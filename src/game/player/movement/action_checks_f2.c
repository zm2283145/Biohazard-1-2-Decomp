/* FILE 2 ONLY | game > player > movement > action_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's own copies of the checks that decide whether a character walks, runs, backs away or turns from the buttons
   held. File 2's character data and status bits differ from File 1's, so the shared C of these checks does not rebuild
   File 2; these do. action_checks.c's file top says how the checks fit together. In general File 1's status bit 0x2000
   (steering with the stick) is 0x800000 here, and 0x80 is 0x20.

   Games: File 2 only.
   Versions: Japanese. */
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
#include "enums/actor_type.h"

/* Starts walking when forward is held: the walking step (entry 3) of the step list for the ground it is on (`set`: 0
   ordinary floors, 1 water, 2 after a climb; walk_step_sets.h). You see the character start to walk. Returns 1 when
   it started. Name: worked out from what it does.

   When it runs: from the control checks of the standing, stopping and turning steps (Char_CheckStandActions and
   others).
   How the games differ: File 1's copy (action_checks.c) is the same.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[3]);
        return 1;
    }
    return 0;
}

/* Starts running when forward and run are held: the running step (entry 6) of the step list for the ground it is on
   (`set`, as in Char_CheckWalk). Not while the character is dying (status bit 8) or has File 2's status bit 0x20 set
   (File 1's bit 0x80; what it is for is not known yet). You see the character break into a run. Returns 1 when it
   started. Name: worked out from what it does.
   When it runs: from the control checks of the standing, turning and walking steps.

   How the games differ: File 1 tests only status bit 8 (dying).

   Games: File 2 only.
   Versions: Japanese.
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

/* Starts backing away when back is held: entry 9 of the step list for the ground it is on (`set`, as in
   Char_CheckWalk). On ordinary floors (set 0), with File 2's status bit 0x20 set (File 1's 0x80; what it is for is not
   known yet), it starts entry 5 instead, a turn on the spot. You see the character step back, or turn. Returns 1 when
   it started. Name: worked out from what it does.

   When it runs: from the control checks of the standing, stopping, turning and walking steps.
   How the games differ: File 1 tests bit 0x80, in any step set.

   Games: File 2 only.
   Versions: Japanese.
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

/* Starts a turn on the spot when a turn button is pressed: entry 1 of the step list for the ground it is on (`set`, as
   in Char_CheckWalk) for right (button 8), entry 2 for left (button 4). You see the character turn where it stands.
   Returns 1 when one was pressed. Name: worked out from what it does (first given by a fan's label list).
   When it runs: from the control checks of the turning steps (Char_ChooseActionTurningOnSpot and others).

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckTurnPressed(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & CTRL_RIGHT) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_LEFT) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
        return 1;
    }
    return 0;
}

/* Starts a turn while a turn button is held or pressed, by the kind of motion the character is in: on the spot,
   walking, running (a walking turn while status flag 0x20 is set, in set 0) or backing away. A held button starts the
   step at its second part. Returns 1 when it started one.
   Runs when Char_CheckStandActions, Char_CheckWalkTurn, Char_ChooseActionBackingAway_f2 and 19 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckTurn(DrawObjFull *o, u8 set) {
    u32 c;
    u32 p;

    switch (o->motionKind) {
    case 0:
    case 0x21:
    case 0x2D:
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
            return 1;
        } else if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
            return 1;
        }
        break;
    case 1:
    case 0x22:
    case 0x2E:
        if (!(o->status & 0x800000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[4]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[4], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[5], 1);
            return 1;
        }
        break;
    case 2:
    case 0x23:
    case 0x2F:
        if ((o->status & 0x20) && set == 0) {
            c = o->ctrl.cur;
            if (c & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[4]);
                return 1;
            }
            if (c & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
                return 1;
            }
            break;
        }
        if (!(o->status & 0x800000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[11]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[10]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[11], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[10], 1);
            return 1;
        }
        break;
    case 3:
    case 0x24:
        if (!(o->status & 0x800000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[7]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[8]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[7], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[8], 1);
            return 1;
        }
        break;
    default:
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
            return 1;
        }
        break;
    }
    return 0;
}

/* While the player steers with the stick (status bit 0x800000), a held turn button (right 8, left 4) starts the turn
   on the spot again from the step list `dir` (the ground it is on, as in Char_CheckWalk), already past its opening
   piece (sub-step 1), so the turn carries on without a break. You see the character keep turning. Returns 1 when it
   did. Name: worked out from what it does (first given by a fan's label list).
   When it runs: from the control checks of the turning and stopping steps.

   How the games differ: File 1's copy (step_check_chains.c) tests bit 0x2000.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->status & 0x800000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & CTRL_RIGHT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[1], 1);
        return 1;
    }
    if (f & CTRL_LEFT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[2], 1);
        return 1;
    }
    return 0;
}

/* While running: when you let go of forward, the character turns on the spot if a turn button is held (right 8, left
   4; the step list comes from what it is doing, its motion kind: 0x22 to 0x24 list 1, 0x2E and 0x2F list 2, others
   list 0) or else stops (its running step is marked finished: sub-step 0xFF); when you let go only of run, it walks on
   (step 3). Returns 1 when it turned, stopped or slowed. Name: worked out from what it does.
   When it runs: from the control check of the running step (Char_ChooseActionRunning).

   How the games differ: File 1's copy also lists motion kind 4 for step set 0.

   Games: File 2 only.
   Versions: Japanese.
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
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[k].s[1]);
            return 1;
        }
        if (c & CTRL_LEFT) {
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

/* When you let go of forward while walking, the character turns on the spot if a turn button is held (right 8, left 4;
   the step list comes from its motion kind: 0x22 to 0x24 list 1, 0x2E and 0x2F list 2, others list 0), or else stops
   (its walking step is marked finished: sub-step 0xFF). While steering with the stick (status bit 0x800000) a player
   goes through Char_CheckTurn instead. Returns 1 when it turned or stopped. Name: worked out from what it does.
   When it runs: from the control check of the walking step (Char_ChooseActionWalking).

   How the games differ: File 1's copy also lists motion kind 4 and calls Char_StepAlwaysOne (which always answers 1)
   before it stops.

   Games: File 2 only.
   Versions: Japanese.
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
            if (c & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[k].s[1]);
                return 1;
            }
            if (c & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[k].s[2]);
                return 1;
            }
        } else if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* What a character does where it stands: it touches the zones around it, starts a pending reaction or door, takes a
   zone action, or leans against a pushable object.
   When the game runs it: inside nearly every control check of action 1.
   In: o, the character. Out: 1 when an action started (or a reaction is pending), else 0.
   Steps:
     1. Touch the zones round it (Char_TouchZones, kinds 7 and 8).
     2. A reaction pending: drop any door request and answer 1.
     3. A door request: a player's status screen closes; in motion kind 0x16 it starts step 0xDD when the door has an
        action.
     4. A zone action (Char_DoZoneAction): tell the other players (update kind 3).
     5. A count kept in the character (unkBBD) grows each frame it walks into a pushable object; when it did not grow
        this frame it starts again from 0. After two-thirds of a second of pushing (20 frames at 30 a second) while
        walking or running (motion kinds 1 and 3), and not dying (status bits 0x28 clear), start step 0xAE (leaning on
        the object) for up to 30 seconds, and send message 3 naming the room object it pushes.
   Name: worked out from what it does.

   How the games differ: File 1 touches zone kind 1 where this touches 8, does not func_001149C8 the status screen, and tests
   status bits 0x90.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    /* step 1: touch the zones round it */
    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 8);
    /* step 2: a reaction waits: it goes first */
    if (o->reactionPending) {
        o->doorPending = 0;
        return 1;
    }
    /* step 3: a door asked for */
    if (o->doorPending) {
        if (o->type == ACTOR_TYPE_PLAYER && !o->isNpc) {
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
    /* step 4: a zone action */
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3); /* (online) tell the other players' machines (update kind 3) */
        return 1;
    }
    /* step 5: no push against the object this frame: the count starts again */
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    /* two-thirds of a second (20 frames at 30 a second) against it while walking or running: lean on it, for up to 30
       seconds */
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
