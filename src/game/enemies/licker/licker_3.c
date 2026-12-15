/* BOTH GAMES | game > enemies > licker > licker_3.c */
/* Licker (type 0): picking its next action, and starting its motions and actions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

s32 start_room23_mask_action(Thing *t);
s8 pick_response_action(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void func_005F0900(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Picks the next action toward its target, unless scenario 2 wants it elsewhere (start_room23_mask_action). It idles
   when the target holds its interest too little (unkBF8 under 250). It leaves or takes up its resting motions 4 and 5
   first (act[2] 10 or 12), and turns first (step 4) when a target within 130 is behind it. */
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t) {
    if (start_room23_mask_action(t)) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
        return;
    }
    if (pick_response_action(t) < 0) {
        return;
    }
    if (t->act[0] == 1 && t->act[1] != 2 && t->act[1] != 13 && (t->unk520 == 4 || t->unk520 == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == 2 && (t->act[1] == 1 || t->act[1] == 2) && t->unk520 != 4 && t->unk520 != 5) {
        t->act[2] = 12;
    } else if (t->act[0] == 1) {
        if (t->unkBD4 < 130.0f && (t->unkBD8 < -0x4000 || t->unkBD8 > 0x4000)) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
    }
    func_005F0900(t);
    t->unkC36 = 7;
}

/* Starts an action at a step. */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005F0900(t);
    t->unkC36 = 7;
}

/* Starts a motion, with a blend of -6 into 0x15 to 0x17 and of 10 frames in action 1, except from a few motions. A
   motion that is playing already plays on. */
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == 1 && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF && cur != 0x10 && cur != 0x11 &&
                   cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

#ifdef VERSION_F2
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion,
                                                                                     f32 start);
#endif
/* Each game has its own function that starts a licker's motion. */
#define START_MOTION VER(request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810, \
                         request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40)

/* The stages act[2] 10 to 13 that several steps share. 10 and 11 play motion 0x15, which leaves the resting motions. 12
   and 13 play 0x16 (on the ceiling 0x17) up to frame 22, which takes them up. Then the step itself starts (act[2]
   0). */
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        START_MOTION(t, 0x15, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 12:
        t->act[2]++;
        switch (t->unkBA3) {
        case 0:
            START_MOTION(t, 0x16, 0.0f);
            break;
        case 1:
            START_MOTION(t, 0x16, 0.0f);
            break;
        case 2:
            START_MOTION(t, 0x17, 0.0f);
            break;
        }
        break;
    case 13:
        if (t->layers[0].unk0 == 22.0f) {
            t->act[2] = 0;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_15_f2.c. */
/* Idles, unless scenario 2 wants it elsewhere (start_room23_mask_action): action 1 at step 0, or from there at random
   at step 0, 1, 2 or 3. It leaves its resting motions 4 and 5 first (act[2] 10). */
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t) {
    if (start_room23_mask_action(t)) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (random_number(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->unkBA0 = 1;
            break;
        case 3:
            t->unkBA0 = 2;
            break;
        case 4:
        case 5:
            t->unkBA0 = 3;
            break;
        default:
            t->unkBA0 = 0;
            break;
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    if (t->unk520 == 4 || t->unk520 == 5) {
        t->act[2] = 10;
    }
    func_005F0900(t);
    t->unkC36 = 7;
}

/* Clears the byte at 0xD33 and the six halfwords at 0xD36 (File 2: 0x18 higher). */
void clear_actor_61c3e0_compact_tracking_history_fields(Thing *t) {
    FIELD(t, s16, VER(0xD3A, 0xD52)) = FIELD(t, s16, VER(0xD3C, 0xD54)) = FIELD(t, s16, VER(0xD3E, 0xD56)) =
        FIELD(t, s16, VER(0xD40, 0xD58)) = FIELD(t, s16, VER(0xD36, 0xD4E)) = FIELD(t, s16, VER(0xD38, 0xD50)) =
            FIELD(t, u8, VER(0xD33, 0xD4B)) = 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_3_f2.c. */
/* Goes on after a hit. Without health, or with unkC2E at 1000, it goes down (action 4, step 4); after motion 0x21 it
   goes to action 1, step 13; else it picks its next action. */
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 4);
    } else if (t->unk520 == 0x21) {
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0xD);
    } else {
        choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
    }
}
