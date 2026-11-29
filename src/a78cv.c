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

// Each line Maria makes becomes a line of 256 TMS9918 colours as it comes:
// in 160A or 160B, its 160 cells each one or two columns wide (none left
// out); in a 320 mode, its 320 pixels through lib/scalen (strokes a pixel
// wide kept). The last
// four are kept; of 224 lines, 32 pairs become one line each, by
// lib/scalen's rule (the same colour, or the one unlike both its
// neighbours, or the first). A line of the screen that is as it was in
// the last picture (its hash) isn't sent to the screen's encoder again.
static uint8_t ring[4][ARC_W];          // the last four lines as colours, line y at y % 4
static int next_row = ARC_H;            // the next of the 192 lines to make
static uint32_t row_hash[ARC_H];
static uint32_t bands_changed;

void a78cv_begin(void) {
    next_row = 0;
    bands_changed = 0;
}

static inline uint32_t hash_row(const uint8_t *r) {
    uint32_t h = 2166136261u, w;
    for (int i = 0; i < ARC_W; i += 4) {
        memcpy(&w, r + i, 4);
        h = (h ^ w) * 16777619u;
        h ^= h >> 15;
    }
    return h;
}

A78CV_HOT static void row_out(int r, const uint8_t *row) {
    const uint32_t h = hash_row(row);
    if (h == row_hash[r]) return;
    row_hash[r] = h;
    arc_screen_t *const s = &a78cv_screen;
    const unsigned base = (unsigned)((r >> 3) * 256 + (r & 7));
    for (int cx = 0; cx < 32; cx++) arc_screen_span(s, base + (unsigned)cx * 8, row + cx * 8);
    bands_changed |= 1u << (r >> 3);
}

A78CV_HOT static void merge(const uint8_t *a, const uint8_t *u, const uint8_t *v, const uint8_t *b, uint8_t *out) {
    for (int k = 0; k < ARC_W; k++) {
        const uint8_t x = u[k], y = v[k];
        // y is a stroke (unlike both its neighbours) and x isn't: y; else x
        out[k] = x == y || !a || x != a[k] || (b && y == b[k]) ? x : y;
    }
}

A78CV_HOT void a78cv_line(int y, const uint8_t *cells, const uint8_t *colours, int mode) {
    static uint8_t merged[ARC_W], wide[ARC_W], pens[A78_W];
    if (next_row >= ARC_H) return;
    uint8_t *const o = ring[y & 3];
    if (mode < 2) {
        uint8_t tms[32];                                 // the line's colours as the TMS9918's
        for (int i = 0; i < 32; i++) tms[i] = a78cv_lut[colours[i]];
        for (int g = 0; g < 32; g++, cells += 5) {       // 5 cells to 8 columns: 2 1 2 1 2
            uint8_t *const q = o + 8 * g;
            const uint8_t c0 = tms[cells[0]], c2 = tms[cells[2]], c4 = tms[cells[4]];
            q[0] = q[1] = c0;
            q[2] = tms[cells[1]];
            q[3] = q[4] = c2;
            q[5] = tms[cells[3]];
            q[6] = q[7] = c4;
        }
    } else {
        a78_line_pens(cells, colours, mode, pens);
        scalen_line(pens, &cols, 0, ARC_W, wide);
        for (int k = 0; k < ARC_W; k++) o[k] = a78cv_lut[wide[k]];
    }
    // each output line once its lines are in: line p, or lines p and p + 1
    // made one, which reads p - 1 and p + 2 too
    while (next_row < ARC_H) {
        const int r = next_row, p = rows.pos[r];
        int need = rows.pair[r] ? p + 2 : p;
        if (need > A78_H - 1) need = A78_H - 1;
        if (y < need) break;
        if (rows.pair[r]) {
            merge(p > 0 ? ring[(p - 1) & 3] : NULL, ring[p & 3], ring[(p + 1) & 3],
                  p + 2 < A78_H ? ring[(p + 2) & 3] : NULL, merged);
            row_out(r, merged);
        } else {
            row_out(r, ring[p & 3]);
        }
        if ((r & 7) == 7 && (bands_changed >> (r >> 3) & 1)) arc_screen_band(&a78cv_screen, (unsigned)(r >> 3));
        if (r == ARC_H - 1) arc_screen_done(&a78cv_screen);
        next_row++;
    }
}

void a78cv_clear(void) {
    memset(row_hash, 0, sizeof row_hash);
    static const uint8_t black[8] = {1, 1, 1, 1, 1, 1, 1, 1};
    for (unsigned a = 0; a < ARC_BYTES; a++) arc_screen_span(&a78cv_screen, a, black);
    for (unsigned b = 0; b < ARC_BYTES / 256; b++) arc_screen_band(&a78cv_screen, b);
}

void a78cv_text(int row, uint8_t colour, const char *str) {
    if (row < 0 || row >= 24) return;
    for (int k = 0; k < 8; k++) row_hash[row * 8 + k] = 0;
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
    if (since < A78CV_EVERY || (a78cv_screen.dirty && since < A78CV_SKIP)) return false;
    since = 0;
    return true;
}

size_t a78cv_list(uint8_t *out, bool has_pokey) {
    uint8_t psg[12];
    const int n = a78snd_psg(&snd, a78_tia, a78_pokey, has_pokey, psg);
    return arc_screen_plain_list(&a78cv_screen, out, psg, n);
}
