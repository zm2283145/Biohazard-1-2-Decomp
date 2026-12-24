// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > door_walk_on.c */
/* Walking forward or backward along a doorway's stand heading and fading out into the next room. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "player_movement.h"
#include "char_action_steps.h"
#include "door_walk_on.h"

/* Steps a character through a doorway (action 1 step 0x2A in File 1, 0x2B in File 2): announces leaving the room when
   at a door, picks forward (sub-steps 2..3) or backward (sub-steps 4..5) from standHeading, eases yaw while stepping
   walkOn down to 0, and either returns to idle or fades out before running the cross-room transition in sub-step 6.
   Both games. */
void Char_StepDoorWalkOn(DrawObjFull *o) {
    s16 targetYaw;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (o->doorAction == 0x31) {
        o->flags |= 0x4000000;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x44;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->atDoor != 0 && o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= VER(0x10000, 0x2000000);
        o->timer0 = 0;
        /* fallthrough */
    case 1:
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        o->act[3] = ((u16)(s16)(o->rot[1] - o->standHeading + 0x4000) < 0x8001) ? 2 : 4;
        break;
    case 2:
        if (o->type == 0 && o->atDoor != 0) {
            f32 limit = D_006E78FC[o->doorAction][0];

            if (!((f32)o->timer0++ < limit)) {
                o->act[3]++;
                Char_SetStopStatus(o);
            }
        }
        /* fallthrough */
    case 3:
        targetYaw = o->standHeading;
        Angle_Ease(&o->rot[1], &o->rot[1], &targetYaw, 1.0f, 8.0f);
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        o->moveSum[2] -= o->rootMove[2];
        *(UnalignedVec3 *)o->pushWorld = *(UnalignedVec3 *)o->rootMove;
        flvecRotY(o->pushWorld, VER_LABEL(D_00239D30, D_002491B4) * (f32)(s32)(u16)o->standHeading / 65536.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        if (o->moveSum[2] <= 0.0f) {
            if (o->atDoor == 0) {
                o->status &= ~VER(0x10000, 0x2000000);
                o->motionKind = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
                activate_actor_animation_track_banks(o);
                return;
            }
            o->act[3] = 6;
            Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 0xF : 0x1E);
        }
        break;
    case 4:
        if (o->type == 0 && o->atDoor != 0) {
            f32 limit = D_006E78FC[o->doorAction][0];

            if (!((f32)o->timer0++ < limit)) {
                o->act[3]++;
                Char_SetStopStatus(o);
            }
        }
        /* fallthrough */
    case 5:
        targetYaw = o->standHeading + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &targetYaw, 1.0f, 8.0f);
        o->motionKind = 2;
        actor_action_one_states_09_0a_0b(o);
        o->motionKind = 0x44;
        o->moveSum[2] += o->rootMove[2];
        *(UnalignedVec3 *)o->pushWorld = *(UnalignedVec3 *)o->rootMove;
        o->pushWorld[2] *= -1.0f;
        flvecRotY(o->pushWorld, VER_LABEL(D_00239D30, D_002491B4) * (f32)(s32)(u16)o->standHeading / 65536.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        if (o->moveSum[2] <= 0.0f) {
            if (o->atDoor == 0) {
                o->status &= ~VER(0x10000, 0x2000000);
                o->motionKind = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
                activate_actor_animation_track_banks(o);
            } else {
                o->act[3] = 6;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 0xF : 0x1E);
            }
        }
        break;
    case 6:
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        if (o->type == 1) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else if (o->fadeTime == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}
