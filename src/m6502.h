// license:BSD-3-Clause
// copyright-holders:Olivier Galibert, Parrot Cart contributors
//
// m6502.h -- the NMOS 6502 as MAME 0.288 runs it (src/devices/cpu/m6502/
// m6502.cpp and om6502.lst), in C, for one CPU. The opcodes are made by
// tools/a7800/m6502gen.py from MAME's microcode, a bus cycle a line, and
// the CPU stops on the bus cycle where its timeslice ends, as MAME's does,
// so a board on lib/sched runs the cycles MAME's runs, in the same order.
//
// The file that includes it first defines the memory:
//
//   M_RD(a)      a read (data, stack, a dummy read)
//   M_RDOP(a)    an opcode fetch (read_sync)
//   M_RDARG(a)   an operand or vector fetch (read_arg)
//   M_RDPC()     M_RDARG(C.PC)
//   M_WR(a, v)   a write
//
// For lib/sched: m6502_run, m6502_abort, m6502_done; m6502_set_nmi and
// m6502_set_irq are execute_set_input.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#if defined(PICO_ON_DEVICE) && PICO_ON_DEVICE
#define M6502_HOT __attribute__((section(".time_critical.m6502")))
#else
#define M6502_HOT
#endif

enum { F_N = 0x80, F_V = 0x40, F_E = 0x20, F_B = 0x10, F_D = 0x08, F_I = 0x04, F_Z = 0x02, F_C = 0x01 };
#define M6502_STATE_RESET 0xff00

typedef struct {
    uint16_t PPC, NPC, PC, SP, TMP;
    uint8_t TMP2, A, X, Y, P, IR;
    int inst_state, inst_substate;
    int icount, slice;           // slice: the cycles of this timeslice (less any taken back)
    uint64_t end;                // total cycles at the end of this timeslice
    bool nmi_state, irq_state, nmi_pending, irq_taken, sync, inhibit_interrupts;
} m6502_t;

extern m6502_t C;               // the one 6502 (in a78board.c)

// device_start's values, then device_reset's
void m6502_init(void);
void m6502_reset(void);
int m6502_run(int cycles);
static inline int m6502_done(void) { return C.slice - C.icount; }
static inline void m6502_abort(void) {
    if (C.icount > 0) {
        C.end -= (uint64_t)(int64_t)C.icount;
        C.slice -= C.icount;
        C.icount = 0;
    }
}
// total_cycles(): since the reset, to now
static inline uint64_t m6502_total(void) { return C.end - (uint64_t)(int64_t)C.icount; }
void m6502_set_nmi(int state);
void m6502_set_irq(int state);
// the partial opcodes (m6502part.c): pick up an instruction a timeslice stopped in
void m6502_partial_run(int state);

// ---- the helpers the microcode calls (m6502.cpp and m6502.h) ----------------------------
static inline bool page_changing(uint16_t base, int delta) { return ((base + delta) ^ base) & 0xff00; }
static inline uint16_t set_l(uint16_t base, uint8_t val) { return (uint16_t)((base & 0xff00) | val); }
static inline uint16_t set_h(uint16_t base, uint8_t val) { return (uint16_t)((base & 0x00ff) | (val << 8)); }
static inline void dec_SP(void) { C.SP = set_l(C.SP, (uint8_t)(C.SP - 1)); }
static inline void inc_SP(void) { C.SP = set_l(C.SP, (uint8_t)(C.SP + 1)); }

static inline void set_nz(uint8_t v) {
    C.P &= ~(F_Z | F_N);
    if (v & 0x80) C.P |= F_N;
    if (!v) C.P |= F_Z;
}

static inline void prefetch_start(void) {
    C.sync = true;
    C.NPC = C.PC;
}
static inline void prefetch_end(void) {
    C.sync = false;
    if ((C.nmi_pending || (C.irq_state && !(C.P & F_I))) && !C.inhibit_interrupts) {
        C.irq_taken = true;
        C.IR = 0x00;
    } else
        C.PC++;
}
static inline void prefetch_end_noirq(void) {
    C.sync = false;
    C.PC++;
}

