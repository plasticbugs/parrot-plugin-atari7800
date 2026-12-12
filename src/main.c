// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Parrot Cart contributors
//
// Atari 7800: plays Atari 7800 games (.a78 files) on the ColecoVision.
//
// The cart has two cores. Core 1 is the cartridge: it answers the console's
// reads from the SDK's frame kernel, which runs one list of video and sound
// writes each TV frame and reads both controllers. Core 0 is this file: it
// loads the game the menu opened, runs the 7800 (a78board.c, MAME 0.288's
// a7800 driver in C) a frame for each TV frame, and makes the lists
// (a78cv.c: the picture squeezed to 256 x 192 in the TMS9918's colours,
// the TIA's and the POKEY's voices on the SN76489).
//
// Controls: the stick and both fire buttons are the 7800 joystick's (left
// fire button 1, right fire button 2). Keypad 1 or # is Reset (start a
// game), 2 or * is Select, 3 is Pause, 5 and 6 flip the left and right
// difficulty switches. Controller 2, USB pad 2 and USB pad 1's right stick
// are player 2's stick. A USB pad's + is Reset, - is Select and a shoulder
// button is Pause. - held and R pressed makes a pad player 2's, - and L
// player 1's, and the other one the other's (cvplayers.h).
#include <stdio.h>
#include <string.h>

#include "pico/stdlib.h"

#include "a78board.h"
#include "a78cart.h"
#include "a78cv.h"
#include "arcade/arcrun.h"
#include "cvdiag.h"
#include "cvframes.h"
#include "cvinput.h"
#include "cvplayers.h"
#include "cvsd.h"
#include "cvusb.h"
#include "gbkernel.h"
#include "handoff.h"

#define NAME "Atari 7800"

enum { C_BLACK = 1, C_LRED = 9, C_LYELLOW = 11, C_GRAY = 14, C_WHITE = 15 };

// ---- the lists --------------------------------------------------------------------------
// (a list is at most about 2,600 bytes: each byte costs the console 23 cycles
// or more, in a frame's 59,736; lib/nescv's NESCV_LIST_MAX)
static uint8_t list[4096];
static size_t len;
static bool pending;            // a list made, not taken yet
static uint32_t list_seen;      // cvf_frames() when the last list was made
static arc_late_t late;
static bool has_pokey;

static void publish(void) {
    if (cvf_publish(list, len)) {
        pending = false;
        arc_late_published(&late);
    }
}

// Every pass of the loop, and four times in each of the 7800's frames
// (a78_poll): a list for each TV frame, made as the frame starts.
static void feed(void) {
    cvf_task(time_us_32());     // RESET, the power, the menu's combo (it doesn't return then)
    cvusb_task();
    if (pending) publish();
    if (!pending && cvf_frames() != list_seen) {
        list_seen = cvf_frames();
        len = a78cv_list(list, has_pokey);
        pending = true;
        publish();
    }
}

// a message on the screen and on the menu's bottom line, then nothing more
static void __attribute__((noreturn)) stop(const char *what, const char *note) {
    a78cv_text(10, C_LRED, what);
    cvf_note(note);
    for (;;) feed();
}

// ---- the game's file --------------------------------------------------------------------
// The file: its 128-byte header, then the ROM. A cart with RAM has it after
// the ROM (those carts are 128 KB at most).
#define ROM_MAX 0x24000         // 144 KB: the biggest of the 7800's carts
static uint8_t file[128 + ROM_MAX];
static uint8_t sector[512];
static uint8_t bios[4096];
static fs_t fs;
static fs_file_t game_file;
static a78_cart_t cart;

// n bytes of the open file into to (the last sector through `sector`)
static bool read_bytes(uint8_t *to, uint32_t n) {
    for (uint32_t k = 0; k * 512 < n; k++) {
        const uint32_t lba = fs_lba(&fs, k);
        const uint32_t m = n - k * 512 < 512 ? n - k * 512 : 512;
        if (!lba) return false;
        if (m == 512) {
            if (!cvsd_read(lba, to + 512 * k)) return false;
        } else {
            if (!cvsd_read(lba, sector)) return false;
            memcpy(to + 512 * k, sector, m);
        }
        if ((k & 7) == 7) feed();
    }
    return true;
}

