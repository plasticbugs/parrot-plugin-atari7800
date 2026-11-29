// a78cart.h -- an .a78 file's header read the way MAME 0.288 reads it
// (a78_slot.cpp: verify_header, validate_header and the type it picks), and
// the carts whose headers MAME gets wrong.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "a78board.h"

// 0 and the cart, or what is wrong with the header. The ROM follows it in the file.
const char *a78_cart_header(const uint8_t head[128], size_t file_size, a78_cart_t *cart);
// The carts whose headers give MAME 0.288 a type that doesn't run them (by
// the ROM's CRC-32): the type they need. True if it changed the cart.
bool a78_cart_fix(a78_cart_t *cart, uint32_t crc);
bool a78_cart_ok(const a78_cart_t *cart);   // false: the type can't run a ROM this size
// Before a78_load: the ROM put in the order MAME's cart reads it, where the
// file has it in another (cart->swap_halves)
void a78_cart_prepare(const a78_cart_t *cart, uint8_t *rom);
uint32_t a78_crc32(uint32_t crc, const uint8_t *p, size_t n);
