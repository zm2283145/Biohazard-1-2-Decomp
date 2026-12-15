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

extern s32 D_0023BED8;
extern SpeedRow D_006F4DC0[];
s16 S16_ClampAbs(s16 v, s16 lim);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
s32 func_00346C50(const f32 *a, const f32 *b);
void func_0062A8A0(Thing *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
extern EnemySet D_0071A030[];
extern u8 D_0048BF7D[];
extern u8 D_0023BF7C;
s32 get_first_room_owner(u16 slot);
s32 Thing_PickTarget(Thing *t, s32 range);
u16 random_number(s32 n);
void func_006290E0(Thing *t, s32 act, s32 step);

/* Starts motion 8 and turns the actor towards its route's goal (its target where the room has no route nodes) while its
   wait runs; picks its next response when the wait ends or the target is within unkBBC. Steps 0xA and 0xB play motion
   6 first. */
void chase_target_using_motion8_route_goal(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        if (D_0023BED8 > 0) {
            if (o->unkBE8[0] != 1 || o->unkBE8[1] != 6) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (o->unkBD4 < FIELD(o, f32, 0xBBC)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (D_0023BED8 > 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, (f32 *)o->unkC44) - o->rot[1], o->unkBDA);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->unkBD8, o->unkBDA);
            }
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[o->unkBA1].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* As chase_target_using_motion8_route_goal, with motion 9 and its turn and animation speeds. */
void chase_target_using_motion9_route_goal(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        if (D_0023BED8 > 0) {
            if (o->unkBE8[0] != 1 || o->unkBE8[1] != 7) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (o->unkBD4 < FIELD(o, f32, 0xBBC)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (D_0023BED8 > 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, (f32 *)o->unkC44) - o->rot[1], o->unkBDC);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->unkBD8, o->unkBDC);
            }
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[o->unkBA1].col1);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

/* Starts motion 8, turns the actor away from its target while its wait runs, then picks its next response. */
void retreat_with_motion8_opposite_target(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->unkBD8 + 0x8000, o->unkBDA);
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[o->unkBA1].col0);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Starts motion 9, turns the actor away from its target while its wait runs, then picks its next response. */
void retreat_with_motion9_opposite_target(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->unkBD8 + 0x8000, o->unkBDC);
            func_0062A8A0(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[o->unkBA1].col1);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Keeps an enemy with byte 0xC37 set hidden, outside action 1, step 0xD; in our own room it tries every 10 seconds,
   with one chance in two, to go to step 0xE. */
void hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(Thing *t) {
    s16 n;

    if (t->unkC37 != 0) {
        if (!(t->act[0] == 1 && t->act[1] == 0xD)) {
            t->visible = 0;
            t->unk32 = 0xFF;
            if (D_0048BF7D[0] == get_first_room_owner(t->scenario)) {
                n = t->unk12 - 1;
                t->unk12 = n;
                if (n < 0) {
                    if ((random_number(1) & 1) && (u8)t->unkC36 == 0) {
                        func_006290E0(t, 1, 0xE);
                    } else {
                        t->unk12 = 600 / D_0023BF7C;
                    }
                }
            }
        }
    }
}

/* Looks for a target for an enemy in our own room whose set is triggered; returns 1 when it has one. */
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t) {
    u8 mine = D_0048BF7D[0];
    s32 r = 0;

    if (mine != get_first_room_owner(t->scenario)) {
        return 0;
    }
    if (D_0071A030[t->set].unk2E == 0) {
        return 0;
    }
    if (Thing_PickTarget(t, 0xFA) != 0) {
        r = 1;
    }
    return r;
}
