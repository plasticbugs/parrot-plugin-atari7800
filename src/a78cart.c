// license:BSD-3-Clause
// copyright-holders:Fabio Priuli, Parrot Cart contributors
//
// a78cart.c -- an .a78 header as MAME 0.288's a78_slot.cpp reads it, and the
// carts whose headers give the wrong type.
#include "a78cart.h"

#include <string.h>

#include "a78list.inc"

// Carts whose ROM isn't in MAME's list, with a header that gives the wrong
// type: the common .a78 files of Activision's two carts, which use their own
// banks (MAME 0.288 runs them as SuperGame carts, and they don't start).
// These files have each 16 KB's halves the other way round from the dumps
// MAME's list has (the 7800-devtools a7800 emulator reads them that way:
// $4000 from $1A000, $A000 the bank's first half).
static const struct { uint32_t crc; uint8_t type; bool swap; } a78_more[] = {
    {0xaa265865, A78_ACTIVISION, true},     // Double Dragon (1989) (Activision)
    {0x39a316aa, A78_ACTIVISION, true},     // Rampage (1989) (Activision)
};

uint32_t a78_crc32(uint32_t crc, const uint8_t *p, size_t n) {
    crc = ~crc;
    while (n--) {
        crc ^= *p++;
        for (int k = 0; k < 8; k++) crc = crc >> 1 ^ (0xEDB88320u & (0u - (crc & 1)));
    }
    return ~crc;
}

// a78_slot.cpp's validate_header: the common errors in headers put right
static int validate_header(int head) {
    switch (head & 0x3d) {
    case 0x05: case 0x09: case 0x11: case 0x21: head &= ~0x01; break;   // POKEY with something else at $4000
    case 0x0c: case 0x14: case 0x24: head &= ~0x04; break;              // RAM with something else
    case 0x18: case 0x28: head &= ~0x08; break;
    case 0x30: head &= ~0x10; break;
    }
    if ((head & 0x3c) && !(head & 0x02)) head |= 0x02;
    if ((head & 0xff00) == 0x100 && (head & 0xff)) head &= 0xff00;
    if ((head & 0xff00) == 0x200 && (head & 0xff)) head &= 0xff00;
    if ((head & 0xff00) > 0x300) head &= 0x00ff;
    return head;
}

static void set_type(a78_cart_t *c, int type) {
    c->type = type;
    c->pokey = type == A78_TYPE1 || type == A78_TYPE3;
}

const char *a78_cart_header(const uint8_t head[128], size_t file_size, a78_cart_t *c) {
    memset(c, 0, sizeof *c);
    if (memcmp(head + 1, "ATARI7800", 9) != 0) return "NOT AN A78 FILE";
    uint32_t len = (uint32_t)head[49] << 24 | (uint32_t)head[50] << 16 | (uint32_t)head[51] << 8 | head[52];
    if (file_size < 128) return "NOT AN A78 FILE";
    if (len + 128 > file_size) len = (uint32_t)(file_size - 128);   // "Invalid length in the header"
    c->header_type = (uint16_t)(head[53] << 8 | head[54]);
    c->controller[0] = head[55];
    c->controller[1] = head[56];
    memcpy(c->title, head + 17, 32);
    c->title[32] = 0;
    const int mapper = validate_header(c->header_type);
    int type = -1;
    switch (mapper & 0x2e) {
    case 0x00: type = mapper & 1 ? A78_TYPE1 : A78_TYPE0; break;
    case 0x02: type = mapper & 1 ? A78_TYPE3 : A78_TYPE2; break;
    case 0x06: type = A78_TYPE6; break;
    case 0x0a: type = A78_TYPEA; break;
    case 0x22: case 0x26: return "VERSABOARD CARTS DON'T RUN";
    default: type = A78_TYPE0; break;
    }
    if ((mapper & 0x40) && type != A78_TYPE2) return "POKEY AT $450 ISN'T MADE";
    if ((mapper & 0xff00) == 0x0100)
        type = A78_ACTIVISION;
    else if ((mapper & 0xff00) == 0x0200)
        type = A78_ABSOLUTE;
    else if ((mapper & 0x0080) == 0x0080)
        type = A78_TYPE8;
    set_type(c, type);
    c->xm = head[63] != 0;      // MAME only says so ("This cart requires XBoarD / XM expansion") and runs it
    if (len == 0 || len > 0x40000) return "THE ROM IS TOO BIG";
    c->size = len;
    // rom_alloc's helpers
    if ((len / 0x4000) & 1)
        c->bank_mask = (int)(len / 0x4000) - 2;
    else
        c->bank_mask = (int)(len / 0x4000) - 1;
    c->base_rom = 0x10000 - (int32_t)len;
    return 0;
}

static bool type_fits(const a78_cart_t *c) {
    switch (c->type) {
    case A78_TYPE0: case A78_TYPE1: case A78_TYPE8: return true;
    case A78_TYPE2: case A78_TYPE3: case A78_TYPE6: return c->bank_mask >= 1 && c->size >= 0x8000;
    case A78_TYPEA: return c->size >= 0xc000;
    case A78_ABSOLUTE: return c->size == 0x10000;
    case A78_ACTIVISION: return c->size == 0x20000;
    }
    return false;
}

bool a78_cart_fix(a78_cart_t *c, uint32_t crc) {
    int type = -1;
    bool swap = false;
    for (size_t i = 0; i < sizeof a78_list / sizeof a78_list[0]; i++)
        if (a78_list[i].crc == crc) type = a78_list[i].type;
    for (size_t i = 0; i < sizeof a78_more / sizeof a78_more[0]; i++)
        if (a78_more[i].crc == crc) type = a78_more[i].type, swap = a78_more[i].swap;
    if (type < 0 || (type == c->type && !swap)) return false;
    const int old = c->type;
    set_type(c, type);
    if (!type_fits(c)) {
        set_type(c, old);
        return false;
    }
    c->swap_halves = swap;
    c->fixed = true;
    return true;
}

void a78_cart_prepare(const a78_cart_t *c, uint8_t *rom) {
    if (!c->swap_halves) return;
    for (uint32_t at = 0; at + 0x4000 <= c->size; at += 0x4000)
        for (uint32_t i = 0; i < 0x2000; i++) {
            const uint8_t t = rom[at + i];
            rom[at + i] = rom[at + 0x2000 + i];
            rom[at + 0x2000 + i] = t;
        }
}

// for a78_load: false if the type can't run this ROM (MAME would read past it)
bool a78_cart_ok(const a78_cart_t *c) { return type_fits(c); }
