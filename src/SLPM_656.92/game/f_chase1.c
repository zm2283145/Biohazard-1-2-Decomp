#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

extern SpeedRow D_006F4DC0[];
extern u8 D_0071A05A[];
extern u8 D_0071A075[];
extern s32 D_24B128;
extern u16 D_003065AA[];
extern u16 D_003065AC[];
extern u8 D_0048BF7D[];
extern u8 D_00386310[];
extern u8 D_0071A074[];
extern u8 D_24B1D0;
extern s32 D_00720940[];
extern s32 D_0072094C[];
extern f32 D_2492F8;
extern f32 D_00239D14;
f32 func_00341860(f32 x);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void func_0065A670(ActorF2 *a, s32 x);
void hand_actor_over_to_target(ActorF2 *a);
void func_00658A80(ActorF2 *a);
void func_006050D0(ActorF2 *a, s32 slot);
void activate_actor_animation_track_banks(ActorF2 *a);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 func_00346C50(const f32 *a, const f32 *b);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorF2 *a, s32 flag);
f32 flAbs(f32 x);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorF2 *a, s32 restart, s8 group);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
s32 get_first_room_owner(u16 room);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
s32 is_idle(void);
void func_0058A460(s32 item);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
u16 func_001ADEF0(s32 n);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(ActorF2 *a, s32 motion, f32 start);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(ActorF2 *a);
void save_actor_6d_state_and_initialize_requested_action_candidate(ActorF2 *a, s32 act, s32 step);
void select_actor_6d_classified_response_state_from_alignment_and_health_candidate(ActorF2 *a);
s32 steer_actor_6d_away_from_projected_alignment_surface_candidate(ActorF2 *a);
void choose_actor_6d_random_primary_one_substate_candidate(ActorF2 *a);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(ActorF2 *a, s32 motion, f32 start);
void save_actor_6c_state_and_initialize_requested_action_candidate(ActorF2 *a, s32 act, s32 step);
void func_006A8960(ActorF2 *a);
void func_006A89E0(ActorF2 *a);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(ActorF2 *a, f32 *v);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
void func_0069E9E0(ActorF2 *a, s32 x);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_0069F7A0(ActorF2 *a, f32 range);
void bind_cached_target(ActorF2 *a, u8 target);
void func_0054D2E0(void);
void *create_callback_task(void *owner, void *fn);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
/* match: no prototype, the callers pass two or three of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();

/* Action handler: step 0 starts motion 2 and refreshes the heading to the route goal; step 1 counts its timer down, picks a target within range 250, and turns toward the chase goal, calling func_006590A0 when D_003065AA is 10 and the goal lies 99 to 200 away in height and within a quarter turn of its facing. */
void func_00654B50(ActorF2 *a) {
    s16 left;
    f32 dy;
    s32 diff;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00659EA0(a, 2, 0.0f);
        activate_actor_animation_track_banks(a);
        if (D_24B128 > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
            } else {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            func_00658A80(a);
        } else if (Thing_PickTarget(a, 0xFA) != 0) {
            hand_actor_over_to_target(a);
        } else if (D_24B128 > 0) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs((s16)func_00346C50(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
            dy = flAbs(a->unkC60[1] - a->pos[1]);
            if (D_003065AA[0] == 0xA && dy < 200.0f && dy > 99.0f && (a->unk16C & 1)) {
                diff = (s16)func_00346C50(a->pos, a->unk154) - a->rot[1];
                if ((s16)diff > -0x4000 && (s16)diff < 0x4000) {
                    func_006590A0(a, 1, 2);
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Action handler: step 0 starts motion 2 and sets the chase goal; step 1 counts its timer down and turns toward the chase goal, and ends through hand_actor_over_to_target when the timer runs out or the distance at 0xBEC drops below 200 times the value at 0xBC. */
void func_00655440(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00659EA0(a, 2, 0.0f);
        activate_actor_animation_track_banks(a);
        if (D_24B128 > 0) {
            if (a->unkBFC != 1 || (a->unkBFD != 5 && a->unkBFD != 6)) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
            }
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0 || a->unkBEC < 200.0f * a->unkBC) {
            hand_actor_over_to_target(a);
        } else {
            if (D_24B128 > 0) {
                a->rot[1] += S16_ClampAbs((s16)func_00346C50(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
            } else {
                a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Action handler for an actor that follows the nearest item pickup: step 0 records it and starts motion 0x19, step 1 keeps tracking it and counts a timer down, step 2 calls hand_actor_over_to_target or func_006590A0 when its timer ends. */
void func_00655D20(ActorF2 *a) {
    u8 pickup;
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC56 = ItemObj_FindNearestPickup(a->pos, a->unkD54);
        func_00659EA0(a, 0x19, 0.0f);
        activate_actor_animation_track_banks(a);
        a->unkC = ((s16)a->unk1EC + 0x12C) / D_24B1D0;
        if (is_idle() == 1) {
            a->unk199 = 0x64;
        }
        a->unk1A8 = D_0072094C[0];
        break;
    case 1:
        pickup = ItemObj_FindNearestPickup(a->pos, a->unkD54);
        if (a->unkC56 != pickup) {
            a->act[2]++;
            a->unkC56 = pickup;
        } else {
            left = a->unkC - 1;
            a->unkC = left;
            if (left < 0) {
                func_0058A460(pickup);
                ((ActorAltF2 *)a)->unkBBB++;
                if (a->unk4 == 0 && *(u8 *)((s32)a + 0xBBB) >= a->unkBC4 + 1 /* match: re-read through an integer address, or the compiler shares the address of the first access */) {
                    func_006590A0(a, 1, 0xA);
                } else {
                    a->unkC = 0x12C / D_24B1D0;
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            if (a->unkC56 == 0) {
                hand_actor_over_to_target(a);
            } else {
                func_006590A0(a, 1, 8);
                a->act[3] = a->unkC56;
            }
            if (is_idle() == 1) {
                a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
            }
            a->unk1A8 = D_00720940[a->unk5];
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler: step 0 starts motion 0x1A, resets the colour bytes and the size members to D_00239D14 when the animation sits at frame 0, and starts a sound and a callback task; step 1 plays the animation and, when it ends, takes the size from the category resource and calls hand_actor_over_to_target. */
void func_00655F50(ActorF2 *a) {
    f32 v;

    a->unk32 = 0xFF;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54F = 0;
        func_00659EA0(a, 0x1A, 0.0f);
        if (a->unk1E4 == 0.0f) {
            a->unkCE6 = 0xFF;
            a->unkCE5 = 0xFF;
            a->unkCE4 = 0xFF;
            a->unkB4 = a->unkB8 = a->unkBC = D_00239D14;
        }
        if (a->unkBC5 == 0) {
            request_spatial_actor_sound_bank12(a, 5, 0);
            if (create_callback_task(a, func_0054D2E0) != NULL) {
                a->unkBC5 = 1;
            }
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_0065A670(a, 1);
            ((ActorAltF2 *)a)->unkBBB = a->unkBC4 + 1;
            v = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = v;
            a->unk54F = 1;
            a->unkBC5 = 0;
            hand_actor_over_to_target(a);
        }
        break;
    }
}

/* Action handler: step 0 resets the actor and its row of the player table; step 1 waits until the room's owner is the local player, then places the actor at the relocation record of its slot and starts the record's state (1 or 4), or ends the action when no record exists. */
void func_006580D0(ActorF2 *a) {
    f32 size;
    u8 slot;
    RelocRecord *r;

    a->unk546 |= 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        func_0065A670(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        size = read_category_resource_float_at_bba_index(a);
        a->unkB4 = a->unkB8 = a->unkBC = size;
        if (D_0071A074[a->unkBB0 * 0x60] == 2) {
            a->act[2] = 0xFF;
        }
        D_0071A075[a->unkBB0 * 0x60] = 1;
        break;
    case 1:
        if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2) && D_00386310[a->unkBB0] == 0xFF) {
            r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(D_003065AC[0], D_003065AC[1], a->unkBCD);
            if (r != NULL) {
                a->pos[0] = r->pos[0];
                a->pos[1] = r->pos[1];
                a->pos[2] = r->pos[2];
                a->rot[1] = r->yaw;
                switch (r->state) {
                case 1:
                    a->unkC48 = 2;
                    slot = a->unkBB0;
                    D_0071A05A[slot * 0x60] = 2;
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 2);
                    func_006590A0(a, 5, 1);
                    break;
                case 4:
                    a->unkC48 = 3;
                    slot = a->unkBB0;
                    D_0071A05A[slot * 0x60] = 3;
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 3);
                    func_006590A0(a, 5, 2);
                    break;
                default:
                    a->act[2] = 0xFF;
                    break;
                }
            } else {
                a->act[2] = 0xFF;
            }
        }
        break;
    }
}

/* Action handler: step 0 shows the actor, clears its row of the player table, starts motion 2 and saves its position; step 1 calls func_00658A80 once the actor is more than 200 away from that position in the ground plane. */
void func_00658550(ActorF2 *a) {
    f32 dx;
    f32 dz;
    u8 slot;

    a->unk546 |= 5;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        a->unk540 = a->unk542;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        func_0065A670(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        slot = a->unkBB0;
        D_0071A075[slot * 0x60] = 0;
        func_006050D0(a, slot);
        func_00659EA0(a, 2, 0.0f);
        activate_actor_animation_track_banks(a);
        *(Vec3 *)a->unkD54 = *(Vec3 *)a->pos;
        break;
    case 1:
        dx = a->unkD54[0] - a->pos[0];
        dz = a->unkD54[2] - a->pos[2];
        if (func_00341860(dx * dx + dz * dz) > 200.0f) {
            a->unkC48 = 0;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot);
            func_00658A80(a);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Action handler: plays motions 0x12 or 0xD in steps 0 to 2, moving on when the animation ends or func_0069F7A0 finds the target in reach, then waits out a timer from D_24B1D0 before calling func_0069E9E0. */
void func_0069CBC0(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unk115 |= 1;
        func_0069F480(a, a->act[1] == 5 ? 0xD : 0x12, 0, 10.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 50.0f) != 0) {
            a->act[2]++;
            func_0069F480(a, a->act[1] == 6 ? 0xD : 0x12, 0, 12.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 54.0f) != 0) {
            a->act[2]++;
            if (func_0069F7A0(a, 54.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                func_0069E9E0(a, 1);
            } else {
                a->unkE = 0x3C / D_24B1D0;
                func_0069F480(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            func_0069E9E0(a, 1);
        }
        break;
    }
}

/* Action handler: plays motions 0xE, 0xF and 0x10 in turn; at the end of the last it hands over to action 3 step 2 (binding the cached target) when the flag at 0xD82 is set; step 3 switches to action 5 when the animation ends or the target is within 24. */
void func_0069D7C0(ActorF2 *a) {
    s16 left;

    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unkD82 = 0;
        a->unkC = 1;
        func_0069F480(a, 0xE, 0, 0.0f, 10.0f);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        a->unk115 |= 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->act[2]++;
            func_0069F480(a, 0xF, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        a->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            if (a->unkD82 != 0) {
                a->act[0] = 3;
                a->act[1] = 2;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                bind_cached_target(a, a->unkC41);
                a->unkD82 = 0;
            } else {
                a->act[2]++;
                func_0069F480(a, 0x10, 0, 0.0f, 0.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(a);
            }
        }
        break;
    case 3:
        a->unk32 = 0xFF;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 24.0f) != 0) {
            a->act[0] = 5;
            a->act[1] = 0;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            a->unkD7E = 0x1E;
        }
        break;
    }
}

/* Action handler: a fall in four steps: step 0 starts motion 0x11, step 1 starts motion 0x10 when the animation ends, step 2 drops the actor onto the floor height at 0xD40 and starts motion 0x13, step 3 chooses the next action by health and the player table row. */
void func_006A8AC0(ActorF2 *a) {
    f32 floor;

    a->unkBBD = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 0x11, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 0x10, 18.0f);
            activate_actor_animation_track_banks(a);
            func_006A8960(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(D_2492F8 + a->unkD40 < a->pos[1])) {
            a->act[2]++;
            a->pos[1] = D_2492F8 + a->unkD40;
            ((ActorAltF2 *)a)->unkBBB = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 0x13, 0.0f);
        }
        floor = a->unkD40;
        if (!(floor < a->pos[1])) {
            a->pos[1] = floor;
        }
        func_006A89E0(a);
        break;
    case 3:
        a->unkBBD = 0;
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(a, 4, 1);
            } else if (D_0071A074[a->unkBB0 * 0x60] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(a, 4, 2);
            } else {
                save_actor_6c_state_and_initialize_requested_action_candidate(a, 4, 0);
            }
        }
        break;
    }
}

/* Action handler: like func_006A8AC0 but step 1 mirrors the heading across the horizontal axis and starts the fall at speed -5, and step 2 lands on the height at 0x170. */
void func_006A8CB0(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 4, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            a->unkBBD = 1;
            ((ActorAltF2 *)a)->unkBBB = 3;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(a, &a->unkD18);
            a->unkD0 = -5.0f;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 0x10, 18.0f);
            activate_actor_animation_track_banks(a);
            func_006A8960(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->pos[1] <= a->unk170) {
            a->act[2]++;
            a->pos[1] = a->unk170;
            ((ActorAltF2 *)a)->unkBBB = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 0x13, 0.0f);
        }
        func_006A89E0(a);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(a, 4, 1);
            } else if (D_0071A074[a->unkBB0 * 0x60] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(a, 4, 2);
            } else {
                save_actor_6c_state_and_initialize_requested_action_candidate(a, 4, 0);
            }
        }
        break;
    }
}

