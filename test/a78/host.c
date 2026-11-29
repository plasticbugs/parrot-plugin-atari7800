// test/a78/host.c -- the board model on the Mac, against MAME 0.288's a7800:
// the same records, pictures and write log as tools/mame-compare's dump.lua
// (test/a78/a7800.desc), and PNG pictures of frames.
//
//   test/a78/build.sh && /tmp/a78host -cart GAME.a78 -bios "7800 BIOS (U).rom" -frames 1800 \
//       -dump out/model.dump -pix out/model.pix -pixevery 60 -script s.txt -taps out/model.taps
//
//   -nofix      the cart's type from its header only, as MAME reads an .a78 file
//   -png DIR -pngevery N    the pictures as PNGs, 320 x 224
//   -drawevery N            Maria's lines made only each Nth frame, as the plugin
//                           skips them (the frames before the -pixevery pictures)
//   -cv DIR -cvevery N      the plugin's side too: a list each frame, and what
//                           the console shows as PNGs, 256 x 192
//   (no -bios: the plugin's start, the BIOS skipped)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "a78board.h"
#include "a78cart.h"
#include "a78cv.h"
#include "m6502.h"
#include "mame_compare.h"
#include "sched/sched.h"
#include "../../src/a78pal.inc"

static FILE *taps, *trace;
static uint32_t trace_from, trace_to, trace_frame;
extern void (*a78_trace)(void);
static void host_trace(void) {
    if (trace && trace_frame > trace_from && trace_frame <= trace_to)
        fprintf(trace, "totalcycles=%08llX A=%02X X=%02X Y=%02X P=%02X SP=%04X %04X:\n", (unsigned long long)sched_total_cycles(0), C.A, C.X, C.Y, C.P, C.SP, C.PPC);
}
static uint8_t frame_pix[A78_H][A78_W];
static bool cv_on;
static void host_line(int y, const uint8_t *cells, const uint8_t *colours, int mode) {
    a78_line_pens(cells, colours, mode, frame_pix[y]);
    if (cv_on) a78cv_line(y, cells, colours, mode);
}
static uint32_t frames_done;

static void sound_tap(unsigned reg, unsigned data) {
    if (!taps) return;
    const sched_time_t t = sched_now();      // the time inside the write: the CPU's
    if (reg < 0x20) {
        if (reg >= 0x15 && reg <= 0x1a)
            mc_tap(taps, "tia", frames_done, reg, data, sched_epoch() + (uint32_t)(t / 1000000000000000000LL),
                   t % 1000000000000000000LL);
    } else
        mc_tap(taps, "pokey", frames_done, 0x4000 + reg - 0x40, data, sched_epoch() + (uint32_t)(t / 1000000000000000000LL),
               t % 1000000000000000000LL);
}

static uint8_t *slurp(const char *path, size_t *n) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    *n = (size_t)ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *p = malloc(*n + 1);
    if (fread(p, 1, *n, f) != *n) { free(p); p = NULL; }
    fclose(f);
    return p;
}

// a PNG without zlib: stored deflate blocks
static uint32_t crc_tab[256];
static uint32_t png_crc(const uint8_t *p, size_t n, uint32_t c) {
    if (!crc_tab[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t k = i;
            for (int j = 0; j < 8; j++) k = k & 1 ? 0xEDB88320u ^ (k >> 1) : k >> 1;
            crc_tab[i] = k;
        }
    c = ~c;
    while (n--) c = crc_tab[(c ^ *p++) & 0xff] ^ (c >> 8);
    return ~c;
}
static void put32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void chunk(FILE *f, const char *type, const uint8_t *data, size_t n) {
    uint8_t h[8];
    put32(h, (uint32_t)n);
    memcpy(h + 4, type, 4);
    fwrite(h, 1, 8, f);
    fwrite(data, 1, n, f);
    uint32_t c = png_crc((const uint8_t *)type, 4, 0);
    c = png_crc(data, n, c);
    put32(h, c);
    fwrite(h, 1, 4, f);
}
static void write_png(const char *path, int w, int h, const uint32_t *rgb) {
    FILE *f = fopen(path, "wb");
    if (!f) return;
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    uint8_t ihdr[13];
    put32(ihdr, (uint32_t)w);
    put32(ihdr + 4, (uint32_t)h);
    ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
    chunk(f, "IHDR", ihdr, 13);
    const size_t raw_n = (size_t)h * (1 + 3 * (size_t)w);
    uint8_t *raw = malloc(raw_n);
    size_t at = 0;
    for (int y = 0; y < h; y++) {
        raw[at++] = 0;
        for (int x = 0; x < w; x++) {
            const uint32_t c = rgb[y * w + x];
            raw[at++] = c >> 16; raw[at++] = c >> 8; raw[at++] = c;
        }
    }
    const size_t blocks = (raw_n + 65534) / 65535;
    uint8_t *z = malloc(raw_n + blocks * 5 + 6);
    size_t zn = 0;
    z[zn++] = 0x78; z[zn++] = 0x01;
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < raw_n; i++) { a = (a + raw[i]) % 65521; b = (b + a) % 65521; }
    for (size_t off = 0; off < raw_n; off += 65535) {
        const size_t n = raw_n - off < 65535 ? raw_n - off : 65535;
        z[zn++] = off + n == raw_n;
        z[zn++] = n & 0xff; z[zn++] = n >> 8; z[zn++] = ~n & 0xff; z[zn++] = (~n >> 8) & 0xff;
        memcpy(z + zn, raw + off, n);
        zn += n;
    }
    put32(z + zn, b << 16 | a);
    zn += 4;
    chunk(f, "IDAT", z, zn);
    chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(raw);
    free(z);
}