// the BIOS, if it's on the card (MAME's 7800.u7, CRC-32 5d13730c), in /BIOS
// or else /A7800: the 7800 starts with it as a real one does. Without it the
// cart starts as if the BIOS had passed it.
static bool bios_load(void) {
    static const char *const names[] = {"/BIOS/7800.u7", "/BIOS/7800 BIOS (U).rom", "/BIOS/BIOS.ROM",
                                        "/A7800/7800.u7", "/A7800/7800 BIOS (U).rom", "/A7800/BIOS.ROM"};
    for (size_t i = 0; i < sizeof names / sizeof names[0]; i++) {
        fs_file_t f;
        if (fs_find(&fs, names[i], &f) != FS_OK || f.is_dir || f.size != sizeof bios) continue;
        if (fs_open(&fs, &f) != FS_OK || !read_bytes(bios, sizeof bios)) continue;
        if (a78_crc32(0, bios, sizeof bios) == 0x5d13730c) return true;
    }
    return false;
}

static void game_load(void) {
    const cvl_t *b = cvf_launch();
    if (!b || !b->path[0]) stop("PICK A .A78 GAME IN THE MENU", NAME ": pick a game");
    const char *slash = strrchr(b->path, '/');
    char name[33];
    snprintf(name, sizeof name, "%.32s", slash ? slash + 1 : b->path);
    a78cv_text(4, C_WHITE, name);
    a78cv_text(6, C_GRAY, "LOADING");
    if (cvsd_open_launched(&fs, b, false, &game_file) != FS_OK) stop("THE FILE WON'T OPEN", NAME ": can't open it");
    if (game_file.size > sizeof file) stop("THE ROM IS TOO BIG", NAME ": the ROM is too big");
    if (game_file.size < 128 + 0x1000) stop("THAT ISN'T AN A78 FILE", NAME ": not an a78 file");
    if (!read_bytes(file, (uint32_t)game_file.size)) stop("A READ FAILED", NAME ": a read failed");
    const char *err = a78_cart_header(file, (size_t)game_file.size, &cart);
    if (err) {
        static char note[33];
        snprintf(note, sizeof note, "7800: %s", err);
        stop(err, note);
    }
    if (cart.size > ROM_MAX) stop("THE ROM IS TOO BIG", NAME ": the ROM is too big");
    a78_cart_fix(&cart, a78_crc32(0, file + 128, cart.size));
    if (!a78_cart_ok(&cart)) stop("THE CART'S TYPE ISN'T MADE", NAME ": its type isn't made");
    a78_cart_prepare(&cart, file + 128);
    has_pokey = cart.pokey;
    uint8_t *ram = NULL;
    if (a78_cart_has_ram(&cart)) {
        if (cart.size + A78_CART_RAM > ROM_MAX) stop("NO ROOM FOR THE CART'S RAM", NAME ": no room for its RAM");
        ram = file + 128 + ((cart.size + 3) & ~3u);
    }
    const bool with_bios = bios_load();
    a78_load(&cart, file + 128, with_bios ? bios : NULL, ram);
}

// ---- the controls -----------------------------------------------------------------------
static cvin_t in;
static cvplayers_t players;         // which player each USB pad is
static uint8_t difficulty = 0xc0;   // both A, as MAME starts

