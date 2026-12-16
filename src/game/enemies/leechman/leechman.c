/* BOTH GAMES | game > enemies > leechman > leechman.c */
/* Leechman (type 27). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "leechman.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "effect.h"
#include "relation.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"

extern u8 D_0023BF7C;
u8 refresh_related_target_and_resource_choice_then_return_either_success_candidate(Thing *t);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(Thing *t);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void remove_type3200_and_route_operation_four_candidate(u8 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start,
                                                                              f32 blend);
extern void (*jtbl_006D6F90[])(Thing *t);
extern void (*jtbl_23A890)(Thing *t);

void func_006050D0(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
extern void (*jtbl_006D6F80[])(Thing *t);
extern void (*jtbl_006D6FB0[])(Thing *t);
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;
extern s8 D_006FC010[];
extern f32 *D_006FC040[];

/* The members of the phase counters' task and of the actor it belongs to that object.h does not name yet. */
typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;

/* Starts idle motion 1, then chooses the actor's next idle substate when the animation ends or a related target
   appears. */
void tick_idle_motion_one_then_choose_next(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 1, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(t)) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(t);
        }
        break;
    }
}

/* Counts its calls, waits in idle, and reselects the attack, approach or wait policy when the timer ends. */
void tick_idle_wait(Thing *t) {
    FIELD(t, s16, VER(0xD2E, 0xD46))++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 0xA:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0xB, 0.0f);
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

/* Action 1, step 5. Chases its target along route nodes until the wait ends, the target is within 100, or room 0x20's
   door triggers. */
void Leechman_ChaseTarget(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    l->chaseTime++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (target->status & 2) {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 3, 0.0f);
        } else {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 2, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 5) {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        } else {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        } else if (t->targetDist < 100.0f) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        } else if (probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one((DrawObjFull *)t) != 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 13);
        } else if (!(t->motionTracks[0].frame <= t->motionTracks[0].unk8)) {
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow].speed);
        break;
    }
}

/* Starts motion 4 and turns the actor 273 (1.5 degrees) per 60th of a second, then chooses its next move when the
   animation ends. */
void rotate_idle_motion_four(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 4, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk9A = D_0023BF7C * 0x111;
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        break;
    }
}

/* Starts idle motion 9, then chooses the actor's next attack, approach or wait when the animation ends. */
void tick_idle_motion_nine(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 9, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        break;
    }
}

/* Action 1, step 8. Runs along route nodes toward the nearest floor item until within 100 or its minute runs out. */
void Leechman_ChaseItem(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 3, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->pickup = ItemObj_FindNearestPickup(t->pos, &l->itemPos.x);
        if (t->pickup == 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
            return;
        }
        l->itemPos = D_003967D0[t->pickup].posVec;
        if (l->timedItem != t->pickup) {
            t->timer2 = 3600 / D_0023BF7C;
            l->timedItem = t->pickup;
        }
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        break;
    case 1:
        if (--t->timer2 < 0) {
            remove_type3200_and_route_operation_four_candidate(t->pickup);
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow].speed);
        dx = l->itemPos.x - t->pos[0];
        dz = l->itemPos.z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) < 100.0f) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 9);
            return;
        }
        if (probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one((DrawObjFull *)t) != 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 13);
            return;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (func_00341860(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->itemPos;
        }
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Action 1, step 9. Turns toward the nearest floor item in motion 35, then holds motion 36 for 40 seconds. */
void Leechman_ReachItem(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 35, 0.0f);
        t->pickup = ItemObj_FindNearestPickup(t->pos, &l->itemPos.x);
        l->itemPos = D_003967D0[t->pickup].posVec;
        if (is_idle() == 1) {
            t->weight = 100;
        }
        break;
    case 1:
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, &l->itemPos.x) - t->rot[1], t->turnSpeed);
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->rot[1] = func_00346C50(t->pos, &l->itemPos.x);
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 36, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer1 = 2400 / D_0023BF7C;
        break;
    case 3:
        if (--t->timer1 < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 10);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Starts motion 0x25 and takes the nearest pickup away, then chooses an idle substate when the animation ends. */
void func_0059C560(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x25, 0.0f);
        /* match: the first access written as an integer address, so the later read does not share its address */
        *(u8 *)((s32)t + VER(0xC38, 0xC56)) = ItemObj_FindNearestPickup(t->pos, &FIELD(t, f32, VER(0xD00, 0xD18)));
        remove_type3200_and_route_operation_four_candidate(FIELD(t, u8, VER(0xC38, 0xC56)));
        if (is_idle() == 1) {
            t->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate((DrawObjFull *)t);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        }
        break;
    }
}

