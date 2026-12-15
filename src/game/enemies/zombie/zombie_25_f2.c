/* FILE 2 ONLY | game > enemies > zombie > zombie_25_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "actord.h"
#include "vu0.h"

void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);
void func_00678E60(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
    s32 step);

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion 0. */
void f2_func_00682FC0(Thing *t) {
    t->unk32 = 0xFF;
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    t->unkE = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Plays the motion out with flag 0x20 of unk54A off, then sends the enemy to action 1, substate 0x24. */
void func_0067AA80(Thing *t) {
    t->unk54A &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x24);
        t->unkC94 &= ~0x2000;
    }
}