static void controls(void) {
    uint8_t joy, fire, key;
    cvf_input(&joy, &fire, &key);
    cvin_frame(&in, joy, fire, key);
    in.pad = players.swap;
    cvin_update(&in);
    const uint8_t h = in.held;
    uint8_t sticks = 0xff, buttons = 0xf0, console = 0xff;
    if (h & CVIN_UP) sticks &= (uint8_t)~0x10;
    if (h & CVIN_DOWN) sticks &= (uint8_t)~0x20;
    if (h & CVIN_LEFT) sticks &= (uint8_t)~0x40;
    if (h & CVIN_RIGHT) sticks &= (uint8_t)~0x80;
    if (h & CVIN_FIRE_L) buttons |= 0x08;
    if (h & CVIN_FIRE_R) buttons |= 0x02;
    const int k = in.key;
    if (k == 1 || k == CVIN_HASH) console &= (uint8_t)~0x01;
    if (k == 2 || k == CVIN_STAR) console &= (uint8_t)~0x02;
    if (k == 3) console &= (uint8_t)~0x08;
    const int pressed = cvin_key(&in);
    if (pressed == 5) difficulty ^= 0x40;
    if (pressed == 6) difficulty ^= 0x80;
    // player 2: controller 2 (low = pressed: bits 0-3 up, right, down, left), a USB pad and
    // player 1's pad's right stick, past 40%: the 7800's second stick (Robotron 2084)
    cvf_input2(&joy, &fire, &key);
    uint8_t p2 = (uint8_t)(~joy & 0x0f), f2 = (uint8_t)(~fire & 3);
    for (int n = 0; n < 2; n++) {
        gamepad_t p;
        if (!cvusb_pad(n, &p)) continue;
        const int who = cvplayers_pad(&players, n, &p);
        if (p.buttons & GP_PLUS) console &= (uint8_t)~0x01;
        if (p.buttons & GP_MINUS) console &= (uint8_t)~0x02;
        if (p.buttons & (GP_L | GP_R)) console &= (uint8_t)~0x08;
        if (who) {
            const uint32_t d = cvusb_pad_dirs(&p);
            p2 |= (uint8_t)((d & GP_UP ? 1 : 0) | (d & GP_RIGHT ? 2 : 0) | (d & GP_DOWN ? 4 : 0) | (d & GP_LEFT ? 8 : 0));
            f2 |= (uint8_t)((p.buttons & GP_SOUTH ? 1 : 0) | (p.buttons & GP_EAST ? 2 : 0));
        } else {
            p2 |= (uint8_t)((p.ry > 819 ? 1 : 0) | (p.rx > 819 ? 2 : 0) | (p.ry < -819 ? 4 : 0) | (p.rx < -819 ? 8 : 0));
        }
    }
    if (p2 & 1) sticks &= (uint8_t)~0x01;
    if (p2 & 4) sticks &= (uint8_t)~0x02;
    if (p2 & 8) sticks &= (uint8_t)~0x04;
    if (p2 & 2) sticks &= (uint8_t)~0x08;
    if (f2 & 1) buttons |= 0x04;
    if (f2 & 2) buttons |= 0x01;
    a78_in.joy = sticks;
    a78_in.buttons = buttons;
    a78_in.console = (uint8_t)((console & 0x3f) | difficulty);
}

// ---- the note: pictures a second, late lists, the 7800's frame time, its speed ----------
static void note_update(uint32_t pictures, uint32_t frames, uint32_t tv, uint32_t us_sum) {
    static char note[33];
    const uint32_t us = frames ? us_sum / frames : 0;
    // (GCC sees that huge numbers would cut the note short. They don't come here, and the
    // menu shows only 32 characters of it anyway.)
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-truncation"
#endif
    snprintf(note, sizeof note, "7800 %lu/s %luL %lu.%lums %lu%%", (unsigned long)pictures,
             (unsigned long)arc_late(&late, cvf_frames(), cvf_waiting()), (unsigned long)(us / 1000),
             (unsigned long)(us / 100 % 10), (unsigned long)(tv ? frames * 100 / tv : 100));
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif
    cvf_note(note);
}

int main(void) {
    static const cvf_config_t cfg = {gbkernel_bin, GBKERNEL_BIN_LEN, handoff_bin, HANDOFF_BIN_LEN};
    cvf_start(&cfg);
    cvd_start();
    cvf_note(NAME);
    cvin_init(&in);
    a78cv_init();
    a78cv_clear();
    a78cv_text(2, C_LYELLOW, "ATARI 7800");
    arc_late_start(&late, cvf_frames(), cvf_waiting());
    list_seen = cvf_frames() - 1;
    cvusb_start();
    feed();
    game_load();
    a78_poll = feed;
    a78_reset();
    arc_late_start(&late, cvf_frames(), cvf_waiting());    // late lists from here: not the load's

    uint32_t tv0 = cvf_frames(), emu = 0;
    uint32_t sec_t = time_us_32(), sec_pictures = 0, sec_frames = 0, sec_tv = cvf_frames(), sec_us = 0;
    for (;;) {
        feed();
        const uint32_t tv = cvf_frames() - tv0;
        if (emu > tv) continue;                         // a frame ahead of the TV: wait for it
        if (tv - emu > 4) {                             // far behind: the game slows down instead
            tv0 += tv - emu;
            continue;
        }
        controls();
        const bool picture = tv - emu <= 1 && a78cv_want_picture();
        a78_draw = picture;
        if (picture) a78cv_begin();
        const uint32_t t0 = time_us_32();
        a78_frame();
        sec_us += time_us_32() - t0;
        emu++;
        sec_frames++;
        sec_pictures += picture;
        if (time_us_32() - sec_t >= 1000000) {
            note_update(sec_pictures, sec_frames, cvf_frames() - sec_tv, sec_us);
            sec_t = time_us_32();
            sec_pictures = sec_frames = sec_us = 0;
            sec_tv = cvf_frames();
        }
    }
}
