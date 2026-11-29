// license:BSD-3-Clause
// copyright-holders:Olivier Galibert, Parrot Cart contributors
//
// m6502part.c -- the 6502's partial opcodes: each picks up an instruction where
// a timeslice stopped it, once a timeslice at most, so they are built small
// and reach the memory through a78_rd and a78_wr.
#include "m6502.h"

#if A78_SPLIT_OPS     // (otherwise a78board.c has them, with its fast memory)

uint8_t a78_rd(uint16_t a);
void a78_wr(uint16_t a, uint8_t d);

#define M_RD(a) a78_rd((uint16_t)(a))
#define M_RDOP(a) a78_rd((uint16_t)(a))
#define M_RDARG(a) a78_rd((uint16_t)(a))
#define M_RDPC() a78_rd(C.PC)
#define M_WR(a, v) a78_wr((uint16_t)(a), (uint8_t)(v))
#undef M6502_HOT
#define M6502_HOT
#include "m6502part.inc"

void m6502_partial_run(int state) { m6502_partial[m6502_index(state)](); }
#endif