int main(int argc, char **argv) {
    const char *cart_path = NULL, *bios_path = NULL, *dump_path = NULL, *pix_path = NULL, *script_path = NULL,
               *taps_path = NULL, *png_dir = NULL, *cv_dir = NULL;
    int frames = 600, pixevery = 0, pngevery = 0, cvevery = 60, drawevery = 1;
    int nofix = 0;
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        const char *v = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(a, "-cart")) cart_path = v, i++;
        else if (!strcmp(a, "-bios")) bios_path = v, i++;
        else if (!strcmp(a, "-frames")) frames = atoi(v), i++;
        else if (!strcmp(a, "-dump")) dump_path = v, i++;
        else if (!strcmp(a, "-pix")) pix_path = v, i++;
        else if (!strcmp(a, "-pixevery")) pixevery = atoi(v), i++;
        else if (!strcmp(a, "-script")) script_path = v, i++;
        else if (!strcmp(a, "-taps")) taps_path = v, i++;
        else if (!strcmp(a, "-png")) png_dir = v, i++;
        else if (!strcmp(a, "-pngevery")) pngevery = atoi(v), i++;
        else if (!strcmp(a, "-nofix")) nofix = 1;
        else if (!strcmp(a, "-trace") && i + 3 < argc) {
            trace_from = (uint32_t)atoi(argv[i + 1]);
            trace_to = (uint32_t)atoi(argv[i + 2]);
            trace = fopen(argv[i + 3], "w");
            i += 3;
        }
        else if (!strcmp(a, "-cv")) cv_dir = v, i++;
        else if (!strcmp(a, "-cvevery")) cvevery = atoi(v), i++;
        else if (!strcmp(a, "-drawevery")) drawevery = atoi(v) > 0 ? atoi(v) : 1, i++;
        else { fprintf(stderr, "a78host: what is %s?\n", a); return 2; }
    }
    if (!cart_path) { fprintf(stderr, "a78host: -cart GAME.a78\n"); return 2; }
    size_t n, bn = 0;
    uint8_t *file = slurp(cart_path, &n);
    if (!file) { perror(cart_path); return 1; }
    uint8_t *bios = NULL;
    if (bios_path) {
        bios = slurp(bios_path, &bn);
        if (!bios || bn != 4096) { fprintf(stderr, "a78host: %s isn't a 4 KB BIOS\n", bios_path); return 1; }
    }
    a78_cart_t cart;
    const char *err = a78_cart_header(file, n, &cart);
    if (err) { fprintf(stderr, "a78host: %s: %s\n", cart_path, err); return 1; }
    const uint32_t crc = a78_crc32(0, file + 128, cart.size);
    if (!nofix && a78_cart_fix(&cart, crc)) fprintf(stderr, "a78host: type %d from the list\n", cart.type);
    if (!a78_cart_ok(&cart)) { fprintf(stderr, "a78host: type %d can't run %u bytes\n", cart.type, cart.size); return 1; }
    fprintf(stderr, "a78host: %s: type %d, %u bytes, crc %08x, header %04x\n", cart.title, cart.type, cart.size, crc,
            cart.header_type);
    mc_script_t s;
    if (mc_script_load(script_path, &s) != 0) { perror(script_path); return 1; }
    FILE *dump = dump_path ? fopen(dump_path, "wb") : NULL;
    FILE *pix = pix_path ? fopen(pix_path, "wb") : NULL;
    taps = taps_path ? fopen(taps_path, "w") : NULL;
    if (pix) mc_pix_rot(pix_path, 0, 0, 0);
    a78_sound_tap = sound_tap;
    a78_cart_prepare(&cart, file + 128);
    static uint8_t cart_ram[A78_CART_RAM];
    a78_load(&cart, file + 128, bios, a78_cart_has_ram(&cart) ? cart_ram : NULL);
    a78_reset();
    static uint32_t rgb[A78_H * A78_W], last[A78_H * A78_W];
    static uint8_t list[0x4000], shown[ARC_W * ARC_H];
    static uint32_t cvrgb[ARC_W * ARC_H];
    uint32_t cv_pictures = 0, cv_bytes = 0, cv_tmax = 0;
    if (cv_dir) a78cv_init();
    cv_on = cv_dir != NULL;
    a78_line = host_line;
    unsigned p1 = 0, p2 = 0, fire = 0, cons = 0;
    a78_trace = host_trace;
    for (uint32_t f = 1; f <= (uint32_t)frames; f++) {
        frames_done = f - 1;
        trace_frame = f;
        memcpy(last, rgb, sizeof rgb);
        a78_draw = (f + 1) % (uint32_t)drawevery == 0;     // (the frame before each -pixevery's)
        const bool picture = cv_dir && a78cv_want_picture();
        if (picture) {
            a78cv_begin();
            cv_pictures++;
        }
        a78_frame();
        if (trace && f >= trace_from && f <= trace_to) fprintf(trace, "-- frame %u\n", f);
        if (cv_dir) {
            const size_t n = a78cv_list(list, cart.pokey);
            cv_bytes += (uint32_t)n;
            if (a78cv_screen.stats.t_max > cv_tmax) cv_tmax = a78cv_screen.stats.t_max;
            if (cvevery && f % (uint32_t)cvevery == 0) {
                arc_screen_shown(&a78cv_screen, shown);
                for (int i = 0; i < ARC_W * ARC_H; i++) cvrgb[i] = arc_tms_rgb[shown[i] & 15];
                char path[512];
                snprintf(path, sizeof path, "%s/%05u.png", cv_dir, f);
                write_png(path, ARC_W, ARC_H, cvrgb);
            }
        }
        for (int y = 0; y < A78_H; y++)
            for (int x = 0; x < A78_W; x++) rgb[y * A78_W + x] = a78_palette[frame_pix[y][x]];
        // MAME's screen:pixels() in frame_done is the frame before's picture
        if (pix && pixevery && f % (uint32_t)pixevery == 0) mc_pix(pix, f, A78_W, A78_H, last);
        if (png_dir && pngevery && f % (uint32_t)pngevery == 0) {
            char path[512];
            snprintf(path, sizeof path, "%s/%05u.png", png_dir, f);
            write_png(path, A78_W, A78_H, rgb);
        }
        for (int i = 0; i < s.n; i++)
            if (s.ev[i].frame == f) {
                const char *nm = s.ev[i].name;
                const unsigned v = s.ev[i].value;
                if (!strcmp(nm, "p1")) p1 = mc_apply(p1, 0xf0, v);
                else if (!strcmp(nm, "p2")) p2 = mc_apply(p2, 0x0f, v);
                else if (!strcmp(nm, "fire")) fire = mc_apply(fire, 0x0f, v);
                else if (!strcmp(nm, "console")) cons = mc_apply(cons, 0x0b, v);
            }
        a78_in.joy = (uint8_t)~(p1 | p2);
        a78_in.buttons = (uint8_t)(0xf0 | fire);
        a78_in.console = (uint8_t)(~cons & 0xff);
        if (dump) {
            mc_begin(dump, "A7FR", f);
            // regs "cpu" :maincpu PC:2 A:1 X:1 Y:1 P:1 SP:2 (MAME's PC is the instruction's start)
            mc_u16(dump, C.NPC);
            mc_u8(dump, C.A);
            mc_u8(dump, C.X);
            mc_u8(dump, C.Y);
            mc_u8(dump, C.P);
            mc_u16(dump, C.SP);
            const uint64_t cyc = a78_cpu_cycles();
            mc_entries(dump, &cyc, 8, 1);
            for (uint32_t a = 0x40; a <= 0xff; a++) mc_u8(dump, a78_peek((uint16_t)a));
            for (uint32_t a = 0x140; a <= 0x1ff; a++) mc_u8(dump, a78_peek((uint16_t)a));
            mc_bytes(dump, a78_ram1, 0x800);
            mc_bytes(dump, a78_ram2 + 0x200, 0x600);
            mc_bytes(dump, a78_riot_ram, 0x80);
            a78_video_t v;
            a78_state(&v);
            mc_bytes(dump, v.palette, 32);
            const uint32_t dll = v.dll;
            mc_entries(dump, &dll, 4, 1);
            mc_entries(dump, &v.dpp, 2, 1);
            mc_u8(dump, v.ctrl_reg);
        }
    }
    {
        extern uint32_t a78_runs, a78_run_cycles;
        fprintf(stderr, "a78host: %.1f 6502 runs a frame, %.1f cycles a run, %.0f cycles a frame\n", (double)a78_runs / frames,
                (double)a78_run_cycles / a78_runs, (double)a78_cpu_cycles() / frames);
    }
    if (cv_dir)
        fprintf(stderr, "a78host: %u pictures in %d frames, lists %u bytes on average, the longest %u cycles\n",
                cv_pictures, frames, cv_bytes / (uint32_t)frames, cv_tmax);
    if (dump) fclose(dump);
    if (pix) fclose(pix);
    if (taps) fclose(taps);
    return 0;
}