/* Action 1, step 11. Walks along route nodes to the nearest room point and enters step 12 within 10 units. */
void Leechman_WalkToPoint(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    f32 dx;
    f32 dz;
    f32 dist;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        find_nearest_room_point((DrawObjFull *)t, &l->pointPos.x);
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        l->chaseTime = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow].speed);
        dx = l->pointPos.x - t->pos[0];
        dz = l->pointPos.z - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        if (dist < 10.0f) {
            t->moveFlags |= 1;
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 12);
            return;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (func_00341860(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->pointPos;
            if (dist < 40.0f) {
                t->moveFlags |= 1;
            }
        }
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Sets the actor's 0xC37 byte, shows it on the first step and runs the handler for its sub-action from
   jtbl_006D6F80. */
void func_0059D060(Thing *t) {
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F80[t->act[1]](t);
}

/* Action 2, step 0. Swings with motion 12 or 13 by targetAngle, turning through frame 28, and sets timer0 when done. */
void Leechman_SwipeTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= ~1;
        if (t->targetAngle < 0) {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 12, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x4A, 1);
        } else {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 13, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x4B, 1);
        }
        break;
    case 1:
        if (t->motionTracks[0].frame <= 28.0f) {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
            t->timer0 = 150 / D_0023BF7C;
        }
        if (test_entity_reference_descriptor_resolves_to_object_candidate(t) != 0) {
            if (t->motion == 12) {
                t->unkC37 |= 8;
            } else {
                t->unkC37 |= 0x10;
            }
        } else if (t->motionTracks[0].frame == 44.0f) {
            if (t->motion == 12) {
                t->unkC37 |= 2;
            } else {
                t->unkC37 |= 4;
            }
        }
        break;
    }
}

/* Sets bit 0x10 of the actor's set record and its 0xC37 byte, shows it on the first step and runs the reaction handler
   for its sub-action. */
void dispatch_secondary_actor_reactions_and_tick_low_bit_selected_motion_seventeen_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    (&jtbl_23A890)[t->act[1]](t);
}

/* Plays motion 0x17 or 0x18 (by the low bit of 0xB1F), then moves the actor to action 1, sub-action 4, step 0xA. */
void func_0059DA00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(
            t, (FIELD(t, u8, 0xB1F) & 1) + 0x17, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 4);
            t->act[2] = 0xA;
        }
        break;
    }
}

/* Clears the actor's 0xC37 byte, shows it on the first step and runs the recovery handler for its sub-action. */
void dispatch_secondary_actor_recovery_and_pause_resume_motion_one_f_by_random_timer_candidate(Thing *t) {
    t->unkC37 = 0;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F90[t->act[1]](t);
}

/* Keeps the actor down in motion 0x1F, switching between holding still and moving at random times, until its wait ends
   and it moves to action 4, sub-action 1. */
void func_0059DC50(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        func_006050D0(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        t->unk12 = (random_number(1) % 30 + 30) / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 1);
        } else {
            if (--t->unk12 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->unkE < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 1);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 1;
            t->unk12 = (random_number(1) % 120 + 60) / D_0023BF7C;
        }
        break;
    case 5:
        t->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk12 = (random_number(1) % 30 + 30) / D_0023BF7C;
        break;
    }
}

/* Lies in motion 0x20 until the state's own timer ends (then action 4, substate 3): the motion is held for half a
   second to a second, runs through once, and is held again for one to three seconds. */
void tick_pause_recovery(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x20, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        func_006050D0(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        t->unk12 = (random_number(1) % 30 + 30) / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 3);
        } else if (--t->unk12 < 0) {
            t->act[2] = 2;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->unkE < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 3);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 1;
            t->unk12 = (random_number(1) % 120 + 60) / D_0023BF7C;
        }
        break;
    case 5:
        t->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x20, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk12 = (random_number(1) % 30 + 30) / D_0023BF7C;
        break;
    }
}

/* Sets the flags of an enemy out of play and runs its step from jtbl_006D6FB0. */
void dispatch_secondary_actor_hidden_states_and_clear_root_delta_on_initial_hidden_phase_candidate(Thing *t) {
    t->unkC37 = 0;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    jtbl_006D6FB0[t->act[1]](t);
}

