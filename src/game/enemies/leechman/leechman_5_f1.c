/* FILE 1 ONLY | game > enemies > leechman > leechman_5_f1.c */
/* Leechman (type 27): picking its next action, and starting its motions and actions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"

/* A vector that is copied as a whole, float by float. */
typedef struct {
    f32 v[3];
} ThingV3;

/* The leechman's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[VER(0xD2C, 0xD44)];
    s16 wait;                /* 0xD2C (File 2: 0xD44): frames before it leaves its room */
    s16 unkD2E;              /* 0xD2E (File 2: 0xD46) */
} Leechman;

extern u8 D_0023BF7C; /* frames per game frame */
extern ThingV3 D_006D7008;

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a,
                                                                         f32 far);
s32 Thing_GetPlayerBackAngle(Thing *t, s8 p);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(Thing *t);
s32 test_related_actor_flag_admission_then_apply_request_8000_value_hundred(Thing *t);
s32 decide_room_resource_action_from_owner_peer_presence_and_candidate_rooms(Thing *t);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit,
                                                                  f32 *normal);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(Thing *t);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 act, s32 step);
void func_0059F200(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void or_primary_animation_track_flags_82(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts a motion, blending into it over 40 frames except into 5 (and from it into 6), 0xF to 0x16, 0x21 and 0x22.
   Walking (2, 3) into 0 or 0xE sets two flags of the motion layer first. A motion that is playing already plays on. */
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion,
                                                                                         f32 start) {
    f32 blend = 40.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 5 || motion == 0x21 || motion == 0x22) {
            blend = 0.0f;
        } else if (motion >= 15 && motion <= 22) {
            blend = 0.0f;
        } else if (motion == 6 && cur == 5) {
            blend = 0.0f;
        }
        if ((cur == 2 || cur == 3) && (motion == 14 || motion == 0)) {
            or_primary_animation_track_flags_82(t);
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Idles (action 1), or leaves its room (step 11) when it should. From one idle step it picks the next: step 0, 1 and 2
   one time in 16 each, else 3. From another step it starts at 0, with the motion that leads there from the old one, and
   waits a minute before it leaves. */
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    ((Leechman *)t)->unkD2E = 0;
    if ((s8)decide_room_resource_action_from_owner_peer_presence_and_candidate_rooms(t)) {
        save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 0xB);
        return;
    }
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        switch (random_number(1) & 0xF) {
        case 0:
            t->unkBA0 = 0;
            break;
        case 1:
            t->unkBA0 = 1;
            break;
        case 2:
            t->unkBA0 = 2;
            break;
        default:
            t->unkBA0 = 3;
            break;
        }
    } else {
        ((Leechman *)t)->wait = 3600 / D_0023BF7C;
        t->unkBA0 = 0;
        switch (t->unk520) {
        case 0xE:
        case 0x12:
        case 0x16:
            t->act[2] = 10;
            break;
        case 3:
            t->act[2] = 5;
            break;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0059F200(t);
    t->unkC36 = 1;
}

/* Picks the next action toward its target: an attack (action 2) when it may and the target is in reach, else going for
   it (action 1, step 5, or 4 within 100), after a turn (step 6) when the target is behind it. Idles when it no longer
   finds a target or an item to go for. */
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    ThingV3 off = D_006D7008;
    DrawObjFull *p = t->target;

    if (p == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((u8)refresh_related_target_and_resource_choice_then_return_either_success_candidate(t) == 0) {
        choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        return;
    }
    if (t->act[0] == 1 && t->act[1] == 8) {
        return;
    }
    if ((p->unkBA0 & 0x20000000) && t->unkBD4 <= 350.0f &&
        query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
            t, off.v, (s16)Thing_GetPlayerBackAngle(t, p->kind), hit, normal) == 2) {
        save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 0xE);
        return;
    }
    if (test_related_actor_flag_admission_then_apply_request_8000_value_hundred(t)) {
        if (flAbs(p->unk38[1] - t->pos[1]) < 20.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else {
            t->act[0] = 2;
            t->act[1] = 0;
        }
    } else if (test_and_apply_related_actor_interaction_admission_candidate(t, p, 0x8000, 0x15, 350.0f)) {
        if (t->unkBE8[0] != 2 && *(s16 *)t->unkC == 0) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if (!(t->unkBD4 <= 100.0f)) {
            t->act[0] = 1;
            t->act[1] = 5;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
    } else if (!(t->unkBD4 <= 100.0f)) {
        t->act[0] = 1;
        t->act[1] = 5;
    } else {
        t->act[0] = 1;
        t->act[1] = 4;
    }
    if (t->unk520 == 0xE || t->unk520 == 0x12 || t->unk520 == 0x16) {
        if (t->act[0] == 1 && (t->act[1] == 0 || t->act[1] == 4)) {
            t->act[2] = 10;
        }
    } else if (t->act[0] == 1 && (t->act[1] == 4 || t->act[1] == 5) && (t->unkBD8 < -0x4000 || t->unkBD8 > 0x4000)) {
        t->act[0] = 1;
        t->act[1] = 6;
    }
    if (t->act[0] == 2) {
        ((Leechman *)t)->unkD2E = 0;
    }
    func_0059F200(t);
    t->unkC36 = 1;
}

/* Starts an action at a step. */
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0059F200(t);
    t->unkC36 = 1;
}
