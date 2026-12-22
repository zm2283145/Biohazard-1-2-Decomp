/* FILE 1 ONLY | game > enemies > scissortail > scissortail_5_f1.c */
/* Scissortail (type 36). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"

/* An enemy's animation speeds by its unkBA1 (a row). */
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;

extern s32 gNavNodeCount;
extern SpeedRow gEnemySpeeds[];
s16 S16_ClampAbs(s16 v, s16 lim);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
s32 func_00346C50(const f32 *a, const f32 *b);
void Scissortail_TurnFromWallAhead(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
extern EnemySet gEnemySets[];
extern u8 gGamePlayerNo[];
extern u8 gFrameStep;
s32 get_first_room_owner(u16 slot);
s32 Thing_PickTarget(Thing *t, s32 range);
u16 random_number(s32 n);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);

/* Starts motion 8 and turns the actor towards its route's goal (its target where the room has no route nodes) while its
   wait runs; picks its next response when the wait ends or the target is within unkBBC. Steps 0xA and 0xB play motion
   6 first.
   File 1 only. */
void chase_target_using_motion8_route_goal(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        if (gNavNodeCount > 0) {
            if (o->prevAct[0] != 1 || o->prevAct[1] != 6) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (o->targetDist < FIELD(o, f32, VER(0xBBC, 0xBBC))) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, (f32 *)o->unkC44) - o->rot[1], o->turnSpeed);
                Enemy_UpdateChaseGoal(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->turnSpeed);
            }
            Scissortail_TurnFromWallAhead(o);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* As chase_target_using_motion8_route_goal, with motion 9 and its turn and animation speeds.
   File 1 only. */
void chase_target_using_motion9_route_goal(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        if (gNavNodeCount > 0) {
            if (o->prevAct[0] != 1 || o->prevAct[1] != 7) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (o->targetDist < FIELD(o, f32, VER(0xBBC, 0xBBC))) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, (f32 *)o->unkC44) - o->rot[1], o->turnSpeed2);
                Enemy_UpdateChaseGoal(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->turnSpeed2);
            }
            Scissortail_TurnFromWallAhead(o);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col1);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* Starts motion 8, turns the actor away from its target while its wait runs, then picks its next response.
   File 1 only. */
void retreat_with_motion8_opposite_target(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle + 0x8000, o->turnSpeed);
            Scissortail_TurnFromWallAhead(o);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col0);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Starts motion 9, turns the actor away from its target while its wait runs, then picks its next response.
   File 1 only. */
void retreat_with_motion9_opposite_target(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle + 0x8000, o->turnSpeed2);
            Scissortail_TurnFromWallAhead(o);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col1);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Keeps an enemy with byte 0xC37 set hidden, outside action 1, step 0xD; in our own room it tries every 10 seconds,
   with one chance in two, to go to step 0xE.
   File 1 only. */
void hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(Thing *t) {
    s16 n;

    if (t->unkC37 != 0) {
        if (!(t->act[0] == 1 && t->act[1] == 0xD)) {
            t->visible = 0;
            t->noHitTimer = 0xFF;
            if (gGamePlayerNo[0] == get_first_room_owner(t->scenario)) {
                n = t->timer3 - 1;
                t->timer3 = n;
                if (n < 0) {
                    if ((random_number(1) & 1) && (u8)t->tellOthers == 0) {
                        Scissortail_SetAction(t, 1, 0xE);
                    } else {
                        t->timer3 = 600 / gFrameStep;
                    }
                }
            }
        }
    }
}

/* Looks for a target for an enemy in our own room whose set is triggered; returns 1 when it has one.
   File 1 only. */
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t) {
    u8 mine = gGamePlayerNo[0];
    s32 r = 0;

    if (mine != get_first_room_owner(t->scenario)) {
        return 0;
    }
    if (gEnemySets[t->set].released == 0) {
        return 0;
    }
    if (Thing_PickTarget(t, 0xFA) != 0) {
        r = 1;
    }
    return r;
}
