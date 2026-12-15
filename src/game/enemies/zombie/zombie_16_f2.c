/* FILE 2 ONLY | game > enemies > zombie > zombie_16_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"

extern EnemySet D_0071A030[];
extern u8 D_24B1D0;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act,
    s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void func_00679280(ActorF2 *a, s32 motion, s8 mode, f32 frame);
void emit_type_one_visual_effect(ActorF2 *a);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(ActorF2 *a, s32 found);
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
s32 f2_func_00688010(ActorF2 *a);
extern u32 D_0048AD90[];
void EvFlag_PutAsOurs(s32 id, s32 on);

static inline s32 EvFlagIsSet(s32 id) {
    u8 b = id;
    u32 word = D_0048AD90[b >> 5];
    return (word & (1 << (b & 0x1F))) != 0;
}
extern u8 D_007267C8[];
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void func_00679510();
void Thing_RotateVector(ActorF2 *t, f32 *v, f32 *out);
void func_005AE270(f32 radius, f32 *pos, ActorF2 *o, s32 kind);

/* Action handler for a hit reaction: step 0 starts motion 0x2C (when the timer at 0xE is set) or 0x21; step 1 runs the
   animation and, when it ends, enters action 4 step 1 (health left), 0xA (f2_func_00688010 true) or 0; when the motion
   reaches the frame in 0x10 the actor loses 500 health, down to 1, and the effect starts. */
void func_0067CB60(ActorF2 *a) {
    s16 value;

    a->unk546 = 0xC;
    a->unkCB0 |= 0x2000;
    if (a->unk540 <= 0) {
        a->unkCB0 |= 0x201;
        a->unk32 = 0xFF;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkE != 0) {
            func_00678E60(a, 0x2C, 0);
        } else {
            func_00678E60(a, 0x21, 0);
        }
        break;
    case 1:
        a->unk546 &= 0xFFDF;
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkCB0 &= ~0x2000;
            if (a->unk540 > 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 1);
            } else if (f2_func_00688010(a) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xA);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0);
            }
        } else if (a->unk10 != 0 && !(a->unk1E4 < (f32)a->unk10)) {
            a->unk10 = 0;
            value = a->unk540;
            if (value > 0) {
                a->unk540 = value - 0x1F4;
                if (a->unk540 <= 0) {
                    a->unk540 = 1;
                }
            }
            emit_type_one_visual_effect(a);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x18, step 1 waits for the flag of the actor's enemy set and takes its delay
   from the set, step 2 counts the delay down, and step 3 waits for the animation, turns the actor half a circle, starts
   motion 0 and saves its prior state. */
void func_0067F170(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 4;
        func_00678E60(a, 0x18, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (--a->unkE <= 0) {
            a->act[2]++;
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            a->rot[1] += -0x8000;
            func_00679370(a, 0, 0);
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the flag
   of the actor's enemy set, then shows the actor, starts the attached effect and takes its delay from the set; step 2
   counts the delay down and enters action 4 step 4. */
void func_0067F330(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 6;
        a->visible = 0;
        func_00679280(a, 0x2F, 0, (f32)(random_number(1) % 70));
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 0);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 4);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x42 and puts the actor at z 9410; step 1 waits for the flag of the actor's
   enemy set and takes its delay from the set; step 2 counts the delay down; step 3 clears flag 8, runs the animation
   and saves the actor's prior state when it ends. */
void func_0067F4E0(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC9E = 1;
        func_00679280(a, 0x42, 0, 0.0f);
        activate_actor_animation_track_banks(a);
        a->pos[2] = 0x24C2;
        break;
    case 1:
        a->unkC9E = 1;
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        }
        break;
    case 2:
        a->unkC9E = 1;
        if (--a->unkE <= 0) {
            a->act[2]++;
        }
        break;
    case 3:
        a->unkCB0 &= ~8;
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the flag of the actor's enemy set, then
   shows the actor, starts the attached effect and takes its delay in seconds from the set; step 2 counts the delay down
   and starts motion 3 for a time set by the byte at 0xBC9; step 3 runs the animation and counts down before handing
   over to the category control handler. */
void func_0067FCB0(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkBBD = 1;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        func_00678E60(a, 1, 0);
        break;
    case 1:
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        }
        break;
    case 2:
        if (--a->unkE <= 0) {
            a->act[2]++;
            a->unkE = ((ActorAltF2 *)a)->unkBC9 * 10;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
        break;
    }
}

/* Action handler: like func_0067FCB0 with the hiding step starting motion 0 and the effect started at the end of the
   delay; step 3 saves the actor's prior state when its time is up. */
void f2_func_00680AB0(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkBBD = 1;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        ((ActorAltF2 *)a)->unkBBB = 0;
        func_00678E60(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        }
        break;
    case 2:
        if (--a->unkE <= 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            a->unkE = ((ActorAltF2 *)a)->unkBC9 * 10;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set
   and publishes the action record; step 1 counts the delay down, then sets a time from the byte at 0xBC9, shows the
   actor and starts the attached effect and motion 6; step 2 saves the actor's prior state when its time is up. */
void func_006812C0(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        }
        break;
    case 1:
        if (--a->unkE <= 0) {
            a->act[2]++;
            a->unkE = ((ActorAltF2 *)a)->unkBC9 * 0x3C / D_24B1D0;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            func_00678E60(a, 6, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set
   and publishes the action record; step 1 counts the delay down, then shows the actor and either jumps to step 3 (room
   1, variant 1 with unk1E 1) or starts motion 3 with a time from the byte at 0xBC9; steps 2 to 5 run the animation and
   chain motion 3, motion 0x37 and the return to action 4 step 0xC. */
void func_00673030(ActorF2 *a) {
    s16 delay;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            delay = D_0071A030[a->unkBB0].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        }
        break;
    case 1:
        if (--a->unkE <= 0) {
            a->visible = 1;
            if (D_00306590.scenario == 1 && D_00306590.unk1C == 1 && D_00306590.unk1E == 1) {
                a->act[2] = 3;
                func_00678E60(a, 0x14, 0);
            } else {
                a->act[2]++;
                a->unkE = ((ActorAltF2 *)a)->unkBC9 * 0x3C / D_24B1D0;
                func_00679370(a, 3, 0);
                activate_actor_animation_track_banks(a);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 3, 0);
        }
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 0x37, 0);
        }
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
        }
        break;
    }
}

/* Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion
   0x33 at a random frame; step 1 waits for the flag of its enemy set, then sets the timer from the set; step 2 counts
   the timer down, raises the event flag and starts motion 0x34; step 3 waits for the animation, then enters action 1
   step 1. */
void func_00673560(ActorF2 *a) {
    s32 id;

    a->unk546 = 0xD;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        if (((ActorAltF2 *)a)->unkBC9 != 0) {
            if (EvFlagIsSet(((ActorAltF2 *)a)->unkBC9)) {
                a->act[2] = 3;
                func_00678E60(a, 0, 0);
                clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
                break;
            }
        }
        func_00679280(a, 0x33, 0, (f32)(s32)(random_number(1) % 0x50));
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            a->unkE = (s16)D_0071A030[a->unkBB0].unk41 * 0x3C / D_24B1D0;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            a->act[2]++;
            id = ((ActorAltF2 *)a)->unkBC9;
            if (id != 0) {
                if (!EvFlagIsSet(id)) {
                    EvFlag_PutAsOurs((u8)id, 1);
                }
            }
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
            func_00678E60(a, 0x34, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 1);
        }
        break;
    }
}
#ifdef NON_MATCHING

