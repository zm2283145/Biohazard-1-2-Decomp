/* BOTH GAMES | game > enemies > giant spider > giant_spider_2.c */
/* Giant spider (type 7): starting its motions and actions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C; /* frames per game frame */

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void init_action_wait_timers(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* Starts a motion, blending into it over 5 frames in action 1 (except from 2, 3, 5, 0xC, 0x11 and 0x16). Leaving motion
   0xC, 0x11, 0x18 or 0x1B, which end facing the other way, turns it round. A motion that is playing already plays
   on. */
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == 1 && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 && cur != 0xC) {
            blend = 5.0f * D_0023BF7C;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts an action at a step. */
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    init_action_wait_timers(t);
    t->unkC36 = 7;
}

/* Starts what follows a hit that takes it down. On the floor that is action 4: step 0 after the hardest hit (parts2[0]
   2), else step 5 dead or 3 alive. From a wall or the ceiling it is action 3, step 1 or 2. */
void select_actor_6d_classified_response_state_from_alignment_and_health_candidate(Thing *t) {
    switch (t->unkBA3) {
    case 0:
        if (t->parts2[0] == 2) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 4;
            if (t->hp <= 0) {
                t->act[1] = 5;
            } else {
                t->act[1] = 3;
            }
        }
        break;
    case 1:
        t->act[0] = 3;
        t->act[1] = 1;
        break;
    case 2:
        t->act[0] = 3;
        t->act[1] = 2;
        break;
    }
}

/* Starts its walking motion (1) for k 1 or 4, else its standing one (0). */
void select_actor_6d_descriptor_one_for_modes_one_or_four_candidate(Thing *t, s8 k) {
    switch (k) {
    case 1:
    case 4:
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        break;
    default:
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0, 0.0f);
        break;
    }
    activate_actor_animation_track_banks(t);
}

/* Starts what follows a hit. Without health it goes down. The hardest hit (parts2[0] 2) knocks it over (action 4, step
   0) or off its wall or ceiling (action 3, step 1 or 2); any other makes it flinch (action 3, step 0). */
void select_actor_6d_unclassified_response_state_with_health_fallback_candidate(Thing *t) {
    if (t->hp <= 0) {
        select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
        return;
    }
    if (t->parts2[0] == 2) {
        switch (t->unkBA3) {
        case 0:
            t->act[0] = 4;
            t->act[1] = 0;
            break;
        case 1:
            t->act[0] = 3;
            t->act[1] = 1;
            break;
        case 2:
            t->act[0] = 3;
            t->act[1] = 2;
            break;
        }
    } else {
        t->act[0] = 3;
        t->act[1] = 0;
    }
}
