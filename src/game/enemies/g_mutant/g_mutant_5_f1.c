/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_5_f1.c */
/* G-Mutant (type 29). */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "ver.h"

/* G-Mutant's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xCCA];
    u8 far;                  /* 0xCCA: the stored place is far away */
    u8 padCCB[0xD23 - 0xCCB];
    u8 pattern;              /* 0xD23 */
    u8 patternStep;          /* 0xD24 */
    u8 padD25[0xD27 - 0xD25];
    u8 hurtMotion;           /* 0xD27: which of the eight flinches comes next */
} GMutant;

extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern Thing *D_0023BF24; /* who hit it */
extern s16 D_0023BF30; /* a shared loop counter */
extern u8 D_006E0730[][6]; /* the patterns: steps of action 5, 0xFF ends one */
extern u16 D_0070BF30[];

void activate_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_00658520(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00659BF0(Thing *t);
u8 Nav_NeighbourToward(u8 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
Thing *Thing_GetHeldObject(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* match: reads the divisor first, as the original does */
static inline s16 S16Val(s16 v) {
    return v;
}

/* Action 3, step 0. Flinches from a hit with one of eight motions, taken in turn from the table for the side it was hit
   on, then picks the next action. */
void func_00656F60(Thing *t) {
    GMutant *g = (GMutant *)t;
    s32 motion;

    switch (t->act[2]) {
    case 0xFF:
        g->hurtMotion++;
        g->hurtMotion &= 7;
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        t->attacker = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        if (t->unkB1F == 1) {
            motion = D_0023ACD8[g->hurtMotion];
        } else {
            motion = D_0023ACE0[g->hurtMotion];
        }
        func_00658760(t, motion, 0, 0.0f, 0.0f);
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Action 3, step 1. A harder hit: plays motion 0xF or 0x10, by the side it was hit on, then picks the next action. */
void func_00657070(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        t->attacker = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        if (t->unkB1F == 1) {
            func_00658760(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            func_00658760(t, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random
   wait and the next route point in the direction it faces. */
void select_actor_state_five_pattern_and_random_route_hold(Thing *t) {
    GMutant *g = (GMutant *)t;

    t->act[0] = 5;
    t->act[1] = D_006E0730[g->pattern][g->patternStep];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->act[1] == 0xFF) {
        g->pattern = random_number(1) & 3;
        g->patternStep = 0;
        t->act[1] = D_006E0730[g->pattern][0];
    }
    g->patternStep++;
    /* @bug: the test is the wrong way round: a step below 6 goes back to 0, so a pattern is not played through. */
    if (g->patternStep < 6) {
        g->patternStep = 0;
    }
    *(u16 *)t->unkC = D_0070BF30[random_number(1) & 7];
    t->unkC9B = Nav_NeighbourToward(t->unkC44, t->pos, (s8)t->unkC9A, 0, (s8)t->unkB9D, t->rot[1]);
}

/* Action 6. Glides to a stored place and heading over 20 frames (motion 3 from far away, else 2), then goes back to
   what it was doing. */
void interpolate_actor_pose_correction(Thing *t) {
    u8 step;
    s16 n;

    t->unk54A = 5;
    t->unkC82 = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->unkCBC = 20;
        t->unkCB0[0] = t->unkCB0[0] / (f32)t->unkCBC;
        t->unkCB0[1] = t->unkCB0[1] / (f32)t->unkCBC;
        t->unkCB0[2] = t->unkCB0[2] / (f32)t->unkCBC;
        t->unkCC0 = t->unkCC0 / S16Val(t->unkCBC);
        if (((GMutant *)t)->far != 0) {
            func_00658760(t, 3, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_00658760(t, 2, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] = t->rot[1] + t->unkCC0;
        n = t->unkCBC - 1;
        t->unkCBC = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}
