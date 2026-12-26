// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > aim_action_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters with a weapon drawn (action 2): what each step looks for before it runs. */

#include "common.h"
#include "aim_action_checks_f2.h"
#include "enums/actor_type.h"
#include "ctrl_bits.h"

/* The frame up to which a new press goes on with the blow.
   File 2 only. */
static inline f32 Strike_GetEndFrame(DrawObjFull *o) {
    if (D_006E5945[(u16)o->weaponKind].kind == 5) {
        switch (o->act[3]) {
        case 6:
            return 64.0f;
        }
    }
    return 38.0f;
}

/* While it strikes: a press at the right time goes on with the next blow, one too early or too late spoils it. After
   the blow it may go on with the weapon ready.
   Runs when Char_CheckAimStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckNextBlow(DrawObjFull *o) {
    f32 late;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            late = Strike_GetEndFrame(o);
            if (o->motionTracks[0].frame < late - (f32)(u32)o->act[3]) {
                if (o->act[3] == 6) {
                    o->act[2] = 12;
                } else {
                    o->act[2] = 10;
                }
                return 1;
            }
            if (o->motionTracks[0].frame <= late) {
                o->act[2] = 3;
                return 1;
            }
        }
        break;
    case 5:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (o->motionTracks[0].frame < 26.0f - (f32)(u32)o->act[3]) {
                o->act[2] = 11;
                return 1;
            }
            if (o->motionTracks[0].frame <= 26.0f) {
                o->act[2] = 6;
                return 1;
            }
        }
        break;
    }
    if (o->motionPassed & 0x80) {
        if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Runs the check that goes with the step of action 2. One who stands in water stands again.
   Runs as entry 2 of the table that Char_RunAction and Player_Step read.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_CheckAimStep(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->flags |= 4;
        return;
    }
    if (((ActorF2 *)o)->floorKind == 3) {
        ((ActorF2 *)o)->contactFlags |= 1;
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[1]) {
    case 0:
        Char_ItemStepReady(o);
        break;
    case 1:
        Char_StepReadyWeapon(o);
        func_00631CE0(o);
        break;
    case 2:
        Char_CheckReadyWeapon(o);
        break;
    case 3:
        Char_ItemStepRepeatUseNarrow(o);
        break;
    case 4:
        Player_CheckIdleOrReadyWeapon(o);
        break;
    case 5:
        Char_CheckAimTurnLeft(o);
        func_00631CE0(o);
        break;
    case 6:
        Char_CheckAimTurnRight(o);
        func_00631CE0(o);
        break;
    case 7:
        func_00555E80(o);
        func_00631CE0(o);
        break;
    case 8:
        f2_func_00555F80(o);
        func_00631CE0(o);
        break;
    case 9:
        enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(o);
        func_00631CE0(o);
        break;
    case 10:
        func_00554C10(o);
        break;
    case 11:
        Char_StepHoldFire(o);
        break;
    case 12:
        func_00556370(o);
        break;
    case 13:
        Char_CheckNextStrike(o);
        break;
    case 14:
        Char_ItemStepRepeatUseNarrow(o);
        break;
    case 15:
        func_00556590(o);
        break;
    case 16:
        func_00556590(o);
        break;
    case 17:
        Char_ItemStepRepeatUseNarrow(o);
        break;
    case 18:
        Char_StepHoldFire(o);
        break;
    case 19:
        Char_StepStandingReady(o);
        break;
    case 20:
        Char_StepStandingReady(o);
        break;
    case 21:
        Char_CheckNextBlow(o);
        break;
    case 22:
        func_00554C10(o);
        break;
    case 23:
        func_00554C10(o);
        break;
    case 24:
        func_00554C10(o);
        break;
    case 25:
        func_00554C10(o);
        break;
    case 26:
        func_00554C10(o);
        break;
    case 27:
        func_00554C10(o);
        break;
    case 28:
        func_00554C10(o);
        break;
    case 29:
        func_00554C10(o);
        break;
    case 30:
        func_00604E00(o);
        break;
    case 31:
        steer_actor_yaw(o);
        break;
    case 32:
        gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(o);
        break;
    case 33:
        route_actor_phase2_3_request_release(o);
        break;
    case 34:
        func_00605130(o);
        break;
    case 35:
        func_00605170(o);
        break;
    case 36:
        end_actor_phase4_when_f80_bit10_released_candidate(o);
        break;
    case 37:
        func_00605220(o);
        break;
    case 38:
        func_00554C10(o);
        break;
    case 39:
        func_00554C10(o);
        break;
    case 40:
        func_00604E00(o);
        break;
    case 41:
        steer_actor_yaw(o);
        break;
    case 42:
        gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(o);
        break;
    case 43:
        route_actor_phase2_3_request_release(o);
        break;
    case 44:
        func_00605130(o);
        break;
    case 45:
        func_00605170(o);
        break;
    case 46:
        Player_CheckConfirmAimRelease(o);
        break;
    case 47:
        func_00605220(o);
        break;
    case 48:
        func_00554C10(o);
        break;
    case 49:
        func_00554C10(o);
        break;
    case 50:
        Char_CheckWalkWithWeapon(o);
        break;
    case 51:
        func_00554C10(o);
        break;
    case 52:
        func_00554C10(o);
        break;
    case 53:
        func_00554C10(o);
        break;
    case 54:
        func_00554C10(o);
        break;

    default:
        func_00554C10(o);
        break;
    }
}
