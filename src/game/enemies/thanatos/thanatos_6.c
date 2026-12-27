/* BOTH GAMES | game > enemies > thanatos > thanatos_6.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_5.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"

extern u8 gFrameStep;
extern Thing *D_0023BFF4;
extern void (*D_0023B290[2])(Thing *);
extern void (*D_00707AF8[])(Thing *);
extern s8 D_0023B2EE[8];
extern s8 D_0023B310[8];
extern s16 D_0023B2F8[4];
extern s16 gSharedLoopCounter;
extern DrawObjFull gPlayers[];       /* the players */

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 Thing_PickTarget(Thing *t, s32 range);
void Thanatos_PickSpottedAction(Thing *t);
void Vec3_Sub();
s32 test_actor_6f18a0_target_class_is_one(Thing *t);
u16 random_number(s32 n);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void or_primary_animation_track_flags_82(Thing *t);
#ifdef VERSION_F2
/* File 2's Thanatos turns with its own copy. */
#define periodically_recompute_target_heading_and_return_limited_turn_step_candidate func_00613E30
#endif
s16 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);

/* The next point of its route. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44, File 2 0xC60 */
} GoalView;

#ifndef VERSION_F2
void Thanatos_WaitStep();
#endif

#ifndef VERSION_F2
/* Waiting. */
void (*D_00707AF8[3])(Enemy *) = {
    (void (*)(Enemy *))Thanatos_WaitStep, (void (*)(Enemy *))Thanatos_WaitStep, (void (*)(Enemy *))Thanatos_WaitStep,
};
#endif

#ifdef VERSION_F1
/* Action 1, step 1: turns round with motion 7, then waits for a target (action 5).
   File 1 only. */
