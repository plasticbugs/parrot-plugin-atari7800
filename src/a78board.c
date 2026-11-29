// license:BSD-3-Clause
// copyright-holders:Dan Boris, Fabio Priuli, Mike Saarna, Robert Tuccitto, Olivier Galibert, Curt Coder,
//   Brad Oliver, Eric Smith, Juergen Buchmueller, Parrot Cart contributors
//
// a78board.c -- the Atari 7800 as MAME 0.288 runs it, on lib/sched. Each part
// follows its MAME file, with the same names where it helps to read them
// side by side:
//
//   a7800.cpp          the memory map, INPTCTRL and the BIOS view, the TIA's
//                      inputs, the scanline and DMA timers, the halts
//   maria.cpp          Maria: the display lists, the DMA's cycles, the line RAM
//   a78_slot.cpp,      the cart types and their banks
//   rom.cpp
//   mos6530.cpp        the 6532 RIOT: its ports, RAM and timer
//   m6502.cpp          the 6502 (its opcodes: m6502full.inc, m6502part.inc)
//   pokey.cpp          the POKEY on some carts, as far as the game can read it
//   screen.cpp,        the beam's position and the frame's timing
//   timer.cpp
#include "a78board.h"

#include <stdlib.h>
#include <string.h>

#include "m6502.h"
#include "sched/sched.h"

#if defined(PICO_ON_DEVICE) && PICO_ON_DEVICE
#define A78_HOT __attribute__((section(".time_critical.a78")))
#else
#define A78_HOT
#endif

a78_in_t a78_in = {0xFF, 0xF0, 0xFF};
bool a78_draw;
void (*a78_poll)(void);
#if A78_TRACE
void (*a78_trace)(void);
#endif
void (*a78_line)(int y, const uint8_t *cells, const uint8_t *colours, int mode);

void a78_line_pens(const uint8_t *cells, const uint8_t *colours, int mode, uint8_t *pens) {
    switch (mode) {
    case 0:
    case 1:     // 160A, 160B: each cell two pixels
        for (int i = 0; i < 160; i++) pens[2 * i] = pens[2 * i + 1] = colours[cells[i]];
        break;
    case 2:     // 320B, 320D
        for (int i = 0; i < 160; i++) {
            const uint8_t p = cells[i];
            pens[2 * i] = colours[(p & 0x10) | (p & 0x02) | ((p >> 3) & 1)];
            pens[2 * i + 1] = colours[(p & 0x10) | ((p << 1) & 0x02) | ((p >> 2) & 1)];
        }
        break;
    default:    // 320A, 320C
        for (int i = 0; i < 160; i++) {
            const uint8_t p = cells[i];
            pens[2 * i] = colours[(p & 0x1c) | (p & 0x02)];
            pens[2 * i + 1] = colours[(p & 0x1c) | ((p << 1) & 0x02)];
        }
        break;
    }
}
uint8_t a78_tia[0x20];
uint8_t a78_pokey[0x10];
void (*a78_sound_tap)(unsigned reg, unsigned data);

uint8_t a78_ram1[0x800];            // $1800-$1FFF
uint8_t a78_ram2[0x800];            // $2000-$27FF ($0040-$00FF and $0140-$01FF are its first 512 bytes)
uint8_t a78_riot_ram[0x80];         // $0480-$04FF, mirrored at $0580

static a78_cart_t s_cart;
static const uint8_t *s_rom;
static const uint8_t *s_bios;       // 4 KB at $F000, or NULL
static uint8_t *s_cart_ram;         // SuperGame RAM, or the mirrored RAM of type 8 (A78_CART_RAM bytes)
static uint8_t s_ff[64], s_zero[64], s_sink[64];
static int s_bank;

// ---- the timing (a7800_ntsc: 14.31818 MHz) ------------------------------------------
#define CPU_HZ 1789772u                         // 14'318'180 / 8, as MAME's u32 division makes it
#define CPU_AS (SCHED_SEC / CPU_HZ)             // HZ_TO_ATTOSECONDS(clock): a cycle, a RIOT tick
#define PIX_AS (SCHED_SEC / 7159090)            // set_raw's pixel clock, 14'318'180 / 2
#define FRAME_AS (PIX_AS * 454 * 263)           // m_frame_period
#define SCAN_AS (FRAME_AS / 263)                // m_scantime
#define PIXT_AS (FRAME_AS / (263 * 454))        // m_pixeltime
#define VIS_END 251                             // visarea.bottom() + 1: the VBLANK starts here
#define LINES 263
#define TRIGGER_HSYNC 64717
#define TRIGGER_SUSPENDTIME -4000               // diexec.h's TRIGGER_SUSPENDTIME

static sched_time_t s_vblank_start;             // m_vblank_start_time
static uint32_t s_frames;
static bool s_frame_done;
static int s_t_scan, s_t_dma, s_t_vbl, s_t_riot;
static bool s_scan_first;
static int s_line;                              // vpos() at the last scanline tick: the DMA's line too
static int s_trigger;                           // the CPU's m_trigger
static int s_timetrig;

// ---- the 6502 -----------------------------------------------------------------------
m6502_t C;

// memory in 64-byte pages: a pointer to the page's bytes, or NULL for a handler
static const uint8_t *s_rd[1024];
static uint8_t *s_wr[1024];
static uint8_t io_rd(uint16_t a);
static void io_wr(uint16_t a, uint8_t d);

static inline uint8_t mem_rd(uint16_t a) {
    const uint8_t *p = s_rd[a >> 6];
    return __builtin_expect(p != NULL, 1) ? p[a & 63] : io_rd(a);
}
static inline void mem_wr(uint16_t a, uint8_t d) {
    uint8_t *p = s_wr[a >> 6];
    if (__builtin_expect(p != NULL, 1))
        p[a & 63] = d;
    else
        io_wr(a, d);
}
uint8_t a78_rd(uint16_t a) { return mem_rd(a); }
void a78_wr(uint16_t a, uint8_t d) { mem_wr(a, d); }

#define M_RD(a) mem_rd((uint16_t)(a))
#define M_RDOP(a) mem_rd((uint16_t)(a))
#define M_RDARG(a) mem_rd((uint16_t)(a))
#define M_RDPC() mem_rd(C.PC)
#define M_WR(a, v) mem_wr((uint16_t)(a), (uint8_t)(v))
#if A78_SPLIT_OPS
// MAME's two kinds of opcode: whole ones, and the partial ones that pick up an
// instruction a timeslice stopped (m6502part.c). Faster, and 100 KB more.
#include "m6502full.inc"
#define RUN_OP(i) m6502_full[i]()
#else
// one kind: the partial ones, from their start (substate 0) as well
#include "m6502part.inc"
#define RUN_OP(i) m6502_partial[i]()
void m6502_partial_run(int state) { m6502_partial[m6502_index(state)](); }
#endif

