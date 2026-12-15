// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_7_f2.c */
/* File 2 action states of the opponent characters (two-step states: step 0 starts the motion, step 1 waits for it). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

extern EnemySet D_0071A030[];
extern u8 D_00386310[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, f32 start, s32 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
void func_0057E760(Thing *t, s32 a);

/* Gets the character up: plays the get-up motion 0x31, refills its health when it is empty and reports that, then picks
   the next state when the motion ends. Past frame 80 of the motion func_0057E760 gets 2 instead of 0. */
void Thing_RunRevive(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 0x31);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (!(t->layers[0].unk0 <= 80.0f)) {
            next = 2;
        }
        break;
    }
    func_0057E760(t, next);
}

/* Same as the get-up state, for the variant that first turns the character around when it came from motion 0x2C and
   plays motion 0x2E. */
void Thing_RunReviveTurn(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x2C) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 0x2E);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (!(t->layers[0].unk0 <= 80.0f)) {
            next = 2;
        }
        break;
    }
    func_0057E760(t, next);
}
