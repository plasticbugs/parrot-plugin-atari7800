// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Parrot Cart contributors
//
// a78cv.c -- see a78cv.h.
#include "a78cv.h"

#include <string.h>

#include "a78board.h"
#include "a78snd.h"
#include "font8.h"
#include "scalen/scalen.h"
#include "a78pal.inc"

#if defined(PICO_ON_DEVICE) && PICO_ON_DEVICE
#define A78CV_HOT __attribute__((section(".time_critical.a78cv")))
#else
#define A78CV_HOT
#endif

arc_screen_t a78cv_screen;
uint8_t a78cv_lut[256];
static scalen_map_t cols, rows;
static a78snd_t snd;

// Colours the nearest by OKLab gets wrong, by eye on the console's palette
static const struct { uint8_t a78, tms; } picks[] = {
    {0x00, 1},      // black
};

void a78cv_init(void) {
    arc_screen_init(&a78cv_screen);
    for (int i = 0; i < 256; i++) a78cv_lut[i] = arc_nearest(a78_palette[i], 0);
    for (size_t i = 0; i < sizeof picks / sizeof picks[0]; i++) a78cv_lut[picks[i].a78] = picks[i].tms;
    scalen_map(&cols, A78_W, ARC_W);
    scalen_map(&rows, A78_H, ARC_H);
    a78snd_init(&snd);
    a78_line = a78cv_line;
}

static uint8_t ring[4][A78_W];          // the last four lines, line y at y % 4
static int next_row = ARC_H;            // the next of the 192 lines to make

void a78cv_begin(void) { next_row = 0; }

A78CV_HOT void a78cv_line(int y, const uint8_t *pens) {
    static uint8_t merged[A78_W], band[8][ARC_W];
    if (next_row >= ARC_H) return;
    memcpy(ring[y & 3], pens, A78_W);
    // each output line once its lines are in: line p, or lines p and p + 1
    // made one, which reads p - 1 and p + 2 too
    while (next_row < ARC_H) {
        const int r = next_row, p = rows.pos[r];
        int need = rows.pair[r] ? p + 2 : p;
        if (need > A78_H - 1) need = A78_H - 1;
        if (y < need) break;
        const uint8_t *line = ring[p & 3];
        if (rows.pair[r]) {
            scalen_pair_row(p > 0 ? ring[(p - 1) & 3] : NULL, ring[p & 3], ring[(p + 1) & 3],
                            p + 2 < A78_H ? ring[(p + 2) & 3] : NULL, A78_W, merged);
            line = merged;
        }
        uint8_t *const out = band[r & 7];
        scalen_line(line, &cols, 0, ARC_W, out);
        if ((r & 7) == 7) {
            arc_screen_t *const s = &a78cv_screen;
            const unsigned b = (unsigned)(r >> 3);
            for (int k = 0; k < 8; k++) {
                const uint8_t *const q = band[k];
                for (int cx = 0; cx < 32; cx++) {
                    uint8_t c[8];
                    for (int i = 0; i < 8; i++) c[i] = a78cv_lut[q[cx * 8 + i]];
                    arc_screen_span(s, b * 256 + (unsigned)(cx * 8 + k), c);
                }
            }
            arc_screen_band(s, b);
            if (b == ARC_H / 8 - 1) arc_screen_done(s);
        }
        next_row++;
    }
}

void a78cv_clear(void) {
    static const uint8_t black[8] = {1, 1, 1, 1, 1, 1, 1, 1};
    for (unsigned a = 0; a < ARC_BYTES; a++) arc_screen_span(&a78cv_screen, a, black);
    for (unsigned b = 0; b < ARC_BYTES / 256; b++) arc_screen_band(&a78cv_screen, b);
}

void a78cv_text(int row, uint8_t colour, const char *str) {
    if (row < 0 || row >= 24) return;
    for (int cx = 0; cx < 32; cx++) {
        char ch = *str ? *str++ : ' ';
        if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 32);
        if (ch < 32 || ch > 95) ch = '?';
        for (int y = 0; y < 8; y++) {
            const uint8_t bits = font8[ch - 32][y];
            uint8_t c[8];
            for (int i = 0; i < 8; i++) c[i] = bits & (0x80 >> i) ? colour : 1;
            arc_screen_span(&a78cv_screen, (unsigned)(row * 256 + cx * 8 + y), c);
        }
    }
    arc_screen_band(&a78cv_screen, (unsigned)row);
}

bool a78cv_want_picture(void) {
    static uint8_t since;
    if (since < 255) since++;
    if (a78cv_screen.dirty && since < A78CV_SKIP) return false;
    since = 0;
    return true;
}

size_t a78cv_list(uint8_t *out, bool has_pokey) {
    uint8_t psg[12];
    const int n = a78snd_psg(&snd, a78_tia, a78_pokey, has_pokey, psg);
    return arc_screen_plain_list(&a78cv_screen, out, psg, n);
}