void m6502_init(void) {
    memset(&C, 0, sizeof C);
    C.X = 0x80;
    C.P = 0x36;
    C.SP = 0x0100;
    C.inst_state = M6502_STATE_RESET;
}
void m6502_reset(void) {
    C.inst_state = M6502_STATE_RESET;
    C.inst_substate = 0;
    C.nmi_pending = false;
    C.irq_taken = false;
    C.sync = false;
    C.inhibit_interrupts = false;
}
#if A78_TRACE
uint32_t a78_runs, a78_run_cycles;
#endif
A78_HOT int m6502_run(int cycles) {
#if A78_TRACE
    a78_runs++;
    a78_run_cycles += (uint32_t)cycles;
#endif
    C.icount = cycles;
    C.slice = cycles;
    if (C.inst_substate) m6502_partial_run(C.inst_state);
    while (C.icount > 0) {
        if (C.inst_state < 0xff00) {
            C.PPC = C.NPC;
            C.inst_state = C.IR;
#if A78_TRACE
            if (a78_trace) a78_trace();
#endif
        }
        RUN_OP(m6502_index(C.inst_state));
    }
    return C.slice - C.icount;
}
void m6502_set_nmi(int state) {
    // don't accept NMI edge at exactly the same time RESET is cleared
    if (!C.nmi_state && state && sched_total_cycles(0)) C.nmi_pending = true;
    C.nmi_state = state != 0;
}
void m6502_set_irq(int state) { C.irq_state = state != 0; }

// ---- the POKEY: what the game can read back ---------------------------------------------
// MAME runs the POKEY as a device of its own, a clock a cycle, after the 6502 in
// each timeslice. The game reads its RANDOM from where the POKEY has got to, and
// a read or write synchronizes, so the model has a device 1 for it that only
// counts its clocks.
#define SK_RESET 0x03
#define POLY9 0x80
static uint32_t s_p9, s_p17;
static uint8_t s_skctl, s_audctl;
static int s_pk_slice;
static uint8_t s_poly9[0x1ff];      // pokey.cpp's m_poly9, the low 8 bits RANDOM reads
static uint32_t s_poly17_at[512];   // m_poly17's LFSR at every 256th entry (the table is 128K entries)

static int pokey_run(int cycles) {
    s_pk_slice = cycles;
    if (s_skctl & SK_RESET) {
        s_p9 = (s_p9 + (uint32_t)cycles) % 0x1ff;
        s_p17 = (s_p17 + (uint32_t)cycles) % 0x1ffff;
    }
    return cycles;
}

// pokey.cpp's poly_init_9_17: the 17-bit LFSR one step on
static inline uint32_t poly17_step(uint32_t lfsr) {
    const uint32_t in8 = ((lfsr >> 8) ^ (lfsr >> 13)) & 1;
    const uint32_t in = lfsr & 1;
    lfsr = lfsr >> 1;
    lfsr = (lfsr & 0xff7f) | (in8 << 7);
    return (in << 16) | lfsr;
}
static void pokey_polys(void) {
    uint32_t lfsr = 0x1ff;
    for (int i = 0; i < 0x1ff; i++) {
        const uint32_t in = (lfsr ^ (lfsr >> 5)) & 1;
        lfsr = (lfsr >> 1) | (in << 8);
        s_poly9[i] = (uint8_t)lfsr;
    }
    lfsr = 0x1ffff;
    for (uint32_t i = 0; i < 0x1ffff; i++) {
        lfsr = poly17_step(lfsr);
        if ((i & 255) == 0) s_poly17_at[i >> 8] = lfsr;
    }
}
static uint8_t poly17(uint32_t i) {     // (m_poly17[i] >> 8) & 0xff
    uint32_t lfsr = s_poly17_at[i >> 8];
    for (uint32_t k = i & ~255u; k < i; k++) lfsr = poly17_step(lfsr);
    return (uint8_t)(lfsr >> 8);
}

#define SCHED_CPUS 2
#define SCHED_RUN(d, n) ((d) == 0 ? m6502_run(n) : pokey_run(n))
#define SCHED_ABORT(d) ((d) == 0 ? m6502_abort() : (void)0)
#define SCHED_DONE(d) ((d) == 0 ? m6502_done() : s_pk_slice)
#include "sched/sched.c"

// ---- the screen (screen.cpp) ------------------------------------------------------------
// delta / SCAN_AS without a 64-bit division (the M33 has none): a guess from
// delta's top bits times 2^71 / SCAN_AS, put right by a step or two
#define SCAN_INV ((uint64_t)(1ull << 63) / (uint64_t)(SCAN_AS >> 8))   // about 2^71 / SCAN_AS
static inline int per_scan(int64_t delta) {
    if (delta < 0 || delta >= (1ll << 54)) return (int)(delta / SCAN_AS);
    int64_t q = (int64_t)((((uint64_t)delta >> 16) * SCAN_INV) >> 55);
    int64_t r = delta - q * SCAN_AS;
    while (r < 0) { q--; r += SCAN_AS; }
    while (r >= SCAN_AS) { q++; r -= SCAN_AS; }
    return (int)q;
}
static int vpos(void) {
    int64_t delta = sched_now() - s_vblank_start;
    delta += PIXT_AS / 2;
    return (VIS_END + per_scan(delta)) % LINES;
}
static sched_time_t time_until_pos(int v) {
    v += LINES - VIS_END;
    v %= LINES;
    int64_t target = (int64_t)v * SCAN_AS;
    const int64_t cur = sched_now() - s_vblank_start;
    if (target <= cur + PIXT_AS / 2) target += FRAME_AS;
    while (target <= cur) target += FRAME_AS;
    return target - cur;
}
static void vblank_begin(int param) {
    (void)param;
    s_vblank_start = sched_now();
    s_frames++;
    s_frame_done = true;
    sched_timer_adjust(s_t_vbl, time_until_pos(VIS_END), 0, SCHED_NEVER);
}

