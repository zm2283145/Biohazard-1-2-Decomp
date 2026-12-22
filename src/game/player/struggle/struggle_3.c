// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > struggle > struggle_3.c */
/* The room's items: placements (item%03d%02d.tbl, by difficulty and a random pick), the item
   types and spots (item%03d.dat) and what the NPCs carry. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
s32 actor_action_three_substate_two_flag(DrawObjFull *o);

/* (Does nothing.)
   File 1 only. */
s32 actor_action_three_default_zero_stub(DrawObjFull *o) {
    return 0;
}

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 actor_action_three_state20_zero_stub(DrawObjFull *o);
s32 actor_action_three_state64_resource_adapter(DrawObjFull *o);

/* Action 3: a motion change from outside sets flag 4 and ends it; otherwise, unless a zone takes the character, runs
   the handler of its step (act[1]). Most steps do nothing; 0x10 and 0x11 wait for the struggle's end, 0x14 and
   0x46 have their own handlers.
   File 1 only. */
void actor_action_three_primary_dispatch(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->flags |= 4;
        return;
    }
    if (Char_CheckZonesAndIdle(o)) {
        return;
    }
    switch (o->act[1]) {
    case 0x0:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x1:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x2:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x3:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x4:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x5:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x6:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x7:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x8:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x9:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xA:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xB:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xC:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xD:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xE:
        actor_action_three_default_zero_stub(o);
        break;
    case 0xF:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x10:
        actor_action_three_substate_two_flag(o);
        break;
    case 0x11:
        actor_action_three_substate_two_flag(o);
        break;
    case 0x12:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x13:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x14:
        actor_action_three_state20_zero_stub(o);
        break;
    case 0x15:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x40:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x41:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x42:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x43:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x44:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x45:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x46:
        actor_action_three_state64_resource_adapter(o);
        break;
    case 0x47:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x48:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x49:
        actor_action_three_default_zero_stub(o);
        break;
    case 0x4A:
        actor_action_three_default_zero_stub(o);
        break;
    default:
        actor_action_three_default_zero_stub(o);
        break;
    }
}

/* For a character in sub-step 2 whose unkCE2 has 0x80 and 0x40: sets 0x20, a count of 60 (120
   at 60 fps) in unk31[1], and starts action 1; returns whether it did.
   Both games. */
s32 actor_action_three_substate_two_flag(DrawObjFull *o) {
    /* match: a switch, as its branches to the shared return show. */
    switch (o->act[2]) {
    case 2:
        if ((o->motionPassed & 0x80) && (o->motionPassed & 0x40)) {
            o->unk31[1] = gOptions.halfRate != 0 ? 0x3CU : 0x78U;
            o->motionPassed |= 0x20;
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
