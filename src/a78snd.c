// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Parrot Cart contributors
//
// a78snd.c -- the 7800's sound chips' registers, read once a TV frame, as the
// SN76489's: the TIA's two voices and the POKEY's four (on the carts that
// have one) become three tones and the noise. The loudest three tonal voices
// get the tones; the loudest noisy one gets the noise.
#include "a78snd.h"

#include <string.h>

#define PSG_HZ 3579545u

// a linear volume (0-15, the TIA's and the POKEY's) as the SN76489's
// attenuation (2 dB a step, 15 off): full volume is full volume
static const uint8_t att_of[16] = {15, 12, 9, 7, 6, 5, 4, 3, 3, 2, 2, 1, 1, 1, 0, 0};

typedef struct {
    uint32_t hz_x16;    // the pitch in 1/16 Hz
    uint8_t vol;        // 0-15, linear
    bool noise;
} voice_t;

// the TIA's AUDC: what divides its 31,399.5 Hz clock after AUDF (0: silent; 1: noise)
static const uint16_t tia_div[16] = {0, 15, 465, 1, 2, 2, 31, 31, 1, 31, 31, 0, 6, 6, 93, 93};

static int tia_voices(const uint8_t *tia, voice_t *v) {
    int n = 0;
    for (int ch = 0; ch < 2; ch++) {
        const uint8_t audc = tia[0x15 + ch] & 0x0f, audf = tia[0x17 + ch] & 0x1f, audv = tia[0x19 + ch] & 0x0f;
        const uint16_t div = tia_div[audc];
        if (!div || !audv) continue;
        const bool noise = audc == 8 || audc == 3;
        // 31,399.5 Hz in 1/16 Hz is 502,392
        const uint32_t hz = 502392u / ((uint32_t)(audf + 1) * (noise ? 1u : div));
        v[n++] = (voice_t){hz, audv, noise};
    }
    return n;
}

static int pokey_voices(const uint8_t *pk, voice_t *v) {
    const uint8_t audctl = pk[8];
    if ((pk[15] & 3) == 0) return 0;                     // SKCTL holds the chip in reset
    const uint32_t base = audctl & 1 ? 1789772u / 114 : 1789772u / 28;
    int n = 0;
    for (int ch = 0; ch < 4; ch++) {
        const uint8_t audc = pk[2 * ch + 1];
        const uint8_t vol = audc & 0x0f;
        if (!vol || (audc & 0x10)) continue;            // silent, or volume only (samples: left out)
        // a channel that is the low half of a 16-bit pair makes no sound of its own
        if ((ch == 0 && (audctl & 0x10)) || (ch == 2 && (audctl & 0x08))) continue;
        uint32_t period;                                  // in clocks of its source, for a half wave
        uint32_t clk = base;
        if (ch == 1 && (audctl & 0x10)) {                 // 2 and 1 joined
            period = (uint32_t)pk[2] << 8 | pk[0];
            if (audctl & 0x40) clk = 1789772u, period += 7; else period += 1;
        } else if (ch == 3 && (audctl & 0x08)) {          // 4 and 3 joined
            period = (uint32_t)pk[6] << 8 | pk[4];
            if (audctl & 0x20) clk = 1789772u, period += 7; else period += 1;
        } else {
            period = pk[2 * ch];
            if ((ch == 0 && (audctl & 0x40)) || (ch == 2 && (audctl & 0x20))) clk = 1789772u, period += 4;
            else period += 1;
        }
        const uint8_t dist = audc & 0xe0;
        const bool noise = dist == 0x00 || dist == 0x80 || dist == 0x40 || dist == 0x20 || dist == 0x60;
        const bool buzz = dist == 0xc0;                   // the 4-bit poly: a buzz at a 15th
        uint64_t hz16 = (uint64_t)clk * 16 / (2 * (uint64_t)period);
        if (buzz) hz16 = hz16 * 2 / 15;
        v[n++] = (voice_t){(uint32_t)hz16, vol, noise && !buzz};
    }
    return n;
}

static uint16_t tone_of(uint32_t hz_x16) {
    if (!hz_x16) return 1023;
    while (hz_x16 < 110 * 16) hz_x16 *= 2;               // below the chip's lowest tone: an octave up
    uint32_t n = (PSG_HZ * 16u / 32u + hz_x16 / 2) / hz_x16;
    if (n < 1) n = 1;
    if (n > 1023) n = 1023;
    return (uint16_t)n;
}

static uint8_t noise_rate(uint32_t hz_x16) {             // the nearest of the chip's 3 rates (6991, 3496, 1748 Hz)
    const uint32_t hz = hz_x16 / 16;
    return hz > 4900 ? 0 : hz > 2450 ? 1 : 2;
}

void a78snd_init(a78snd_t *s) {
    memset(s, 0, sizeof *s);
    s->noise_ctl = 0xff;
}

int a78snd_psg(a78snd_t *s, const uint8_t *tia, const uint8_t *pokey, bool has_pokey, uint8_t *out) {
    voice_t v[6];
    int n = tia_voices(tia, v);
    if (has_pokey) n += pokey_voices(pokey, v + n);
    // the loudest three tonal voices, and the loudest noisy one
    int tone[3] = {-1, -1, -1}, noise = -1;
    for (int i = 0; i < n; i++) {
        if (v[i].noise) {
            if (noise < 0 || v[i].vol > v[noise].vol) noise = i;
            continue;
        }
        for (int k = 0; k < 3; k++)
            if (tone[k] < 0 || v[i].vol > v[tone[k]].vol) {
                for (int j = 2; j > k; j--) tone[j] = tone[j - 1];
                tone[k] = i;
                break;
            }
    }
    int at = 0;
    for (int k = 0; k < 3; k++) {
        const uint16_t t = tone[k] >= 0 ? tone_of(v[tone[k]].hz_x16) : 0;
        const uint8_t att = tone[k] >= 0 ? att_of[v[tone[k]].vol] : 15;
        out[at++] = (uint8_t)(0x80 | k << 5 | (t & 0x0f));
        out[at++] = (uint8_t)(t >> 4);
        out[at++] = (uint8_t)(0x90 | k << 5 | att);
    }
    out[at++] = (uint8_t)(0xf0 | (noise >= 0 ? att_of[v[noise].vol] : 15));
    if (noise >= 0) {
        const uint8_t ctl = (uint8_t)(0xe4 | noise_rate(v[noise].hz_x16));   // white noise
        if (ctl != s->noise_ctl) {      // writing it restarts the noise: only when it changes
            s->noise_ctl = ctl;
            out[at++] = ctl;
        }
    }
    return at;
}