// ---- the CPU's halts (diexec.cpp) -------------------------------------------------------
static void cpu_trigger(int id) {              // device_execute_interface::trigger
    sched_abort();
    if (sched_suspended(0, SCHED_SUSPEND_TRIGGER) && s_trigger == id) {
        sched_resume(0, SCHED_SUSPEND_TRIGGER);
        s_trigger = 0;
    }
}
static void spin_until_trigger(int id) {
    sched_suspend(0, SCHED_SUSPEND_TRIGGER, true);
    s_trigger = id;
}
static void timed_trigger(int id) { cpu_trigger(id); }
static void spin_until_time(sched_time_t duration) {
    const int id = TRIGGER_SUSPENDTIME + s_timetrig;
    spin_until_trigger(id);
    sched_timer_set(duration, timed_trigger, id);
    s_timetrig = (s_timetrig + 1) % 256;
}
static sched_time_t cycles_to_time(uint64_t cycles) {   // clocks_to_attotime, for under a second
    return (sched_time_t)cycles * CPU_AS;
}

// ---- Maria (maria.cpp) --------------------------------------------------------------------
static uint8_t m_maria_palette[32];
static uint8_t m_line_ram[2][160];
static int m_active_buffer;
static bool m_write_mode;
static uint16_t m_dll, m_dl;
static int m_holey, m_offset;
static uint8_t m_vblank;
static bool m_dmaon;
static uint16_t m_dpp;
static bool m_wsync, m_color_kill, m_cwidth, m_bcntl, m_kangaroo;
static int m_rm;
static bool m_dli;
static uint16_t m_charbase;
static uint8_t s_ctrl;

static void maria_reset(void) {
    memset(m_maria_palette, 0, sizeof m_maria_palette);
    memset(m_line_ram, 0, sizeof m_line_ram);
    m_active_buffer = 0;
    m_write_mode = false;
    m_dmaon = false;
    m_vblank = 0x80;
    m_dll = 0;
    m_wsync = false;
    m_color_kill = m_cwidth = m_bcntl = m_kangaroo = false;
    m_rm = 0;
    m_dl = 0;
    m_holey = 0;
    m_offset = 0;
    m_dpp = 0;
    m_dli = false;
    m_charbase = 0;
}

static inline bool is_holey(uint16_t addr) {
    return ((m_holey & 2) && (addr & 0x9000) == 0x9000) || ((m_holey & 1) && (addr & 0x8800) == 0x8800);
}

// write_line_ram: the cells a byte of graphics makes (2 or 4). Not drawing, only the read
// the cells a byte of graphics makes (2 or 4) in the line buffer lr from offset:
// its pixels that aren't 0, or all of them in Kangaroo mode
static inline __attribute__((always_inline)) int write_cells(uint8_t *lr, uint8_t offset, uint8_t pal, uint8_t data) {
    const int n = m_write_mode ? 2 : 4;
    if (data == 0 && !m_kangaroo) return n;                    // all its cells clear: none drawn
    pal = (uint8_t)(pal << 2);
    if (offset <= 160 - 4 && !m_kangaroo) {                     // the usual: no edge, no Kangaroo mode
        uint8_t *const o = lr + offset;
        if (m_write_mode) {
            if (data & 0xc0) o[0] = (uint8_t)((pal & 0x10) | (data & 0x0c) | (data >> 6));
            if (data & 0x30) o[1] = (uint8_t)((pal & 0x10) | ((data & 0x03) << 2) | ((data & 0x30) >> 4));
        } else {
            if (data & 0xc0) o[0] = (uint8_t)(pal | (data >> 6));
            if (data & 0x30) o[1] = (uint8_t)(pal | ((data >> 4) & 3));
            if (data & 0x0c) o[2] = (uint8_t)(pal | ((data >> 2) & 3));
            if (data & 0x03) o[3] = (uint8_t)(pal | (data & 3));
        }
        return n;
    }
    if (m_write_mode) {
        uint8_t c = (uint8_t)((pal & 0x10) | (data & 0x0c) | (data >> 6));  // P2 D3 D2 D7 D6
        if (((c & 3) || m_kangaroo) && offset < 160) lr[offset] = c;
        offset++;
        c = (uint8_t)((pal & 0x10) | ((data & 0x03) << 2) | ((data & 0x30) >> 4));  // P2 D1 D0 D5 D4
        if (((c & 3) || m_kangaroo) && offset < 160) lr[offset] = c;
        return 2;
    }
    for (int i = 0; i < 4; i++, offset++) {
        const uint8_t c = (uint8_t)(pal | ((data >> (6 - 2 * i)) & 0x03));
        if (((c & 3) || m_kangaroo) && offset < 160) lr[offset] = c;
    }
    return 4;
}

// write_line_ram: a byte of graphics read and its cells written. Not drawing, only the read
static int write_line_ram(uint16_t addr, uint8_t offset, uint8_t pal) {
    const uint8_t data = mem_rd(addr);
    if (!a78_draw) return m_write_mode ? 2 : 4;
    return write_cells(m_line_ram[m_active_buffer], offset, pal, data);
}

// [a, a + n) all memory (no handler, so reading a byte or not changes nothing), not wrapping
static inline bool mem_span(uint32_t a, uint32_t n) {
    if (a + n > 0x10000) return false;
    for (uint32_t p = a >> 6; p <= (a + n - 1) >> 6; p++)
        if (!s_rd[p]) return false;
    return true;
}

static void halt_cpu(int state) {
    if (state)
        spin_until_trigger(TRIGGER_HSYNC);
    else
        cpu_trigger(TRIGGER_HSYNC);
}

// the line: the scanline tick's, 7 cycles before (vpos() then and now are the same)
static inline int dma_line(void) {
#if A78_TRACE
    if (vpos() != s_line) abort();
#endif
    return s_line;
}

