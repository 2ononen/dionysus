/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Axo */
/* DIONYSUS — the generators and the presets.
 * Each track's pattern is written by its style's rules, from a seed: the same seed, the same pattern. A preset is a
 * style, a tempo, a key and a scale, its sounds nudged, its LFOs routed, and the seeds of its patterns. */
#include <stdint.h>
#include "dionysus_dsp.h"

const char *const STYLE_NAME[NSTYLE] = {"FULL-ON", "PROGRESSIVE", "DARK", "GOA", "DARK FULL-ON"};
const char *const SCALE_NAME[NSCALE] = {"PHRYGIAN", "PHRYG DOM", "AEOLIAN", "DORIAN", "HARM MIN", "HUNGARIAN"};
const int8_t SCALE[NSCALE][7] = {
    {0, 1, 3, 5, 7, 8, 10}, {0, 1, 4, 5, 7, 8, 10}, {0, 2, 3, 5, 7, 8, 10},
    {0, 2, 3, 5, 7, 9, 10}, {0, 2, 3, 5, 7, 8, 11}, {0, 2, 3, 6, 7, 8, 11},
};

/* ===================================================================== the dice === */
static uint32_t gs;
static uint32_t grnd(void)
{
    uint32_t x = gs ? gs : 0x6C8E9CF5u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    gs = x;
    return x;
}
static int chance(uint32_t pct) { return grnd() % 100u < pct; }
static int32_t pick(int32_t n) { return (int32_t)(grnd() % (uint32_t)n); }

static int8_t degree(const song_t *s, int32_t d)     /* a scale degree (octaves too) as semitones */
{
    int32_t o = d >= 0 ? d / 7 : -((6 - d) / 7);
    return (int8_t)(SCALE[s->scale % NSCALE][d - o * 7] + 12 * o);
}
static void put(song_t *s, uint32_t t, uint32_t i, int32_t note, uint8_t fl)
{
    s->st[t][i].note = (int8_t)note;
    s->st[t][i].fl = (uint8_t)(fl | ST_ON);
}

void gen_clear(song_t *s, uint32_t t)
{
    uint32_t i;
    for (i = 0; i < NSTEP; i++) {
        s->st[t][i].note = 0;
        s->st[t][i].fl = 0;
    }
}

/* ================================================================= the patterns === */
static void gen_kick(song_t *s)
{
    uint32_t i;
    gen_clear(s, T_KICK);
    for (i = 0; i < 16u; i += 4u)
        put(s, T_KICK, i, 0, i == 0u ? ST_ACC : 0u);
    s->len[T_KICK] = 16;
}

/* the rolling bass: between the kicks, KBBB (full-on, dark, goa) or K-BB (progressive); the last beat moves */
static void gen_bass(song_t *s)
{
    static const int8_t FULL[8][3] = {{0, 0, 0}, {0, 0, 12}, {0, 12, 0}, {0, 0, 1}, {0, 0, 3}, {12, 0, 0}, {0, 0, 7}, {0, 7, 0}};
    static const int8_t DARK[8][3] = {{0, 0, 0}, {0, 0, 1}, {0, 1, 0}, {0, 0, 6}, {0, 12, 1}, {0, 0, 0}, {1, 0, 0}, {0, 6, 0}};
    uint32_t b, k, style = s->style;
    int prog = style == ST_PROG;
    gen_clear(s, T_BASS);
    s->len[T_BASS] = 16;
    for (b = 0; b < 4u; b++) {
        int vary = b == 3u ? chance(style == ST_DFULL ? 85u : 70u) : b == 1u ? chance(style == ST_DFULL ? 40u : 25u) : 0;
        int32_t row = vary ? 1 + pick(7) : 0;
        for (k = 1; k < 4u; k++) {
            int32_t note;
            uint8_t fl = 0;
            if (prog && k == 1u)
                continue;                        /* K-BB */
            if (style == ST_GOA && vary)         /* goa walks the scale */
                note = degree(s, (int32_t)(k + b) % 5);
            else
                note = (style == ST_DARK || (style == ST_DFULL && chance(60)) ? DARK : FULL)[row][k - 1u];
            if ((style == ST_FULLON || style == ST_DFULL) && k == 1u)
                fl |= ST_ACC;                    /* K b B B: the first one leans in */
            if (style == ST_GOA && k == 3u && chance(20))
                fl |= ST_SLIDE;
            put(s, T_BASS, b * 4u + k, note, fl);
        }
    }
}

