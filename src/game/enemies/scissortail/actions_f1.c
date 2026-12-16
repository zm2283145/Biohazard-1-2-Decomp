/* FILE 1 ONLY | game > enemies > scissortail > actions_f1.c */
/* Route patrol, turn-away, probe-point approach, and ceiling drop-in actions for the File 1 scissortail (type 36). */

#include "scissortail.h"

/* Walks along the scissortail's route in motion 8, steering toward the next route node or switching to step 3 on a wall
   when routes are absent, until its timer expires or it spots a target. */
void Scissortail_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (D_0023BED8 > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 2) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->routeGroup);
            } else {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else {
            if (D_0023BED8 > 0) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->routeGroup);
                t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], 0xB6);
            } else if (t->wallFlags != 0) {
                func_006290E0(t, 1, 3);
                return;
            }
            func_0062A8A0(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Plays motion 6, then turns away from its target in motion 0x10 or 0x11 until its timer ends or it faces within 0x1000
   of the opposite direction, before entering action 1, step 10 or 11. */
void Scissortail_TurnAway(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 6);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            if (t->act[3] != 0) {
                select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x11);
            } else {
                select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x10);
            }
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->spin[1] = D_0023BF7C * 0xB6;
        }
        break;
    case 2:
        if (--t->timer1 < 0 || t->targetAngle > 0x7000 || t->targetAngle < -0x7000) {
            if ((random_number(1) & 0xF) < 6) {
                func_006290E0(t, 1, 0xA);
            } else {
                func_006290E0(t, 1, 0xB);
            }
        } else {
            /* match: casting to u16 before S16_ClampAbs keeps the 16-bit mask after adding 0x8000. */
            t->rot[1] += S16_ClampAbs((u16)(t->targetAngle + 0x8000), t->spin[1]);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Walks in motion 8 toward the probe point in D_006DE6C0 selected by its step and probeIndex, then picks its target
   response once within 100 units. */
void Scissortail_GoToProbePoint(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    u8 idx;
    f32 dx;
    f32 dz;

    if (t->act[1] == 0x12) {
        t->moveFlags |= 5;
        t->enemyFlags |= 0x201;
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        idx = ((t->act[1] - 0x11) + (scis->probeIndex << 1)) & 3;
        t->goalPosVec = D_006DE6C0[idx];
        break;
    case 1:
        idx = ((t->act[1] - 0x11) + (scis->probeIndex << 1)) & 3;
        t->rot[1] += S16_ClampAbs(
                heading_to_target_aligned((HeadingView *)t, &D_006DE6C0[idx].x) - t->rot[1], t->turnSpeed);
        dx = D_006DE6C0[idx].x - t->pos[0];
        dz = D_006DE6C0[idx].z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) < 100.0f) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow][0]);
        break;
    }
}

/* Waits hidden until this machine owns the room and selects a target, then drops to the floor in motion 0x2C, plays
   landing motion 0x15, and chooses its next action. */
void Scissortail_DropInOnTarget(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    t->noFloor = 1;
    t->moveFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t) != 0) {
            t->act[2]++;
            func_006050D0(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2C);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unkC40 = t->pos[1] - (64.0f + scis->floorY);
        if (t->unkC40 == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(t, t->unkC40, 0.0f);
        t->unkC2B = 0;
        D_0071A030[t->set].unk2A = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 2:
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = scis->floorY;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        break;
    }
}

#pragma opt_propagation off /* match: loads 21.875f into $f1 before the u32-to-f32 conversion. */
/* Enters at full health in motion 0x14 while advancing forward, snaps to floorY for landing motion 0x15, clears its
   set's respawn byte, and picks a target response. */
void Scissortail_LeapInAndLand(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x14);
        {
            Vec3 step = {0.0f, 0.0f, 0.0f};
            f32 k = 21.875f;

            step.z = k * (u32)D_0023BF7C;
            flvecRotY(&step.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)t->forward = step;
        }
        t->unkC40 = 1.0f;
        t->hp = t->maxHp;
        func_006050D0(t);
        break;
    case 1:
        t->pos[0] += t->forward[0];
        t->pos[2] += t->forward[2];
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->pos[1] = scis->floorY;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            t->unkC2B = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}
#pragma opt_propagation reset

/* In action 5, step 0, probes forward for a climbable wall (flag 0x100001), aligns the scissortail's pose and
   quaternion to that surface, caches the hit point and normal, and returns 1. */
s32 Scissortail_ClingToWall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 dir;
    Vec3 base = D_006DE7A0;
    s32 ok = 0;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    f32 reach;

    if (t->act[0] != 5 || t->act[1] != 0) {
        return 0;
    }
    reach = 101.0f * t->scale[2];
    func_003405D0(&dir.x, &base.x, t->scale[2]);
    flvecRotY(&dir.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&end.x, &dir.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            t->rot[1] = func_00346C50(&normal.x, &zero.x);
            t->rot[1] += -0x8000;
            t->pos[0] = hit.x + normal.x * reach;
            t->pos[1] = hit.y + normal.y * reach;
            t->pos[2] = hit.z + normal.z * reach;
            t->unkBA3 = 2;
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(scis->alignment, &normal.x, 2);
            func_00629B30(t);
            *(Vec3 *)scis->surfacePoint = hit;
            *(Vec3 *)scis->surfaceNormal = normal;
            ok = 1;
        }
    }
    return ok;
}
