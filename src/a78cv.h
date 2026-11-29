// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Parrot Cart contributors
//
// a78cv.h -- the 7800's picture and sound on the ColecoVision: Maria's
// 320 x 224 picture squeezed to 256 x 192 (lib/scalen, strokes a pixel wide
// kept), its colours as the TMS9918's nearest, and the lists that send it
// (lib/arcade's Graphics II screen) with the sound chip's bytes. Plain C:
// the plugin, the Mac tests and the speed bench share it.
//
//   a78cv_init();                         // a78_line = a78cv_line
//   before a frame drawn (a78_draw set):  a78cv_begin();
//   once a TV frame:                      n = a78cv_list(list, has_pokey);
//
// The picture is made a band at a time as Maria makes its lines, from the
// last four of them, so the plugin never keeps the 7800's whole picture.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "arcade/arcscreen.h"

extern arc_screen_t a78cv_screen;

void a78cv_init(void);
// a picture of the next frame, from its lines
void a78cv_begin(void);
void a78cv_line(int y, const uint8_t *cells, const uint8_t *colours, int mode);     // a78_line
// text on the screen wanted (rows 0-23, 32 columns, the menu's font: capitals,
// digits and some signs), for the messages before a game starts
void a78cv_text(int row, uint8_t colour, const char *s);
void a78cv_clear(void);
// before a frame: whether to make a picture of it (A78CV_EVERY frames since
// the last, and the console has had its bytes, or A78CV_SKIP frames have gone by)
#define A78CV_EVERY 2
#define A78CV_SKIP 4
bool a78cv_want_picture(void);
// the next list for the console, with the sound chips' registers as they are now
size_t a78cv_list(uint8_t *out, bool has_pokey);
// the TMS9918 colour for each of the 7800's 256
extern uint8_t a78cv_lut[256];