static A78_HOT void draw_scanline(void) {
    if (m_dmaon) {
        uint32_t maria_cycles = 16;
        uint16_t dl = m_dl;
        for (;;) {
            uint16_t graph_adr;
            int width;
            uint8_t hpos, pal;
            bool ind;
            const uint8_t *const pg = s_rd[dl >> 6];
            if (pg && (dl & 63) <= 59) {        // the header in memory: each byte read once
                const uint8_t *const h = pg + (dl & 63);
                if ((h[1] & 0x5f) == 0 || maria_cycles >= 426) break;
                graph_adr = (uint16_t)((h[2] << 8) | h[0]);
                if (!(h[1] & 0x1f)) {           // the extended header
                    width = ((h[3] ^ 0xff) & 0x1f) + 1;
                    hpos = h[4];
                    pal = h[3] >> 5;
                    m_write_mode = (h[1] >> 7) & 1;
                    ind = (h[1] >> 5) & 1;
                    dl = (uint16_t)(dl + 5);
                    maria_cycles += 10;
                } else {
                    width = ((h[1] ^ 0xff) & 0x1f) + 1;
                    hpos = h[3];
                    pal = h[1] >> 5;
                    ind = false;
                    dl = (uint16_t)(dl + 4);
                    maria_cycles += 8;
                }
            } else if ((mem_rd((uint16_t)(dl + 1)) & 0x5f) == 0 || maria_cycles >= 426) {
                break;
            } else if (!(mem_rd((uint16_t)(dl + 1)) & 0x1f)) {      // the extended header, every read as MAME's
                graph_adr = (uint16_t)((mem_rd((uint16_t)(dl + 2)) << 8) | mem_rd(dl));
                width = ((mem_rd((uint16_t)(dl + 3)) ^ 0xff) & 0x1f) + 1;
                hpos = mem_rd((uint16_t)(dl + 4));
                pal = mem_rd((uint16_t)(dl + 3)) >> 5;
                m_write_mode = (mem_rd((uint16_t)(dl + 1)) >> 7) & 1;
                ind = (mem_rd((uint16_t)(dl + 1)) >> 5) & 1;
                dl = (uint16_t)(dl + 5);
                maria_cycles += 10;
            } else {
                graph_adr = (uint16_t)((mem_rd((uint16_t)(dl + 2)) << 8) | mem_rd(dl));
                width = ((mem_rd((uint16_t)(dl + 1)) ^ 0xff) & 0x1f) + 1;
                hpos = mem_rd((uint16_t)(dl + 3));
                pal = mem_rd((uint16_t)(dl + 1)) >> 5;
                ind = false;
                dl = (uint16_t)(dl + 4);
                maria_cycles += 8;
            }
            // the graphics: when they're all memory, as MAME does them but without
            // the reads a frame not drawn doesn't need
            if (maria_cycles >= 426) continue;
            const int holey = m_holey;
            const bool draw = a78_draw;
            uint8_t *const lr = m_line_ram[m_active_buffer];
            if (ind) {
                const uint16_t base = (uint16_t)(m_charbase + (m_offset << 8));    // (m_charbase | c) + (m_offset << 8) less c
                if (mem_span(graph_adr, (uint32_t)width) && mem_span(base, 256u + m_cwidth)) {
                    const uint32_t step = m_cwidth ? 9 : 6;
                    if (!draw && !holey) {
                        uint32_t n = (426 - maria_cycles + step - 1) / step;
                        if (n > (uint32_t)width) n = (uint32_t)width;
                        maria_cycles += step * n;
                        continue;
                    }
                    for (int x = 0; x < width; x++) {
                        if (maria_cycles >= 426) break;
                        const uint16_t data_addr = (uint16_t)(base + mem_rd((uint16_t)(graph_adr + x)));
                        if (holey && is_holey(data_addr)) continue;
                        maria_cycles += step;
                        if (draw) {
                            hpos = (uint8_t)(hpos + write_cells(lr, hpos, pal, mem_rd(data_addr)));
                            if (m_cwidth) hpos = (uint8_t)(hpos + write_cells(lr, hpos, pal, mem_rd((uint16_t)(data_addr + 1))));
                        }
                    }
                    continue;
                }
            } else {
                const uint16_t base = (uint16_t)(graph_adr + (m_offset << 8));
                if (mem_span(base, (uint32_t)width)) {
                    if (!draw && !holey) {
                        uint32_t n = (426 - maria_cycles + 2) / 3;
                        if (n > (uint32_t)width) n = (uint32_t)width;
                        maria_cycles += 3 * n;
                        continue;
                    }
                    for (int x = 0; x < width; x++) {
                        if (maria_cycles >= 426) break;
                        const uint16_t data_addr = (uint16_t)(base + x);
                        if (holey && is_holey(data_addr)) continue;
                        maria_cycles += 3;
                        if (draw) hpos = (uint8_t)(hpos + write_cells(lr, hpos, pal, mem_rd(data_addr)));
                    }
                    continue;
                }
            }
            // the rest (a handler's register among them): every read as MAME makes it
            for (int x = 0; x < width; x++) {
                if (maria_cycles >= 426) break;
                if (ind) {
                    const uint8_t c = mem_rd((uint16_t)(graph_adr + x));
                    const uint16_t data_addr = (uint16_t)((m_charbase | c) + (m_offset << 8));
                    if (is_holey(data_addr)) continue;
                    maria_cycles += 3;
                    if (m_cwidth) {
                        hpos = (uint8_t)(hpos + write_line_ram(data_addr, hpos, pal));
                        hpos = (uint8_t)(hpos + write_line_ram((uint16_t)(data_addr + 1), hpos, pal));
                        maria_cycles += 6;
                    } else {
                        hpos = (uint8_t)(hpos + write_line_ram(data_addr, hpos, pal));
                        maria_cycles += 3;
                    }
                } else {
                    const uint16_t data_addr = (uint16_t)(graph_adr + x + (m_offset << 8));
                    if (is_holey(data_addr)) continue;
                    hpos = (uint8_t)(hpos + write_line_ram(data_addr, hpos, pal));
                    maria_cycles += 3;
                }
            }
        }
        // Last Line post-render DMA cycle penalties
        if (m_offset == 0) {
            maria_cycles += 6;
            if (mem_rd((uint16_t)(m_dll + 3)) & 0x80) maria_cycles += 17;
        }
        // If MARIA used up all of the DMA time then the CPU can't run until next line
        if (maria_cycles >= 426) {
            halt_cpu(1);
            m_wsync = true;
        }
        if (!m_wsync) spin_until_time(cycles_to_time((maria_cycles + 3) / 4));   // dma_wait_cb
    }

    // draw the line buffer to the screen
    m_active_buffer ^= 1;
    if (!a78_draw) return;
    uint8_t *const lr = m_line_ram[m_active_buffer];
    const int y = dma_line() - A78_TOP;
    if (y >= 0 && y < A78_H) {
        const uint8_t kill = m_color_kill ? 0x0f : 0xff;
        uint8_t colours[32];
        for (int i = 0; i < 32; i++) colours[i] = m_maria_palette[i] & kill;
        if (a78_line) a78_line(y, lr, colours, m_rm);
    }
    memset(lr, 0, 160);    // the buffer is cleared once shown
}

static void maria_interrupt(int v) {
    if (m_wsync) {
        halt_cpu(0);
        m_wsync = false;
    }
    const int frame_scanline = v % (LINES + 1);
    if (frame_scanline == 16) m_vblank = 0x00;
    if (frame_scanline == LINES - 5) m_vblank = 0x80;
}

static void dll_entry(void) {
    m_dl = (uint16_t)((mem_rd((uint16_t)(m_dll + 1)) << 8) | mem_rd((uint16_t)(m_dll + 2)));
    const uint8_t header = mem_rd(m_dll);
    m_offset = header & 0x0f;
    m_holey = (header & 0x60) >> 5;
    m_dli = (header >> 7) & 1;
}