/* hats: the open one on the off-beat; closed between, as the style likes them */
static void gen_hats(song_t *s)
{
    uint32_t i, st = s->style;
    gen_clear(s, T_HATS);
    s->len[T_HATS] = 16;
    for (i = 0; i < 16u; i++) {
        uint32_t k = i & 3u;
        if (k == 2u)
            put(s, T_HATS, i, 0, ST_ALT | (chance(30) ? ST_ACC : 0u));
        else if (k == 0u) {
            if (st == ST_DARK || st == ST_GOA)
                put(s, T_HATS, i, 0, 0);
        } else {
            uint32_t pc = st == ST_DARK ? 95u : st == ST_GOA ? 85u : st == ST_DFULL ? 80u : st == ST_FULLON ? 70u : 45u;
            if (chance(pc)) {
                uint8_t fl = 0;
                if (chance(st == ST_DARK ? 25u : st == ST_DFULL ? 16u : 10u))
                    fl |= (uint8_t)(1u << ST_RAT_SH);           /* a ratchet: two */
                if (chance(20))
                    fl |= (uint8_t)(1u << ST_PROB_SH);          /* 75 % */
                put(s, T_HATS, i, 0, fl);
            }
        }
    }
}

static void gen_clap(song_t *s)
{
    gen_clear(s, T_CLAP);
    s->len[T_CLAP] = 16;
    if (s->style == ST_DARK) {
        put(s, T_CLAP, 12, 0, ST_ACC);
        if (chance(60))
            put(s, T_CLAP, 4, 0, 0);
        if (chance(50))
            put(s, T_CLAP, 14, 0, (uint8_t)(2u << ST_PROB_SH));
    } else {
        put(s, T_CLAP, 4, 0, 0);
        put(s, T_CLAP, 12, 0, ST_ACC);
        if (s->style == ST_GOA && chance(40))
            put(s, T_CLAP, 15, 0, (uint8_t)(2u << ST_PROB_SH));
    }
}

/* perc: a euclidean rhythm, turned; its notes from a pentatonic handful */
static void gen_perc(song_t *s)
{
    static const int8_t NOTES[6] = {0, 3, 5, 7, 10, 12};
    uint32_t len = s->style == ST_PROG ? 16u : (uint32_t)(chance(50) ? 16 : chance(50) ? 12 : 10);
    uint32_t hits = 3u + (uint32_t)pick(s->style == ST_DARK || s->style == ST_DFULL ? 6 : 4), rot = (uint32_t)pick((int32_t)len), i, acc = 0;
    gen_clear(s, T_PERC);
    s->len[T_PERC] = (uint8_t)len;
    for (i = 0; i < len; i++) {
        acc += hits;
        if (acc >= len) {                        /* Bresenham's euclid */
            uint8_t fl = 0;
            acc -= len;
            if (chance(15))
                fl |= (uint8_t)(pick(3) + 1) << ST_RAT_SH;
            if (chance(25))
                fl |= ST_ACC;
            put(s, T_PERC, (i + rot) % len, NOTES[pick(6)] - ((s->style == ST_DARK || s->style == ST_DFULL) && chance(30) ? 6 : 0), fl);
        }
    }
}

/* the dark degrees a line leans on: the root most, the minor second (phrygian's), the third, the fifth, the sixth,
 * the seventh under the root */
static int32_t dark_degree(uint32_t st)
{
    static const int8_t D[10] = {0, 0, 0, 1, 1, 2, 4, 4, 5, -1};
    int32_t d = D[pick(10)];
    if (st == ST_PROG && d == 1)
        d = 2;                                   /* (progressive: softer, no minor second) */
    return d;
}

/* acid: a low line on the dark degrees, its octave jumps mostly down, accents and slides; the dark ones step off it */
static void gen_acid(song_t *s)
{
    uint32_t st = s->style, len, i, pon = st == ST_GOA ? 72u : st == ST_FULLON || st == ST_DFULL ? 64u : st == ST_DARK ? 58u : 45u;
    gen_clear(s, T_ACID);
    len = chance(70) ? 16u : chance(50) ? 12u : 14u;
    s->len[T_ACID] = (uint8_t)len;
    for (i = 0; i < len; i++) {
        int32_t note;
        uint8_t fl = 0;
        if (i && !chance(pon))
            continue;
        note = degree(s, i == 0u ? 0 : dark_degree(st));
        if (chance(st == ST_DARK || st == ST_DFULL ? 18u : 12u))
            note += chance(80) ? -12 : 12;       /* (the leap, mostly down: the growl under it) */
        if ((st == ST_DARK && chance(12)) || (st == ST_DFULL && chance(7)))
            note = chance(50) ? 1 : 6;           /* the minor second, the tritone */
        if (chance(30))
            fl |= ST_ACC;
        if (chance(st == ST_GOA || st == ST_DFULL ? 26u : 18u))
            fl |= ST_SLIDE;
        put(s, T_ACID, i, note, fl);
    }
}

