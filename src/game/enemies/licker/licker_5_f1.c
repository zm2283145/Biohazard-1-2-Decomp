/* FILE 1 ONLY | game > enemies > licker > licker_5_f1.c */
/* GAME.BIN: more action states: the players' played and held motions (actions 0x25, 0x30, 0x31, 0x34, 0xA0) and the
   interrupts on control loss, and the enemies' motion steps, chases, retreats and hidden waits. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"

/* An enemy's animation speeds by its unkBA1 (a row). */
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;
extern u8 gEnemySetTimer[];
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];
s16 S16_ClampAbs(s16 v, s16 lim);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
void Licker_ChooseNextAction(Thing *t);
s32 func_00346C50(const f32 *a, const f32 *b);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

/* Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends.
   File 1 only. */
void tick_actor_61c3e0_primary_four_motion2a(Thing *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2A, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Licker_ChooseNextAction(o);
        }
        break;
    }
}

/* Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends.
   File 1 only. */
void tick_actor_61c3e0_primary_four_motion2e(Thing *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2E, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Licker_ChooseNextAction(o);
        }
        break;
    }
}

/* Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends.
   File 1 only. */
void tick_actor_61c3e0_primary_four_motion2b(Thing *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2B, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (gEnemySets[o->set].unk43[1] == 1) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 8);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 3);
            }
        }
        break;
    }
}

/* Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends.
   File 1 only. */
void tick_actor_61c3e0_primary_four_motion2f(Thing *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x2F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (gEnemySets[o->set].unk43[1] == 1) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 8);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 7);
            }
        }
        break;
    }
}

/* Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next
   action.
   File 1 only. */
void tick_actor_61c3e0_primary_one_secondary(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
        activate_actor_animation_track_banks(o);
        if (o->prevAct[0] != 1 || o->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(o, 0);
        } else {
            Enemy_UpdateChaseGoal(o, 1);
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Licker_ChooseNextAction(o);
        } else if (o->targetDist < 130.0f) {
            Licker_ChooseNextAction(o);
        } else {
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(o) == 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, (f32 *)o->unkC44) - o->rot[1], o->turnSpeed);
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col0);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}

/* Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next
   action.
   File 1 only. */
void tick_actor_61c3e0_primary_one_motion7(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 7, 0.0f);
        activate_actor_animation_track_banks(o);
        if (o->prevAct[0] != 1 || o->prevAct[1] != 6) {
            Enemy_UpdateChaseGoal(o, 0);
        } else {
            Enemy_UpdateChaseGoal(o, 1);
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Licker_ChooseNextAction(o);
        } else if (o->targetDist < 130.0f) {
            Licker_ChooseNextAction(o);
        } else {
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(o) == 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, (f32 *)o->unkC44) - o->rot[1], o->turnSpeed2);
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col1);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