static void maria_startdma(int param) {
    (void)param;
    const int frame_scanline = dma_line() % (LINES + 1);
    if (frame_scanline == 16 && m_dmaon) {
        m_dll = m_dpp;     // end of vblank
        dll_entry();
    }
    if (frame_scanline > 15 && frame_scanline < LINES - 5) draw_scanline();
    if (frame_scanline > 16 && frame_scanline < LINES - 5 && m_dmaon) {
        if (m_offset == 0) {
            m_dll = (uint16_t)(m_dll + 3);
            dll_entry();
        } else
            m_offset--;
    }
    if (m_dli) {
        sched_set_input(0, SCHED_ASSERT_LINE);     // pulse_input_line(NMI, zero)
        sched_set_input(0, SCHED_CLEAR_LINE);
        m_dli = false;
    }
}

static uint8_t maria_read(int offset) { return offset == 0x08 ? m_vblank : 0x00; }

static void maria_write(int offset, uint8_t data) {
    if (offset & 3) m_maria_palette[offset] = data;
    switch (offset) {
    case 0x00:
        for (int i = 0; i < 8; i++) m_maria_palette[4 * i] = data;
        break;
    case 0x04:     // WSYNC
        halt_cpu(1);
        m_wsync = true;
        break;
    case 0x0c: m_dpp = (uint16_t)((m_dpp & 0x00ff) | (data << 8)); break;
    case 0x10: m_dpp = (uint16_t)((m_dpp & 0xff00) | data); break;
    case 0x14: m_charbase = (uint16_t)(data << 8); break;
    case 0x1c:
        s_ctrl = data;
        m_color_kill = (data >> 7) & 1;
        switch ((data >> 5) & 3) {
        case 2: m_dmaon = true; break;
        case 3: m_dmaon = false; break;
        default: break;     // DMA test modes
        }
        m_cwidth = (data >> 4) & 1;
        m_bcntl = (data >> 3) & 1;
        m_kangaroo = (data >> 2) & 1;
        m_rm = data & 3;
        break;
    }
}

// ---- a7800.cpp: INPTCTRL, the TIA's inputs, the timers ------------------------------------
static bool m_ctrl_lock, m_maria_flag, m_bios_on;
static uint8_t m_ctrl_reg;
static bool m_p1_one_button = true, m_p2_one_button = true;
static void map_cart(void);
static void map_bank(int bank);

static uint8_t tia_r(int offset) {
    const uint8_t b = a78_in.buttons;
    switch (offset & 0x0f) {
    case 0x00: case 0x01: case 0x02: case 0x03:
    case 0x04: case 0x05: case 0x06: case 0x07: return 0x00;
    case 0x08: return (uint8_t)((b & 0x02) << 6);
    case 0x09: return (uint8_t)((b & 0x08) << 4);
    case 0x0a: return (uint8_t)((b & 0x01) << 7);
    case 0x0b: return (uint8_t)((b & 0x04) << 5);
    case 0x0c: return ((b & 0x08) || (b & 0x02)) && m_p1_one_button ? 0x00 : 0x80;
    case 0x0d: return ((b & 0x01) || (b & 0x04)) && m_p2_one_button ? 0x00 : 0x80;
    default: return 0xff;
    }
}

static void tia_w(int offset, uint8_t data) {
    if (data & 1) {
        if (m_ctrl_lock && offset == 0x01)
            m_maria_flag = true;
        else if (!m_ctrl_lock)
            m_maria_flag = true;
    }
    if (!m_ctrl_lock) {
        m_ctrl_lock = data & 1;
        m_ctrl_reg = data;
        const bool on = !(m_ctrl_reg & 4);
        if (on != m_bios_on) {
            m_bios_on = on;
            map_cart();
        }
    }
    a78_tia[offset] = data;     // tia_sound_w
    if (a78_sound_tap) a78_sound_tap((unsigned)offset, data);
}

static void scanline_tick(int param) {          // timer.cpp's scanline_tick, a7800_state::interrupt
    (void)param;
    int next_vpos = 0;
    if (!s_scan_first) {
        const int v = vpos();
        s_line = v;
        sched_timer_adjust(s_t_dma, cycles_to_time(7), 0, SCHED_NEVER);   // DMA begins 7 cycles after hblank
        maria_interrupt(v);
        if (v + 1 < LINES) next_vpos = v + 1;
        if (a78_poll && (v & 63) == 0) a78_poll();      // the plugin's lists, four times a frame
    }
    s_scan_first = false;
    sched_timer_adjust(s_t_scan, time_until_pos(next_vpos), 0, SCHED_NEVER);
}

// ---- the 6532 RIOT (mos6530.cpp) ------------------------------------------------------------
enum { TIMER_IDLE, TIMER_COUNTING, TIMER_SPINNING };
static uint8_t r_pa_out, r_pa_ddr, r_pb_out, r_pb_ddr, r_pa7, r_pa7_dir;
static bool r_ie_timer, r_irq_timer, r_ie_edge, r_irq_edge;
static int r_timershift, r_timerstate;
static sched_time_t r_timeout;

static sched_time_t from_ticks_abs(uint64_t ticks) {   // attotime::from_ticks(ticks, clock), from the epoch
    const uint64_t secs = ticks / CPU_HZ, rem = ticks % CPU_HZ;
    return ((sched_time_t)secs - (sched_time_t)sched_epoch()) * SCHED_SEC + (sched_time_t)rem * CPU_AS;
}
// attotime::as_ticks(clock) of a time under a second, floor(t * CPU_HZ / 1e18),
// without a 64-bit division (the M33 has none, and games read the timer in a
// loop): a guess from t's top bits, put right by comparing t * CPU_HZ with
// guess * 1e18 exactly, in 32-bit pieces
#define TICK_INV ((uint64_t)(1ull << 63) / (uint64_t)CPU_AS)     // about 2^63 / CPU_AS
#define E18_HI (1000000000000000000ull >> 32)
#define E18_LO (1000000000000000000ull & 0xffffffffu)
static inline bool ticks_le(uint64_t g, uint64_t th, uint64_t tl) {    // g * 1e18 <= t * CPU_HZ
    const uint64_t xl = tl * CPU_HZ, yl = g * E18_LO;
    const uint64_t xh = th * CPU_HZ + (xl >> 32), yh = g * E18_HI + (yl >> 32);
    return yh < xh || (yh == xh && (uint32_t)yl <= (uint32_t)xl);
}
static int64_t ticks_of(sched_time_t t) {
    if (t < 0 || t >= SCHED_SEC) return (int64_t)sched_ticks(t, CPU_HZ) - (int64_t)sched_ticks(0, CPU_HZ);
    const uint64_t th = (uint64_t)t >> 32, tl = (uint64_t)t & 0xffffffffu;
    uint64_t g = (((uint64_t)t >> 20) * TICK_INV) >> 43;
    while (g > 0 && !ticks_le(g, th, tl)) g--;
    while (ticks_le(g + 1, th, tl)) g++;
#if A78_TRACE
    if ((int64_t)g != (int64_t)sched_ticks(t, CPU_HZ) - (int64_t)sched_ticks(0, CPU_HZ)) abort();
#endif
    return (int64_t)g;
}

