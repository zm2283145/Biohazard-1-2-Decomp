/* FILE 2 ONLY | game > items > items_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Items and weapons, File 2: how much damage an attack does to an enemy, a draft for special pick-ups, and reading a
   value off an animation curve.

   Games: File 2 only.
   Versions: Japanese. */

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
#include "batch_gameplay_step.h"
#include "game_items_types.h"
#include "game_items_f2_decls.h"

extern u8 gRoomItemId[];
#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */
void Actor_EnterStepB6(DrawObjFull *a);
void f2_func_00601D10(DrawObjFull*);
#endif

s16 D_0074C050[432][2] = {
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 0 },
    { 80, 0 },
    { 60, 0 },
    { 100, 0 },
    { 60, 0 },
    { 40, 0 },
    { 100, 0 },
    { 90, 0 },
    { 80, 0 },
    { 100, 2 },
    { 90, 2 },
    { 80, 1 },
    { 100, 2 },
    { 90, 2 },
    { 80, 1 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 1 },
    { 90, 1 },
    { 80, 1 },
    { 100, 0 },
    { 70, 0 },
    { 50, 0 },
    { 100, 0 },
    { 80, 0 },
    { 60, 0 },
    { 100, 2 },
    { 90, 2 },
    { 80, 1 },
    { 100, 0 },
    { 80, 0 },
    { 60, 0 },
    { 150, 2 },
    { 40, 1 },
    { 10, 0 },
    { 150, 2 },
    { 40, 1 },
    { 10, 0 },
    { 100, 2 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 80, 1 },
    { 70, 1 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 100, 0 },
    { 80, 0 },
    { 70, 0 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 1, 1 },
    { 1, 1 },
    { 1, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 0 },
    { 50, 0 },
    { 30, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 0 },
    { 90, 0 },
    { 90, 0 },
    { -100, 0 },
    { -100, 0 },
    { -100, 0 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 1 },
    { 100, 1 },
    { 100, 1 },
    { 100, 2 },
    { 100, 2 },
    { 100, 2 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
    { 100, 0 },
};

/* Works out the damage a character's attack does to an enemy.

   In: a, the enemy; b, the attacker; rec, the attack's record (its 20th byte, 0x13, is the weapon number); mult, a
   multiplier. Out: the damage; and, through out, how hard the enemy reacts (0 to 2).
   The damage, by weapon number:
   - 200 and up (0xC8): attacks that carry their own damage in their record; that damage times the attacker's
     damage scale;
   - 144 to 199 (0x90 to 0xC7): no damage;
   - below 144: the weapon's power (File 2's weapon D_0023B790 table, D_00740E90) times a percentage from the enemy type's
     table, which has three columns by distance (under 140 game units, under 600, further), times the attacker's
     damage scale and mult.
   A mult over 1 makes the reaction one step harder. The enemy also keeps, in its record at byte 0xC52, the highest
   number any weapon that hit it has in a second table by weapon number (D_0074C710; what that number stands for is not
   known yet).
   Runs when a character's attack hits an enemy; it is called only from File 2 code not yet turned into C
   (Hit_AddDamage).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s16 Attack_CalcEnemyDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult) {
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
        /* Code note: kept this way to rebuild the original exactly: the store goes through the enemy's address worked
           out as a plain number; the usual field form gives two different machine words. */
        *(s16 *)((s32)a + 0xC52) = D_0074C710[rec[0x13]];
    }
    return r;
}
#endif

/* Attack_CalcEnemyDamage for a target that is no enemy: the percentage depends on the weapon and the distance alone,
   and rule bit 8 doubles the damage.
   Runs when Hit_AddDamage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s16 Attack_CalcPlainDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult) {
    f32 f;
    f32 dist;
    s16 band;
    s32 v;
    s16 d;
    s16 r;
    s16 *e;
    s16 t;

    if (rec[0x13] >= 0xC8) {
        *out = rec[0x11];
        return ((AttackData *)rec)->damage;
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
    e = D_0074C050[band + rec[0x13] * 3];
    v = e[0];
    *out = e[1];
    t = D_00740E90[rec[0x13]];
    d = t * v / 100;
    f = (f32)d * b->damageScale;
    f = f * mult;
    if (D_0048C026[0] & 8) {
        f = f * 2.0f;
    }
    f = f < -32767.0f ? -32767.0f : (f > 32767.0f ? 32767.0f : f);
    r = f;
    if (!(mult <= 1.0f)) {
        if (*out < 2) {
            (*out)++;
        }
    }
    return r;
}
#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */

/* Starts the character's step for using one of a few special items, by the item: the coin (0x193) starts step 0xB6
   (two animations one after the other, Actor_EnterStepB6); the time bomb (0xA0) and the three scenario items that are
   put down (0x3201, 0x2B02, 0x2CF4) start step 0xB8 (f2_func_00601D10). For the time bomb, when the character is run
   by this machine, it first also sets one byte of the game's memory (at 0x38AE15) to 1 and adds one to a count (at
   0x38ADE4); what those two record is not known yet. Returns 1 when the item was one of them, 0 for any other.

   Not finished: this C does not rebuild the original yet, so the build uses the original's machine code (the
   original keeps the item number in a different working place; 14 machine words differ).
   Runs when a character uses an item from File 2's item screen (Item_UsePickedSlot, File 2's "use" action, not turned
   into C yet).

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_0061FFC0(ActorD *a, s32 id) {
    switch (*(u16 *)(gRoomItemId + (id & 0xFF) * 0x3C)) {
    case 0x193:
        Actor_EnterStepB6(a);
        break;
    case 0xA0:
        if (is_locally_controlled_actor((Character *)a) == 1) {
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
#endif

/* Reads a value off a curve made of points (value, time), joined by straight lines.

   In: k, the points; t, the time, in the curve's own frame count; n, how many points; end, the caller's "finished"
   mark. Out: the value at time t. Before the first point: the first value. Past the last point: the last value, and
   the caller's "finished" mark is set to 1.
   Used by curve-driven motions (evaluate_curve_matrix, evaluate_curve_matrix).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
#endif
