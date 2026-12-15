/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_f2.c */
/* Alpha hunter, MA-124 (type 22). */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "item.h"
#include "talkcond.h"

extern EnemySet D_0071A030[];
extern u8 D_00386310[];
extern f32 D_006F4DC0[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
s16 func_005EB980(ActorD *a, void *target);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorD *a, s16 err, s32 step);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(ActorD *a, s32 motion);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(ActorD *a, s32 motion);
void save_actor_60f710_state_transition_and_select_event_code_candidate(ActorD *a, s32 act, s32 step);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(ActorD *a);
void func_005F1D50(ActorD *a);
void func_005F1A50(ActorD *a, s32 x, s32 y);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorD *a, s32 mode, s8 slot);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorD *a, f32 *pos, s16 step);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(ActorD *a);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(ActorD *a);
s32 Thing_PickTarget(ActorD *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_005E3AF0(ActorD *a, s32 x);
s32 func_005F1230(ActorD *a);
void func_003404F0(f32 *out, f32 *a, f32 *b);
extern u8 D_0071A06E[];
extern u8 D_0071A071[];
extern void (*jtbl_0071CEE0[])(ActorD *a);
extern void (*jtbl_0071CF00[])(ActorD *a);
extern void (*jtbl_0071CF70[])(ActorD *a);
extern void (*jtbl_249B48[2])(ActorD *a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
extern u8 D_24B1D0;
void func_005F1950(ActorD *a, s32 flag);

void func_0057CB50(ActorD *a, s16 motion, f32 start, f32 blend);

/* Roaming step handler: step 0 starts motion 1 and picks a route goal. Step 1 keeps the goal fresh and turns toward the
   point at 0xC60, picks the next idle or roam action when the timer at 0xE runs out, and arms a reaction delay once it
   has a target. Step 2 waits out that delay and then starts the chase or goes back to step 1. */
void func_005EA840(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 1);
        activate_actor_animation_track_banks(a);
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
            turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
            if (Thing_PickTarget(a, 0xFA) != 0) {
                a->act[2]++;
                a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    case 2:
        wait = a->unkC - 1;
        a->unkC = wait;
        if (wait <= 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(a);
            } else {
                a->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    }
}

/* The same idle step handler for the kind that uses the func_005F0C30 motions; it picks its next target action when the
   timer runs out. */
void func_005EA9D0(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0);
        activate_actor_animation_track_banks(a);
        func_005E3AF0(a, 0);
        break;
    case 1:
        if (a->unkC != 0) {
            wait = a->unkC - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC = 0;
            }
        } else if (func_005F1230(a) != 0) {
            func_005E3AF0(a, 0);
            return;
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_005E3AF0(a, 1);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(a);
        }
        break;
    }
}

/* Glides the actor to a stored point over 20 steps with a motion, then restores the action bytes saved in the actor. */
void glide_actor_with_received_transform(ActorD *a) {
    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 3);
            activate_actor_animation_track_banks(a);
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 1);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Sets the actor's 0xC4A byte to 1 and runs the handler for its current step. */
void dispatch_step_5EB9D0(ActorD *a) {
    a->unkC4A = 1;
    jtbl_0071CEE0[a->act[1]](a);
}

/* Turn-and-play action: step 0 picks the heading to the target and starts motion 0x12, step 1 turns toward it between
   frames 6 and 15, step 2 waits for the animation and starts action 1 step 2. */
void turn_to_heading_then_play_motion(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s16 bearing = func_005EB980(a, a->target);

            a->unk10 = bearing + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x12);
        a->unk115 &= 0xFE;
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 15.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                    a->act[2]++;
                }
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        break;
    }
}

/* Step handler that turns during motion 0x13: step 0 picks the heading (measured to the target when byte 0xC42 is 2,
   otherwise from the stored bearing) and starts the motion, step 1 turns the actor between frames 8 and 22, and step 2
   waits for the motion to end and goes to action 1, step 2. */
void func_005EBB50(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x13);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 8.0f)) {
            if (dist <= 22.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x14, turning between frames 154 and 172. */
void func_005EBCA0(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x14);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 154.0f)) {
            if (dist <= 172.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x15, turning between frames 28 and 68; at the end it starts motion 0, turns the
   actor by another 0x5000 and picks its next action. */
void func_005EBDF0(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x15);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 28.0f)) {
            if (dist <= 68.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0);
            a->rot[1] += 0x5000;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(a);
        }
        return;
    }
}

/* The same turning handler with motion 0x1F, turning between frames 20 and 36. */
void func_005EC2E0(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = func_005EB980(a, a->target);

            a->unk10 = diff + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x1F);
        a->unk115 &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 20.0f)) {
            if (dist <= 36.0f &&
                turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        return;
    }
}

/* Sets flag 0x10 of the actor's enemy set, clears its 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5EC430(ActorD *a) {
    D_0071A030[a->unkBB0].unk45 |= 0x10;
    a->unkC4A = 0;
    jtbl_0071CF00[a->act[1]](a);
}

/* Starts a random or fixed motion, waits for the animation, then picks the next target action or an idle or roam
   state. */
void play_random_motion_then_choose_action(ActorD *a) {
    s32 motion;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkB37 != 0) {
            motion = 9;
        } else {
            motion = random_number(1) % 3 + 6;
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, motion);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                choose_actor_60f710_next_target_action_or_secondary_three_candidate(a);
            } else {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
            }
        }
        break;
    }
}