/* lead: a phrase, not dice. A rhythm from the psy riffs, a motif of four to six notes on the dark degrees; said,
 * then answered: the second half its rhythm again, its last notes changed and resolved home (the root, or the minor
 * second hanging over it). Slides bend one note into the next (a twisted lead); the dark ones add ratchets */
static void gen_lead(song_t *s)
{
    static const uint8_t RIFF[8][8] = {
        {1, 0, 1, 1, 0, 1, 0, 1}, {1, 1, 0, 1, 1, 0, 1, 0}, {1, 0, 0, 1, 0, 0, 1, 0}, {1, 0, 1, 0, 1, 1, 0, 1},
        {0, 1, 1, 0, 1, 1, 0, 1}, {1, 0, 0, 1, 0, 1, 1, 0}, {1, 1, 0, 0, 1, 0, 1, 1}, {1, 0, 1, 1, 1, 0, 0, 1},
    };
    uint32_t st = s->style, i, r = st == ST_PROG ? (chance(60) ? 2u : 5u) : (uint32_t)pick(8);
    int32_t motif[8];
    gen_clear(s, T_LEAD);
    s->len[T_LEAD] = 16;
    for (i = 0; i < 8u; i++) {                   /* the motif: a walk that keeps near home */
        int32_t d = i == 0u ? 0 : dark_degree(st);
        if (st == ST_GOA && i > 0u && chance(40))
            d = motif[i - 1u] + (chance(50) ? 1 : -1);   /* (goa: steps along the scale) */
        motif[i] = d < -2 ? -2 : d > 5 ? 5 : d;
    }
    for (i = 0; i < 16u; i++) {
        uint32_t j = i & 7u;
        int32_t d = motif[j];
        uint8_t fl = 0;
        if (!RIFF[r][j])
            continue;
        if (i >= 8u && j >= 5u)                  /* the answer: its end changed, coming home */
            d = j == 7u ? (chance(60) ? 0 : 1) : dark_degree(st);
        if ((st == ST_DARK && chance(15)) || (st == ST_DFULL && chance(10)))
            d = chance(50) ? 1 : -1;
        if ((j & 1u) == 1u && chance(40))
            fl |= ST_ACC;                        /* (the off-beats lean in) */
        if (i + 1u < 16u && RIFF[r][(j + 1u) & 7u] && chance(st == ST_DFULL ? 38u : st == ST_GOA || st == ST_DARK ? 30u : 20u))
            fl |= ST_SLIDE;
        if ((st == ST_DARK && chance(12)) || (st == ST_DFULL && chance(8)))
            fl |= (uint8_t)(1u << ST_RAT_SH);
        put(s, T_LEAD, i, degree(s, d), fl);
    }
}

static void gen_fx(song_t *s)
{
    gen_clear(s, T_FX);
    s->len[T_FX] = 16;
    put(s, T_FX, (uint32_t)(chance(60) ? 0 : 8), 0, (uint8_t)(2u << ST_PROB_SH));
    if (chance(70))
        put(s, T_FX, (uint32_t)(chance(50) ? 14 : 10), chance(50) ? 0 : 7, ST_ALT | (uint8_t)(1u << ST_PROB_SH));
    if ((s->style == ST_DARK && chance(60)) || (s->style == ST_DFULL && chance(40)))
        put(s, T_FX, (uint32_t)(5 + pick(3)), 0, (uint8_t)((2u << ST_PROB_SH) | (2u << ST_RAT_SH)));
}

static void throw_last(song_t *s, uint32_t t, uint32_t pct)   /* a phrase's last note sometimes thrown */
{
    int32_t i;
    for (i = (int32_t)(s->len[t] ? s->len[t] : 16u) - 1; i >= 0; i--)
        if (s->st[t][i].fl & ST_ON) {
            if (chance(pct))
                s->st[t][i].fl |= ST_ALT;
            return;
        }
}

void gen_track(song_t *s, uint32_t t, uint32_t seed)
{
    gs = seed * 2654435761u + 0x9E37u + t;
    switch (t) {
    case T_KICK: gen_kick(s); break;
    case T_BASS: gen_bass(s); break;
    case T_HATS: gen_hats(s); break;
    case T_CLAP: gen_clap(s); break;
    case T_PERC: gen_perc(s); break;
    case T_ACID: gen_acid(s); throw_last(s, t, 15); break;
    case T_LEAD: gen_lead(s); throw_last(s, t, s->style == ST_FULLON ? 30u : s->style == ST_DFULL ? 40u : 50u); break;
    default: gen_fx(s); break;
    }
}