static inline void do_adc_d(uint8_t val) {
    uint8_t c = C.P & F_C ? 1 : 0;
    C.P &= ~(F_N | F_V | F_Z | F_C);
    uint8_t al = (uint8_t)((C.A & 15) + (val & 15) + c);
    if (al > 9) al += 6;
    uint8_t ah = (uint8_t)((C.A >> 4) + (val >> 4) + (al > 15));
    if (!(uint8_t)(C.A + val + c))
        C.P |= F_Z;
    else if (ah & 8)
        C.P |= F_N;
    if (~(C.A ^ val) & (C.A ^ (ah << 4)) & 0x80) C.P |= F_V;
    if (ah > 9) ah += 6;
    if (ah > 15) C.P |= F_C;
    C.A = (uint8_t)((ah << 4) | (al & 15));
}
static inline void do_adc_nd(uint8_t val) {
    uint16_t sum = (uint16_t)(C.A + val + (C.P & F_C ? 1 : 0));
    C.P &= ~(F_N | F_V | F_Z | F_C);
    if (!(uint8_t)sum)
        C.P |= F_Z;
    else if ((int8_t)sum < 0)
        C.P |= F_N;
    if (~(C.A ^ val) & (C.A ^ sum) & 0x80) C.P |= F_V;
    if (sum & 0xff00) C.P |= F_C;
    C.A = (uint8_t)sum;
}
static inline void do_adc(uint8_t val) {
    if (C.P & F_D)
        do_adc_d(val);
    else
        do_adc_nd(val);
}
static inline void do_arr_nd(void) {
    bool c = C.P & F_C;
    C.P &= ~(F_N | F_Z | F_C | F_V);
    C.A >>= 1;
    if (c) C.A |= 0x80;
    if (!C.A)
        C.P |= F_Z;
    else if ((int8_t)C.A < 0)
        C.P |= F_N;
    if (C.A & 0x40) C.P |= F_V | F_C;
    if (C.A & 0x20) C.P ^= F_V;
}
static inline void do_arr_d(void) {
    bool c = C.P & F_C;
    C.P &= ~(F_N | F_Z | F_C | F_V);
    uint8_t a = C.A >> 1;
    if (c) a |= 0x80;
    if (!a)
        C.P |= F_Z;
    else if ((int8_t)a < 0)
        C.P |= F_N;
    if ((a ^ C.A) & 0x40) C.P |= F_V;
    if ((C.A & 0x0f) >= 0x05) a = (uint8_t)(((a + 6) & 0x0f) | (a & 0xf0));
    if ((C.A & 0xf0) >= 0x50) {
        a += 0x60;
        C.P |= F_C;
    }
    C.A = a;
}
static inline void do_arr(void) {
    if (C.P & F_D)
        do_arr_d();
    else
        do_arr_nd();
}
static inline void do_cmp(uint8_t val1, uint8_t val2) {
    C.P &= ~(F_N | F_Z | F_C);
    uint16_t r = (uint16_t)(val1 - val2);
    if (!r)
        C.P |= F_Z;
    else if ((int8_t)r < 0)
        C.P |= F_N;
    if (!(r & 0xff00)) C.P |= F_C;
}
static inline void do_sbc_d(uint8_t val) {
    uint8_t c = C.P & F_C ? 0 : 1;
    C.P &= ~(F_N | F_V | F_Z | F_C);
    uint16_t diff = (uint16_t)(C.A - val - c);
    uint8_t al = (uint8_t)((C.A & 15) - (val & 15) - c);
    uint8_t ah = (uint8_t)((C.A >> 4) - (val >> 4) - ((int8_t)al < 0));
    if (!(uint8_t)diff)
        C.P |= F_Z;
    else if (diff & 0x80)
        C.P |= F_N;
    if ((C.A ^ val) & (C.A ^ diff) & 0x80) C.P |= F_V;
    if (!(diff & 0xff00)) C.P |= F_C;
    if ((int8_t)al < 0) al -= 6;
    if ((int8_t)ah < 0) ah -= 6;
    C.A = (uint8_t)((ah << 4) | (al & 15));
}
static inline void do_sbc_nd(uint8_t val) {
    uint16_t diff = (uint16_t)(C.A - val - (C.P & F_C ? 0 : 1));
    C.P &= ~(F_N | F_V | F_Z | F_C);
    if (!(uint8_t)diff)
        C.P |= F_Z;
    else if ((int8_t)diff < 0)
        C.P |= F_N;
    if ((C.A ^ val) & (C.A ^ diff) & 0x80) C.P |= F_V;
    if (!(diff & 0xff00)) C.P |= F_C;
    C.A = (uint8_t)diff;
}
static inline void do_sbc(uint8_t val) {
    if (C.P & F_D)
        do_sbc_d(val);
    else
        do_sbc_nd(val);
}
static inline void do_bit(uint8_t val) {
    C.P &= ~(F_N | F_Z | F_V);
    uint8_t r = C.A & val;
    if (!r) C.P |= F_Z;
    if (val & 0x80) C.P |= F_N;
    if (val & 0x40) C.P |= F_V;
}
static inline uint8_t do_asl(uint8_t v) {
    C.P &= ~(F_N | F_Z | F_C);
    uint8_t r = (uint8_t)(v << 1);
    if (!r)
        C.P |= F_Z;
    else if ((int8_t)r < 0)
        C.P |= F_N;
    if (v & 0x80) C.P |= F_C;
    return r;
}
static inline uint8_t do_lsr(uint8_t v) {
    C.P &= ~(F_N | F_Z | F_C);
    if (v & 1) C.P |= F_C;
    v >>= 1;
    if (!v) C.P |= F_Z;
    return v;
}
static inline uint8_t do_ror(uint8_t v) {
    bool c = C.P & F_C;
    C.P &= ~(F_N | F_Z | F_C);
    if (v & 1) C.P |= F_C;
    v >>= 1;
    if (c) v |= 0x80;
    if (!v)
        C.P |= F_Z;
    else if ((int8_t)v < 0)
        C.P |= F_N;
    return v;
}
static inline uint8_t do_rol(uint8_t v) {
    bool c = C.P & F_C;
    C.P &= ~(F_N | F_Z | F_C);
    if (v & 0x80) C.P |= F_C;
    v = (uint8_t)(v << 1);
    if (c) v |= 0x01;
    if (!v)
        C.P |= F_Z;
    else if ((int8_t)v < 0)
        C.P |= F_N;
    return v;
}
static inline uint8_t do_asr(uint8_t v) {
    C.P &= ~(F_N | F_Z | F_C);
    if (v & 1) C.P |= F_C;
    v >>= 1;
    if (!v)
        C.P |= F_Z;
    else if (v & 0x40) {
        C.P |= F_N;
        v |= 0x80;
    }
    return v;
}

// the opcode table's index of an instruction state (0xff00: the reset)
static inline int m6502_index(int state) { return state == M6502_STATE_RESET ? 256 : state & 0xff; }
