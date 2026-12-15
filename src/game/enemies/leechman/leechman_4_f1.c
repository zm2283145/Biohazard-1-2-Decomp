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
    u8 padD18[0xD2E - 0xD18];
    s16 unkD2E;
} RoomPointView;
extern u8 D_0023BF7C;
extern s8 D_006FC010[];
extern f32 *D_006FC040[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s8 find_nearest_room_point(DrawObjFull *o, f32 *point);
void update_actor_record_state_and_optional_type33_payload_candidate(DrawObjFull *o, s32 a, s32 b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(s32 room, s32 point);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 motion,
                                                                                       f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(DrawObjFull *o, s32 act, s32 step);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(DrawObjFull *o);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(DrawObjFull *o);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(DrawObjFull *o);
s32 reject_room_1b_or_nonvariant_two_room20(u8 a, u16 room);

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
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 8, 0.0f);
        } else {
            ((Thing *)o)->unk9A = D_0023BF7C * -0x111;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 7, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += ((Thing *)o)->unk9A;
        if (--o->unkE < 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(o);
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
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 6, 0.0f);
        o->act[3] = find_nearest_room_point(o, v->point);
        *(Vec3 *)o->unk38 = *(Vec3 *)v->point;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->unkD2E = 0;
            update_actor_record_state_and_optional_type33_payload_candidate(o, 0x23, 0x33);
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 5, 0);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 64.0f, 1.0f) != 0) {
            admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate((s8)o->unk1E2, (s8)o->act[3]);
        }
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
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0xE, 0.0f);
            t->unkB1E = 0;
            o->unkF4[0x21] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x4C, 1);
            break;
        case 1:
            o->unk92 += S16_ClampAbs(t->unkBD8, t->unkBDC);
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->unkF4[0x21] |= 1;
                choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(o);
                break;
            }
            if (t->unkB1E == 1 && Thing_TakeCandidateTarget(o) != 0) {
                request_spatial_actor_sound_bank12(o, 0xE, 0);
                if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
                    save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 2, 2);
                    break;
                }
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 2, 3);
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