/* a mutation: a few steps changed, in the track's own way (the kick keeps its four) */
void gen_mutate(song_t *s, uint32_t t, uint32_t seed)
{
    uint32_t n, k, len = s->len[t] ? s->len[t] : 16u;
    gs = seed * 2246822519u + 0x51u + t;
    if (t == T_KICK)
        return;
    n = 1u + (uint32_t)pick(3);
    for (k = 0; k < n; k++) {
        step_t *st = &s->st[t][(uint32_t)pick((int32_t)len)];
        uint32_t what = (uint32_t)pick(5);
        if (t == T_HATS || t == T_CLAP || t == T_FX) {   /* drums: a hit moved, a ratchet, a chance */
            if (what < 2u)
                st->fl ^= ST_ON;
            else if (what < 4u)
                st->fl = (uint8_t)((st->fl & ~ST_RAT_M) | ((uint32_t)pick(3) << ST_RAT_SH));
            else
                st->fl = (uint8_t)((st->fl & ~ST_PROB_M) | ((uint32_t)pick(3) << ST_PROB_SH));
            continue;
        }
        switch (what) {
        case 0:                                  /* a note on or off (bass keeps its beat: notes only) */
            if (t != T_BASS)
                st->fl ^= ST_ON;
            break;
        case 1:
        case 2: {                                /* a note moved along the scale */
            int32_t d, o = st->note >= 0 ? st->note / 12 : -((11 - st->note) / 12), r = st->note - o * 12;
            for (d = 6; d > 0; d--)
                if (SCALE[s->scale % NSCALE][d] <= r)
                    break;
            st->note = (int8_t)(degree(s, d + 7 * o + (chance(50) ? 1 : -1)));
            if (st->note > 24)
                st->note = (int8_t)(st->note - 12);
            if (st->note < -12)
                st->note = (int8_t)(st->note + 12);
            break;
        }
        case 3:
            st->fl ^= ST_ACC;
            break;
        default:
            if (t == T_ACID || t == T_LEAD)
                st->fl ^= ST_SLIDE;
            else
                st->fl = (uint8_t)((st->fl & ~ST_RAT_M) | ((uint32_t)pick(2) << ST_RAT_SH));
            break;
        }
    }
}

/* ================================================================ a style's sounds === */
/*                                     KICK                          BASS                         HATS */
static const uint8_t SND_BASE[NSTYLE][NTRK][NSND] = {
    {   /* FULL-ON: a tight kick, a bright rolling bass, a screaming acid, a supersaw */
        {64, 72, 40, 55, 45, 35, 18, 85}, {42, 34, 62, 34, 42, 8, 62, 58}, {60, 22, 42, 30, 70, 40, 40, 0},
        {60, 42, 30, 50, 50, 95, 30, 45}, {66, 52, 24, 45, 40, 8, 28, 85}, {30, 84, 66, 40, 62, 62, 0, 40},
        {44, 64, 40, 60, 0, 3, 46, 52}, {8, 42, 72, 72, 60, 18, 40, 72},
    },
    {   /* PROGRESSIVE: a rounder kick, a deep K-BB bass, plucks, a snare */
        {60, 60, 52, 40, 30, 40, 40, 70}, {34, 26, 44, 50, 28, 4, 72, 78}, {56, 18, 36, 24, 58, 50, 50, 0},
        {52, 52, 72, 40, 46, 70, 20, 50}, {58, 36, 30, 30, 26, 4, 40, 90}, {30, 84, 50, 50, 50, 30, 30, 60},
        {46, 44, 38, 30, 0, 2, 30, 56}, {56, 72, 64, 60, 40, 30, 20, 24},
    },
    {   /* DARK: a hard kick, a gritty bass, glitches, a dirty acid */
        {66, 86, 30, 70, 70, 30, 10, 95}, {52, 58, 78, 28, 80, 30, 52, 48}, {64, 18, 34, 40, 74, 60, 60, 52},
        {84, 34, 40, 60, 40, 90, 70, 60}, {70, 60, 18, 50, 80, 36, 18, 110}, {44, 88, 76, 30, 76, 80, 64, 30},
        {40, 56, 34, 96, 0, 1, 56, 60}, {120, 24, 46, 70, 60, 40, 60, 104},
    },
    {   /* GOA: a warm kick, a square bass that walks, the acid singing, a melody */
        {62, 66, 46, 45, 40, 38, 26, 75}, {40, 40, 56, 40, 36, 70, 56, 62}, {60, 22, 44, 30, 66, 40, 40, 0},
        {62, 44, 26, 50, 50, 95, 30, 40}, {64, 60, 26, 50, 50, 6, 30, 80}, {32, 90, 72, 44, 70, 50, 0, 50},
        {46, 58, 52, 70, 0, 8, 48, 50}, {40, 30, 80, 80, 64, 10, 60, 8},
    },
    {   /* DARK FULL-ON: a hard kick, a gritty rolling bass, a dirty acid, a talking lead that bends */
        {64, 78, 36, 62, 60, 32, 14, 90}, {48, 48, 70, 32, 72, 22, 56, 54}, {62, 20, 40, 32, 70, 45, 50, 30},
        {70, 40, 35, 50, 45, 95, 50, 50}, {62, 52, 22, 50, 50, 20, 24, 96}, {34, 86, 74, 36, 72, 82, 40, 40},
        {42, 60, 40, 104, 0, 3, 54, 62}, {16, 36, 58, 76, 58, 24, 50, 88},
    },
};
/*                                 KICK BASS HATS CLAP PERC ACID LEAD FX */
static const uint8_t MIX_LVL[NTRK] = {100, 80, 50, 62, 50, 64, 54, 38};
static const uint8_t MIX_PAN[NTRK] = {64, 64, 72, 62, 52, 64, 64, 64};
static const uint8_t MIX_DLY[NTRK] = {0, 0, 6, 12, 44, 34, 56, 66};
static const uint8_t MIX_REV[NTRK] = {0, 0, 10, 36, 30, 16, 44, 56};
static const uint8_t TEMPO[NSTYLE] = {145, 136, 152, 143, 146};