/* Step handler: step 0 starts motion 0x1D; step 1 runs func_005F1A50 after frame 100 while byte 0x174 is 1 and starts
   motion 0x22 when the animation ends; step 2 plays it out and goes to action 4, step 4 when its set's byte 0x44 is 1
   and step 2 otherwise. */
void func_005ECD50(ActorD *a) {
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x1D);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x22);
            break;
        }
        if (a->unk174 == 1 && !(a->unk1E4 <= 100.0f)) {
            func_005F1A50(a, 1, 0);
        }
        break;
    case 2:
        a->unk546 = 4;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (D_0071A030[a->unkBB0].unk43[1] == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(a, 4, 4);
                break;
            }
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 4, 2);
        }
        break;
    }
}

/* Step handler: step 0 sets byte 0xBBB to 2, switches off its set's timer in D_00386310 and starts motion 0xF, then
   0x10 over it; step 1 returns to action 1 when the animation ends. While byte 0x174 is 1 it also runs func_005F1D50
   after frame 56. */
void func_005ED810(ActorD *a) {
    a->unkCB0 |= 1;
    a->unk546 = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 2;
        D_00386310[a->unkBB0] = 0xFF;
        a->unkC4C = 0;
        if (a->unkC == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xF);
        } else {
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0xF);
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x10);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 0);
            break;
        }
        if (a->unk174 == 1 && !(a->unk1E4 <= 56.0f)) {
            func_005F1D50(a);
        }
        break;
    }
}

/* Entry action with steps 0, 1 and 3: starts motion 0xE, then waits until its enemy set's timer (D_00386310) is off,
   restores its health from its enemy set's maximum and starts action 4 step 3. */
void start_slot_restore_action(ActorD *a) {
    a->unkCB0 |= 1;
    a->unk546 = 4;
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 1;
        if (a->unkC == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xE);
        } else {
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0xE);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (D_00386310[a->unkBB0] == 0xFF) {
            D_0071A030[a->unkBB0].unk45 = 0;
            a->unk540 = D_0071A030[a->unkBB0].maxHp;
            D_0071A030[a->unkBB0].hp = D_0071A030[a->unkBB0].maxHp;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 4, 3);
        }
        break;
    case 3:
        a->act[2] = 1;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xE);
        a->unkBB8.byte[3] = 1;
        func_005F1A50(a, 1, 1);
        a->unk174 = 1;
        break;
    }
}

/* The same step handler with byte 0xBBB = 1 and motions 0xE and 0x11. */
void func_005EDAD0(ActorD *a) {
    a->unkCB0 |= 1;
    a->unk546 = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 1;
        D_00386310[a->unkBB0] = 0xFF;
        a->unkC4C = 0;
        if (a->unkC == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xE);
        } else {
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0xE);
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 0);
            break;
        }
        if (a->unk174 == 1 && !(a->unk1E4 <= 56.0f)) {
            func_005F1D50(a);
        }
        break;
    }
}

/* Clears the actor's 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5EDE50(ActorD *a) {
    a->unkC4A = 0;
    jtbl_0071CF70[a->act[1]](a);
}

/* Hides the actor and sets its flags. */
void reset_hidden_state_flags(ActorD *a) {
    a->visible = 0;
    a->unk546 = 0x1F;
    a->unk32 = 0xFF;
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
}

/* Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay
   in seconds, then plays out the animation and chooses an idle or roam state. */
void wait_then_idle_action(ActorD *a) {
    s16 steps;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        a->unkC9E = 1;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x20);
        break;
    case 1:
        a->unkC9E = 1;
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            steps = D_0071A030[a->unkBB0].unk41;
            a->unkE = steps * 60 / D_24B1D0;
            func_005F1950(a, 1);
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 2:
        a->unkC9E = 1;
        if (--a->unkE <= 0) {
            a->act[2]++;
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 3:
        a->unkCB0 &= ~8;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBBC.byte[1] = 0;
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
        }
        break;
    }
}

/* Clears the actor's 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5EFB70(ActorD *a) {
    a->unkC4A = 0;
    jtbl_249B48[a->act[1]](a);
}

/* One-shot entry state: hides the actor, copies its enemy set's byte 0x43 to 0x24 and the low 3 bits of 0x41 to 0x3E,
   restarts its motion, looks up its route node and switches to action 7 step 3. */
void enter_route_node_state_with_rotation(ActorD *a) {
    s32 off;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        D_0071A030[a->unkBB0].unk23[1] = D_0071A030[a->unkBB0].unk43[0];
        /* match: the members of D_0071A030 (unk3B[3], unk41) give one different instruction here. */
        off = a->unkBB0 * 0x60;
        *(s16 *)&D_0071A06E[off] = D_0071A071[off] % 8;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0);
        activate_actor_animation_track_banks(a);
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x1E);
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->act[0] = 7;
        a->act[1] = 3;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already
   the actor's motion, in which case it only advances the animation tracks. */
void func_005F0D60(ActorD *a, s32 motion, f32 start) {
    f32 blend = 10.0f;

    if (a->unk520 != motion) {
        if (a->act[0] == 5 && a->act[1] == 5 && motion == 4) {
            blend = 0.0f;
        }
        func_0057CB50(a, motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}