/* Probes the point 25 units ahead of the actor: by the interaction status read from the room masks it either advances the action to motion 0x34 or checks the probe result, hands over to the category control handler when nothing is hit, and finishes with a second probe from the actor's speed.
   Draft, 55 words off: the probe vectors sit at other stack slots (REG-ONLY, 4 attempts); next: array locals for the two vectors. */
void func_00683140(ActorF2 *a) {
    Vec3 probe;
    Vec3 hit;
    s32 status;

    a->unk546 = 5;
    a->unkC9E = 1;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(a->unkAD0);
    if (status == 1 || status == 6 || status == 5) {
        a->act[2]++;
        a->unk115 |= 1;
        func_00678E60(a, 0x34, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Thing_RotateVector(a, &probe.x, &hit.x);
    func_003404F0(&probe, (Vec3 *)a->pos, &hit);
    a->unkAB8 = 0;
    a->unkAB9 = 0;
    func_005AE270(50.0f, &probe.x, a, 4);
    if (a->unkAB8 != 0) {
        if (a->unkAB9 == 7) {
            a->act[2]++;
            a->unk115 |= 1;
            func_00678E60(a, 0x34, 0);
        }
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
    }
    probe.x = ((ActorAltF2 *)a)->unkD60[0];
    probe.y = ((ActorAltF2 *)a)->unkD60[1];
    probe.z = ((ActorAltF2 *)a)->unkD60[2];
    probe.x += ((ActorAltF2 *)a)->unkCC[0];
    probe.z += ((ActorAltF2 *)a)->unkCC[2];
    func_00615DB0(a, 5.0f, &probe.x, D_007267C8);
}
#endif

/* Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips
   ahead to step 2 (in room 1, variant 1 with unk1E 1) or starts motion 3 with a timer of 0xB4 over the frame divisor;
   step 1 counts the timer down and saves the prior state, step 2 starts motion 0x37 and step 3 enters action 4 step
   0xC. */
void func_00684960(ActorF2 *a) {

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        if (D_00306590.scenario == 1 && D_00306590.unk1C == 1 && D_00306590.unk1E == 1) {
            a->act[2] = 2;
            func_00679370(a, 3, 0);
        } else {
            a->unkE = 0xB4 / D_24B1D0;
            func_00679370(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        a->unkC55 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 0x37, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
        }
        break;
    }
}

/* Sets the actor's action 3: step 7 for kind 6 (rank 2), step 9 for kind 9 (rank 1), otherwise a step by the byte at 0x140
   (rank 1 or 2); the rank is stored at 0xBBB. */
void func_00686FB0(ActorF2 *a) {
    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unk4 == 6) {
        a->act[1] = 7;
        ((ActorAltF2 *)a)->unkBBB = 2;
    } else if (a->unk4 == 9) {
        a->act[1] = 9;
        ((ActorAltF2 *)a)->unkBBB = 1;
    } else {
        switch (a->unk140) {
        case 0:
            a->act[1] = 2;
            ((ActorAltF2 *)a)->unkBBB = 1;
            break;
        case 1:
            a->act[1] = 3;
            ((ActorAltF2 *)a)->unkBBB = 1;
            break;
        case 2:
            func_00679510(a);
            if (a->unkB37 == 0) {
                ((ActorAltF2 *)a)->unkBBB = 2;
            } else {
                ((ActorAltF2 *)a)->unkBBB = 1;
            }
            break;
        }
    }
}