void gen_defaults(song_t *s, uint32_t style)
{
    uint32_t t, i;
    s->magic = SONG_MAGIC;
    s->style = (uint8_t)(style % NSTYLE);
    s->root = 6;
    s->scale = SC_PHRYGDOM;
    s->tempo = TEMPO[s->style];
    s->swing = 0;
    s->autoarr = 1;
    s->seclen = 64;
    s->evolve = 60;
    s->mute = 0;
    for (t = 0; t < NTRK; t++) {
        for (i = 0; i < NSND; i++)
            s->snd[t][i] = SND_BASE[s->style][t][i];
        s->mix[t][MX_LEVEL] = MIX_LVL[t];
        s->mix[t][MX_PAN] = MIX_PAN[t];
        s->mix[t][MX_DELAY] = MIX_DLY[t];
        s->mix[t][MX_REVERB] = MIX_REV[t];
        s->len[t] = 16;
    }
    s->fx[FX_DTIME] = 3;                         /* 3/16: the dotted eighth every psy delay leans on */
    s->fx[FX_DFB] = 56;
    s->fx[FX_DTONE] = 70;
    s->fx[FX_DLEVEL] = 80;
    s->fx[FX_RSIZE] = 60;
    s->fx[FX_RDAMP] = 62;
    s->fx[FX_RLEVEL] = 70;
    s->fx[FX_RWIDTH] = 90;
    s->fx[FX_SC] = 72;
    s->fx[FX_SCREL] = 36;
    s->fx[FX_DRIVE] = 14;
    s->fx[FX_CRUSH] = 0;
    s->fx[FX_FILTER] = 64;
    s->fx[FX_FRES] = 30;
    s->fx[FX_WIDTH] = 64;
    s->fx[FX_LEVEL] = 100;
    s->lfo[0][LF_TGT] = LT_ACIDCUT;
    s->lfo[0][LF_RATE] = 6;                      /* 4 bars */
    s->lfo[0][LF_DEPTH] = 104;
    s->lfo[0][LF_SHAPE] = 0;
    s->lfo[1][LF_TGT] = LT_LEADCUT;
    s->lfo[1][LF_RATE] = 7;                      /* 8 bars */
    s->lfo[1][LF_DEPTH] = 92;
    s->lfo[1][LF_SHAPE] = 1;
}

/* ===================================================================== presets === */
/* a preset: its style, tempo, key, scale, swing; its patterns' seed; its LFOs; the delay's time; up to eight sounds
 * nudged ({track, sound, value}; track 8: an effect, 9: a mix level) */
