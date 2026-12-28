/* BOTH GAMES | game > enemies > scissortail > scissortail.c */
/* Scissortail (type 36). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "vu0.h"

extern u8 gFrameStep;
extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[];
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void flinch_when_wounded(Thing *t);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
    f32 blend);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 Thing_PickTarget(); /* match: no prototype, as tick_spin_in_place leaves the range out */
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);

/* The members of an actor that object.h does not name yet: its alignment mode and alignment quaternion. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[VER(0xBA3, 0xBBB) - 0x44];
    u8 alignMode;
    u8 padBA4[VER(0xD00, 0xD18) - VER(0xBA4, 0xBBC)];
    f32 alignQuat[4];
} HeadingView;

void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
s32 func_00346C50(f32 *a, f32 *b);

Vec3 D_006DE7E0 = { 0.0f, 1.0f, 0.0f };

#ifdef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;
#else
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifdef VERSION_F2
CategoryMot8F2 D_0071F930[48] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0 }, 107, 107 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0 }, 350, 350 },
    { 2, { 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0 }, 352, 352 },
    { 2, { 0, 0, 0 }, 353, 353 },
    { 2, { 0, 0, 0 }, 354, 354 },
    { 2, { 0, 0, 0 }, 355, 355 },
    { 2, { 0, 0, 0 }, 356, 356 },
    { 2, { 0, 0, 0 }, 357, 357 },
    { 2, { 0, 0, 0 }, 358, 358 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0 }, 108, 108 },
    { 2, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 355, 355 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 203, 203 },
};
#else
CategoryMot12F1 D_006DE9B0[48] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 107, 107 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 350, 350 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 352, 352 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 353, 353 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 354, 354 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 355, 355 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 356, 356 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 357, 357 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 358, 358 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 108, 108 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 355, 355 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 203, 203 },
};
#endif

/* Idles with the motion kept in act[3] for a number of loops, unless a target comes within 250.
   File 1 only. */
void tick_motion_variant_loop(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkC37 == 0) {
            t->visible = 1;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3]);
        activate_actor_animation_track_banks(t);
        if (t->act[3] != 0) {
            t->timer1 = 1;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        } else {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            }
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Turns at a fixed rate to the side act[3] gives until the timer ends or a target comes within 250.
   File 1 only. */
void tick_timed_turn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = gFrameStep * 0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x11);
        } else {
            t->unk9A = gFrameStep * -0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x10);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        } else {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                t->rot[1] += t->unk9A;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Holds the motion kept in act[3] and reacts again when the timer ends or the target is more than a quarter turn
   off.
   Both games. */
void tick_motion_hold_reselect(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3]);
        activate_actor_animation_track_banks(t);
        if (t->act[3] != 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else {
            if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Turns on the spot (motion 0x10 or 0x11 by the side) until it nearly faces its target or the timer ends, then the
   step kept in act[3].
   Both games. */
void tick_motion_turn_10(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->targetAngle < 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x10);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x11);
        }
        activate_actor_animation_track_banks(t);
        t->unk9A = gFrameStep * 0xB6;
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            Scissortail_SetAction(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Lies down with motion 0x2F, its 600 frame timer set, then goes to action 1 step 2; from sub-step 2 it plays motion
   6 and starts over.
   File 1 only. */
void tick_motion_2f(Thing *t) {
    t->noHitTimer = 0xFF;
    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC37 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2F);
        t->timer3 = 600 / gFrameStep;
        Enemy_ForgetTargets(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Scissortail_SetAction(t, 1, 2);
        }
        break;
    case 2:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 6);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Comes up from 150 below its floor height with full health and motion 0x2E, then picks the base state.
   File 1 only. */
void tick_motion_2e(Thing *t) {
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC37 = 0;
        t->visible = 1;
        t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40)) - 150.0f;
        t->hp = t->maxHp;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2E);
        t->timer3 = 600 / gFrameStep;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        }
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Falls with motion 0x25 (turned by 0xE39 after motions 0x23 and 0x24), then goes to action 4, step 2 when dead and
   step 1 otherwise.
   File 1 only. */