static void riot_update_pb(void) {
    const uint8_t data = (uint8_t)((r_pb_out & r_pb_ddr) | (r_pb_ddr ^ 0xff));
    m_p1_one_button = (data >> 2) & 1;          // riot_button_pullup_w
    m_p2_one_button = (data >> 4) & 1;
}
static void riot_edge_detect(void) {
    const uint8_t data = (uint8_t)((r_pa_out & r_pa_ddr) | (0xff & ~r_pa_ddr));   // m_pa_in stays 0xff
    const uint8_t state = (data >> 7) & 1;
    if ((r_pa7 ^ state) && !(r_pa7_dir ^ state) && !r_irq_edge) r_irq_edge = true;   // (its IRQ goes nowhere)
    r_pa7 = state;
}
static uint8_t riot_get_timer(void) {
    const int shift = r_timerstate == TIMER_COUNTING ? r_timershift : 0;
    const int64_t remain = ticks_of(sched_timer_remaining(s_t_riot));
    const uint8_t val = (uint8_t)(remain >> shift);
    return (remain & ((1 << shift) - 1)) ? val : (uint8_t)(val - 1);
}
static void riot_timer_start(uint8_t data) {
    r_timerstate = TIMER_COUNTING;
    const sched_time_t now = sched_now();
    const uint64_t target = sched_ticks(now, CPU_HZ) + 1 + ((uint64_t)data << r_timershift);
    sched_timer_adjust(s_t_riot, from_ticks_abs(target) - now, 0, SCHED_NEVER);
}
static void riot_timer_end(int param) {
    (void)param;
    if (r_timerstate == TIMER_COUNTING) {
        r_timeout = sched_now();
        r_irq_timer = true;
    }
    r_timerstate = TIMER_SPINNING;
    sched_timer_adjust(s_t_riot, 256 * CPU_AS, 0, SCHED_NEVER);
}
static uint8_t riot_timer_r(bool ie) {
    const uint8_t data = riot_get_timer();
    if (r_timeout < sched_now() - SCHED_SEC / (2 * CPU_HZ)) {   // attotime::from_hz(2 * clock())
        r_irq_timer = false;
        if (r_timerstate == TIMER_SPINNING) riot_timer_start(data);
    }
    r_ie_timer = ie;
    return data;
}
static uint8_t riot_r(int offset) {
    switch (offset) {
    case 0x00: case 0x08: case 0x10: case 0x18:
        return (uint8_t)((r_pa_out & r_pa_ddr) | (a78_in.joy & ~r_pa_ddr));
    case 0x01: case 0x09: case 0x11: case 0x19: return r_pa_ddr;
    case 0x02: case 0x0a: case 0x12: case 0x1a:
        return (uint8_t)((r_pb_out & r_pb_ddr) | (a78_in.console & ~r_pb_ddr));
    case 0x03: case 0x0b: case 0x13: case 0x1b: return r_pb_ddr;
    case 0x04: case 0x06: case 0x14: case 0x16: return riot_timer_r(false);
    case 0x0c: case 0x0e: case 0x1c: case 0x1e: return riot_timer_r(true);
    default: {     // 0x05 mirror 0x1a: irq_r
        const uint8_t data = (uint8_t)((r_irq_timer ? 0x80 : 0) | (r_irq_edge ? 0x40 : 0));
        r_irq_edge = false;
        return data;
    }
    }
}
static void riot_w(int offset, uint8_t data) {
    switch (offset) {
    case 0x00: case 0x08: case 0x10: case 0x18:
        r_pa_out = data;
        riot_edge_detect();
        return;
    case 0x01: case 0x09: case 0x11: case 0x19:
        r_pa_ddr = data;
        riot_edge_detect();
        return;
    case 0x02: case 0x0a: case 0x12: case 0x1a:
        r_pb_out = data;
        riot_update_pb();
        return;
    case 0x03: case 0x0b: case 0x13: case 0x1b:
        r_pb_ddr = data;
        riot_update_pb();
        return;
    }
    if (offset >= 0x14 && offset <= 0x17) {     // timer_off_w
        static const uint8_t timershift[4] = {0, 3, 6, 10};
        r_timershift = timershift[offset & 3];
        riot_timer_start(data);
        r_irq_timer = false;
        r_ie_timer = false;
    } else if (offset >= 0x1c) {                // timer_on_w
        static const uint8_t timershift[4] = {0, 3, 6, 10};
        r_timershift = timershift[offset & 3];
        riot_timer_start(data);
        r_irq_timer = false;
        r_ie_timer = true;
    } else if ((offset & 0x04) && !(offset & 0x10)) {     // 0x04-0x07, 0x0c-0x0f: edge_w
        r_pa7_dir = offset & 1;
        r_ie_edge = (offset >> 1) & 1;
    }
}
static void riot_reset(void) {
    r_pa_out = r_pa_ddr = r_pb_out = r_pb_ddr = 0;
    r_ie_timer = r_ie_edge = r_irq_edge = false;
    r_pa7_dir = 0;
    riot_update_pb();
    riot_edge_detect();
}

// ---- the POKEY's registers ---------------------------------------------------------------
static uint8_t pokey_r(int offset) {
    sched_synchronize(NULL, 0);     // force resync
    switch (offset & 15) {
    case 0x0a: return s_audctl & POLY9 ? s_poly9[s_p9] : poly17(s_p17);   // RANDOM
    case 0x08: return s_skctl & SK_RESET ? 0xff : 0x00;     // ALLPOT: m_ALLPOT (0), or its complement
    case 0x09: return 0x09;         // KBCODE: no key
    case 0x0d: return 0x00;         // SERIN
    case 0x0e: return 0xf7;         // IRQST: IRQ_SEROC, active low
    case 0x0f: return 0xff;         // SKSTAT
    default: return 0x00;           // POT0-7: none measured (m_pot_counter)
    }
}
static void pokey_sync_write(int param) {
    const int offset = (param >> 8) & 0x0f;
    const uint8_t data = (uint8_t)param;
    if (offset == 0x0f) {          // SKCTL
        if (data == s_skctl) return;
        s_skctl = data;
        if (!(data & SK_RESET)) s_p9 = s_p17 = 0;
    }
    if (offset == 0x08) s_audctl = data;
    a78_pokey[offset] = data;
}
static void pokey_w(int offset, uint8_t data) {
    sched_synchronize(pokey_sync_write, (offset & 0x0f) << 8 | data);
    if (a78_sound_tap) a78_sound_tap(0x40 + (unsigned)(offset & 0x0f), data);
}

