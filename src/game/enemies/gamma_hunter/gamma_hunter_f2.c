/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_f2.c */
/* Gamma hunter (type 23). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "message.h"
#include "actor_f2.h"

void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);

extern EnemySet D_0071A030[];
extern u8 D_00386310[];
void func_0057D780(Thing *t);

/* Starts motion 0x34 (restoring the actor's health if it was gone), then chooses its next state when the animation
   ends. */
void func_00581CB0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x34, 0.0f);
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
        }
        break;
    }
}

/* Saves the actor's state and moves it to action 1, picking its idle substate at random. */
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        if (FIELD(t, u8, 0x188) != 0) {
            if (random_number(1) % 10 < 3) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        } else {
            if (random_number(1) % 10 <= 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
    } else {
        t->act[1] = 0;
    }
    func_0057D780(t);
    t->unkC36 = 1;
}

/* Sets the actor's variant byte to a random 0 or 1 in a few selected states. */
void randomize_actor_family_secondary_variant_for_selected_states_candidate(DrawObjFull *o) {
    if (o->act[0] == 1) {
        switch (o->act[1]) {
        case 0:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        case 6:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        case 2:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        }
    } else if (o->act[0] == 3) {
        if (o->act[1] == 0) {
            o->act[3] = (u16)random_number(1) & 1;
        }
    }
}
