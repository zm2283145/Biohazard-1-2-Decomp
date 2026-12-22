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

s32 Char_CheckNothingAfterCondition(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
void Char_SaveStart(DrawObjFull *o);

s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 check_action_button_for_local_player(DrawObjFull *o);
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir);

s32 Char_CheckRun(DrawObjFull *o, u8 set);
s32 Char_CheckBackAway(DrawObjFull *o, u8 set);

/* Evaluates movement, interaction, and release transitions once clip 0x101C reaches frame 6.
   Both games. */
s32 Char_StepClip101CRelease(DrawObjFull *actor) {
    MoveCtrlView *o = (MoveCtrlView *)actor;

    if (o->clip != 0x101C) {
        return 0;
    }
    if (o->frame0 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(actor) != 0) {
        return 1;
    }
    if (VER(1, !(actor->status & 0x28)) && (o->heldBtns & 0x440)) {   /* File 2 not while status 0x28 */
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
        if (resume_turn_step_from_held_button(actor, 1) != 0) {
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

/* Evaluates prioritized player control checks while excluding the character matching D_0048BF7E[0].
   File 2 skips the 0x59 button check while status bits 0x28 are set.
   Both games. */
s32 Char_PrioritizeControls(DrawObjFull *actor) {
    MoveCtrlView *o = (MoveCtrlView *)actor;

    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(actor) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (Char_CheckNothingAfterStickFlick(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(actor) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(actor) != 0) {
        return 1;
    }
#ifdef VERSION_F2
    /* File 2 skips this check while status bits 0x28 (word 0xBB8) are set */
    if (!(*(u32 *)((u8 *)actor + 0xBB8) & 0x28) && (o->heldBtns & 0x440)) {
#else
    if (o->heldBtns & 0x440) {
#endif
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
