/* FILE 2 ONLY | game > player > movement > action_checks_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "walk_step_sets.h"
#include "player_movement.h"

/* How a player character decides what to do next, File 2's own copies of the checks in action_checks.c.

   File 2's character struct and status flags differ from File 1's, so the shared C of the walk, run and back-away
   checks, the stop turn, the walk turn and the zones and idle check does not match there; these are the versions
   that do. Read the opener of action_checks.c for how the checks fit together. Where a check differs from its File 1
   twin, its own comment says how; in general the status flag File 1 tests as 0x2000 is 0x800000 here, and 0x80 is 0x20.
   File 2 only. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[3]);
        return 1;
    }
    return 0;
}

/* Starts running when forward and run are held, unless a status flag of mask 0x28 is set (File 1 tests only flag 8
   here): the running step of step set `set`. Returns 1 when it started.
   File 2 only. */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->status & 0x28) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & CTRL_RUN) && (c & CTRL_FORWARD)) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[6]);
        return 1;
    }
    return 0;
}

/* Starts backing away when back is held: entry 9 of step set `set`, or entry 5 (a turn) while a status flag is set
   (File 1 0x80, File 2 0x20, in set 0; what the flag means is not settled). Returns 1 when it started.
   File 2 only. */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if ((o->status & 0x20) && set == 0) {
        if (o->ctrl.cur & CTRL_BACK) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[9]);
        return 1;
    }
    return 0;
}

/* Starts the turn on the spot (entry 1 for a pressed 8, entry 2 for a pressed 4) of step set `set`. Returns 1 when
   a turn button was pressed.
   File 2 only. */
s32 Char_CheckTurnPressed(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & CTRL_LEFT) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_RIGHT) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
        return 1;
    }
    return 0;
}

/* With a status flag set (File 1 0x2000, File 2 0x800000), a held turn button (8 or 4) starts the turn on the spot
   of step set `dir` at sub-step 1. Returns 1 when it did.
   File 2 only. */
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->status & 0x800000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & CTRL_LEFT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[1], 1);
        return 1;
    }
    if (f & CTRL_RIGHT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[2], 1);
        return 1;
    }
    return 0;
}

/* While running: when forward is let go, turns on the spot to the left (8) or right (4) with the entry of the
   floor's step set or, with no turn held, ends the move (sub-step 1 set to 0xFF); when only run is let go, goes on
   at walking pace (step 3). Returns 1 when something started or ended. Unlike File 1's, it does not list motion 4.
   File 2 only. */
s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & CTRL_FORWARD)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[k].s[1]);
            return 1;
        }
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[k].s[2]);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & CTRL_RUN)) {
        Char_StartAction(o, 1, 3);
        return 1;
    }
    return 0;
}

/* Forward is let go while walking: turns on the spot to the left (8) or right (4) with the entry of the floor's
   step set, unless a status flag is set (File 1 0x2000, File 2 0x800000; then a player goes through
   Char_CheckTurn). With no turn button held the move ends (sub-step 1 set to 0xFF). Returns 1 when it did either.
   Unlike File 1's, it does not list motion 4 and does not call the admission stub before the player check.
   File 2 only. */
s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u8 k;
    u32 c = o->ctrl.cur;

    if (!(c & CTRL_FORWARD)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (!(o->status & 0x800000)) {
            if (c & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[k].s[1]);
                return 1;
            }
            if (c & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[k].s[2]);
                return 1;
            }
        } else if (o->type == 0 && Char_CheckTurn(o, 0)) {
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* What a character does where it stands: touches the zones around it, starts a pending reaction or door (a pending
   door in motion 0x16 starts step 0xDD when it has an action), takes a zone action (Char_DoZoneAction), or starts
   the idle step 0xAE after unkBBD counts 20 or 40 frames in motions 1 and 3 (what unkBBD counts is a weak guess:
   only Char_TouchZones raises it). Returns 1 when an action started. Unlike File 1's, it touches zone kind 8 where
   File 1 touches 1, closes the game UI first for a player whose door is pending, and tests status mask 0x28 where
   File 1 tests 0x90.
   File 2 only. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 8);
    if (o->reactionPending) {
        o->doorPending = 0;
        return 1;
    }
    if (o->doorPending) {
        if (o->type == 0 && !o->isNpc) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        switch (o->motionKind) {
        case 0x16:
            o->doorPending = 0;
            if (!o->doorAction) {
                return 0;
            }
            Char_StartAction(o, 1, 0xDD);
            return 1;
        }
    }
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    if (!(o->status & 0x28) && o->unkBBD >= (gOptions.halfRate ? 20 : 40)) {
        switch (o->motionKind) {
        case 1:
        case 3:
            o->timer0 = gOptions.halfRate ? 900 : 1800;
            Char_StartAction(o, 1, 0xAE);
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 3, o->unkCB0);
            return 1;
        }
    }
    return 0;
}