typedef struct {
    const char *name;
    uint8_t style, tempo, root, scale, swing;
    uint16_t seed;
    uint8_t lfo[2][NLF];
    uint8_t dtime;
    uint8_t tw[8][3];
} preset_t;
#define TW_END {255, 0, 0}
enum { C_, Db, D_, Eb, E_, F_, Gb, G_, Ab, A_, Bb, B_ };
static const preset_t PRESET[NPRESETS] = {
    /* ------------------------------------------------------------------ FULL-ON */
    {"SOLAR FLARE", ST_FULLON, 145, Gb, SC_PHRYGDOM, 0, 101, {{LT_ACIDCUT, 6, 108, 0}, {LT_LEADCUT, 7, 92, 1}}, 3,
     {{T_FX, 0, 8}, TW_END}},
    {"HYPERSPACE", ST_FULLON, 146, G_, SC_PHRYG, 0, 202, {{LT_ACIDCUT, 5, 112, 1}, {LT_DLYFB, 6, 90, 0}}, 3,
     {{T_LEAD, 1, 92}, {T_ACID, 1, 104}, TW_END}},
    {"MAYA", ST_FULLON, 144, E_, SC_PHRYGDOM, 8, 303, {{LT_ACIDENV, 4, 100, 0}, {LT_PAN, 3, 110, 0}}, 2,
     {{T_LEAD, 3, 40}, {T_PERC, 1, 80}, TW_END}},
    {"ORBITAL", ST_FULLON, 147, A_, SC_HARM, 0, 404, {{LT_ACIDCUT, 7, 110, 2}, {LT_LEADDET, 6, 100, 0}}, 3,
     {{T_BASS, 0, 50}, {T_FX, 0, 24}, TW_END}},
    {"GALACTIC", ST_FULLON, 145, F_, SC_PHRYGDOM, 0, 505, {{LT_ACIDRES, 6, 96, 0}, {LT_DJ, 8, 80, 0}}, 5,
     {{T_ACID, 6, 100}, {T_LEAD, 4, 32}, TW_END}},
    {"TRIBE", ST_FULLON, 143, D_, SC_PHRYG, 12, 606, {{LT_PERCPIT, 4, 100, 5}, {LT_ACIDCUT, 6, 100, 0}}, 3,
     {{T_PERC, 0, 50}, {T_PERC, 5, 40}, {9, T_PERC, 64}, TW_END}},
    {"SUNRISE", ST_FULLON, 142, A_, SC_AEOL, 4, 707, {{LT_LEADCUT, 7, 100, 0}, {LT_REVERB, 8, 90, 1}}, 3,
     {{T_LEAD, 4, 72}, {T_LEAD, 2, 70}, TW_END}},
    {"VORTEX", ST_FULLON, 148, Gb, SC_HUNG, 0, 808, {{LT_ACIDCUT, 4, 116, 0}, {LT_FXPIT, 5, 92, 5}}, 3,
     {{T_ACID, 5, 90}, {T_FX, 7, 104}, TW_END}},
    /* -------------------------------------------------------------- PROGRESSIVE */
    {"LUCID", ST_PROG, 136, A_, SC_AEOL, 0, 111, {{LT_LEADCUT, 7, 100, 0}, {LT_ACIDCUT, 8, 96, 1}}, 2,
     {{T_ACID, 0, 26}, TW_END}},
    {"DRIFT", ST_PROG, 134, D_, SC_DORIAN, 10, 222, {{LT_PAN, 5, 110, 0}, {LT_BASSCUT, 6, 90, 0}}, 3,
     {{T_LEAD, 3, 70}, TW_END}},
    {"PRISM", ST_PROG, 137, E_, SC_AEOL, 0, 333, {{LT_LEADDET, 6, 100, 1}, {LT_DLYSEND, 7, 96, 0}}, 2,
     {{T_LEAD, 3, 60}, {T_LEAD, 4, 32}, TW_END}},
    {"AURA", ST_PROG, 135, F_, SC_DORIAN, 6, 444, {{LT_LEADCUT, 8, 104, 0}, {LT_REVERB, 7, 96, 0}}, 3,
     {{T_CLAP, 2, 90}, TW_END}},
    {"SILK", ST_PROG, 136, Bb, SC_AEOL, 0, 555, {{LT_ACIDENV, 6, 96, 0}, {LT_PAN, 4, 104, 1}}, 3,
     {{T_BASS, 6, 86}, TW_END}},
    {"MIRAGE", ST_PROG, 138, G_, SC_HARM, 0, 666, {{LT_LEADCUT, 6, 100, 2}, {LT_DJ, 8, 76, 0}}, 5,
     {{T_LEAD, 0, 56}, TW_END}},
    {"NAUTILUS", ST_PROG, 135, C_, SC_DORIAN, 8, 777, {{LT_PERCFM, 5, 100, 0}, {LT_LEADCUT, 7, 96, 0}}, 3,
     {{T_PERC, 1, 70}, TW_END}},
    {"ECLIPSE", ST_PROG, 137, Db, SC_PHRYG, 0, 888, {{LT_ACIDCUT, 7, 104, 0}, {LT_DLYFB, 8, 88, 1}}, 2,
     {{9, T_ACID, 70}, TW_END}},
    /* --------------------------------------------------------------------- DARK */
    {"NIGHT BOG", ST_DARK, 152, E_, SC_PHRYG, 0, 121, {{LT_ACIDCUT, 5, 112, 5}, {LT_PERCFM, 4, 110, 5}}, 3,
     {{T_FX, 0, 120}, TW_END}},
    {"MYCELIUM", ST_DARK, 150, F_, SC_HUNG, 0, 232, {{LT_ACIDRES, 4, 104, 0}, {LT_FXPIT, 3, 92, 5}}, 1,
     {{T_PERC, 0, 92}, TW_END}},
    {"BANSHEE", ST_DARK, 156, Gb, SC_PHRYG, 0, 343, {{LT_LEADDET, 4, 120, 2}, {LT_ACIDCUT, 6, 110, 0}}, 3,
     {{T_LEAD, 3, 80}, {9, T_LEAD, 64}, TW_END}},
    {"GOBLIN", ST_DARK, 154, D_, SC_PHRYGDOM, 0, 454, {{LT_PERCPIT, 3, 120, 5}, {LT_ACIDENV, 5, 100, 0}}, 3,
     {{T_ACID, 6, 127}, TW_END}},
    {"SWAMP", ST_DARK, 148, C_, SC_PHRYG, 6, 565, {{LT_ACIDCUT, 7, 110, 0}, {LT_DLYFB, 5, 100, 5}}, 4,
     {{8, FX_CRUSH, 22}, TW_END}},
    {"OWL", ST_DARK, 150, A_, SC_HUNG, 0, 676, {{LT_PAN, 3, 120, 5}, {LT_HATDEC, 4, 110, 0}}, 3,
     {{T_HATS, 7, 90}, TW_END}},
    {"ROOTS", ST_DARK, 153, Eb, SC_PHRYG, 0, 787, {{LT_ACIDCUT, 5, 108, 4}, {LT_BASSCUT, 4, 96, 0}}, 3,
     {{T_BASS, 4, 104}, TW_END}},
    {"HEXAGON", ST_DARK, 158, G_, SC_HUNG, 0, 898, {{LT_FXPIT, 2, 92, 5}, {LT_ACIDRES, 6, 104, 1}}, 2,
     {{T_FX, 0, 104}, {T_FX, 7, 120}, TW_END}},
    /* ---------------------------------------------------------------------- GOA */
    {"ANJUNA", ST_GOA, 144, E_, SC_PHRYGDOM, 0, 131, {{LT_ACIDCUT, 6, 108, 0}, {LT_LEADCUT, 7, 96, 1}}, 3,
     {TW_END}},
    {"KALI", ST_GOA, 145, Gb, SC_HARM, 0, 242, {{LT_ACIDENV, 5, 110, 0}, {LT_LEADDET, 7, 100, 0}}, 3,
     {{T_LEAD, 3, 50}, TW_END}},
    {"LOTUS 303", ST_GOA, 142, A_, SC_PHRYGDOM, 0, 353, {{LT_ACIDCUT, 4, 116, 1}, {LT_ACIDRES, 8, 100, 0}}, 3,
     {{9, T_ACID, 80}, {9, T_LEAD, 40}, TW_END}},
    {"NAGA", ST_GOA, 143, D_, SC_PHRYG, 4, 464, {{LT_PERCPIT, 5, 104, 0}, {LT_ACIDCUT, 6, 104, 0}}, 2,
     {{T_ACID, 6, 100}, TW_END}},
    {"SADHU", ST_GOA, 141, F_, SC_HUNG, 0, 575, {{LT_LEADCUT, 6, 100, 0}, {LT_PAN, 4, 110, 0}}, 3,
     {{T_LEAD, 4, 40}, TW_END}},
    {"TEMPLE", ST_GOA, 144, Bb, SC_PHRYGDOM, 6, 686, {{LT_ACIDCUT, 7, 112, 2}, {LT_REVERB, 6, 96, 0}}, 5,
     {{T_PERC, 4, 90}, TW_END}},
    {"MANTRA", ST_GOA, 142, C_, SC_PHRYGDOM, 0, 797, {{LT_LEADCUT, 5, 104, 0}, {LT_ACIDENV, 7, 100, 1}}, 3,
     {{T_LEAD, 0, 58}, TW_END}},
    {"GANESH", ST_GOA, 146, G_, SC_HARM, 0, 909, {{LT_ACIDCUT, 6, 110, 0}, {LT_FXPIT, 4, 92, 5}}, 3,
     {{T_BASS, 5, 100}, TW_END}},
    /* ------------------------------------------------------------ DARK FULL-ON */
    {"MUTANT", ST_DFULL, 146, E_, SC_PHRYGDOM, 0, 141, {{LT_ACIDCUT, 6, 108, 0}, {LT_LEADCUT, 4, 96, 1}}, 3,
     {TW_END}},
    {"TOXIC", ST_DFULL, 147, Gb, SC_HUNG, 0, 252, {{LT_ACIDENV, 5, 104, 0}, {LT_DLYFB, 7, 90, 0}}, 3,
     {{T_ACID, 6, 90}, TW_END}},
    {"SHAPESHIFT", ST_DFULL, 145, G_, SC_PHRYGDOM, 0, 363, {{LT_LEADCUT, 3, 100, 0}, {LT_ACIDCUT, 7, 104, 2}}, 2,
     {{T_LEAD, 3, 120}, TW_END}},
    {"PARANOIA", ST_DFULL, 148, F_, SC_PHRYG, 0, 474, {{LT_PERCFM, 4, 104, 5}, {LT_ACIDRES, 6, 96, 0}}, 3,
     {{T_PERC, 1, 80}, {T_FX, 0, 104}, TW_END}},
    {"HALLUCINATE", ST_DFULL, 146, A_, SC_HUNG, 4, 585, {{LT_LEADDET, 5, 104, 0}, {LT_PAN, 3, 110, 0}}, 5,
     {{T_LEAD, 4, 40}, TW_END}},
    {"GREMLIN", ST_DFULL, 149, D_, SC_PHRYGDOM, 0, 696, {{LT_ACIDCUT, 4, 112, 5}, {LT_FXPIT, 3, 92, 5}}, 3,
     {{T_BASS, 4, 96}, {T_FX, 7, 120}, TW_END}},
    {"MINDBENDER", ST_DFULL, 145, Eb, SC_HARM, 0, 717, {{LT_LEADCUT, 6, 104, 2}, {LT_ACIDENV, 6, 100, 0}}, 3,
     {{T_LEAD, 7, 80}, TW_END}},
    {"SPORE", ST_DFULL, 147, Gb, SC_PHRYG, 6, 828, {{LT_ACIDCUT, 5, 110, 0}, {LT_REVERB, 7, 96, 0}}, 4,
     {{8, FX_CRUSH, 14}, TW_END}},
};
const char *const PRESET_NAME[NPRESETS] = {
    "SOLAR FLARE", "HYPERSPACE", "MAYA", "ORBITAL", "GALACTIC", "TRIBE", "SUNRISE", "VORTEX",
    "LUCID", "DRIFT", "PRISM", "AURA", "SILK", "MIRAGE", "NAUTILUS", "ECLIPSE",
    "NIGHT BOG", "MYCELIUM", "BANSHEE", "GOBLIN", "SWAMP", "OWL", "ROOTS", "HEXAGON",
    "ANJUNA", "KALI", "LOTUS 303", "NAGA", "SADHU", "TEMPLE", "MANTRA", "GANESH",
    "MUTANT", "TOXIC", "SHAPESHIFT", "PARANOIA", "HALLUCINATE", "GREMLIN", "MINDBENDER", "SPORE",
};