/* Action handler: step 0 starts motion 1 and refreshes the route goal heading; step 1 counts its timer down, picks a target within range 250, steers away from the alignment surface and turns toward the chase goal, and starts action 1 step 2 when a second timer runs out. */
void func_006AD350(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 1, 0.0f);
        activate_actor_animation_track_banks(a);
        if (D_24B128 > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
            } else {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            }
        } else {
            a->unkC = 0xA / D_24B1D0;
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            choose_actor_6d_random_primary_one_substate_candidate(a);
        } else if (a->unk12 == 0 && Thing_PickTarget(a, 0xFA) != 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(a);
        } else if (D_24B128 > 0) {
            if ((s8)steer_actor_6d_away_from_projected_alignment_surface_candidate(a) == 0) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
                a->rot[1] += S16_ClampAbs((s16)func_00346C50(a->pos, a->unkC60) - a->rot[1], 0x16C);
            }
        } else if (((ActorAltF2 *)a)->unkBBB == 0 && --a->unkC < 0 && a->unk16C != 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(a, 1, 2);
        } else {
            steer_actor_6d_away_from_projected_alignment_surface_candidate(a);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Action handler: step 0 starts motion 1 and the chase goal; step 1 counts its timer down, steers away from the alignment surface and turns toward the chase goal, and picks the peer interaction state when the timer runs out or 0xBEC drops below 0xBD4. */
void func_006AD730(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 1, 0.0f);
        activate_actor_animation_track_banks(a);
        if (D_24B128 > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 4) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
            }
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(a);
        } else if (a->unkBEC < a->unkBD4) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(a);
        } else if ((s8)steer_actor_6d_away_from_projected_alignment_surface_candidate(a) == 0) {
            if (D_24B128 > 0) {
                a->rot[1] += S16_ClampAbs((s16)func_00346C50(a->pos, a->unkC60) - a->rot[1], 0x16C);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
            } else {
                a->rot[1] += S16_ClampAbs(a->unkBF4, 0x16C);
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Action handler: step 0 starts motion 0xD; step 1 ends through the classified response when the animation ends with no health left, or otherwise sometimes starts action 2 step 1 (when the owner is the local player and the turn at 0xBF4 is small), else picks the peer interaction state. */
void func_006AE5C0(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0xD, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 <= 0) {
                select_actor_6d_classified_response_state_from_alignment_and_health_candidate(a);
            } else if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2)
                       && ((ActorAltF2 *)a)->unkBBB == 0 && a->unkBF4 < 0x2000 && a->unkBF4 > -0x2000
                       && func_001ADEF0(1) % 3 == 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(a, 2, 1);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(a);
            }
        }
        break;
    }
}
