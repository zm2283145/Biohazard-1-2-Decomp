/* FILE 1 ONLY | game > enemies > leechman > leechman_4_f1.c */
/* Leechman (type 27). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "leechman.h"
#include "talkcond.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

/* An actor at a room point (from 0xD0C; File 2: 0xD24). */
typedef struct {
    u8 pad0[VER(0xD0C, 0xD24)];
    f32 point[3];
    Vec3 delta;
    u8 padD24[0xD2E - 0xD24];
    s16 unkD2E;
} RoomPointView;
extern u8 D_0023BF7C;
extern s8 D_006FC010[];
extern f32 *D_006FC040[];
void update_actor_record_state_and_optional_type33_payload_candidate(DrawObjFull *o, s32 a, s32 b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(DrawObjFull *o);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(DrawObjFull *o);
s32 reject_room_1b_or_nonvariant_two_room20(u8 a, u16 room);
/* match: s16 ang keeps rot[1] signed (lh, not lhu) in Leechman_StrikeDoor. */
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(u8 *o, f32 *off, s16 ang, f32 *hit, f32 *normal);

typedef struct {
    s16 v[8];
} Delays8;
extern Delays8 D_006D7020;
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0(Thing *t);

/* A secondary actor turning on the spot while idle: it starts turn motion 7 or 8 (by act[3]) and turns 273 (1.5
   degrees) per 60th of a second until its wait runs out, then picks an idle substate; when it finds a target or an
   item it switches to that instead. */
void tick_secondary_idle_turn_wait(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            ((Thing *)o)->unk9A = D_0023BF7C * 0x111;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate((Thing *)o, 8, 0.0f);
        } else {
            ((Thing *)o)->unk9A = D_0023BF7C * -0x111;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate((Thing *)o, 7, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += ((Thing *)o)->unk9A;
        if (--o->unkE < 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate((Thing *)o);
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(o) != 0) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* An actor that arrives at the room point nearest to it, plays its motion and then leaves: step 0 starts motion 6,
   finds the nearest point and moves the actor there; step 1 waits for the motion, then records its move to
   room 0x23 and starts action 5, and at frame 64 of the motion admits the room's text work. */
void tick_actor_enter_and_leave_room_point(DrawObjFull *o) {
    Thing *t = (Thing *)o;
    RoomPointView *v = (RoomPointView *)o;

    o->unk54A |= 5;
    t->unkBA5 = 1;
    o->unk31[1] = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC37 = 0;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 6, 0.0f);
        o->act[3] = find_nearest_room_point(o, v->point);
        *(Vec3 *)o->unk38 = *(Vec3 *)v->point;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->unkD2E = 0;
            update_actor_record_state_and_optional_type33_payload_candidate(o, 0x23, 0x33);
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 5, 0);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 64.0f, 1.0f) != 0) {
            admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate((s8)o->unk1E2, (s8)o->act[3]);
        }
        break;
    }
}

/* Action 1, step 13. Slides into standPos with doorAction 0x29 over a second in room 0x20, then waits two seconds. */
void Leechman_UseDoorAction29(DrawObjFull *o) {
    Thing *t = (Thing *)o;
    RoomPointView *v = (RoomPointView *)o;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        if (probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one(o) != 0) {
            t->act[2]++;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 3, 0.0f);
            activate_actor_animation_track_banks(o);
            t->timer1 = 60 / D_0023BF7C;
            t->doorAction = 0x29;
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, (u8)t->doorModel);
            v->delta.x = (t->standPos[0] - t->pos[0]) / t->timer1;
            v->delta.y = 0.0f;
            v->delta.z = (t->standPos[2] - t->pos[2]) / t->timer1;
            t->spin[1] = (s16)((s16)t->standHeading - t->rot[1]) / t->timer1;
            v->unkD2E = 0;
        } else {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        t->pos[0] += v->delta.x;
        t->pos[2] += v->delta.z;
        t->rot[1] += t->spin[1];
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->timer1 = 120 / D_0023BF7C;
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[t->speedRow].speed);
        break;
    case 2:
        if (--t->timer1 < 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 14. Aligns facing a door in lock state 2 and alternates motions 12 and 13 against it. */
void Leechman_StrikeDoor(DrawObjFull *o) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off = D_006D6FD8;
    DrawObjFull *target = o->target;
    Thing *t = (Thing *)o;
    RoomPointView *v = (RoomPointView *)o;

    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 12, 0.0f);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)o, 0x4A, 1);
        t->act[3] = 0;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
                (u8 *)t, &off.x, (s16)Thing_GetPlayerBackAngle(t, target->kind), hit, normal) == 2) {
            f32 zero[3] = {0.0f, 0.0f, 0.0f};

            t->timer1 = 30 / D_0023BF7C;
            v->delta.x = (hit[0] - t->pos[0]) / t->timer1;
            v->delta.z = (hit[2] - t->pos[2]) / t->timer1;
            if (normal[0] != 0.0f) {
                v->delta.x = 0.0f;
            }
            if (normal[2] != 0.0f) {
                v->delta.z = 0.0f;
            }
            t->spin[1] = (func_00346C50(normal, zero) - t->rot[1]) / t->timer1;
        }
        break;
    case 1:
        if (target == NULL || !(target->status & 0x20000000)) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
            break;
        }
        if (--t->timer1 > 0) {
            t->pos[0] += v->delta.x;
            t->pos[2] += v->delta.z;
            t->rot[1] += t->spin[1];
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            t->act[2]++;
        }
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate((u8 *)t, &off.x, t->rot[1], hit, normal) !=
            2) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
            t->contactFlags |= 1;
        }
        break;
    case 2:
        t->act[2] = 1;
        t->act[3] ^= 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, t->act[3] + 12, 0.0f);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)o, t->act[3] + 0x4A, 1);
        t->timer1 = 0;
        break;
    }
}