void gen_preset(song_t *s, uint32_t p)
{
    const preset_t *pr = &PRESET[p % NPRESETS];
    uint32_t t, k;
    gen_defaults(s, pr->style);
    s->tempo = pr->tempo;
    s->root = pr->root;
    s->scale = pr->scale;
    s->swing = pr->swing;
    for (k = 0; k < 2u; k++)
        for (t = 0; t < NLF; t++)
            s->lfo[k][t] = pr->lfo[k][t];
    s->fx[FX_DTIME] = pr->dtime;
    for (k = 0; k < 8u && pr->tw[k][0] != 255u; k++) {
        uint8_t a = pr->tw[k][0], b = pr->tw[k][1], v = pr->tw[k][2];
        if (a < NTRK)
            s->snd[a][b % NSND] = v;
        else if (a == 8u)
            s->fx[b % NFX] = v;
        else
            s->mix[b % NTRK][MX_LEVEL] = v;
    }
    for (t = 0; t < NTRK; t++)
        gen_track(s, t, (uint32_t)pr->seed * 31u + t * 7u);
    for (k = 0; k < 11u && pr->name[k]; k++)
        s->name[k] = pr->name[k];
    s->name[k] = 0;
}

/* INIT: a blank song to write your own: the style's sounds and effects, every track empty, the arrangement off */
void gen_init(song_t *s, uint32_t style)
{
    static const char NAME[] = "INIT";
    uint32_t t;
    gen_defaults(s, style);
    s->autoarr = 0;
    s->evolve = 0;
    for (t = 0; t < NTRK; t++)
        gen_clear(s, t);
    for (t = 0; t < sizeof NAME; t++)
        s->name[t] = NAME[t];
}
