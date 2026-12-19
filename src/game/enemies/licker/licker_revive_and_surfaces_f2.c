/* FILE 2 ONLY | game > enemies > licker > licker_revive_and_surfaces_f2.c */
/* Licker (type 0), File 2: getting up with its health back (Licker_ReviveStep, Licker_ReviveOtherSideStep), starting
   an action,
   looking for a surface to hold on to and building its tilt each frame. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"

/* The licker's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the normal of the surface it holds on to */
    u8 padD0C[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to that surface */
} Licker;

extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
extern EnemySet gEnemySets[];

s32 func_00346C50(const f32 *a, const f32 *b);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion,
                                                                                     f32 start);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

extern f32 D_0071D960[12];
extern f32 D_0071D990[12];
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void Licker_ChooseNextAction(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Licker_SetStepTimersF2(Thing *t);
void Licker_BuildMatrixAndMove(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Action 4, step 1. Gets up (motion 0x2A), refilling its health when it had none left, clears its knock-down and
   its enemy set's dead mark, then picks the next action.
   File 2 only. */
void Licker_ReviveStep(Thing *t) {
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x2A, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 4, step 5. Gets up (motion 0x2E), refilling its health when it had none left, clears its knock-down and
   its enemy set's dead mark, then picks the next action.
   File 2 only. */
void Licker_ReviveOtherSideStep(Thing *t) {
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x2E, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    }
}

/* Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells
   the others.
   File 2 only. */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, u8 act, u8 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Licker_SetStepTimersF2(t);
    t->tellOthers = 7;
}

/* Looks for a surface to hold on to: casts four short lines out from the licker (by the table), keeps the nearest
   wall, floor or ceiling hit, and returns how far it must turn to face it.
   File 2 only. */
#ifdef NON_MATCHING /* 147 instructions, not 157: the original clears an unused vector and copies tables by 16 bytes */
s32 Licker_ProbeSurfaces(Thing *t, f32 *outNormal, f32 *outPoint) {
    f32 starts[4][3];
    f32 ends[4][3];
    f32 hits[4][3];
    f32 normal[3];
    f32 bestNormal[3];
    f32 best = 10000.0f;
    s32 kind;
    s8 i;
    s8 bestIndex = -1;

    for (i = 0; i < 12; i++) {
        ((f32 *)starts)[i] = D_0071D960[i];
        ((f32 *)ends)[i] = D_0071D990[i];
    }
    for (i = 0; i < 4; i++) {
        f32 distance;

        func_003404F0(starts[i], starts[i], t->pos);
        func_003404F0(ends[i], ends[i], t->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                ends[i], starts[i], hits[i], normal, -1, 0, &kind) == 0) {
            continue;
        }
        if ((kind & 1) && (kind & 0x100000)) {
            distance = flvecCalcDistance(t->pos, hits[i]);
            if (distance < best) {
                best = distance;
                bestIndex = i;
                bestNormal[0] = normal[0];
                bestNormal[1] = normal[1];
                bestNormal[2] = normal[2];
            }
        }
    }
    if (bestIndex < 0) {
        return 0;
    }
    {
        s16 yaw = func_00346C50(t->pos, hits[bestIndex]) - t->rot[1];

        if (outNormal != NULL) {
            outNormal[0] = bestNormal[0];
            outNormal[1] = bestNormal[1];
            outNormal[2] = bestNormal[2];
        }
        if (outPoint != NULL) {
            outPoint[0] = hits[bestIndex][0];
            outPoint[1] = hits[bestIndex][1];
            outPoint[2] = hits[bestIndex][2];
        }
        return yaw;
    }
}
#endif

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   12) its matrix takes its new place first.
   File 2 only. */
void Licker_ApplyTiltAndMove(Thing *t) {
    Licker *licker = (Licker *)t;

    if (t->act[0] == 1 && t->act[1] == 12) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(licker->tilt, licker->normal, t->posture);
    Licker_BuildMatrixAndMove(t);
}
