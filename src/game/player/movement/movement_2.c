/* BOTH GAMES | game > player > movement > movement_2.c */
/* Standing, walking, running, turning and aiming from the controls. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "shot.h"
#include "batch_gameplay_step.h"

s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o);
s32 Char_CheckConditionChange(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 leave_motion2004_family_by_input_and_surface_candidate(DrawObjFull *o);
s32 leave_walk_state(DrawObjFull *o);
s32 resume_substate0c_phase_one_from_f80_bit1(DrawObjFull *o);
s32 resume_substate09_phase_one_from_f80_bit2(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);

s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 dir);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir);

s32 Char_CheckRun(DrawObjFull *o, u8 set);
s32 Char_CheckBackAway(DrawObjFull *o, u8 set);

s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_fb80(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_dcf0(DrawObjFull *o, u8 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_TouchZones(DrawObjFull *o, s32 a, s32 b);
s32 Char_DoZoneAction(DrawObjFull *p, s32 a);
s32 is_session_submode_1_or_2(void);
u16 Char_GetNetId(DrawObjFull *o);
s32 transition_substates_0f_10_34_from_selector_gates_candidate(DrawObjFull *o);
s32 Char_RunAction(DrawObjFull *o);

/* Step 9 (backing away): the 0xB7 step, a change of condition (for everyone), obstacles, zones, aiming, the
   quick turn, turning, letting go. */
s32 actor_action_one_primary_state09(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && leave_walk_state(o)) {
        return 1;
    }
    return 0;
}

/* Steps 0xA and 0xB (turning while backing away): as step 9, with letting go before turning, then back to it while
   its button is held. */
s32 actor_action_one_primary_states_0a_0b(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && leave_walk_state(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && resume_substate09_phase_one_from_f80_bit2(o)) {
        return 1;
    }
    return 0;
}

/* Step 0xC (running): the 0xB7 step, a change of condition (for everyone), obstacles, zones, letting go of run,
   turning. */
s32 actor_action_one_primary_state0c(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && leave_motion2004_family_by_input_and_surface_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* Steps 0xD and 0xE (turning while running): as step 0xC, then back to it while up is held. */
s32 actor_action_one_primary_states_0d_0e(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && leave_motion2004_family_by_input_and_surface_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && resume_substate0c_phase_one_from_f80_bit1(o)) {
        return 1;
    }
    return 0;
}

/* Returns 1 for a type-0 actor whose primary transition is disabled. */
s32 actor_action_one_primary_state19(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    return 0;
}

/* Control check of action 1 step 0x1A, from sub-step 0x15 on: control bit 0x20 starts step 0x1B. */
/* match: case 0x21 falls into default. */
s32 actor_action_one_primary_state1a_phase_gated_transition(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x15:
        if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
            return 1;
        }
    case 0x20:
    case 0x21:
        if (o->ctrl.pressed & 0x20) {
            o->act[0] = 1;
            o->act[1] = 0x1B;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    default:
        return 0;
    }
}