void Thanatos_TurnAndWaitStep(Thing *t) {
    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

#endif

#ifdef VERSION_F2
/* File 2 reads the hidden flag as a signed byte. */
#define TH_HIDDEN(t) (*(s8 *)&(t)->targetHidden)
s32 func_006D4BB0(Thing *t);
#else
#define TH_HIDDEN(t) ((t)->targetHidden)
#endif
/* Action 1, steps 2 and 3: goes from node to node of the route map, each time taking the neighbour that lies most
   nearly ahead of it (Nav_NeighbourToward), and moves with motion 4. It starts over when the first node is out of
   view; it takes the next node when within 100 (0xBD4) and stops (func_006C4410) when there is none, when the next one
   is out of view or when its timer (D_0023B2F8) runs out. Looks for a target within 250 all the while.
   File 2 gives the first step 120 more frames and counts down only when
   the enemy is ours to run (func_006D4BB0).
   Both games. */
void Thanatos_RouteAheadStep(Thing *t) {
    GoalView *g = (GoalView *)t;
    u8 started;

    if (t->unkD65 == 0) {
        Thing_PickTarget(t, 0xFA);
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (t->nextNode == 0xFF) {
            func_006C4410(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0x6E) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        if (Thing_IsInView(t, &g->goal.x, 0x7FF8) == 0) {
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        t->timer1 += (s16)(120 / gFrameStep); /* File 2 gives the timer 120 more frames */
#endif
        if ((u16)t->layers[0].motion != 0x6E) {
            or_primary_animation_track_flags_82(t);
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
            t->parts[33] = 0;
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 1:
        started = 0;
        if ((u16)t->layers[0].motion != (u16)t->layers[1].motion && !(((MotionTrack *)&t->layers[1])->frame < ((MotionTrack *)&t->layers[1])->endFrame)) {
            or_primary_animation_track_flags_82(t);
            func_006C4300(t, 4, 0, t->layers[0].frame, 10.0f);
            t->parts[33] = 0;
            started = 1; /* match: a byte, so the 1 loads with daddiu */
        }
        if (t->unkBD4 <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
            t->tellOthers = 0x44;
            if (Thing_IsInView(t, &g->goal.x, 0x71C) == 0) {
                return;
            }
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        if (TH_HIDDEN(t) != 0) {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        if ((started & 0xFF) == 0) {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006C4410(t);
        }
        return;
    }
#ifdef VERSION_F2
    if (func_006D4BB0(t) && --t->timer1 <= 0) { /* File 2 counts down only when the enemy is ours to run */
#else
    if (--t->timer1 <= 0) {
#endif
        func_006C4410(t);
    }
}


s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
#ifdef VERSION_F2
/* File 2's Thanatos has its own copies of these two (scripts_11_f2.c). */
#define Thanatos_IsRouteSetToSavedPlace func_006D08F0
#define func_006C0840 func_006D0830
#endif
u8 Thanatos_IsRouteSetToSavedPlace(Thing *t);
void func_006C0840(Thing *t);
s32 Thanatos_SlideToSpot(Thing *t, Vec3 *dst, s32 targetYaw, s32 dur);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
f32 Math_SafeSqrt(f32 x);
extern s16 D_00707EA6[];
extern f32 D_0023BFEC;
extern f32 D_0023BFE8;
extern f32 D_0023BFE4;

/* Where it goes back to, and its heading there. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44, File 2 0xC60 */
    u8 padC50[VER(0xD14 - 0xC50, 0xD2C - 0xC6C)];
    Vec3 home;              /* 0xD14, File 2 0xD2C */
    u8 padD20[0xD4C - 0xD20];
    s16 homeYaw;            /* 0xD4C, File 2 0xD64 */
} HomeView;


/* Action 1, step 4: heads back to the place it has saved (0xD14), straight when nothing is in the way and by the
   route map's nodes otherwise, over twice its usual time. On the way it takes any other player it would notice within
   170 as its target (action 6, step 1, sub-step 5). Within 30 of the saved place it settles there (func_006C0840); at
   the last node it slides in with motion 5 (sub-step 4). It turns round (sub-steps 2 and 3) when the first point is out
   of view.
   File 2 keeps the goal at 0xC60 and the saved place at 0xD2C, gives the first step 120 more frames and
   counts down only when the enemy is ours to run.
   Both games. */
void Thanatos_ReturnHomeStep(Thing *t) {
    HomeView *g = (HomeView *)t;
    s32 hit;
    u8 started; /* only cleared in sub-step 1: the other sub-steps that fall through test whatever it holds */

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->timer1 = t->timer1 * 2;
        if (Coll_IsBlockedOnGrid0(t->pos, &g->home.x, 0x20FFFF, 0, &hit) == 0) {
            g->goal = g->home;
        } else {
            t->nextNode = Nav_NextPoint(&g->goal.x, &g->home.x, t->pos);
            if (t->nextNode == 0xFF) {
                func_006C4410(t);
                return;
            }
        }
        t->tellOthers = 0x3B;
        if (Thing_IsInView(t, &g->goal.x, 0x6388) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            return;
        }
        if (D_00707EA6[3] != (u16)t->layers[0].motion) {
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        t->timer1 += (s16)(120 / gFrameStep); /* as in Thanatos_RouteAheadStep */
#endif
        if ((u16)t->layers[0].motion != 0x6E) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 1:
        started = 0;
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (t->targetIndex != gSharedLoopCounter
                && gate_related_actor_admission_by_room_owner_authority_candidate(t, &gPlayers[gSharedLoopCounter],
                       0x4718, VER(0, 20), 170.0f)) { /* File 2 passes 20 */
                D_0023BFF4 = (Thing *)&gPlayers[gSharedLoopCounter];
                t->target = D_0023BFF4;
                t->targetIndex = gSharedLoopCounter;
                t->act[0] = 6;
                t->act[1] = 1;
                t->act[2] = 5;
                t->act[3] = 0;
                return;
            }
        }
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 100.0f) {
            t->node = t->nextNode;
            if (Thanatos_IsRouteSetToSavedPlace(t)) {
                if (D_0023BFE4 <= 30.0f) {
                    func_006C0840(t);
                    return;
                }
                t->act[2] = 4;
                func_006C4300(t, 5, 0, 0.0f, 5.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            } else {
                t->nextNode = Nav_NextPoint(&g->goal.x, &g->home.x, t->pos);
                if (t->nextNode == 0xFF) {
                    func_006C4410(t);
                    return;
                }
                t->act[2] = 1;
                t->timer1 = D_0023B2F8[random_number(1) & 3];
                t->timer1 = t->timer1 / gFrameStep;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (Thanatos_SlideToSpot(t, &g->goal, g->homeYaw, 0x14)) {
            func_006C0840(t);
            return;
        }
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 30.0f) {
            func_006C0840(t);
        }
        return;
    }
    if (TH_HIDDEN(t) != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            (s16)(t->turnSpeed2 * 2), 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
    if ((started & 0xFF) == 0) {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
#ifdef VERSION_F2
    if (func_006D4BB0(t) && --t->timer1 <= 0) {
#else
    if (--t->timer1 <= 0) {
#endif
        func_006C4410(t);
    }
}


extern u8 D_0023B2D0[8];
u32 func_006C21E0(Thing *t);
s32 Thanatos_IsPathToTargetBlocked(Thing *t, u8 kind); /* match: called with the target's kind too, which it ignores */
s8 resolve_actor_route_goal(Thing *t, s32 slot, f32 *out, f32 *a, f32 *b);
void Thanatos_PickAttack(Thing *t);
s32 Thanatos_ShouldLeaveForTarget(Thing *t);

#ifdef VERSION_F1
/* Action 6, step 0: walks after its target. It starts running (step 1, with a random sub-step from D_0023B2D0) as
   soon as func_006C21E0 gives a speed; it stops (func_006C4410) once its interest in the target drops under 0xFA,
   attacks a target within 170 and goes home (action 1, step 4) when Thanatos_ShouldLeaveForTarget says so. It heads
   straight for the
   target, or by the route map while something blocks the way, taking a new route point within 100 and every 600
   frames. Sub-steps 2 and 3 turn it half round when the target starts out of view.
   File 1 only. */
void Thanatos_ChaseWalkStep(Thing *t) {
    HomeView *g = (HomeView *)t;
    f32 speed;

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->unkD68 = 0;
        if (Thing_IsInView(t, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_00707EA6[0] != (u16)t->layers[0].motion) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        speed = (f32)func_006C21E0(t);
        if (speed) {
            t->act[1] = 1;
            or_primary_animation_track_flags_82(t);
            func_006C4300(t, 4, 0, speed, 10.0f);
            t->act[3] = D_0023B2D0[random_number(1) & 7];
            t->parts[33] = 0;
            return;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->interest[0][t->targetIndex] < 0xFA) {
            func_006C4410(t);
            return;
        }
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, D_0023BFF4, 0x4718, 0, 170.0f)) {
            Thanatos_PickAttack(t);
            return;
        }
        if (Thanatos_ShouldLeaveForTarget(t)) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
        }
        return;
    }
    if (Thanatos_IsPathToTargetBlocked(t, D_0023BFF4->kind)) {
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0 || FIELD(t, s16, VER(0xD54, 0xD54)) >= 0x1E) {
                D_0023BFE4 = 0.0f;
            } else {
                D_0023BFEC = g->goal.x - t->pos[0];
                D_0023BFE8 = g->goal.z - t->pos[2];
                D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
            }
        } else {
            D_0023BFE4 = 0.0f;
        }
        if (D_0023BFE4 <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = resolve_actor_route_goal(t, t->targetIndex, &g->goal.x, D_0023BFF4->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        t->unkD68 = 1;
    } else {
        t->unkD68 = 0;
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        if (Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8) <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = resolve_actor_route_goal(t, t->targetIndex, &g->goal.x, D_0023BFF4->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        g->goal.x = D_0023BFF4->pos[0];
        g->goal.z = D_0023BFF4->pos[2];
    }
    if (t->targetHidden != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed2, 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
}
#endif

/* Its jump: the fall speed (0xD58) and what the speed gains a frame (0xCC), and its height above the floor (0x4EC). */
typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[0x4EC - 0xD8];
    f32 lift;               /* 0x4EC */
    u8 pad4F0[VER(0xD58, 0xD74) - VER(0x4F0, 0x4F0)];
    f32 vel[3];             /* 0xD58 */
} JumpView;

s32 filter_kind_by_distance(Thing *t, s32 kind);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
extern f32 D_00239D54;

#ifdef VERSION_F1
/* Action 6, step 1: runs after its target. It switches to any other player in reach (sub-step 5), goes home
   (action 1, step 4) when Thanatos_ShouldLeaveForTarget says so, and stops to swipe (sub-step 2, then action 1) or
   leaps (sub-step 5)
   as filter_kind_by_distance allows its planned attack. Sub-step 5 leaps on frame 14, 30 or 44 of the run with
   sound 0x33; sub-step 6 rises while the leap is under way and ends it (func_006C4410) on the motion's event. It
   steers like the walk step, by the route map while something blocks the way.
   File 1 only. */
void Thanatos_ChaseRunStep(Thing *t) {
    HomeView *g = (HomeView *)t;
    JumpView *v = (JumpView *)t;
    f32 dist;

    switch (t->act[2]) {
    case 0xFF:
        t->act[3] = D_0023B2D0[random_number(1) & 7];
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->unkD68 = 0;
        if (Thing_IsInView(t, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 3;
            t->parts[33] |= 1;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_00707EA6[3] != (u16)t->layers[0].motion) {
            or_primary_animation_track_flags_82(t);
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
        }
        t->parts[33] = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (t->targetIndex != gSharedLoopCounter
                && gate_related_actor_admission_by_room_owner_authority_candidate(t, &gPlayers[gSharedLoopCounter],
                       0x4718, 0, 170.0f)) {
                D_0023BFF4 = (Thing *)&gPlayers[gSharedLoopCounter];
                t->target = D_0023BFF4;
                t->targetIndex = gSharedLoopCounter;
                t->act[2] = 5;
                return;
            }
        }
        if (Thanatos_ShouldLeaveForTarget(t)) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        switch ((u8)filter_kind_by_distance(t, t->act[3])) {
        case 1:
        case 2:
            t->act[2] = 2;
            func_006C4300(t, 5, 0, 0.0f, 5.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            t->parts[33] |= 1;
            return;
        case 3:
            t->act[2] = 5;
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        return;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            t->parts[33] = 0;
        }
        return;
    case 5: {
        u16 f;

        tick_actor_animation_tracks_candidate(t, 1.0f);
        f = (u16)(u32)t->layers[0].frame & 0x7FFE;
        if (f == 0xE || f == 0x1E || f == 0x2C) {
            t->act[2]++;
            t->parts[33] |= 1;
            v->vel[2] = 6.0f;
            v->accel[2] = D_00239D54;
            request_spatial_actor_sound_bank12(t, 0x33, 0);
            func_006C4300(t, 6, 0, 16.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        break;
    }
    case 6:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (((MotionTrack *)&t->layers[0])->event & 0x40) {
            func_006C4410(t);
            return;
        }
        if (t->layers[0].frame >= 36.0f) {
            if (v->vel[2] > 0.0f) {
                v->lift += v->vel[2];
                v->vel[2] += v->accel[2];
            }
        }
        return;
    }
    if (Thanatos_IsPathToTargetBlocked(t, D_0023BFF4->kind)) {
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0 || FIELD(t, s16, VER(0xD54, 0xD54)) >= 0x1E) {
                dist = 0.0f;
            } else {
                D_0023BFEC = g->goal.x - t->pos[0];
                D_0023BFE8 = g->goal.z - t->pos[2];
                dist = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
            }
        } else {
            dist = 0.0f;
        }
        if (dist <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = resolve_actor_route_goal(t, t->targetIndex, &g->goal.x, D_0023BFF4->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        t->unkD68 = 1;
    } else {
        t->unkD68 = 0;
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        if (Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8) <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = resolve_actor_route_goal(t, t->targetIndex, &g->goal.x, D_0023BFF4->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        g->goal.x = D_0023BFF4->pos[0];
        g->goal.z = D_0023BFF4->pos[2];
    }
    if (t->targetHidden != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed2, 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed, 0x6AA4, 1);
    }
}

/* Starts action 7 (sub-step 0xFF) at the place and heading it has saved (0xD14, 0xD4C). In rooms 0x50 and 0x56 a table
   picks step 0 or 1; elsewhere it is step 0.
   File 1 only. */
void func_006C0840(Thing *t) {
    t->act[0] = 7;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    switch (t->scenario) {
    case 0x50:
        if (D_0023B2EE[FIELD(t, u8, VER(0xD6C, 0xD88))] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_0023B310[FIELD(t, u8, VER(0xD6C, 0xD88))] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = FIELD(t, Vec3, VER(0xD14, 0xD14));
    t->rot[1] = FIELD(t, s16, VER(0xD4C, 0xD4C));
}

/* Whether its route point (unkC44) is the place saved at 0xD14.
   File 1 only. */
u8 Thanatos_IsRouteSetToSavedPlace(Thing *t) {
    if (FIELD(t, f32, VER(0xD14, 0xD14)) != ((f32 *)t->unkC44)[0]) {
        return 0;
    }
    if (FIELD(t, f32, VER(0xD18, 0xD18)) != ((f32 *)t->unkC44)[1]) {
        return 0;
    }
    return FIELD(t, f32, VER(0xD1C, 0xD1C)) == ((f32 *)t->unkC44)[2];
}

/* Whether its route point (unkC44) is where to stand for the door it is heading for (0xABC).
   File 1 only. */
u8 Thanatos_IsRouteSetToDoor(Thing *t) {
    if (t->standPos[0] != ((f32 *)t->unkC44)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xAC0) != ((f32 *)t->unkC44)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xAC4) == ((f32 *)t->unkC44)[2];
}

/* Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step.
   File 1 only. */
void Thanatos_Wait(Thing *t) {
    if (Thing_PickTarget(t, 0xFA) != 0) {
        Thanatos_PickSpottedAction(t);
        return;
    }
    t->parts[33] |= 1;
    D_00707AF8[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* Where to stand for a door, and the rest of the block. */
typedef struct {
    u8 pad0[0xABC];
    f32 unkABC[3]; /* 0xABC */
    f32 unkAC8[2]; /* 0xAC8 */
    f32 unkAD0[2]; /* 0xAD0 */
} V6C0BE0;

s32 Enemy_IsRunByThisMachine(Thing *t);
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos);
s8 Enemy_FindNextRouteDoorPose(Thing *t, f32 *edge, f32 *frame, f32 *pos);

#ifdef VERSION_F1
/* Compares where it stands with the door it is heading for, by Thanatos_GetRoomFloorBand's number for a place in the room. 0 when
   it is not ours to run, is in room 0x56, knows a player (over 250) or has no door to go to; 1 for the same number (and
   in any room but 0x50), 2 when the door's is higher, 3 when it is lower.
   File 1 only. */
s32 func_006C0BE0(Thing *t) {
    V6C0BE0 *v = (V6C0BE0 *)t;
    s16 i;
    s8 mine;
    s8 theirs;
    s32 result;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    if (t->scenario == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 0xFA) {
            return 0;
        }
    }
    if (Enemy_FindNextRouteDoorPose(t, v->unkAD0, v->unkAC8, v->unkABC) == 0) {
        return 0;
    }
    switch (t->scenario) {
    case 0x50:
    case 0x56:
        mine = Thanatos_GetRoomFloorBand(t->scenario, t->pos);
        theirs = Thanatos_GetRoomFloorBand(t->scenario, v->unkABC);
        if (mine == -1 || theirs == -1) {
            return 0;
        }
        if (mine == theirs) {
            return 1;
        }
        if (mine < theirs) {
            return 2;
        }
        if (mine > theirs) {
            return 3;
        }
        return 0;
    default:
        result = 1;
    }
    return result;
}
#endif

#ifdef VERSION_F1
/* Action 7: runs the function of its current step, or picks another action when it has no target.
   File 1 only. */
void func_006C23B0(Thing *t) {
    Thing *target = t->target;

    D_0023BFF4 = target;
    if (target == NULL) {
        func_006C4410(t);
        return;
    }
    D_0023B290[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* Its jump: how far it moves each frame (0xD58). */
typedef struct {
    u8 pad0[VER(0xD58, 0xD74)];
    f32 jump[3];        /* 0xD58 */
} ThanatosJumpView;
#define JUMP(t) (((ThanatosJumpView *)(t))->jump)
/* match: the moves read the jump through a raw offset from 0xD54, the step before it. */
#define JUMP_RAW(t) ((f32 *)((u8 *)(t) + VER(0xD54, 0xD70)))

extern s16 D_00707EE8[];
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void *Effect_SpawnWithCounter(s32 id, void *m, f32 *ofs, s32 counter);

/* The kind of jump byte at 0xD6C (0x16 jumps lower). */
#define JUMPKIND(t) (*((u8 *)(t) + VER(0xD6C, 0xD88)))

/* The higher jump step (act[2] 0xFF, 0 to 5), as Thanatos_JumpInRoomStep: starts motion 0xE and in room 0x50 or
   0x56 leaps forward (15 or 7 units a frame, 55 up, or 45 when byte 0xD6C is 0x16, slowed by 3 a frame), then drops
   to its floor without playing on, plays motion 0xF and puts effect 0x81 on its matrix. Nothing in the game points
   at it.
   File 2 jumps in room 4 as in room 0x50.
   Both games. */
void Thanatos_HighJumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            func_006C4300(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
#ifdef VERSION_F2
        case 4: /* File 2's room 4 jumps as room 0x50 does */
#endif
        case 0x50:
            in.z = 15.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            if (JUMPKIND(t) == 0x16) {
                *(Vec3 *)JUMP(t) = out;
                JUMP(t)[1] = 45.0f;
                t->accel[0] = -0.0f;
                t->accel[1] = -3.0f;
                t->accel[2] = -0.0f;
            } else {
                *(Vec3 *)JUMP(t) = out;
                JUMP(t)[1] = 55.0f;
                t->accel[0] = -0.0f;
                t->accel[1] = -3.0f;
                t->accel[2] = -0.0f;
            }
            break;
        case 0x56:
            in.z = 7.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 55.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            func_006C4300(t, 0xF, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 4:
        t->act[2]++;
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_006C4410(t);
        }
        break;
    }
}

/* A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 units a
   frame, 24 or 20 up, slowed by 4 or 3 a frame) until it lands on its floor, plays motion 0xF and puts effect 0x81
   on its matrix, then hands over to func_006C4410 when the motion says so. Nothing in the game points at it.
   File 2 jumps in room 4 as in room 0x50.
   Both games. */
void Thanatos_JumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            func_006C4300(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
#ifdef VERSION_F2
        case 4: /* File 2's room 4 jumps as room 0x50 does */
#endif
        case 0x50:
            in.z = 15.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 24.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -4.0f;
            t->accel[2] = -0.0f;
            break;
        case 0x56:
            in.z = 8.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 20.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            func_006C4300(t, 0xF, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 4:
        t->act[2]++;
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_006C4410(t);
        }
        break;
    }
}

#ifdef VERSION_F1
/* Which of the four players it would notice within 500 behind it (turned half round for the test), or -1.
   File 1 only. */
s8 Thanatos_FindPlayerBehind(Thing *t) {
    DrawObjFull *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return gSharedLoopCounter;
        }
        p++;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}

/* When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than
   200 away. Returns 1 when it is less than 500 away.
   File 1 only. */
s32 test_actor_6f18a0_cached_target_range(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (test_actor_6f18a0_target_class_is_one(t) != 0) {
        Vec3_Sub((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}
#endif
