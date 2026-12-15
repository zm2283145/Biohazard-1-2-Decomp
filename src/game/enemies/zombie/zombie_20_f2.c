/* FILE 2 ONLY | game > enemies > zombie > zombie_20_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "ver.h"

void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);
void func_005E94F0(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(void *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, u8 a);

s8 tick_actor_animation_tracks_candidate(ActorF2 *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *t, s32 act,
    s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *t);
void func_005E90D0(ActorF2 *t, s32 act, s32 step);
void func_005E8D90(ActorF2 *t);
void func_005E9730(ActorF2 *t, u8 a, u8 b);
void func_00687650(ActorF2 *t, u8 a, u8 b);
void move_actor_by_rotated_offset(Thing *t, f32 range, f32 *target, f32 *offset);
extern f32 D_0071CD50[];
s32 f2_func_00687AD0(ActorF2 *a);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);

/* A list of three ids. */
typedef struct {
    u16 v[3];
} IdList3;
extern IdList3 D_249DF0;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);

/* Sets the actor's flags and a 90-frame wait, starts its motion and picks its scene program. */
void func_005E7B10(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->act[2]++;
    t->unkE = 0x5A;
    func_005E94F0(t, 1, 0);
    activate_actor_animation_track_banks(t);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, FIELD(t, u8, 0xAD0));
}

/* Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads
   nowhere, its usual choice for bank 0, otherwise through the door. */
void func_005E7B80(ActorF2 *t) {
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    t->unk546 = 0xF;
    t->unk32 = 0xFF;
    t->unkCB0 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(t->unkAD0, &bank, &id, &unused) == 0) {
            func_005E90D0(t, 5, 1);
            return;
        }
        if (bank == 0) {
            func_005E8D90(t);
            return;
        }
        func_005E9730(t, id, t->unkAD0);
    }
}

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion. */
void func_005E7D40(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->act[2]++;
    t->unkE = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Starts motion 5 and moves the enemy toward the point at 0xABC by the offset D_0071CD50, unless it is within 5 units
   of it. */
void func_005E7F20(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    t->unkC94 |= 0x201;
    t->act[2]++;
    t->parts[33] &= 0xFE;
    func_005E94F0(t, 5, 0);
    move_actor_by_rotated_offset(t, 5.0f, &FIELD(t, f32, 0xABC), D_0071CD50);
}

/* Ticks the actor's animation and, unless f2_func_00687AD0 takes over, turns it toward the point at 0xC60 and routes it
   to its handler once it is within 50 units of that point. */
void func_00677100(ActorF2 *a) {
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (f2_func_00687AD0(a) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        if (func_00615C30(a->unkC60, a->pos, 50.0f) != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
    }
}

/* Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads
   nowhere, its usual choice for bank 0, otherwise through the door. */
void func_00682E20(ActorF2 *t) {
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    t->unk546 = 0xF;
    t->unk32 = 0xFF;
    t->unkCB0 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(t->unkAD0, &bank, &id, &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        func_00687650(t, id, t->unkAD0);
    }
}

/* Picks a random variant, puts the actor in action 1 with its saved substate and publishes the change. */
void func_00684DF0(Thing *t) {
    if (random_number(1) & 1) {
        t->unkBA0 = 0;
    } else {
        t->unkBA0 = 1;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Picks a random id from a fixed list for the actor; a pick is returned 100 lower, 0 means none. */
s32 func_00679430(Thing *t) {
    IdList3 list = D_249DF0;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}
