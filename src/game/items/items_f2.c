/* FILE 2 ONLY | game > items > items_f2.c */
/* Items. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"

extern u8 *D_0074BF30[];
extern s16 D_00740E90[];
extern s16 D_0074C710[];
extern u8 gRoomItemId[];
#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */
void Actor_EnterStepB6(ActorD *a);
s32 is_locally_controlled_actor(ActorD *a);
void f2_func_00601D10(ActorD *a, s32 id);
#endif

/* A value and the time it is reached. */
typedef struct {
    f32 v;
    s32 t;
} KeyPair;

/* The damage character b's attack `rec` does to enemy a: the attack's own value from weapon 0xC8 up, nothing from 0x90,
   otherwise the weapon's power (D_00740E90) times the enemy kind's percentage for the weapon and the distance (under
   140, under 600, further), times unkBC4 and mult. out gets the reaction, one stronger when mult is over 1; enemy a
   also keeps the weapon's D_0074C710 value in 0xC52 when it is higher.
   File 2 only. */
s16 func_0057CE40(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult) {
    f32 f;
    f32 dist;
    s16 band;
    s32 v;
    s16 d;
    s16 r;
    u8 *tbl;
    s16 *e;
    s16 t;

    if (rec[0x13] >= 0xC8) {
        *out = rec[0x11];
        return (f32)*(s16 *)(rec + 2) * b->damageScale;
    }
    if (rec[0x13] > 0x8F) {
        *out = 0;
        return 0;
    }
    dist = flvecCalcDistance(a->pos, b->pos);
    if (dist < 140.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    tbl = D_0074BF30[a->kind];
    if (tbl != NULL) {
        e = (s16 *)(tbl + (band + rec[0x13] * 3) * 4);
        v = e[0];
        *out = e[1];
    } else {
        *out = 0;
        v = 0x64;
    }
    t = D_00740E90[rec[0x13]];
    d = t * (s16)v / 100;
    f = (f32)d * b->damageScale;
    f = f * mult;
    f = f < -32767.0f ? -32767.0f : (f > 32767.0f ? 32767.0f : f);
    r = f;
    if (!(mult <= 1.0f)) {
        if (*out < 2) {
            (*out)++;
        }
    }
    if (FIELD(a, s16, 0xC52) < D_0074C710[rec[0x13]]) {
        /* match: stored through an integer address; FIELD(a, s16, 0xC52) gives 2 other words. */
        *(s16 *)((s32)a + 0xC52) = D_0074C710[rec[0x13]];
    }
    return r;
}
#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */

/* Handles an item pickup by the kind of the item (the half word at 0x3967D6 + 0x3C a row): kind 0x193 runs
   Actor_EnterStepB6, kind 0xA0 also marks the local player, and the kinds 0x2CF4, 0x2B02 and 0x3201 call
   f2_func_00601D10. Returns 1 when it handled the kind.
   File 2 only. */
s32 func_0061FFC0(ActorD *a, s32 id) {
    switch (*(u16 *)(gRoomItemId + (id & 0xFF) * 0x3C)) {
    case 0x193:
        Actor_EnterStepB6(a);
        break;
    case 0xA0:
        if (is_locally_controlled_actor(a) == 1) {
            *(u8 *)&D_00389695 = 1;
            *(s32 *)&D_00389664 += 1;
        }
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        f2_func_00601D10(a, id);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

/* Linear interpolation over n (value, time) pairs at time t; past the last pair it returns the last value and sets
   *end.
 * File 2 only. */
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(KeyPair *k, s32 t, s32 n, s32 *end) {
    s32 i;
    s32 j;
    KeyPair *p;
    KeyPair *q;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        *end = 1;
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    j = i - 1;
    q = &k[j];
    p = &k[i];
    r = (f32)(t - q->t) / (f32)(p->t - q->t);
    return q->v + r * (p->v - q->v);
}
