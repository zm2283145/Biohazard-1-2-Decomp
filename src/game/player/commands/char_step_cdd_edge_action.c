/* BOTH GAMES | game > player > commands > char_step_cdd_edge_action.c */
/* Starting, refusing and cancelling a character's actions. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "vu0.h"
#include "shot.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"

void Char_SaveStart(DrawObjFull *o);

s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o);

/* Ticks the 0xCDD struggle counter for motion set 0x304 and routes edge buttons 8 or 4 to action 0x82 or 0x83.
   File 1 only. */
s32 Char_StepCddEdgeAction(DrawObjFull *actor) {
    CddActorView *o = (CddActorView *)actor;
    u8 prev;

    if (Char_CheckNothingAfterStickFlick(actor) != 0) {
        return 1;
    }
    if (lookup_actor_current_descriptor_motion_variant_entry_candidate(actor, 0x304) != 0) {
        if (o->lockDir != 0) {
            o->edgeBtns &= ~0xF;
            o->heldBtns &= ~0xF;
        }
        switch (o->act[2]) {
        case 0:
            if (o->motionKind != 0x31) {
                o->cdd = 10;
                o->timer = gOptions.halfRate ? 15 : 30;
            }
            break;
        case 1:
        case 2:
            prev = o->cdd;
            if (o->timer-- <= 0) {
                o->timer = gOptions.halfRate ? 15 : 30;
                o->cdd = 10;
            }
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(actor) <= 0) {
                o->act[0] = 1;
                o->act[1] = 0xD6;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(actor);
            } else if (o->cdd != prev) {
                o->timer = gOptions.halfRate ? 15 : 30;
            }
            break;
        }
    }
    if (o->edgeBtns & 8) {
        o->act[0] = 1;
        o->act[1] = 0x82;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    if (o->edgeBtns & 4) {
        o->act[0] = 1;
        o->act[1] = 0x83;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    return 0;
}
