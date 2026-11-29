// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Parrot Cart contributors
//
// a78snd.h -- the 7800's sound (the TIA's two voices, and a cart's POKEY)
// as the ColecoVision's SN76489, from the chips' registers once a TV frame.
//
//   a78snd_init(&s);
//   n = a78snd_psg(&s, a78_tia, a78_pokey, cart.pokey, psg);   // psg: 11 bytes of room
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t noise_ctl;      // the noise control byte last written (0xff: none yet)
} a78snd_t;

void a78snd_init(a78snd_t *s);
// the SN76489's writes for the registers as they are now: the three tones'
// pitch and volume and the noise's volume (10 bytes, every time), and the
// noise control byte when it changes. Returns the count.
int a78snd_psg(a78snd_t *s, const uint8_t *tia, const uint8_t *pokey, bool has_pokey, uint8_t *out);
