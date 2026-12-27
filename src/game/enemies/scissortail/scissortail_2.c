/* BOTH GAMES | game > enemies > scissortail > scissortail_2.c */
/* Scissortail (type 36). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "task.h"
#include "enemy.h"
#include "camera.h"

extern void (*D_006DE5E0[])(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
s32 Thing_PickTarget(Thing *t, s32 a);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Scissortail_CheckRoom12Gate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
extern f32 gEnemySpeedsColumn2[][3];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern void (*jtbl_006DE630[])(Thing *t);
extern void (*jtbl_006DE640[])(Thing *t);
extern void (*jtbl_006DE660[])(Thing *t);
extern void (*jtbl_006DE680[])(Thing *t);
void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

void Enemy_ForgetTargets(Thing *t);

s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
s32 Scissortail_ClingToWall(Thing *t);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void *memset(void *p, s32 c, u32 n);
extern u8 gFrameStep;
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void select_variant_for_step(Thing *t);

/* The direction an actor leans on its support. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 lean[3];
} LeanView;

void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed);

#ifndef VERSION_F2
void Scissortail_DropInOnTarget();
void Scissortail_Flinch(Enemy *t);
void Scissortail_GoToProbePoint();
void Scissortail_KnockbackAndFall();
void Scissortail_LaunchOffWall();
void Scissortail_LeapAttack();
void Scissortail_LeapInAndLand();
void Scissortail_StepBackAndFall();
void Scissortail_StepSurfaceTurn();
void Scissortail_TurnAway();
void Scissortail_WalkRoute();
void chase_target_using_motion8_route_goal();
void chase_target_using_motion9_route_goal();
void fade_actor_out_with_sound();
void func_00627B10(Enemy *t);
void initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target();
void interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple();
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery();
void play_reaction_then_enter_action_4();
void relocate_actor_to_room_slot();
void retreat_with_motion8_opposite_target();
void retreat_with_motion9_opposite_target();
void run_actor_motion7(Enemy *t);
void tick_motion_08();
void tick_motion_08_short();
void tick_motion_25();
void tick_motion_26();
void tick_motion_27();
void tick_motion_28();
void tick_motion_2a();
void tick_motion_2b();
void tick_motion_2d();
void tick_motion_2e();
void tick_motion_2f();
void tick_motion_hold_reselect();
void tick_motion_turn_10();
void tick_motion_variant_loop();
void tick_timed_turn();
void tick_variant_motion_hold();
#endif
void Scissortail_GrabTarget();
void Scissortail_LeapDownAttack();
void play_target_motion_then_respond(Enemy *t);
#ifdef VERSION_F2
void func_0062B8A0();
#endif

#ifdef VERSION_F2
/* Attacks. */
void (*jtbl_006DE630[4])(Enemy *t) = {
    (void (*)(Enemy *t))play_target_motion_then_respond, (void (*)(Enemy *t))func_0062B8A0,
    (void (*)(Enemy *t))Scissortail_LeapDownAttack, (void (*)(Enemy *t))Scissortail_GrabTarget,
};
#else
/* Movement. */
void (*D_006DE5E0[20])(Enemy *t) = {
    (void (*)(Enemy *t))tick_motion_variant_loop, (void (*)(Enemy *t))run_actor_motion7,
    (void (*)(Enemy *t))Scissortail_WalkRoute, (void (*)(Enemy *t))tick_timed_turn,
    (void (*)(Enemy *t))tick_motion_hold_reselect, (void (*)(Enemy *t))tick_variant_motion_hold,
    (void (*)(Enemy *t))chase_target_using_motion8_route_goal,
    (void (*)(Enemy *t))chase_target_using_motion9_route_goal, (void (*)(Enemy *t))tick_motion_turn_10,
    (void (*)(Enemy *t))Scissortail_TurnAway, (void (*)(Enemy *t))retreat_with_motion8_opposite_target,
    (void (*)(Enemy *t))retreat_with_motion9_opposite_target, (void (*)(Enemy *t))tick_motion_variant_loop,
    (void (*)(Enemy *t))tick_motion_2f, (void (*)(Enemy *t))tick_motion_2e,
    (void (*)(Enemy *t))Scissortail_StepSurfaceTurn,
    (void (*)(Enemy *t))initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target,
    (void (*)(Enemy *t))Scissortail_GoToProbePoint, (void (*)(Enemy *t))Scissortail_GoToProbePoint,
    (void (*)(Enemy *t))interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple,
};

/* Attacks. */
void (*jtbl_006DE630[4])(Enemy *t) = {
    (void (*)(Enemy *t))play_target_motion_then_respond, (void (*)(Enemy *t))Scissortail_LeapAttack,
    (void (*)(Enemy *t))Scissortail_LeapDownAttack, (void (*)(Enemy *t))Scissortail_GrabTarget,
};

/* After a hit. */
void (*jtbl_006DE640[6])(Enemy *t) = {
    (void (*)(Enemy *t))Scissortail_Flinch,
    (void (*)(Enemy *t))play_reaction_motion20_until_completion_then_select_health_dependent_recovery,
    (void (*)(Enemy *t))play_reaction_then_enter_action_4, (void (*)(Enemy *t))Scissortail_LaunchOffWall,
    (void (*)(Enemy *t))Scissortail_KnockbackAndFall, (void (*)(Enemy *t))Scissortail_StepBackAndFall,
};