void tick_motion_25(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x23 || t->motion == 0x24) {
            t->rot[1] += 0xE39;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x25);
        activate_actor_animation_track_banks(t);
        if (t->timer1 < 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            if (t->hp <= 0) {
                Scissortail_SetAction(t, 4, 2);
            } else {
                Scissortail_SetAction(t, 4, 1);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Scissortail_SetAction(t, 4, 2);
        }
        break;
    }
}

/* Gets up with motion 0x28, its health restored if it had run out, then flinches or falls again.
   File 1 only. */
void tick_motion_28(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x28);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                Scissortail_SetAction(t, 4, 0);
            } else {
                flinch_when_wounded(t);
            }
        }
        break;
    }
}

/* Falls dead with motion 0x26, then goes on to step 4 or 3 of action 4 by its enemy set.
   File 1 only. */
void tick_motion_26(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x26);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (gEnemySets[t->set].unk43[1] == 1) {
                Scissortail_SetAction(t, 4, 4);
            } else {
                Scissortail_SetAction(t, 4, 3);
            }
        }
        break;
    }
}

/* Lies down with motion 0x27 until the timer ends; with a timer below 0 it lies dead until its gEnemySetTimer entry is
   0xFF. Both lead to action 4 step 1.
   File 1 only. */
void tick_motion_27(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x27);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            Scissortail_SetAction(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            Scissortail_SetAction(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x27);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Waits hidden until it gets a target, then appears with motion 0x2A, tells the others and starts action 1 step
   0x10.
   File 1 only. */
void tick_motion_2a(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t)) {
            t->act[2]++;
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2A);
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Scissortail_SetAction(t, 1, 0x10);
        }
        break;
    }
}

/* Holds motion 0x2B until it gets a target, then gets up with motion 0x1A from frame 156 and reacts to a target or
   picks the base state.
   File 1 only. */
void tick_motion_2b(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2B);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t)) {
            t->act[2]++;
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 2:
        t->act[2]++;
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        FIELD(t, f32, VER(0xC40, 0xC5C)) = 156.0f;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x1A);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        break;
    }
}

/* As tick_motion_2a, from 150 below its floor height with motion 0x2D; then it reacts to a target within 250 or
   picks the base state.
   File 1 only. */
void tick_motion_2d(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t)) {
            t->act[2]++;
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40)) - 150.0f;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2D);
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        break;
    }
}

/* Waits hidden until it gets a target, then holds motion 8 for 300 frames and reacts to a target within 250 or picks
   the base state.
   File 1 only. */
void tick_motion_08(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t)) {
            t->act[2]++;
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks(t);
        t->timer1 = 300 / gFrameStep;
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 2:
        if (--t->timer1 < 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts the motion that fits the current action: 0x27 in action 4, 0x29, 0x2B or 0 in action 5, otherwise the one
   kept in act[3].
   File 1 only. */
void select_terminal_motion(Thing *t) {
    if (t->act[0] == 4) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x27, 0.0f, 0.0f);
    } else if (t->act[0] == 5) {
        switch (t->act[1]) {
        case 0:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x29, 0.0f, 0.0f);
            break;
        case 2:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x2B, 0.0f, 0.0f);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
            break;
        }
    } else {
        /* match: the original sign-extends the byte before the call. */
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

/* Returns the heading from the actor to a point: in the world in alignment mode 0, or in the frame turned by the
   actor's alignment in mode 1.
   Both games. */
s16 heading_to_target_aligned(HeadingView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 up = D_006DE7E0;
    f32 m[16];
    f32 q[4];
    s16 r;

    switch (v->alignMode) {
    case 0:
        r = func_00346C50(v->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->alignQuat, &up.x, q);
        flQuatCnv(q, m);
        PointToPoint(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
