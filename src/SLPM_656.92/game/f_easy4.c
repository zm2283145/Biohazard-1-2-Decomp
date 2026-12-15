#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

/* Memory the symbol lists do not name, read by absolute address. */
#define D_003137BC (*(u16 *)0x3137BC)
#define D_003137BA (*(u16 *)0x3137BA)
#define D_003137BE (*(u16 *)0x3137BE)

typedef struct {
    u8 padC44[0xC44];
    f32 doorPos[3]; /* 0xC44 */
    u8 padC50[0xC5C - 0xC50];
    s16 doorTurn; /* 0xC5C */
} ActorDoorF2;

typedef struct {
    u8 padC50[0xC50];
    f32 slide; /* 0xC50 */
} ActorSlideF2;

typedef struct {
    u8 padFB8[0xFB8];
    s16 unkFB8; /* 0xFB8 */
    s8 unkFBA; /* 0xFBA */
} ActorLocalF2;

extern u8 D_24B1D0;
extern s32 D_0048FE74[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
f32 flAbs(f32 x);
u16 func_001ADEF0(s32 n);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
void func_0069E9E0(ActorF2 *a, s32 x);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void or_primary_animation_track_flags_82(ActorF2 *a);
void func_00679280(ActorF2 *a, s32 motion, s8 mode, f32 frame);
void emit_type_one_visual_effect(ActorF2 *a);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate();
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
s32 f2_func_00688010(ActorF2 *a);
s32 Char_StepToDoorSpot(ActorF2 *o, u8 how);
s32 is_locally_controlled_actor(ActorF2 *a);
void func_0058E9B0(ActorF2 *a);

/* Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the actor's row flag, then shows the actor, starts the attached effect and takes its delay from the row; step 2 counts the delay down and starts motion 3 for a time set by the byte at 0xBC9; step 3 runs the animation and counts down before handing over to the category control handler. */
void func_0067FCB0(ActorF2 *a) {
    s16 left;
    u8 who;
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
        who = a->unkBB0;
        if (D_0071A05E[who * 0x60] != 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1, delay, who);
        }
        break;
    case 2:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[2]++;
            a->unkE = ((ActorAltF2 *)a)->unkBC9 * 10;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
        break;
    }
}

/* Action handler: like func_0067FCB0 with the hiding step starting motion 0 and the effect started at the end of the delay; step 3 saves the actor's prior state when its time is up. */
void f2_func_00680AB0(ActorF2 *a) {
    s16 left;
    u8 who;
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
        who = a->unkBB0;
        if (D_0071A05E[who * 0x60] != 0) {
            a->act[2]++;
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1, delay, who);
        }
        break;
    case 2:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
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
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise step 0 remembers the door spot from the actor's members and steps toward it, later steps keep stepping, then start motion 0x1017 and wait for it, and step 0xFF restarts the action with motion 0x2050. */
void func_0064C340(ActorF2 *a) {
    a->unk546 |= 0x17;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x21;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        ((ActorDoorF2 *)a)->doorPos[0] = a->unkABC[0];
        ((ActorDoorF2 *)a)->doorPos[2] = a->unkABC[2];
        ((ActorDoorF2 *)a)->doorPos[1] = a->pos[1];
        ((ActorDoorF2 *)a)->doorTurn = a->unkAC8;
        Char_StepToDoorSpot(a, 3);
        break;
    default:
        if (Char_StepToDoorSpot(a, 3)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1017, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, a->unkBC0)) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 16.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0 enters state 0xD, step 1 starts motion 0x204B and remembers the slide at 0x4E4, step 2 adds the slide each frame until it reaches 120 and starts motion 0x2024, step 3 waits for the animation and ends through func_0058E9B0, and step 0xFF restarts the action with motion 0x2050 (clearing the local player's values at 0xFB8 and 0xFBA). */
void func_00644680(ActorF2 *a) {
    a->unk546 |= 0xD;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x40;
    a->unk32 = 0xFF;
    a->unkBB8 |= 0x800;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0xD;
        a->unkD14 = 0;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unkBB8 |= 0x04000000;
    case 1:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x204B, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        ((ActorSlideF2 *)a)->slide = a->unk4E4[0];
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        ((ActorSlideF2 *)a)->slide = ((ActorSlideF2 *)a)->slide + a->unk4E4[0];
        if (!(flAbs(((ActorSlideF2 *)a)->slide) < 120.0f)) {
            a->act[2]++;
            or_primary_animation_track_flags_82(a);
            Char_StartMotion(a, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) == 1) {
            func_0058E9B0(a);
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(a) == 1) {
            ((ActorLocalF2 *)a)->unkFBA = 0;
            ((ActorLocalF2 *)a)->unkFB8 = 0;
        }
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0 starts motion 0x18, step 1 waits for the actor's row flag and takes its delay from the row, step 2 counts the delay down, and step 3 waits for the animation, turns the actor half a circle, starts motion 0 and saves its prior state. */
void func_0067F170(ActorF2 *a) {
    s16 left;
    u8 who;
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
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 0, delay, who);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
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

/* Action handler: step 0 hides the actor and, once its row flag is set, takes the delay from the row and publishes the action record; step 1 counts the delay down, then sets a time from the byte at 0xBC9, shows the actor and starts the attached effect and motion 6; step 2 saves the actor's prior state when its time is up. */
void func_006812C0(ActorF2 *a) {
    s16 left;
    u8 who;
    s16 delay;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1, delay, who);
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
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
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Alternate two motions for 15 ticks, fire the effect once at frame 138 of the next motion, then fade out. */
void func_00681470(ActorF2 *a) {
    u8 shade;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0048FE74[0] & 0x400) {
            a->act[2]++;
            a->visible = 1;
            a->unkC48 = 0x11;
            D_0071A05A[a->unkBB0 * 0x60] = a->unkC48;
            func_00678E60(a, 0x1E, 0);
        }
        break;
    case 1:
        a->act[2]++;
        a->unkE = 15;
        a->unkC = 0;
        /* fall through */
    case 2:
        if (--a->unkE <= 0) {
            a->act[2]++;
            a->unkE = 138;
            func_00678E60(a, 0x21, 0);
        } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkC++;
            if (a->unkC & 1) {
                func_00678E60(a, 0x1F, 0);
            } else {
                func_00678E60(a, 0x1E, 0);
            }
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 0x12, 0);
        } else if (a->unkE != 0 && !(a->unk1E4 < a->unkE)) {
            a->unkE = 0;
            emit_type_one_visual_effect(a);
        }
        break;
    case 4:
        if (a->unkCE4 < 8) {
            a->unkCE4 = 0;
            a->act[2]++;
            a->visible = 0;
            reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        } else {
            a->unkCE4 -= 8;
        }
        shade = a->unkCE4;
        a->unkCE6 = shade;
        a->unkCE5 = shade;
        a->unkCE7 = shade;
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 5:
        a->visible = 0;
        break;
    }
}

/* Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips ahead to step 2 (when the three stage values at 0x3137BA, 0x3137BC and 0x3137BE are all 1) or starts motion 3 with a timer of 0xB4 over the frame divisor; step 1 counts the timer down, step 2 starts motion 0x37 and step 3 enters action 4 step 0xC. */
void func_00684960(ActorF2 *a) {
    s16 left;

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
        if (D_003137BA == 1 && D_003137BC == 1 && D_003137BE == 1) {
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
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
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

/* Action handler: step 0 sends the contact effect and falls into step 0xFF, which starts motion 0x1A and sets the timer from the difficulty table; step 1 waits for the animation flag and starts motion 0x17, step 2 counts the timer down and starts motion 0x18, and step 3 waits for the flag and calls func_0069E9E0. */
void func_0069DBC0(ActorF2 *a) {
    s16 left;

    a->unk546 |= 4;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(a, a->kind);
    case 0xFF:
        or_primary_animation_track_flags_82(a);
        func_0069F480(a, 0x1A, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        a->unk10 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(a, a->unkC47);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3E;
        }
        a->act[2] = 1;
        a->unkD7E = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (((ActorAltF2 *)a)->unk1F1 & 0x40) {
            a->act[2]++;
            func_0069F480(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unk10 - 1;
        a->unk10 = left;
        if (left <= 0) {
            a->act[2]++;
            func_0069F480(a, 0x18, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (((ActorAltF2 *)a)->unk1F1 & 0x40) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the actor's row flag, then shows the actor, starts the attached effect and takes its delay from the row; step 2 counts the delay down and enters action 4 step 4. */
void func_0067F330(ActorF2 *a) {
    s16 left;
    u8 who;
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
        func_00679280(a, 0x2F, 0, (f32)(func_001ADEF0(1) % 70));
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 0, delay, who);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 4);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x42 and puts the actor at height 9410; step 1 waits for the actor's row flag and takes its delay from the row; step 2 counts the delay down; step 3 clears flag 8, runs the animation and saves the actor's prior state when it ends. */
void func_0067F4E0(ActorF2 *a) {
    s16 left;
    u8 who;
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
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1, delay, who);
        }
        break;
    case 2:
        a->unkC9E = 1;
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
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

/* Action handler for a hit reaction: step 0 starts motion 0x2C (when the value at 0xE is set) or 0x21; step 1 runs the animation and, when it ends, enters action 4 step 1 (value at 0x540 above 0), 0xA (func_00688010 true) or 0, otherwise a hit at the distance in 0x10 lowers the value at 0x540 by 500 and emits the effect. */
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
