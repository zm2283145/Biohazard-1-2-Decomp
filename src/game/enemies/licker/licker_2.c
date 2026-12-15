/* BOTH GAMES | game > enemies > licker > licker_2.c */
/* GAME.BIN: the enemies' action handlers (the 0x5FA, 0x6055E0, 0x60BD20, 0x60F710 and 0x61C3E0 groups among them): the
   dispatchers that jump through a table by the action or sub-action, and the handlers that tick one sub-action. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

extern u8 D_0071A075[];
extern void (*jtbl_006DBC20[])(Thing *t);
extern void (*jtbl_006DBC30[])(Thing *t);
extern void (*jtbl_006DBC50[])(Thing *t);
extern void (*jtbl_006DBC80[])(Thing *t);

/* Action 2 of a 0x61C3E0 actor: on the first step shows it at full colour, then runs the handler for its
   sub-action. */
void dispatch_actor_61c3e0_primary_two_and_tick_merged_motion18_19_action_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC20[t->act[1]](t);
}

/* Action 4 of a 0x61C3E0 actor: on the first step shows it at full colour and clears its alignment mode (0xBA3), then
   runs the handler for its sub-action. */
void dispatch_actor_61c3e0_primary_four_and_tick_merged_ground_recovery_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkBA3 = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC50[t->act[1]](t);
}

/* Action 3 of a 0x61C3E0 actor: sets bit 0x10 of its set record, on the first step shows it at full colour, then runs
   the handler for its sub-action. */
void dispatch_actor_61c3e0_primary_three_and_tick_merged_recoil_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC30[t->act[1]](t);
}

/* Action 5 of a 0x61C3E0 actor: sets its 0x301 flags, on the first step restores its full colour, then runs the
   handler for its sub-action. */
void dispatch_actor_61c3e0_primary_five_and_tick_merged_owner_activation_wait_candidate(Thing *t) {
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC80[t->act[1]](t);
}
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
extern f32 D_006F4DC8[][3];

/* Plays attack motion 0x18 or 0x19 (by act[3]) with its contact descriptor, then picks the next action. */
void func_005EDBB0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x18, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 4, 1);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x19, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 5, 1);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            t->parts[33] |= 1;
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        break;
    case 0xC:
        t->act[2] = 0;
        break;
    }
}
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(Thing *t);
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];

/* Puts the actor on its surface height and plays motion 0x29 (turned half round when it was in motion 0x23), then
   picks the next action by its health. */
void func_005EEC80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x23) {
            t->rot[1] += -0x8000;
        }
        t->pos[1] = FIELD(t, f32, 0xD2C);
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(t);
        }
        break;
    }
}

/* Waits in its idle motion until its set record is released (D_0071A05E), then, on the console that owns the room,
   tells the others and starts idling. */
void func_005EF5A0(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch (t->unkBA3) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)) {
            if (D_0071A05E[t->set * 0x60] != 0) {
                t->unkC2B = 0;
                D_0071A05A[t->set * 0x60] = 0;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t);

/* Plays a reaction motion (0x1F + act[3]), then picks the next action by health. */
void func_005EE410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, t->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(t);
        }
        break;
    }
}
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

extern u8 D_0023BF7C;

void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *t);
extern f32 D_006F4DC0[][3];

/* Plays the idle motion for the actor's alignment mode (0xBA3) once, then picks the next action. */
void tick_actor_61c3e0_primary_one_secondary_eight_motion_completion_selection_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->unkBA3) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Side steps with motion 0xB or 0xA (by act[3]) until the wait ends, then picks the next action. */
void tick_actor_61c3e0_primary_one_secondary_nine_timed_opposite_side_step_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Idles until the wait, counted in loops of the motion, ends or a target comes into range. */
void tick_actor_61c3e0_primary_one_secondary_zero_idle_loop_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->unkBA3) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(t);
        }
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}
s16 S16_ClampAbs(s16 v, s16 limit);

void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

/* Side steps with motion 0xA or 0xB (by act[3]) while turning toward the target, until the wait ends. */
void tick_actor_61c3e0_primary_one_secondary_seven_bearing_side_step_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unkBDA);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Turns the actor toward its target with motion 0xC or 0xD until it nearly faces it or the wait ends, then moves to
   the sub-action saved in act[3]. */
void tick_actor_61c3e0_primary_one_secondary_four_target_bearing_alignment_candidate(Thing *t) {
    s16 n;

    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = D_0023BF7C * 585;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}