/* Hides the enemy, and on its first frame stops its movement. */
void func_0059E5A0(Thing *t) {
    t->unk54A |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->unk4E4[2] = 0;
        t->unk4E4[1] = 0;
        t->unk4E4[0] = 0;
    }
}

/* Action 5, step 1. Waits hidden above EnemySet.place, then enters with motion 5 and idles. */
void Leechman_EnterAtPlace(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    ReenterDelays delays;

    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        t->moveFlags |= 3;
        t->timer1 = 60 / D_0023BF7C;
        if (D_006FC010[t->room] > 0) {
            copy_room_position_candidate_when_signed_index_in_range_candidate(
                t->pos, (u8)t->room, D_0071A030[t->set].place);
            t->pos[1] += 221.0f;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        l->wait = 3600 / D_0023BF7C;
        if (l->unkD33 == 0) {
            func_00542390(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        t->moveFlags |= 3;
        if (--t->timer1 < 0) {
            delays = D_0023A8A0;
            t->act[2]++;
            t->timer1 = delays.frames[admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(
                (s8)t->room, D_0071A030[t->set].place)];
        }
        break;
    case 2:
        t->unkC82 = 1;
        t->moveFlags |= 3;
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->visible = 1;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 5, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        }
        break;
    }
}

/* Goes for the actor's target, or starts action 1, step 7 when the target has status 2; nothing in step 8 or without
   a target. */
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    switch (t->act[1]) {
    case 8:
        return;
    }
    FIELD(t, s16, VER(0xD2E, 0xD46)) = 0;
    if (!(target->unkBA0 & 2)) {
        choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 7;
    t->act[2] = 0;
    t->act[3] = 0;
    t->unkC36 = 1;
}

/* In action 1, substate 2, sets the actor's phase byte to a random 0 or 1. */
void randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0(DrawObjFull *o) {
    if (o->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (o->act[1]) {
        case 2:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* Starts the secondary actor's first motion for its current action and substate. */
void select_secondary_actor_initial_motion(Thing *t) {
    if (t->act[0] == 4) {
        switch (t->act[1]) {
        case 0:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
            break;
        case 2:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x20, 0.0f);
            break;
        case 4:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x21, 0.0f);
            break;
        case 6:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x22, 0.0f);
            break;
        default:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
            break;
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks((DrawObjFull *)t);
}

/* Copies a point of the room's point table to out; returns 1, or 0 when the room has no such point. */
s32 copy_room_position_candidate_when_signed_index_in_range_candidate(f32 *out, u8 room, s8 index) {
    f32 *src;

    if (index >= 0 && index < D_006FC010[room]) {
        src = D_006FC040[room] + index * 3;
        *(Vec3 *)out = *(Vec3 *)src;
        return 1;
    }
    return 0;
}

/* Notes in byte 0xD31, a bit each, which active players have status 2, and in 0xD32 the last one to get it (-1 when
   that one lost it). */
void update_actor_peer_flag_mask_and_last_new_flagged_slot(DrawObjFull *o) {
    s32 i;
    DrawObjFull *p = D_00476DD0;

    for (i = 0; i < *(s8 *)&D_0023BE14; i++, p++) {
        if (p->active != 0) {
            if (p->unkBA0 & 2) {
                if (!(o->unkD30[1] & (1 << i))) {
                    o->unkD32 = i;
                }
                o->unkD30[1] |= 1 << i;
            } else {
                if ((s8)o->unkD32 == i) {
                    *(s8 *)&o->unkD32 = -1;
                }
                o->unkD30[1] &= ~(1 << i);
            }
        }
    }
}

/* Counts the two wrapped phase counters down and publishes each as a fraction of its period on the owning actor. */
void update_phase_fractions(DrawObjFull *o) {
    PhaseView *target = ((PhaseView *)o)->unk28;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->act[1] = 0;
        o->unkC = 0x1C2;
        o->unkE = 0x5A;
        o->visible = 1;
        break;
    case 1:
        if (--o->unkC < 0) {
            o->unkC = 0x1C1;
        }
        if (--o->unkE < 0) {
            o->unkE = 0x59;
        }
        target->unkD24 = (f32)o->unkC / 450.0f;
        target->unkD28 = (f32)o->unkE / 90.0f;
        break;
    }
}
