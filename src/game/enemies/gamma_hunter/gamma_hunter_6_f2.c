/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_6_f2.c */
/* Gamma hunter (type 23). */

#include "common.h"
#include "thing.h"

/* The gamma hunter's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x188];
    u8 unk188;               /* 0x188: not 0: it moves in another way, with motions of its own */
} GammaHunter;

extern u8 D_0023BF7C; /* frames per game frame */
extern void (*D_00718460[])(Thing *t); /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Action 1. Looks at the players and the enemies and runs the step. */
void func_0057EBA0(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x11);
    D_00718460[t->act[1]](t);
}

/* Action 1, step 2. Turns on the spot to one side, with the motion for that side and way of moving, until its wait ends
   (then it idles) or it finds a target. */
void primary_one_state2_signed_fixed_yaw_step_with_timeout_candidate(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (((GammaHunter *)t)->unk188 != 0) {
            if (t->act[3] != 0) {
                t->unk9A = D_0023BF7C * -0xB6;
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 9, 0.0f);
            } else {
                t->unk9A = D_0023BF7C * 0xB6;
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0xA, 0.0f);
            }
        } else if (t->act[3] != 0) {
            t->unk9A = D_0023BF7C * -0xA3;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 7, 0.0f);
        } else {
            t->unk9A = D_0023BF7C * 0xA3;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 8, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        left = t->unkE - 1;
        t->unkE = left;
        if (left < 0) {
            reset_actor_family_to_primary_one_with_random_idle_choice_candidate(t);
        } else if (Thing_PickTarget(t, 250) != 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