// ---- the cart (a78_slot.cpp, rom.cpp) -------------------------------------------------------
// read_40xx and write_40xx for the bytes the page tables can't hold
static uint8_t cart_rd(uint16_t a) {
    const uint32_t offset = a - 0x4000u;
    if ((s_cart.type == A78_TYPE1 || s_cart.type == A78_TYPE3) && offset < 0x4000) return pokey_r((int)(offset & 0x0f));
    return 0xff;    // (not reached: every other byte is in the tables)
}
static void cart_wr(uint16_t a, uint8_t d) {
    const uint32_t offset = a - 0x4000u;
    switch (s_cart.type) {
    case A78_TYPE1:
        if (offset < 0x4000) pokey_w((int)(offset & 0x0f), d);
        break;
    case A78_TYPE2:
    case A78_TYPE6:
        if (offset >= 0x4000 && offset < 0x8000) {
            map_bank(d & s_cart.bank_mask);
        }
        break;
    case A78_TYPE3:
        if (offset < 0x4000)
            pokey_w((int)(offset & 0x0f), d);
        else if (offset < 0x8000) {
            map_bank(d & s_cart.bank_mask);
        }
        break;
    case A78_TYPEA:
        if (offset >= 0x4000 && offset < 0x8000) {
            map_bank((d & s_cart.bank_mask) + 1);
        }
        break;
    case A78_ABSOLUTE:
        if (offset == 0x4000) {
            if (d & 1)
                map_bank(0);
            else if (d & 2)
                map_bank(1);
        }
        break;
    case A78_ACTIVISION:
        if (offset >= 0xa000) {
            map_bank((int)(offset & 7));
        }
        break;
    default: break;
    }
}

// the ROM byte at offset (from $4000) of read_40xx, as a pointer, or NULL for a handler
static const uint8_t *cart_page(uint32_t offset) {
    const uint8_t *rom = s_rom;
    const int m = s_cart.bank_mask;
    switch (s_cart.type) {
    case A78_TYPE0:
    case A78_TYPE1:
    case A78_TYPE8:
        if (offset < 0x4000 && s_cart.type == A78_TYPE1) return NULL;
        if (offset < 0x4000 && s_cart.type == A78_TYPE8) return s_cart_ram + (offset & 0xfeff);
        if ((int32_t)(offset + 0x4000) < s_cart.base_rom) return s_ff;
        return rom + (int32_t)(offset + 0x4000) - s_cart.base_rom;
    case A78_TYPE2:
        if (offset < 0x4000) return rom + (offset & 0x3fff) + (uint32_t)(m - 1) * 0x4000;
        if (offset < 0x8000) return rom + (offset & 0x3fff) + (uint32_t)s_bank * 0x4000;
        return rom + (offset & 0x3fff) + (uint32_t)m * 0x4000;
    case A78_TYPE3:
        if (offset < 0x4000) return NULL;
        if (offset < 0x8000) return rom + (offset & 0x3fff) + (uint32_t)s_bank * 0x4000;
        return rom + (offset & 0x3fff) + (uint32_t)m * 0x4000;
    case A78_TYPE6:
        if (offset < 0x4000) return s_cart_ram + offset;
        if (offset < 0x8000) return rom + (offset & 0x3fff) + (uint32_t)s_bank * 0x4000;
        return rom + (offset & 0x3fff) + (uint32_t)m * 0x4000;
    case A78_TYPEA:
        if (offset < 0x4000) return rom + (offset & 0x3fff);
        if (offset < 0x8000) return rom + (offset & 0x3fff) + (uint32_t)s_bank * 0x4000;
        return rom + (offset & 0x3fff) + (uint32_t)(m + 1) * 0x4000;
    case A78_ABSOLUTE:
        if (offset < 0x4000) return rom + (offset & 0x3fff) + (uint32_t)s_bank * 0x4000;
        return rom + (offset - 0x4000) + 0x8000;
    case A78_ACTIVISION:
        switch (offset & 0xe000) {
        case 0x0000:
        case 0x2000: return rom + (offset | 0x18000);
        case 0x6000:
        case 0x8000: return rom + ((offset & 0x3fff) | (uint32_t)s_bank * 0x4000);
        default: return rom + (offset | 0x1c000);    // 0x4000, 0xa000
        }
    }
    return s_ff;
}

static bool cart_writes(uint32_t offset) {      // does write_40xx do anything here?
    switch (s_cart.type) {
    case A78_TYPE1: return offset < 0x4000;
    case A78_TYPE2: case A78_TYPE6: case A78_TYPEA: return offset >= 0x4000 && offset < 0x8000;
    case A78_TYPE3: return offset < 0x8000;
    case A78_ABSOLUTE: return offset < 0x4040 && offset >= 0x4000;
    case A78_ACTIVISION: return offset >= 0xa000;
    default: return false;
    }
}

static void map_cart_pages(uint32_t lo, uint32_t hi) {
    for (uint32_t p = lo; p < hi; p++) {
        const uint32_t offset = p * 64 - 0x4000;
        if (m_bios_on && p >= 0x300) {      // the BIOS view: ROM, writes go nowhere
            const uint32_t at = p * 64 - 0xc000;
            s_rd[p] = s_bios && at >= 0x3000 ? s_bios + at - 0x3000 : s_ff;
            s_wr[p] = s_sink;
            continue;
        }
        s_rd[p] = cart_page(offset);
        if ((s_cart.type == A78_TYPE6 && offset < 0x4000) || (s_cart.type == A78_TYPE8 && offset < 0x4000))
            s_wr[p] = (uint8_t *)s_rd[p];
        else
            s_wr[p] = cart_writes(offset) ? NULL : s_sink;
    }
}
static void map_cart(void) { map_cart_pages(0x100, 0x400); }

