/* BOTH GAMES | game > enemies > giant spider > giant_spider_3.c */
/* GAME.BIN: actor phase functions of the roster actors (6c, 6d, 6edec0) and the fixed scene sound tasks */

#include "common.h"
#include "thing.h"
#include "ver.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern f32 D_006F4DC8[][3];
extern u8 D_0023BF7C;

void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

/* Starts motion 0xE, then moves the actor to action 4, substate 4 or 5 by its health when the animation ends. */
void advance_actor_6d_descriptor_fourteen(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 4);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 5);
            }
        }
        break;
    }
}

/* While the actor has a target, plays motion 0xC with a contact descriptor, then chooses its next peer interaction
   state. */
void advance_actor_6d_descriptor_twelve(Thing *t) {
    u8 profile;

    if (t->target != NULL) {
        t->unk54A |= 8;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xC, 0.0f);
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x80, 1);
            break;
        case 1:
            profile = t->unkBA1;
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
                t->unk12 = 0x12C / D_0023BF7C;
            }
            break;
        }
    }
}