/* A secondary actor's attack turn: it starts motion 14 and turns toward its target by the clamped step while it
   plays; at the end it picks its next approach or wait, and when its hit moment (byte 0xB1E = 1) is reached and it
   has a target it plays its sound and goes to state 2 with step 2 or 3 by its mode. */
void tick_secondary_attack_turn_state(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    if (o->unk24 != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0xE, 0.0f);
            t->unkB1E = 0;
            o->unkF4[0x21] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)o, 0x4C, 1);
            break;
        case 1:
            o->unk92 += S16_ClampAbs(t->unkBD8, t->unkBDC);
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->unkF4[0x21] |= 1;
                choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
                break;
            }
            if (t->unkB1E == 1 && Thing_TakeCandidateTarget(o) != 0) {
                request_spatial_actor_sound_bank12(o, 0xE, 0);
                if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
                    save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 2, 2);
                    break;
                }
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 2, 3);
            }
            break;
        }
    }
}

/* Sets the timers an enemy starts its action and step with: action 1 by step (step 0 from D_006D7020), action 4's
   even steps below 8 by the difficulty; then picks the motion variant. */
void func_0059F200(Thing *t) {
    Delays8 tbl;

    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            tbl = D_006D7020;
            t->unkE = tbl.v[random_number(1) & 7];
            break;
        case 2:
        case 4:
        case 7:
            t->unkE = (random_number(1) % 0x3C + 0x1E) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (random_number(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (random_number(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] < 8) {
            if ((t->act[1] & 1) == 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                    t, t->unkC2A);
            }
        }
        break;
    }
    randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0(t);
}

/* Applies hit damage to a leechman, releases or interrupts a grab, and starts its stagger or knockdown reaction. */
s32 Leechman_TakeHit(Thing *t) {
    LeechmanGrab *grab = (LeechmanGrab *)t;
    u16 angle;
    DrawObjFull *attacker;
    s8 death;

    attacker = Thing_GetHeldObject(t);
    t->partner = attacker;
    if (grab->grabAnswer == 1) {
        grab->grabAnswer = 0;
        ((LeechmanGrab *)attacker)->grabAnswer = 6;
    }
    angle = Thing_GetPlayerAngle(t, attacker->kind);
    D_006F74F0[t->hitKind](t, 0x1B);
    if (random_number(1) % 3 == 0) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
    }
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(attacker);
    }
    death = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, attacker, 1000);
    if (death == 1) {
        D_0071A075[t->set * 0x60] = 1;
    } else if (death == 2) {
        D_0071A075[t->set * 0x60] = 2;
    }
    if (death != 0) {
        t->hitStrength = 2;
    } else if (t->hitStrength == 2) {
        t->hitStrength = 1;
    }
    if (t->hitStrength == 0) {
        return 2;
    }
    if (is_idle() == 1) {
        t->weight = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate((DrawObjFull *)t);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 3) {
            if (t->act[2] < 3) {
                if (t->found != NULL) {
                    ((LeechmanGrab *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A898, (Knock *)grab->hitSlots);
            return 2;
        }
        switch (t->hitStrength) {
        case 1:
            grab->hitWhere = ((angle + 0x4000) & 0xFFFFU) >> 15;
            t->act[0] = 3;
            t->act[1] = 0;
            break;
        case 2:
            grab->hitWhere = ((angle + 0x2000) & 0xFFFFU) >> 14;
            t->act[0] = 3;
            t->act[1] = 1;
            break;
        default:
            return 0;
        }
    } else if (t->act[0] == 3) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A898, (Knock *)grab->hitSlots);
        return 2;
    } else if (t->act[0] == 4) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A898, (Knock *)grab->hitSlots);
        return 2;
    } else {
        switch (t->hitStrength) {
        case 1:
            grab->hitWhere = ((angle + 0x4000) & 0xFFFFU) >> 15;
            t->act[0] = 3;
            t->act[1] = 0;
            break;
        case 2:
            grab->hitWhere = ((angle + 0x2000) & 0xFFFFU) >> 14;
            t->act[0] = 3;
            t->act[1] = 1;
            break;
        default:
            return 0;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Finds the point of the current room's point table that is nearest to an actor, within 10000 units, copies it to
   `out` and returns its number; returns -1 for a room that refuses or has no table, or when none is near enough. */
s8 find_nearest_room_point(DrawObjFull *o, f32 *out) {
    f32 dist;
    f32 nearest = 10000;
    s32 i;
    s32 best = -1;
    f32 *points;

    if ((s8)reject_room_1b_or_nonvariant_two_room20(*((u8 *)&o->unkBA8 + 1), o->unk1E2) != 0) {
        return -1;
    }
    points = D_006FC040[o->unk1E2];
    if (points == NULL) {
        return -1;
    }
    for (i = 0; i < D_006FC010[o->unk1E2]; i++) {
        dist = flvecCalcDistance(o->unk38, points + i * 3);
        if (dist < nearest) {
            nearest = dist;
            best = i;
        }
    }
    if (best >= 0) {
        *(Vec3 *)out = *(Vec3 *)(D_006FC040[o->unk1E2] + best * 3);
    }
    return best;
}