/* In step 0x14 of its state, button 0x20 starts action 1, step 0x1E; returns 1 when it did. */
/* match: a one-case switch for the original's branch over the return */
s32 actor_action_one_primary_state1d_to_1e_input_transition(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x14:
        if (o->ctrl.pressed & 0x20) {
            o->act[0] = 1;
            o->act[1] = 0x1E;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action. */
s32 actor_action_one_primary_state39_control_transition_adapter(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Turns the actor's yaw by the left and right controls, snapping it to its saved yaw when it comes close to it. */
s32 turn_actor_yaw_from_f80_and_snap(DrawObjFull *o) {
    if (o->ctrl.cur & 8) {
        o->unk92 -= 0x800;
    }
    if (o->ctrl.cur & 4) {
        o->unk92 += 0x800;
    }
    if (flAbs((f32)(o->unkBCE - o->unk92)) < 2048.0f) {
        o->unk92 = o->unkBCE;
    }
    return 0;
}

/* In sub-step 1, when the motion has covered the distance left and a control bit is held, starts action 1 and runs
   it at once. */
s32 preempt_state_2c(DrawObjFull *o) {
    switch (o->act[3]) {
    case 1:
        if (o->unkC40[2] - FIELD(o, f32, 0x4EC) <= 0.0f && (o->ctrl.cur & 0xF3F)) {
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Step 0x32 (stopping): obstacles, the action button, zones, aiming, the quick turn, running, walking, backing away,
   turning. */
s32 actor_action_one_primary_state32(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb80(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* The checks of steps 0xF, 0x10 and 0x34, for players only: the action button, zones and idling, then the step's
   own; returns 1 when one started an action. */
s32 actor_action_one_primary_states_0f_10_34_priorities(DrawObjFull *o) {
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && transition_substates_0f_10_34_from_selector_gates_candidate(o)) {
        return 1;
    }
    return 0;
}

/* When the cancel button is pressed, marks the actor's action as cancelled, publishes it and returns 1. */
s32 publish_action_cancel_marker(DrawObjFull *o) {
    if (o->ctrl.pressed & 0x10) {
        o->act[3] = 0xFF;
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; the aim buttons start step 0x59; running, walking, backing away, pressing
   left or right; letting go of both starts step 0x4A. */
s32 prioritize_actor_controls(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && transition_directional_substate_from_f78_edge_bits_candidate(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; the aim buttons start step 0x59; running, backing away, turning; letting go
   of up starts a turning step or step 0x4A. */
s32 prioritize_actor_controls_then_idle(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; the aim buttons start step 0x59; running, backing away; letting go of up
   starts a turning step or step 0x4A; turning; with up held step 0x4D goes on at sub-step 1. */
s32 prioritize_actor_controls_then_hold(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; the aim buttons start step 0x59; backing away, turning; letting go of up
   starts a turning step or step 0x4A, letting go of button 0x10 step 0x4D. */
s32 prioritize_actor_controls_then_enter(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (!(f & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    } else if (!(f & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; the aim buttons start step 0x59; backing away; letting go of up starts a
   turning step or step 0x4A, letting go of button 0x10 step 0x4D; turning; with both held step 0x50 goes on at
   sub-step 1. */
s32 prioritize_actor_controls_then_escalate(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (!(f & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    } else if (!(f & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0x50;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, zones; the aim buttons (0x440) start step 0x59, button 0x10 with down held step 0x5A; turning; letting
   go of down step 0x4A. */
s32 prioritize_short_control_chain(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if ((f & 0x10) && (o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x5A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, zones; the aim buttons start step 0x59, letting go of down step 0x4A; turning; with down held step 0x53
   goes on at sub-step 1. */
s32 prioritize_short_control_chain_then_hold(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0x53;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* In sub-step 2, acts as if button 0x20 were pressed and lets a player go at an obstacle; returns 1 when that
   started an action. */
s32 synthesize_f78_bit20_for_action_b2_and_probe_contact_transition_candidate(DrawObjFull *o) {
    if (o->act[3] == 2) {
        o->ctrl.pressed |= 0x20;
        if (o->type == 0 && Char_CheckObstacle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Clears o's link (what hit it, and who); online a player first tells the others that who has linked to it. */
/* match: a one-case switch for the `type == 0` test. */
void update_cooperation_request_fields_and_optional_notify_candidate(DrawObjFull *o, DrawObjFull *who) {
    if (is_session_submode_1_or_2() == 1 && o->type != 1) {
        switch (o->type) {
        case 0:
            o->unkC64 = 2;
            o->unkC65 = 2;
            o->unkC66 = Char_GetNetId(who);
            serialize_actor_state_message_candidate(o, 8);
            break;
        }
    }
    o->unkC64 = 0;
    o->unkC65 = 0;
    o->unkC66 = Char_GetNetId(who);
}

/* Updates the actor's zones and, when a zone action runs, publishes the change and returns 1. */
s32 refresh_and_consume_interaction_request(DrawObjFull *o) {
    Char_TouchZones(o, 0, 0);
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    return 0;
}

/* With down held, goes on with action 1, step 9 at sub-step 1; returns 1 when it did. */
s32 resume_substate09_phase_one_from_f80_bit2(DrawObjFull *o) {
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0x9;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* With up held, goes on with action 1, step 0xC at sub-step 1; returns 1 when it did. */
s32 resume_substate0c_phase_one_from_f80_bit1(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0xC;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2
/* Evaluates movement, interaction, and release transitions once clip 0x101C reaches frame 6. */
s32 Char_StepClip101CRelease(DrawObjFull *actor) {
    MoveCtrlView *o = (MoveCtrlView *)actor;

    if (o->clip != 0x101C) {
        return 0;
    }
    if (o->frame0 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(actor) != 0) {
        return 1;
    }
    if (o->heldBtns & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(actor, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(actor, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(actor, 1) != 0) {
        return 1;
    }
    if (!(o->edgeBtns & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(actor, 1) != 0) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    return 0;
}

/* Evaluates prioritized player control checks while excluding the character matching D_0048BF7E[0]. */
s32 Char_PrioritizeControls(DrawObjFull *actor) {
    MoveCtrlView *o = (MoveCtrlView *)actor;

    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(actor) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (actor_primary_transition_disabled_zero_stub_f680(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(actor) != 0) {
        return 1;
    }
    if (o->heldBtns & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    if ((o->heldBtns & 0x10) && (o->edgeBtns & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x5A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(actor, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(actor, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(actor, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(actor, 1) != 0) {
        return 1;
    }
    return 0;
}
#endif
