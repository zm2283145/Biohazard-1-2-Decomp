/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_f2.c */
/* G-Mutant (type 29).
 *
 *   action 1  func_00656330  moving, by patterns of steps (D_006E0500)
 *   action 2  func_00656C80  attacking
 *   action 3  func_006683D0  hurt
 *   action 4  func_00657A40  dead (D_006E0550)
 *   action 5  func_00657DC0  following its target along the route points (D_006E0570)
 *   action 6  func_0066B4B0  gliding to a stored place */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"

/* G-Mutant's own fields, and those thing.h has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x1E8 - 0xCC];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
    u8 pad1EC[0xC60 - 0x1EC];
    f32 route[3];            /* 0xC60: thing.h's unkC44 */
    u8 padC6C[0xD32 - 0xC6C];
    u8 hitSide;              /* 0xD32: the side it was hit on */
    u8 padD33[0xD3F - 0xD33];
    u8 hurtMotion;           /* 0xD3F: which of the eight motions comes next */
    u8 padD40[0xD43 - 0xD40];
    u8 hidden;               /* 0xD43: its target was hidden last frame */
} GMutant;

extern EnemySet D_0071A030[];
extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];
extern f32 D_0023BF20;
extern Thing *D_0023BF24;
extern Thing *D_0023BF28; /* its target */
extern s8 D_0023BF2C;
extern s16 D_0023BF30; /* a shared loop counter */
extern Thing *D_24B17C; /* who hit it */
extern void (*D_006E0570[])(Thing *t); /* the steps of action 5 */
extern void (*jtbl_00721290[])(Thing *); /* the steps of action 3 */

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void GMutant_WalkAlongRoute(Thing *t);
void GMutant_ChaseAlongRoute(Thing *t);
void func_00658520(Thing *t);
void func_00658760(Thing *t, s32 motion, s8 set, f32 start, f32 blend);
void func_00659BF0(Thing *t);
s32 func_0066B480(void);
s32 is_session_submode_1_or_2(void);
u8 Nav_NeighbourToward(f32 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
u8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
s32 test_frame_in_open_window(Thing *t);
Thing *Thing_GetHeldObject(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 kind);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* match: identity helper plus a named local make y and z load the position before the velocity (the original adds in
   that order) */
static inline f32 F32Val(f32 v) {
    return v;
}

/* Action 1, step 5. Goes on moving, and starts motion 8 at the first frame of the old motion where it may. When motion
   8 has ended it picks the next action. */
void func_00656A00(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0:
        n = test_frame_in_open_window(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (!(t->layers[0].unk0 < ((GMutant *)t)->unk1E8)) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
                return;
            }
            func_00658520(t);
            return;
        }
        break;
    }
    *(s16 *)t->unkC = 0x7FFF;
    GMutant_WalkAlongRoute(t);
}

/* Action 2, step 1. Plays motion 8, then picks the next action. Coming in with act[2] 0xFF it picks the route point
   toward its target first and tells the other players. */
void func_00656D70(Thing *t) {
    DrawObjFull *target = t->target;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = Nav_NeighbourToward(target->unk38, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        t->unkC36 = 0x41;
    case 0:
        t->act[2] = 1;
        t->parts[33] = 0;
        func_00658760(t, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
            } else {
                func_00658520(t);
            }
        }
        break;
    }
}

/* Action 3. Marks its set as hit, remembers the attacker and runs the step. */
void func_006683D0(Thing *t) {
    t->parts[33] |= 1;
    D_0071A030[t->set].unk45 |= 0x10;
    D_24B17C = t->attacker;
    jtbl_00721290[t->act[1]](t);
}

/* Action 3, step 4. Is held back by a hit: plays one of eight motions, taken in turn from the table for the side it was
   hit on, until the wait at 0x10 is over, then motion 0x15 or 0x16, and picks the next action. */
void func_006578A0(Thing *t) {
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
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        if (g->hitSide == 1) {
            motion = D_0023ACE8[g->hurtMotion];
        } else {
            motion = D_0023ACF0[g->hurtMotion];
        }
        func_00658760(t, motion, 0, 0.0f, 0.0f);
        break;
    case 1:
        D_0023BF2C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0) {
            t->act[2]++;
            motion = 0x16;
            if (g->hitSide == 1) {
                motion = 0x15;
            }
            func_00658760(t, motion, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Action 5. Sets where it walks to and runs the step: straight to its target, or the next route point toward it while
   the target is hidden (a new one within 40 of the last, or after 600 frames). */
void func_00657DC0(Thing *t) {
    GMutant *g = (GMutant *)t;

    if (t->target != NULL) {
        if (Thing_IsPlayerHidden(t, D_0023BF28->kind)) {
            if (g->hidden != 0) {
                if (--*(s16 *)t->unk10 <= 0) {
                    t->unkBD4 = 0.0f;
                }
            } else {
                t->unkBD4 = 0.0f;
            }
            if (t->unkBD4 <= 40.0f) {
                t->unkC9A = t->unkC9B;
                t->unkC9B = Nav_NextPoint(g->route, D_0023BF28->pos, t->pos);
                *(s16 *)t->unk10 = 600;
            }
            g->hidden = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        g->hidden = 0;
        g->route[0] = D_0023BF28->pos[0];
        g->route[2] = D_0023BF28->pos[2];
    }
    D_006E0570[t->act[1]](t);
}

/* Action 5, step 2. Goes on walking, and starts motion 8 at the first frame of the old motion where it may. When motion
   8 has ended and the wait is over it picks the next step. */
void func_00658420(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0xFF:
    case 0:
        n = test_frame_in_open_window(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (--*(s16 *)t->unkC <= 0 && !(t->layers[0].unk0 < ((GMutant *)t)->unk1E8)) {
            select_actor_state_five_pattern_and_random_route_hold(t);
        }
        break;
    }
    GMutant_ChaseAlongRoute(t);
}

/* Moves the enemy by its motion's movement this frame, turned and scaled as the enemy is. */
void func_00658630(Thing *t) {
    GMutant *g = (GMutant *)t;
    f32 m[16];
    f32 s[16];
    f32 py;
    f32 pz;

    flmatInit(m);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_00340310(0, t->rot[1], 0, m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    }
    if (!(t->unk54A & 8)) {
        flmatMakeScale(s, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(m, s);
    }
    t->unk54A &= ~8;
    flvecApplyMat33(g->vel, t->unk4E4, m);
    g->vel[0] *= t->unkF0;
    g->vel[1] *= t->unkF0;
    g->vel[2] *= t->unkF0;
    t->pos[0] += g->vel[0];
    py = F32Val(t->pos[1]);
    t->pos[1] = py + g->vel[1];
    pz = F32Val(t->pos[2]);
    t->pos[2] = pz + g->vel[2];
}

/* In an online session, tells the other players about the enemy's new action. */
void func_0066B3A0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* Would measure how far it is from its stored place and heading, as func_0069E210 does for the caterpillar. Its test,
   func_0066B480, always says no, so it returns 0. */
s32 func_0066B3E0(SavedTargetThing *t) {
    f32 len;

    if (func_0066B480() != 0) {
        func_00340560(t->toTarget, t->savedPos, t->pos);
        len = flvecCalcLength(t->toTarget);
        t->turnError = t->savedYaw - t->yaw;
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            t->farBand = 0;
        } else {
            t->farBand = 1;
        }
        return 1;
    }
    return 0;
}

/* Returns 0. */
s32 func_0066B480(void) {
    return 0;
}

/* Starts action 6, the glide to a stored place. */
void f2_func_0066B490(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
