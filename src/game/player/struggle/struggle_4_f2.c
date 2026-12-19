/* FILE 2 ONLY | game > player > struggle > struggle_4_f2.c */
/* GAME.BIN, File 2 only: the motion events of things: per kind (D_00718320), the sounds, attacks and effects each
   motion starts as it passes the listed frames. */
#include "common.h"
#include "motionm.h"
s32 Char_TakeMotionChange(void *o);
void func_00631CE0(void *t);
s32 Char_CheckZonesAndIdle(void *o);
s32 func_00567830(void *t);
s32 func_00568030(void *t);
s32 actor_action_three_substate_two_flag(void *t);
s32 actor_action_three_state64_resource_adapter(void *t);

/* Per-frame step of an action: takes a requested motion change, checks the zones, then runs the handler of the action's
   step. Most steps share func_00567830, which does nothing.
   File 2 only. */
void func_00567840(MotionActor *t) {
    if (Char_TakeMotionChange(t)) {
        t->unkBBC |= 4;
        return;
    }
    func_00631CE0(t);
    if (Char_CheckZonesAndIdle(t)) {
        return;
    }
    switch (t->unk9) {
    case 0:
        func_00567830(t);
        break;
    case 1:
        func_00567830(t);
        break;
    case 2:
        func_00567830(t);
        break;
    case 3:
        func_00567830(t);
        break;
    case 4:
        func_00567830(t);
        break;
    case 5:
        func_00567830(t);
        break;
    case 6:
        func_00567830(t);
        break;
    case 7:
        func_00567830(t);
        break;
    case 8:
        func_00567830(t);
        break;
    case 9:
        func_00567830(t);
        break;
    case 0xA:
        func_00567830(t);
        break;
    case 0xB:
        func_00567830(t);
        break;
    case 0xC:
        func_00567830(t);
        break;
    case 0xD:
        func_00567830(t);
        break;
    case 0xE:
        func_00567830(t);
        break;
    case 0xF:
        func_00567830(t);
        break;
    case 0x10:
        actor_action_three_substate_two_flag(t);
        break;
    case 0x11:
        actor_action_three_substate_two_flag(t);
        break;
    case 0x12:
        func_00567830(t);
        break;
    case 0x13:
        func_00567830(t);
        break;
    case 0x14:
        func_00568030(t);
        break;
    case 0x15:
        func_00567830(t);
        break;
    case 0x16:
        func_00567830(t);
        break;
    case 0x40:
        func_00567830(t);
        break;
    case 0x41:
        func_00567830(t);
        break;
    case 0x42:
        func_00567830(t);
        break;
    case 0x43:
        func_00567830(t);
        break;
    case 0x44:
        func_00567830(t);
        break;
    case 0x45:
        func_00567830(t);
        break;
    case 0x46:
        actor_action_three_state64_resource_adapter(t);
        break;
    case 0x47:
        func_00567830(t);
        break;
    case 0x48:
        func_00567830(t);
        break;
    case 0x49:
        func_00567830(t);
        break;
    case 0x4A:
        func_00567830(t);
        break;
    case 0x4B:
        func_00567830(t);
        break;
    case 0x4C:
        func_00567830(t);
        break;
    case 0x4D:
        func_00567830(t);
        break;
    case 0x4E:
        func_00567830(t);
        break;
    case 0x4F:
        func_00567830(t);
        break;
    case 0x50:
        func_00567830(t);
        break;
    case 0x51:
        func_00567830(t);
        break;
    case 0x52:
        func_00567830(t);
        break;
    case 0x53:
        func_00567830(t);
        break;
    case 0x54:
        func_00567830(t);
        break;
    case 0x55:
        func_00567830(t);
        break;
    default:
        func_00567830(t);
        break;
    }
}