/* Recovery. */
void (*jtbl_006DE660[5])(Enemy *t) = {
    (void (*)(Enemy *t))tick_motion_25, (void (*)(Enemy *t))tick_motion_28, (void (*)(Enemy *t))tick_motion_26,
    (void (*)(Enemy *t))tick_motion_27, (void (*)(Enemy *t))fade_actor_out_with_sound,
};

/* Returning to a surface. */
void (*jtbl_006DE680[9])(Enemy *t) = {
    (void (*)(Enemy *t))func_00627B10, (void (*)(Enemy *t))tick_motion_2a, (void (*)(Enemy *t))tick_motion_2b,
    (void (*)(Enemy *t))tick_motion_2d, (void (*)(Enemy *t))Scissortail_DropInOnTarget,
    (void (*)(Enemy *t))tick_motion_08, (void (*)(Enemy *t))relocate_actor_to_room_slot,
    (void (*)(Enemy *t))Scissortail_LeapInAndLand, (void (*)(Enemy *t))tick_motion_08_short,
};
#endif

/* Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame, and runs the
   handler for its current phase.
   File 1 only. */
void dispatch_actor_655d40_substates(Thing *t) {
    if (t->unkC37 == 0) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x19);
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Thing_PickTarget(t, 0xFA);
        }
        Scissortail_CheckRoom12Gate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DE5E0[t->act[1]](t);
}

/* Starts motion 7, then picks the actor's base state when the animation ends, or reacts to a target.
   File 1 only. */
void run_actor_motion7(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 7);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DE630.
   Both games. */
void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE630[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* While the actor has a target, plays attack motion 0x12 with its contact descriptor, then picks its response.
   File 1 only. */
void play_target_motion_then_respond(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->parts[33] &= 0xFE;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x12);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x17, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            }
            break;
        }
    }
}

/* Sets bit 0x10 of the actor's set record, on the first step shows it at full colour, then runs the reaction handler
   for its sub-action.
   File 1 only. */
void mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE640[t->act[1]](t);
}

/* Plays a reaction motion (0x1C + act[3]), then picks the next action by health.
   File 1 only. */
void Scissortail_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3] + 0x1C);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(t);
        }
        break;
    }
}

/* On the first step shows the actor at full colour and clears its alignment mode (0xBA3), then runs the recovery
   handler for its sub-action.
   File 1 only. */
void dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->posture = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE660[t->act[1]](t);
}

/* Sets the actor's 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action
   from jtbl_006DE680.
   File 1 only. */
void dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence(Thing *t) {
    t->moveFlags |= 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE680[t->act[1]](t);
}

/* Waits in motion 0x29 until the actor has a target and a surface ahead to attach to, then plays motion 0xA, tells the
   other consoles and moves to action 1, sub-action 2.
   File 1 only. */
void func_00627B10(Thing *t) {
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x29);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t) &&
            (s8)Scissortail_ClingToWall(t)) {
            t->act[2]++;
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 2:
        t->act[2]++;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xA);
        t->unkC2B = 0;
        D_0071A05A[t->set * 0x60] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            Scissortail_SetAction(t, 1, 2);
            t->act[2] = 1;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
            activate_actor_animation_track_banks(t);
            t->posture = 1;
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(
                (f32 *)((u8 *)t + ENM(0xD18)), (f32 *)((u8 *)t + ENM(0xD00)), (s8)t->posture);
            memset(t->rootMove, 0, 0xC);
        }
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
        break;
    }
}

/* Sets the timers an enemy starts its action and step with: actions 1 and 2 by step, action 4 steps 0 and 3 (-1 when
   dead) and action 5 step 6 by the difficulty; then picks the motion variant.
   File 1 only. */
void Scissortail_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 2:
        case 4:
        case 6:
        case 10:
        case 11:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
            break;
        case 9:
            t->timer1 = (random_number(1) % 0x1E + 0x1E) / gFrameStep;
            break;
        case 17:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 18:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 1 || t->act[1] == 2) {
            t->timer1 = (random_number(1) % 0x5A) / gFrameStep;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3) {
            if (t->hp > 0) {
                t->timer1 = Enemy_ScaleDifficultyWait(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    case 5:
        if (t->act[1] == 6) {
            t->timer1 = Enemy_ScaleDifficultyWait(
                t, t->unkC2A);
        }
        break;
    }
    select_variant_for_step(t);
}

/* Puts an actor on the surface under it: traces from its position along its support direction (100 units sideways, 1
   up or down) and, when the hit surface is solid, moves the actor to the hit plus its support direction and makes
   that its previous position too.
   Both games. */
void snap_actor_to_support(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    LeanView *v = (LeanView *)o;
    f32 end[3];

    end[0] = o->pos[0] - 100.0f * v->lean[0];
    end[1] = o->pos[1] - v->lean[1];
    end[2] = o->pos[2] - 100.0f * v->lean[2];
    if (Grid_ShortenSegment(
            o->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            func_003404F0(o->pos, hit, v->lean);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
    }
}

/* Starts action 1, step 0x13 without saving where it starts.
   File 1 only. */
void set_actor_primary_one_secondary13_and_clear_nested_phases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x13);
}

/* Plays the sounds of the 65dcb0 actor's primary motions as their listed frames pass.
   File 1 only. */
void request_actor_65dcb0_primary_motion_sound_crossing_schedules_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        Enemy_PlaySoundAtFrame(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xCE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xDA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xFC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0x10, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x48, t, 0x10, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x62, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, 8, 2, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0, t, 0xE, 0, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x163:
        Enemy_PlaySoundAtFrame(0x14, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xC, 0, speed);
        break;
    }
}