// a bank switch: only the pages its bank shows change (and nothing, if it's the same bank)
static void map_bank(int bank) {
    if (bank == s_bank) return;
    s_bank = bank;
    switch (s_cart.type) {
    case A78_ABSOLUTE: map_cart_pages(0x100, 0x200); break;     // $4000-$7FFF
    case A78_ACTIVISION: map_cart_pages(0x280, 0x380); break;   // $A000-$DFFF
    default: map_cart_pages(0x200, 0x300); break;               // $8000-$BFFF
    }
}

// ---- the low memory -----------------------------------------------------------------------
static uint8_t io_rd(uint16_t a) {
    if ((a & 0xfce0) == 0x0000) return tia_r(a & 0x1f);
    if ((a & 0xfce0) == 0x0020) return maria_read(a & 0x1f);
    if ((a & 0xfe80) == 0x0280) return riot_r(a & 0x1f);
    if (a >= 0x4000) return cart_rd(a);
    return 0;
}
static void io_wr(uint16_t a, uint8_t d) {
    if ((a & 0xfce0) == 0x0000)
        tia_w(a & 0x1f, d);
    else if ((a & 0xfce0) == 0x0020)
        maria_write(a & 0x1f, d);
    else if ((a & 0xfe80) == 0x0280)
        riot_w(a & 0x1f, d);
    else if (a >= 0x4000)
        cart_wr(a, d);
}

static void map_low(void) {
    for (uint32_t p = 0; p < 0x100; p++) {
        const uint32_t a = p * 64;
        const uint8_t *r = s_zero;
        uint8_t *w = s_sink;
        if (a < 0x400 && ((a & 0xfce0) == 0x0000 || (a & 0xfce0) == 0x0020)) r = w = NULL;    // TIA, Maria
        else if (a < 0x400 && (a & 0xfe80) == 0x0280) r = w = NULL;                            // the RIOT's ports
        else if (a < 0x200) r = w = a78_ram2 + a;                                               // $0040-$00FF, $0140-$01FF
        else if (a < 0x600 && (a & 0xfe80) == 0x0480) r = w = a78_riot_ram + (a & 0x7f);
        else if (a >= 0x1800 && a < 0x2000) r = w = a78_ram1 + (a - 0x1800);
        else if (a >= 0x2000 && a < 0x2800) r = w = a78_ram2 + (a - 0x2000);
        s_rd[p] = r;
        s_wr[p] = w;
    }
}

uint8_t a78_peek(uint16_t a) {
    const uint8_t *p = s_rd[a >> 6];
    return p ? p[a & 63] : 0;
}

// ---- power on and reset ---------------------------------------------------------------------
bool a78_cart_has_ram(const a78_cart_t *cart) { return cart->type == A78_TYPE6 || cart->type == A78_TYPE8; }

void a78_load(const a78_cart_t *cart, const uint8_t *rom, const uint8_t *bios, uint8_t *cart_ram) {
    s_cart = *cart;
    s_rom = rom;
    s_cart_ram = cart_ram;
    s_bios = bios;
    memset(s_ff, 0xff, sizeof s_ff);
    pokey_polys();
}

void a78_reset(void) {
    // power on: MAME's device_start, then machine and device resets
    memset(a78_ram1, 0, sizeof a78_ram1);
    memset(a78_ram2, 0, sizeof a78_ram2);
    memset(a78_riot_ram, 0, sizeof a78_riot_ram);
    if (s_cart_ram) memset(s_cart_ram, 0, A78_CART_RAM);
    memset(a78_tia, 0, sizeof a78_tia);
    memset(a78_pokey, 0, sizeof a78_pokey);
    sched_init();
    sched_cpu(0, CPU_HZ, 1, 1);
    sched_cpu(1, CPU_HZ, 1, 1);
    sched_line(0, 0, SCHED_LINE_NORMAL, 0, m6502_set_nmi);
    sched_keep(&s_vblank_start);
    sched_keep(&r_timeout);
    s_vblank_start = 0;
    s_frames = 0;
    s_trigger = 0;
    s_timetrig = 0;
    s_t_vbl = sched_timer_alloc(vblank_begin);
    s_t_scan = sched_timer_alloc(scanline_tick);
    s_t_dma = sched_timer_alloc(maria_startdma);
    s_t_riot = sched_timer_alloc(riot_timer_end);
    // the screen's start: the first VBLANK a frame from now
    sched_timer_adjust(s_t_vbl, time_until_pos(VIS_END), 0, SCHED_NEVER);
    // the RIOT's device_start
    r_timershift = 10;
    r_timerstate = TIMER_COUNTING;
    r_pa7 = 1;
    r_irq_timer = false;
    r_timeout = 0;
    sched_timer_adjust(s_t_riot, (sched_time_t)(256 << 10) * CPU_AS, 0, SCHED_NEVER);
    // the resets
    m6502_init();
    sched_reset_cpu(0);
    m6502_reset();
    maria_reset();
    riot_reset();
    s_bank = 0;
    s_p9 = s_p17 = 0;
    s_skctl = 0;
    s_audctl = 0;
    if (s_cart.pokey) {
        sched_reset_cpu(1);
    } else {
        sched_reset_cpu(1);
        sched_suspend(1, SCHED_SUSPEND_DISABLE, false);    // MAME has no such device
    }
    m_ctrl_lock = false;
    m_ctrl_reg = 0;
    m_maria_flag = false;
    m_bios_on = true;
    if (!s_bios) {      // as if the BIOS had passed the cart: locked, Maria on, the BIOS out
        m_ctrl_lock = true;
        m_ctrl_reg = 0x07;
        m_maria_flag = true;
        m_bios_on = false;
    }
    m_p1_one_button = m_p2_one_button = true;
    riot_update_pb();
    map_low();
    map_cart();
    s_scan_first = true;
    sched_timer_adjust(s_t_scan, 0, 0, SCHED_NEVER);
}

void a78_frame(void) {
    s_frame_done = false;
    while (!s_frame_done) sched_timeslice();
}

uint32_t a78_frames(void) { return s_frames; }
uint64_t a78_cpu_cycles(void) { return sched_total_cycles(0); }

void a78_state(a78_video_t *v) {
    memcpy(v->palette, m_maria_palette, 32);
    v->dll = m_dll;
    v->dl = m_dl;
    v->dpp = m_dpp;
    v->charbase = m_charbase;
    v->offset = (uint8_t)m_offset;
    v->holey = (uint8_t)m_holey;
    v->ctrl = s_ctrl;
    v->vblank = m_vblank;
    v->dmaon = m_dmaon;
    v->wsync = m_wsync;
    v->dli = m_dli;
    v->ctrl_reg = m_ctrl_reg;
    v->ctrl_lock = m_ctrl_lock;
    v->bank = s_bank;
}
