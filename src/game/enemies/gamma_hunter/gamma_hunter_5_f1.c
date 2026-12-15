/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_5_f1.c */
/* GAME.BIN: more action states: the players' played and held motions (actions 0x25, 0x30, 0x31, 0x34, 0xA0) and the
   interrupts on control loss, and the enemies' motion steps, chases, retreats and hidden waits. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
extern u8 D_0023BF7C;
s32 Thing_TakeCandidateTarget(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Plays motion 0x13 with a contact descriptor; returns to action 1 when it ends, or takes a candidate target and
   moves on when its flag is set. */
void primary_two_state3_contact_descriptor13(Thing *o) {
    if (o->target != NULL) {
        o->unkBA5 = 1;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->parts[33] &= 0xFE;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x13, 0.0f);
            o->unkB1E = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x68, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, 3);
            } else if (o->unkB1E == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 2, 4);
                }
            }
            break;
        }
        if (o->act[0] != 2) {
            FIELD(o, s16, 0xC) = 0x168 / D_0023BF7C;
        }
    }
}

/* Plays motion 0x18 with a contact descriptor; returns to action 1 when it ends, or takes a candidate target and
   moves on when its flag is set. */
void primary_two_state5_contact_descriptor18(Thing *o) {
    if (o->target != NULL) {
        o->unkBA5 = 1;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->parts[33] &= 0xFE;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x18, 0.0f);
            o->unkB1E = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x69, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, 3);
            } else if (o->unkB1E == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 2, 6);
                }
            }
            break;
        }
        if (o->act[0] != 2) {
            FIELD(o, s16, 0xC) = 0xB4 / D_0023BF7C;
        }
    }
}
