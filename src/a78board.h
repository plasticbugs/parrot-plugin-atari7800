// license:BSD-3-Clause
// copyright-holders:Dan Boris, Fabio Priuli, Mike Saarna, Robert Tuccitto, Parrot Cart contributors
//
// a78board.h -- the Atari 7800 as MAME 0.288 runs it (src/mame/atari/a7800.cpp,
// maria.cpp, src/devices/bus/a7800, the 6502 and the 6532 RIOT), in C, on
// the kit's lib/sched: the same cycles in the same order, so a frame of the
// model matches a frame of MAME's. The same file builds for the cart and
// for the Mac tests.
//
//   a78_load(&cart, rom, bios);   // the cart from its .a78 header, the BIOS (4 KB) or NULL to skip it
//   a78_reset();
//   for (;;) {
//       a78_in.joy = ...;          // the controls, as MAME's ports
//       a78_draw = want_picture;   // Maria's lines to a78_line only when asked
//       a78_frame();               // to the next VBLANK start (MAME's frame_done)
//   }
#pragma once
#include <stdbool.h>
#include <stdint.h>

// ---- the cart: a78_cart.c reads the header ----------------------------------------------
enum {
    A78_TYPE0,      // no bank switching, up to 48 KB at the top
    A78_TYPE1,      // the same with a POKEY at $4000
    A78_TYPE2,      // SuperGame: 16 KB banks at $8000, the second to last at $4000
    A78_TYPE3,      // SuperGame with a POKEY at $4000
    A78_TYPE6,      // SuperGame with 16 KB of RAM at $4000
    A78_TYPE8,      // no bank switching, RAM at $4000 with A8 left off (mirrored)
    A78_TYPEA,      // SuperGame with 9 banks: bank 0 at $4000
    A78_ABSOLUTE,   // F-18 Hornet: two banks at $4000, chosen at $8000
    A78_ACTIVISION, // Double Dragon, Rampage: 8 banks at $A000, chosen by writes at $E000
};

typedef struct {
    int type;
    uint32_t size;          // the ROM's bytes
    int bank_mask;          // MAME's m_bank_mask
    int32_t base_rom;       // MAME's m_base_rom: 0x10000 - size
    bool pokey;             // a POKEY on the cart
    bool fixed;             // the type isn't what the header says (a78_cart_fix)
    bool swap_halves;       // the file has each 16 KB's two halves the other way round (a78_cart_prepare)
    bool xm;                // the header asks for the XM expansion (there's none: MAME 0.288 runs it without)
    uint16_t header_type;   // bytes 53 and 54 of the header
    uint8_t controller[2];  // bytes 55 and 56: 1 joystick, 2 light gun, 3 paddle ...
    char title[33];
} a78_cart_t;

// ---- the controls, as MAME's ports (a7800.cpp INPUT_PORTS_START) -------------------------
typedef struct {
    uint8_t joy;            // JOYSTICKS, low = pressed: P1 bits 4-7 up, down, left, right; P2 bits 0-3
    uint8_t buttons;        // BUTTONS, high = pressed: 0x08 P1 button 1, 0x02 P1 button 2, 0x04 P2 1, 0x01 P2 2
    uint8_t console;        // CONSOLE, low = pressed: 0x01 Reset, 0x02 Select, 0x08 Pause; 0x40 0x80 difficulty A
} a78_in_t;
extern a78_in_t a78_in;

// ---- the picture -----------------------------------------------------------------------
#define A78_W 320
#define A78_H 224               // lines 27 to 250 (MAME's visible area)
#define A78_TOP 27
extern bool a78_draw;           // set before a78_frame(): Maria makes the frame's lines
// each line Maria makes (y 0-223, in order): its line buffer (160 cells of 5
// bits), Maria's 32 colours as the line has them (colour kill made), and the
// read mode (0-3, CTRL's low bits: 160A and 160B, -, 320B and 320D, 320A and 320C)
extern void (*a78_line)(int y, const uint8_t *cells, const uint8_t *colours, int mode);
// the line's 320 pens from those (the 7800's colour numbers, MAME's picture)
void a78_line_pens(const uint8_t *cells, const uint8_t *colours, int mode, uint8_t *pens);

// called at lines 0, 64, 128, 192 and 256 when set: the plugin's chance to
// hand the console its next list in the middle of a long frame
extern void (*a78_poll)(void);

// ---- the sound chips' registers, for the sound -------------------------------------------
extern uint8_t a78_tia[0x20];   // the TIA's registers as last written ($15-$1A: AUDC0-1, AUDF0-1, AUDV0-1)
extern uint8_t a78_pokey[0x10]; // the POKEY's write registers as last written (AUDF1 .. SKCTL)
// a write to a sound register (TIA 0-$1F, or $40 + the POKEY's 0-$F), for a test's write log
extern void (*a78_sound_tap)(unsigned reg, unsigned data);

// ---- the machine -------------------------------------------------------------------------
// The cart's ROM (cart->size bytes) stays where it is; bios is 4 KB at $F000, or NULL: the
// cart then starts as if the BIOS had passed it (INPTCTRL locked at $07). cart_ram:
// A78_CART_RAM bytes for a cart that has RAM (a78_cart_has_ram), or NULL.
#define A78_CART_RAM 0x4000
bool a78_cart_has_ram(const a78_cart_t *cart);
void a78_load(const a78_cart_t *cart, const uint8_t *rom, const uint8_t *bios, uint8_t *cart_ram);
void a78_reset(void);
void a78_frame(void);           // to the next VBLANK start
uint32_t a78_frames(void);      // frames done since power on

// For the tests: memory as the CPU reads it, without side effects (I/O reads 0)
uint8_t a78_peek(uint16_t a);
extern uint8_t a78_ram1[0x800], a78_ram2[0x800], a78_riot_ram[0x80];
typedef struct {
    uint8_t palette[32];
    uint16_t dll, dl, dpp, charbase;
    uint8_t offset, holey, ctrl, vblank;
    bool dmaon, wsync, dli;
    uint8_t ctrl_reg;
    bool ctrl_lock;
    int bank;
} a78_video_t;
void a78_state(a78_video_t *v);
uint64_t a78_cpu_cycles(void);  // the 6502's total cycles
