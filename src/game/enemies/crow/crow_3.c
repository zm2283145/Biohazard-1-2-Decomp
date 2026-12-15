/* BOTH GAMES | game > enemies > crow > crow_3.c */
/* The crow (enemy type 5): changing its motion and choosing its next step. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */
extern s8 D_006D8030[][3];      /* four rounds of three resting steps */

void func_005B4600(Thing *t, s32 motion, f32 start);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
void initialize_variant_e_transition_counters_candidate(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
    f32 blend);
/* Starts motion from frame start, unless it is the current one, with a blend of -5 (action 1, step 11) or 5 (the rest
   of action 1) per game frame, none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
/* The blend for the action t is in: -5 or 5 per game frame for action 1, else blend. */
static inline f32 Mot_ActionBlend(Thing *t, f32 blend) {
    if (t->act[0] == 0) {
        return blend;
    }
    if (t->act[0] == 1) {
        if (t->act[1] == 11) {
            f32 k = -5.0f;
            blend = k * (f32)(u32)D_0023BF7C;
        } else {
            f32 k = 5.0f;
            blend = k * (f32)(u32)D_0023BF7C;
        }
    } else if (t->act[0] == 5) {
    }
    return blend;
}

void func_005B4600(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, Mot_ActionBlend(t,
            blend));
    }
}
#pragma opt_propagation reset
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_30_f2.c. */
/* Goes on to another step of action 1: from steps 0 to 6 one or two on, at random, in the round of three that unkB9F
   picks; from 7 up, step 9. Tells the other players. */
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t) {
    s8 i;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->unkBA0 = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->unkBA0 = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    initialize_variant_e_transition_counters_candidate(t);
    t->unkC36 = 1;
}

/* With a target: takes off (action 1, step 7), or rests on when its count for the target (unkBF8) is under 250 and
   unk12 is clear. */
void choose_variant_e_state7_or_rotate_followup_candidate(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unk12 == 0 && t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        rotate_variant_e_followup_state_using_category_cycle_candidate(t);
        return;
    }
    t->unkBA0 = 7;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[3] = 0;
    t->act[2] = 0;
    initialize_variant_e_transition_counters_candidate(t);
    t->unkC36 = 1;
}

/* Starts action act at step, keeps the old pair in unkBE8 and tells the other players. */
void set_variant_e_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    initialize_variant_e_transition_counters_candidate(t);
    t->unkC36 = 1;
}
