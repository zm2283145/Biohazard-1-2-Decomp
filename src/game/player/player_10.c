/* BOTH GAMES | game > player > player_10.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"

extern DrawObjFull D_00476DD0[];

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(Obj250L *p, f32 *v);
void update_ramp_follow_effect(Obj250L *p, f32 *v);
void animate_follow_variant_six_scalar_y_scale_and_two_looped_parameter_curves(Obj250L *p, f32 *v);
void animate_follow_variant_seven_scalar_y_scale_and_shorter_first_curve_loop(Obj250L *p, f32 *v);
s32 func_00620530(Obj250L *p);
void func_340560(f32 *a, f32 *b, f32 *c);
s32 is_idle(void);
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
#ifdef VERSION_F2
#define func_00829830 query_or_execute_single_cross_room_action_candidate
#endif
void func_00829830(DrawObjFull *o, s32 a);

/* Held until the player works the 20 units of unkCDD down (step 0xC6) or another character helps from step 0xC3
   (step 0xC4). */
s32 interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x14;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

/* As interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units with 60 units and 1200 frames (600 at
   double speed), after which step 0xCA follows. */
s32 interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] < 3) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x3C;
        FIELD(o, s16, 0x12) = D_00306590.unkC ? 0x258 : 0x4B0;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        if (FIELD(o, s16, 0x12)-- == 0) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* In sub-step 2: goes on and tells the others when a character is in step 0xC4, waits while one is in 0xC5, 0xC8 or
   0xC9, and with none of these ends (sub-step 0xFF). */
s32 coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

/* Reads the controls in a waiting step: the action button and zones first, then step 0xD0 or 0xD1 by direction, or
   action 3 step 0x14 on controls 0x440. */
s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14(DrawObjFull *o) {
    u32 f;

    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = 0xD0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = 0xD1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Whether a character cannot be disturbed now: hidden, out of action, or in one of thirteen motions of action 1. */
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->unkBA0 & 0x178) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->unk54F) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
        return 1;
    }
    return 0;
}

/* Offline, takes a partner through the door it is at; out of our room it is hidden and its colour fade ended. Then
   it stands. */
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o) {
    if (is_idle() != 0 && o->unkABA != 0 && o->type == 0 && o->kind != 0) {
        o->unkBD0 = 0;
        func_00829830(o, 1);
        if (o->unk1E2 != D_00306590.unk1C) {
            o->visible = 0;
            o->unkBA4 &= ~0xC000;
            o->unkCEC = 0;
            o->unkCF0 = 0;
            o->unkCE8 = -1;
        }
        o->unkBA0 &= ~VER(0x10000, 0x2000000);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Whether a poisoned character gives off its effect: not in flag 0x10000, and only in some motions. */
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o) {
    if (!(o->unkBA0 & 2)) {
        return 0;
    }
    if (o->unkBA4 & 0x10000) {
        return 0;
    }
    switch (o->unk54F) {
    case 0x1A:
        if (o->act[1] == 0x34) {
            break;
        }
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

/* Update of a following effect, by its number (0 to 7); any other ends it. */
void dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers(Obj250L *p) {
    switch (p->unk4) {
    case 0:
        Eff_StepParentDelayedUvGrid(p);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(p, &p->unkF0);
        break;
    case 5:
        update_ramp_follow_effect(p, &p->unkF0);
        break;
    case 6:
        animate_follow_variant_six_scalar_y_scale_and_two_looped_parameter_curves(p, &p->unkF0);
        break;
    case 7:
        animate_follow_variant_seven_scalar_y_scale_and_shorter_first_curve_loop(p, &p->unkF0);
        break;
    default:
        func_00620530(p);
        break;
    }
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 9
   and 11 to 13), less than 500 away. Keeps the way there, the turn and whether it is more than 200 away. */
s32 admit_cached_steering_target_inside_five_hundred_and_update_distance_band(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            func_340560(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0, 1 and
   3 to 14), less than 500 away. Keeps the way there, the turn and whether it is more than 200 away. */
s32 admit_received_actor_command_by_opcode_distance_and_yaw_difference_candidate(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            func_340560(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (1 to 7),
   less than 500 away. Keeps the way there, the turn and whether it is more than 200 away. */
s32 admit_actor_60bd20_received_command_by_state_distance_and_yaw_candidate(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_340560(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Caches a follow effect's parent position and steps its 2x4 UV grid every two frames after a 22-frame delay. */
void Eff_StepParentDelayedUvGrid(Obj250L *p) {
    UvGridEffect *e = (UvGridEffect *)p;
    Obj250L *parent = e->parent;

    if (parent == NULL) {
        e->step = 3;
    }
    switch (e->step) {
    case 0:
        e->flags = 0x2C2C3;
        e->pos = parent->pos;
        e->scaleZ = 1.0f;
        e->scaleY = 1.0f;
        e->scaleX = 1.0f;
        e->colB = 1.0f;
        e->colG = 1.0f;
        e->colR = 1.0f;
        e->colA = 0.75f;
        e->visible = 1;
        e->step++;
        e->stepU = 0.5f;
        e->stepV = 0.25f;
        e->row = 0;
        e->col = 0;
        e->wait = 2;
        e->delay = 22;
        e->uvZero1 = 0.0f;
        e->uvZero0 = 0.0f;
        e->uvScaleU = 1.0f;
        e->uvScaleV = 1.0f;
    case 1:
        if (e->delay != 0) {
            e->delay--;
            return;
        }
        if (e->wait <= 0) {
            e->wait = 2;
            if (++e->col >= 2) {
                e->u = 0.0f;
                e->col = 0;
                if (++e->row >= 4) {
                    e->v = 0.0f;
                    e->row = 0;
                } else {
                    e->v += e->stepV;
                }
            } else {
                e->u += e->stepU;
            }
        }
        e->wait--;
        break;
    case 2:
        e->step++;
        e->visible = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}
