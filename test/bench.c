// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Parrot Cart contributors
//
// test/bench.c -- the plugin's work for each TV frame, for tools/armcount:
// the 7800 run for a frame, its picture made when the plugin would make one,
// and the console's list. The game comes in with --load bench_data=GAME.a78;
// the BIOS is skipped, as on the cart without one. After 60 frames it
// presses Reset, then moves the stick and presses the buttons now and then.
//
//   PATH=$PATH:<arm-none-eabi-gcc's folder>
//   tools/armcount/build.sh /tmp/a78bench.elf test/bench.c src/a78cart.c src/a78snd.c src/m6502part.c \
//       lib/arcade/arclist.c --hot src/a78cv.c lib/scalen/scalen.c lib/arcade/arcscreen.c src/a78board.c \
//       -- -Isrc -Isdk/firmware/revc/midihello -fno-data-sections
//   ~/armcount-venv/bin/python3 tools/armcount/armcount.py /tmp/a78bench.elf \
//       --load bench_data=GAME.a78 --lists 1200 --from 120 --mhz 150,200
#include <stdint.h>
#include <string.h>

#include "a78board.h"
#include "a78cart.h"
#include "a78cv.h"
#include "benchclock.h"

uint8_t bench_data[128 + 0x24000];
static uint8_t cart_ram[A78_CART_RAM];
static uint8_t list[4096];
static a78_cart_t cart;
static uint32_t frame, rng = 7800;
#ifdef BENCH_HOST
static uint32_t pictures;
#endif

static uint32_t next_rand(void) {
    rng = rng * 1103515245u + 12345u;
    return rng >> 16;
}

static void bench_list(void) {
    frame++;
    uint8_t console = 0xff;
    if (frame >= 60 && frame < 70) console &= (uint8_t)~0x01;      // Reset: start the game
    static uint8_t sticks = 0xff, buttons = 0xf0;
    if (frame > 120 && next_rand() % 20 == 0) {
        static const uint8_t dirs[] = {0xff, 0xef, 0xdf, 0xbf, 0x7f, 0xaf, 0x6f, 0x9f, 0x5f};
        sticks = dirs[next_rand() % 9];
        buttons = (uint8_t)(0xf0 | (next_rand() & 1 ? 0x08 : 0) | (next_rand() % 3 == 0 ? 0x02 : 0));
    }
    a78_in.joy = sticks;
    a78_in.buttons = buttons;
    a78_in.console = console;
    const bool picture = a78cv_want_picture();
    a78_draw = picture;
    if (picture) a78cv_begin();
    a78_frame();
    (void)a78cv_list(list, cart.pokey);
#ifdef BENCH_HOST
    pictures += picture;
#endif
}

#ifdef BENCH_HOST
#include <stdio.h>
#include <stdlib.h>
void bench_mark(void) {
    static uint32_t lists, limit, t0;
    if (!limit) {
        const char *n = getenv("BENCH_LISTS");
        limit = n && atoi(n) > 0 ? (uint32_t)atoi(n) : 600;
        t0 = bench_us();
    }
    if (++lists >= limit) {
        printf("%u lists, %u pictures, in %u ms on this computer\n", (unsigned)lists, (unsigned)pictures,
               (unsigned)((bench_us() - t0) / 1000));
        exit(0);
    }
}
#else
void __attribute__((noinline)) bench_mark(void) { __asm volatile("" ::: "memory"); }
#endif

int main(void) {
    if (a78_cart_header(bench_data, sizeof bench_data, &cart)) for (;;) bench_mark();
    a78_cart_fix(&cart, a78_crc32(0, bench_data + 128, cart.size));
    a78cv_init();
    a78_cart_prepare(&cart, bench_data + 128);
    a78_load(&cart, bench_data + 128, NULL, a78_cart_has_ram(&cart) ? cart_ram : NULL);
    a78_reset();
    for (;;) {
        bench_list();
        bench_mark();
    }
}

#ifndef BENCH_HOST
extern uint32_t __stack_top;
void __attribute__((naked, noreturn)) _start(void) {
    __asm volatile("ldr sp, =__stack_top\n bl main\n b .");
}
void *_sbrk(int n) { (void)n; return (void *)-1; }
#endif
