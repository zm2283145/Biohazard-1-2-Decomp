// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > movement > action_checks.c */
/* How a player character decides what to do next, part 1: the single checks and the chains for standing and for
   steps 1 to 8.

   A character's action is four bytes in act[]: the action (1 moving about, 2 aiming ...), its step, and two
   sub-steps. Each frame the action's handler runs (D_006DEC90, by act[0]). For action 1 the handler runs the
   check chain of the current step, looked up in the step table gActionOneStepChecks (read by player.c and, in File 2,
   not_sorted_yet_28_f2.c). A chain
   is a list of checks: each one tests the controls and either starts another action (it calls Char_StartAction
   and returns 1) or returns 0 and the next check runs. A check guarded by `o->type == 0` is for player characters
   (the players and the computer's partners); the condition change also runs for NPCs.

   Which function runs each step (the rest is in step_check_chains.c):
     0 and 0x46   standing                    Char_CheckStandActions
     1, 2         turning on the spot         Char_ChooseActionTurningOnSpot
     3            walking                     Char_ChooseActionWalking
     4, 5         turning while walking       Char_ChooseActionTurningWalking
     6            running                     Char_ChooseActionRunning
     7, 8         turning while running       Char_ChooseActionTurningRunning
     0x15         the quick turn              Char_ChooseActionQuickTurning

   The single checks (Char_CheckWalk, Char_CheckRun, Char_CheckBackAway, Char_CheckAim, Char_CheckQuickTurn,
   Char_CheckTurn, Char_CheckObstacle, Char_CheckActionButton ...) each test one button and start one action. The
   steps they start come from gWalkStepSets (walk_step_sets.h): set 0 for the standing stance, set 1 for steps
   0x4A to 0x55 (what that second stance is is not settled). Char_DoZoneAction, Char_CheckZonesAndIdle and
   Char_CheckActionButton also handle doors, zones, pick-ups and the requests between players online. File 2's own
   copies of the checks that differ are in action_checks_f2.c. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "walk_step_sets.h"
#include "player_movement.h"

#ifdef VERSION_F2
/* File 2's own names for these. */
#define derive_room_grid_object_entry_half_height_and_conditionally_count_candidate func_0068AE00
#define derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate func_0068AED0
#endif

#ifndef VERSION_F2
u16 D_006DD9B0[52][2] = {
    { 0, 0 },
    { 23, 95 },
    { 23, 95 },
    { 38, 0 },
    { 39, 0 },
    { 40, 0 },
    { 41, 0 },
    { 42, 44 },
    { 43, 45 },
    { 38, 0 },
    { 39, 0 },
    { 51, 52 },
    { 53, 52 },
    { 93, 52 },
    { 94, 52 },
    { 68, 69 },
    { 91, 92 },
    { 26, 26 },
    { 29, 29 },
    { 0, 0 },
    { 66, 67 },
    { 99, 52 },
    { 100, 52 },
    { 101, 67 },
    { 136, 136 },
    { 136, 136 },
    { 103, 104 },
    { 66, 102 },
    { 101, 102 },
    { 150, 0 },
    { 151, 0 },
    { 42, 104 },
    { 42, 104 },
    { 142, 0 },
    { 143, 0 },
    { 144, 0 },
    { 145, 0 },
    { 146, 0 },
    { 147, 0 },
    { 105, 0 },
    { 106, 0 },
    { 103, 104 },
    { 142, 0 },
    { 144, 0 },
    { 146, 0 },
    { 42, 58 },
    { 23, 95 },
    { 42, 104 },
    { 42, 104 },
    { 42, 44 },
    { 0, 0 },
    { 0, 0 },
};
#endif

#ifdef VERSION_F2
u16 D_006DD9B0[56][2] = {
    { 0, 0 },
    { 23, 95 },
    { 23, 95 },
    { 38, 0 },
    { 39, 0 },
    { 40, 0 },
    { 41, 0 },
    { 42, 44 },
    { 43, 45 },
    { 38, 0 },
    { 39, 0 },
    { 51, 52 },
    { 53, 52 },
    { 93, 52 },
    { 94, 52 },
    { 68, 69 },
    { 91, 92 },
    { 26, 26 },
    { 29, 29 },
    { 0, 0 },
    { 66, 67 },
    { 99, 52 },
    { 100, 52 },
    { 101, 67 },
    { 136, 136 },
    { 136, 136 },
    { 103, 104 },
    { 66, 102 },
    { 101, 102 },
    { 0, 0 },
    { 0, 0 },
    { 42, 104 },
    { 42, 104 },
    { 142, 0 },
    { 143, 0 },
    { 144, 0 },
    { 145, 0 },
    { 146, 0 },
    { 147, 0 },
    { 105, 0 },
    { 106, 0 },
    { 103, 104 },
    { 142, 0 },
    { 144, 0 },
    { 146, 0 },
    { 42, 58 },
    { 23, 95 },
    { 42, 104 },
    { 42, 104 },
    { 42, 44 },
    { 61, 219 },
    { 179, 0 },
    { 179, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};
#else
StepSet gWalkStepSets[1] = {
    { { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 0 } },
};
#endif

#ifndef VERSION_F2
u32 D_006DD950[24] = {
    0x004B004AU, 0x004D004CU, 0x004F004EU, 0x00510050U, 0x00530052U, 0x00550054U, 0x00510050U, 0x004A0052U,
    0x00750074U, 0x00770076U, 0x00790078U, 0x00780077U, 0x007A0079U, 0x007C007BU, 0x00780077U, 0x00740079U,
    0x004B004AU, 0x004D004CU, 0x004F004EU, 0x00510050U, 0x00530052U, 0x00550054U, 0x00510050U, 0x004A0052U,
};
#endif

/* The standing step's checks: each starts its action (1 when it did). */

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts walking when forward is held: the walking step of step set `set`. Returns 1 when it started.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[3]);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts running when forward and run are held, unless the character is dying (status flag 8): the running step of
   step set `set`. Returns 1 when it started.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   Both games. */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->status & VER(8, 0x28)) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & CTRL_RUN) && (c & CTRL_FORWARD)) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[6]);
        return 1;
    }
    return 0;
}

/* An empty check: it never starts anything and always returns 0. In the chains it sits between the quick turn and
   the run check.
   Both games. */
s32 Char_CheckNothingBeforeRun(DrawObjFull *o, s32 a) {
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts backing away when back is held: entry 9 of step set `set`, or entry 5 (a turn) while a status flag is set
   (File 1 0x80, File 2 0x20, in set 0; what the flag means is not settled). Returns 1 when it started.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if (o->status & 0x80) {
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

/* Starts aiming (action 2) when an aim button is held: 0x400 aims at the nearest target, 0x40 at nothing. Not
   while dying, and only with a weapon that allows aiming (flag 1 in gWeapons). Returns 1 when it started.
   Both games. */
s32 Char_CheckAim(DrawObjFull *o) {
    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if ((u16)o->weaponKind != 0 && !(gWeapons[(u16)o->weaponKind].flags & 1)) {
        return 0;
    }
    if (o->ctrl.cur & CTRL_AIM) {
        o->unk24 = Char_PickAimTarget(o);
        Char_StartAction(o, 2, 0);
        return 1;
    }
    if (o->ctrl.cur & CTRL_AIM_FREE) {
        o->unkCDC = 0xFF;
        o->unk24 = 0;
        Char_StartAction(o, 2, 0);
        return 1;
    }
    return 0;
}

/* Starts the quick turn (step 0x15) when run is pressed while back is held. Not while dying or at condition 3 (no
   health left), and only with a weapon that allows it (flag 4 in gWeapons). Returns 1 when it started.
   Both games. */
s32 Char_CheckQuickTurn(DrawObjFull *o) {
    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->condition == 3) {
        return 0;
    }
    if ((u16)o->weaponKind != 0 && !(gWeapons[(u16)o->weaponKind].flags & 4)) {
        return 0;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x15);
        return 1;
    }
    return 0;
}

/* Starts step 0x38 when button 0x800 is pressed while the item in hand is below its capacity and the inventory
   holds more of it. A reload, as a good guess: the step's motion is not checked.
   Both games. */
s32 Char_CheckReload(DrawObjFull *o) {
    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->handItem != 0 && test_resource_below_capacity_and_available_compatible_inventory_quantity(o,
            o->handItem) && (o->ctrl.pressed & CTRL_USE_ITEM)) {
        Char_StartAction(o, 1, 0x38);
        return 1;
    }
    return 0;
}

/* Starts step 0xB7 when the confirm button (0x20) is pressed while a status flag is set (File 1 0x80, File 2 0x20;
   what the flag and the step mean is not settled). Returns 1 when it started.
   Both games. */
s32 Char_CheckConfirmWhileBusy(DrawObjFull *o) {
    if (!(o->status & VER(0x80, 0x20))) {
        return 0;
    }
    if (!(o->ctrl.pressed & CTRL_CONFIRM)) {
        return 0;
    }
    Char_StartAction(o, 1, 0xB7);
    return 1;
}

/* Starts step 0x11 when the left stick is flicked up and step 0x3C when it is flicked down, unless the
   character's motion is already that step's. Does nothing while dying or while button 0x80 is held. Returns 1 when
   it started.
   Both games. */
s32 Char_CheckStickFlick(DrawObjFull *o) {
    s32 q;

    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->ctrl.cur & 0x80) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0xF00000)) {
        return 0;
    }
    q = ((o->ctrl.langle + 0x2000) & 0xC000) >> 14;
    if (q == 0 && o->motionKind != 0x1E) {
        Char_StartAction(o, 1, 0x11);
        return 1;
    }
    if (q == 2 && o->motionKind != 0x42) {
        Char_StartAction(o, 1, 0x3C);
        return 1;
    }
    return 0;
}

/* An empty check: it never starts anything and always returns 0. In the chains it sits right after the condition
   change.
   Both games. */
s32 Char_CheckNothingAfterCondition(DrawObjFull *o) {
    return 0;
}

/* Runs Char_CheckActionButton when the confirm button (0x20) is pressed, except for our own player while button
   0x8000 is pressed and the map request (D_0048BF7E) is clear. Returns 1 when the action button started something.
   Both games. */
s32 check_action_button_for_local_player(DrawObjFull *o) {
    if (o->type == 0 && !(o->ctrl.pressed & CTRL_CONFIRM)) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && (o->ctrl.pressed & 0x8000) && D_0048BF7E[0] == 0) {
        return 0;
    }
    return Char_CheckActionButton(o) != 0;
}

/* An empty check: it never starts anything and always returns 0. In the standing chain it sits after the stick
   flick.
   Both games. */
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o) {
    return 0;
}

/* An empty check: it never starts anything and always returns 0. In the chains it is one of two slots right after
   Char_CheckZonesAndIdle.
   File 1 only. */
s32 Char_CheckNothingAfterZonesA(DrawObjFull *o) {
    return 0;
}

/* An empty check: it never starts anything and always returns 0. In the chains it is one of two slots right after
   Char_CheckZonesAndIdle.
   File 1 only. */
s32 Char_CheckNothingAfterZonesB(DrawObjFull *o) {
    return 0;
}

/* For Mark (character 1) when he is our own player: starts action 2 at step 0x15 (File 2: 0x1F), sub-step 1 set to
   10, when run and an aim button (0x40 or 0x400) are held. Not while dying. What this does for Mark is a weak
   guess.
   Both games. */
s32 Char_CheckMarkRunAim(DrawObjFull *o) {
    u32 c;

    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->character == 1 && o->kind == gGamePlayerNo[0] && ((c = o->ctrl.cur) & CTRL_RUN) && (c & CTRL_AIM_ANY)) {
        Char_StartActionSub(o, 2, VER(0x15, 0x1F), 10);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_port_f2.c. */
/* Looks at what is ahead with Char_ProbeAhead (55 ahead, 75 when the condition is danger, behind when backing
   away). When confirm (0x20) is pressed at a step, ledge or the like it starts climbing it (action 1, steps 0x13,
   0x47, 0x14, 0x3B or 0x56 to 0x58). Otherwise, for our own player pushing forward against a wall 96 ahead for one
   second, it touches the zones and runs the zone action. Returns 1 when an action started.
   Both games. */
#if !defined(VERSION_F2) || defined(NON_MATCHING) /* File 2 still differs */
s32 Char_CheckObstacle(DrawObjFull *o) {
    f32 v[3];
    f32 d;
    f32 a;
    s32 k;
    u16 w;

    if (o->status & 8) {
        return 0;
    }
    if (o->floorKind == 1) {
        return 0;
    }
    if (o->condition == 2) {
        d = 75.0f;
    } else {
        d = 55.0f;
    }
    k = Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -d : d);
    switch ((u16)k) {
    case 4:
    case 0x10:
        if ((o->ctrl.pressed & CTRL_CONFIRM) && prepare_contact_alignment(o, 0x2000, 50.0f)) {
            if (k == 4) {
                Char_StartAction(o, 1, 0x13);
            } else {
                Char_StartAction(o, 1, 0x47);
            }
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 8:
    case 0x20:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if ((o->status & 0x4000)
                    && !(s8)derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(o)) {
                break;
            }
            if (prepare_contact_alignment(o, 0x2000, 50.0f)) {
                if (k == 8) {
                    Char_StartAction(o, 1, 0x14);
                } else {
                    Char_StartAction(o, 1, 0x3B);
                }
                serialize_actor_state_message_candidate(o, 6);
                return 1;
            }
        }
        break;
    case 0x40:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x56);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x100:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x58);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x80:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x57);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x800:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x56);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x200:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x57);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    }
    w = Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -96.0f : 96.0f);
    if (w != 2) {
        o->wallPush = 0;
    }
    if (w != 0) {
        switch (w) {
        case 2:
            if (is_locally_controlled_actor(o) == 1 && !(o->status & 0x90)) {
                if (o->ctrl.cur & CTRL_FORWARD) {
                    v[0] = -1.0f * o->probeNormal[0];
                    v[1] = -1.0f * o->probeNormal[1];
                    v[2] = -1.0f * o->probeNormal[2];
                    a = flvecInnerProduct((f32 *)&o->unkA8, v);
                    if (a < func_00340100(0x2000)) {
                        o->wallPush = 0;
                    } else {
                        o->wallPush++;
                        if (o->wallPush >= (gOptions.halfRate ? 30 : 60)) {
                            Char_TouchZones(o, 1, 5);
                            o->wallPush = 0;
                            if (Char_DoZoneAction(o, 0)) {
                                serialize_actor_state_message_candidate(o, 3);
                                return 1;
                            }
                        }
                    }
                } else {
                    o->wallPush = 0;
                }
            }
            break;
        }
    }
    return 0;
}
#endif

/* Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that
   D_006DD9B0 gives for it (while a status flag is set only some actions are allowed). With b 0 and a character
   that is not walking, a player instead has the room's owner run it (announce_own_player_left_room). Returns 1
   when it acted.
   Both games. */
s32 Char_DoZoneAction(DrawObjFull *o, u8 b) {
    s32 k;

    if (!o->doorPending) {
        return 0;
    }
    o->doorPending = 0;
    k = o->doorAction;
    if (!k) {
        return 0;
    }
    if (o->status & VER(0x80, 0x20)) {
        if (k != 0x2F && k != 0x30 && k != 0x20 && k != 0x1F && k != 7 && k != 0x29 && k != 0x1A && k != 2 &&
            k != 1) {
            return 0;
        }
    }
    if (b == 0) {
        switch (o->act[0]) {
        case 1:
            break;
#ifdef VERSION_F2 /* File 2 also leaves a walking character (action 2, step 0x32) alone */
        case 2:
            switch (o->act[1]) {
            case 0x32:
                break;
            default:
                goto def_act;
            }
            break;
#endif
        default:
#ifdef VERSION_F2
        def_act:
#endif
            if (o->type != 0) {
                break;
            }
            if (is_locally_controlled_actor(o) == 1) {
                Char_SetStopStatus(o);
            } else if (is_session_offline() == 1) {
                execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
                o->unkBD0 = 0;
            }
            announce_own_player_left_room(o->kind);
            return 1;
        }
    }
    Char_StartAction(o, 1, D_006DD9B0[o->doorAction][b]);
    switch (o->doorAction) {
    case 0: /* never taken: doorAction is not 0 here (see the check at the top) */
        break;
    case 1:
    case 2:
        if (b == 0) {
            Char_StartAction(o, 1, o->atDoor ? 0x17U : 0x18U);
        }
        break;
    }
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* What a character does where it stands: touches the zones around it, starts a pending reaction or door (a pending
   door in motion 0x16 starts step 0xDD when it has an action), takes a zone action (Char_DoZoneAction), or starts
   the idle step 0xAE after unkBBD counts 20 or 40 frames in motions 1 and 3 (what unkBBD counts is a weak guess:
   only Char_TouchZones raises it). Returns 1 when an action started.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 1);
    if (o->reactionPending) {
        o->doorPending = 0;
        return 1;
    }
    if (o->doorPending) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        /* SLES_515.89 closes the player's status screen first, as File 2 does (type 0 is a player). */
        if (o->type == 0 && !o->isNpc) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
#endif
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
    if (!(o->status & 0x90) && o->unkBBD >= (gOptions.halfRate ? 20 : 40)) {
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

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts a turn from the turn buttons (8 turns left, 4 right) with the entries of step set `set`. Standing: turns
   while a button is held. Walking, backing away, running and the other motions: turn when a button is pressed (a
   quick turn) and keep turning while it is held (sub-step 1 set to 1). The entry depends on the motion. Returns 1
   when it started.
   File 2 has this function too (its assembly, not yet built from this C).
   File 1 only. */
s32 Char_CheckTurn(DrawObjFull *o, u8 set) {
    u32 c;
    u32 p;

    switch (o->motionKind) {
    case 0:
    case 0x21:
    case 0x2D:
        c = o->ctrl.cur;
        if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
            return 1;
        } else if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
            return 1;
        }
        break;
    case 1:
    case 0x22:
    case 0x2E:
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[4]);
                return 1;
            }
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[4], 1);
            return 1;
        }
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[5], 1);
            return 1;
        }
        break;
    case 2:
    case 0x23:
    case 0x2F:
        if (o->status & 0x80) {
            c = o->ctrl.cur;
            if (c & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[4]);
                return 1;
            }
            if (c & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
                return 1;
            }
            break;
        }
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[11]);
                return 1;
            }
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[10]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[11], 1);
            return 1;
        }
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[10], 1);
            return 1;
        }
        break;
    case 3:
    case 0x24:
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[7]);
                return 1;
            }
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[8]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[7], 1);
            return 1;
        }
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[8], 1);
            return 1;
        }
        break;
    case 4:
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[13]);
                return 1;
            }
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[14]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[13], 1);
            return 1;
        }
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[14], 1);
            return 1;
        }
        break;
    default:
        c = o->ctrl.cur;
        if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
            return 1;
        }
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
            return 1;
        }
        break;
    }
    return 0;
}

/* Step table entries 0 and 0x46 (standing): the first of a player's possible actions that starts. In order:
   confirm while busy, Mark's run-aim, stick flick, two empty checks, obstacles, the action button, zones and idle,
   two empty checks, aiming, the quick turn, an empty check, run, walk, back away, turn, and the hand item
   (reload). With the map screen up for our own player only the zones and idle check runs. Returns 1 when one
   started.
   File 1 only. */
s32 Char_CheckStandActions(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && func_006AC490()) {
        if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
            return 1;
        }
        return 0;
    }
    o->unkBBD = 0;
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckMarkRunAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStickFlick(o)) {
        return 1;
    }
    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
#ifndef VERSION_F2
    if (o->type == 0 && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterZonesB(o)) {
        return 1;
    }
#endif
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingBeforeRun(o, 0)) {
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
    if (o->type == 0 && Char_CheckReload(o)) {
        return 1;
    }
    return 0;
}

/* Starts step 0x62 (the change of condition) when the character's condition is not the one its motion started
   with. Not while a status flag is set (File 1 0x80, File 2 0x20; meaning not settled). Returns 1 when it started.
   Both games. */
s32 Char_CheckConditionChange(DrawObjFull *o) {
    u8 cond;

    if (o->status & VER(0x80, 0x20)) {
        return 0;
    }
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    cond = o->condition;
    if (o->status & 8) {
        cond = 3;
    }
    if (cond != o->prevCondition) {
        o->moveFlags |= 0x10;
        Char_StartAction(o, 1, 0x62);
        return 1;
    }
    return 0;
}

/* Takes a pending joint action request (unkC64 2; unkC65 says which of kinds 1 to 4) and reacts. Kind 1: from a
   moving step (0 to 0xE, 0x31, 0x32) starts step 0xAC, otherwise it only clears the request. Kind 2: ends the
   joint action and returns to step 0 with motion 0x2050 (the original starts step 0 twice, with the message to the
   other players between them; the second start sets sub-step 1. Kept as the original has it; not shown to be a bug).
   Kind 3 starts step 0xA1 and kind 4 step 0xA2, both only in motion 0x16. Returns 1 when it handled one.
   File 2 has this function too (its assembly, not yet built from this C).
   File 1 only. */
s32 Char_HandleJointRequest(DrawObjFull *o) {
    DrawObjFull *k;

    if (gGame.unk28 != 0) {
        return 0;
    }
    if (o->unkC64 == 2) {
        o->unkC64 = 0;
        switch (o->unkC65) {
        case 1:
            k = Char_GetLinked(o);
            if ((gGame.unkB9 & 2) || (o->condition != 2 && !(o->status & 8)) || (o->flags & 0x10000) ||
                o->unkBD0 != 0) {
                Char_ClearJointRequest(o, k);
                return VER(1, 0);
            }
#ifdef VERSION_F2
            if (o->type == 0 && (k->act[0] != 1 || k->act[1] != 0xA1 || k->act[2] >= 2)) {
                Char_ClearJointRequest(o, k);
                return 0;
            }
#endif
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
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
                case 0xA:
                case 0xB:
#ifndef VERSION_F2
                case 0xC:
                case 0xD:
                case 0xE:
#endif
                case 0x31:
#ifndef VERSION_F2
                case 0x32:
#endif
                    if (is_session_submode_1_or_2() == 1) {
                        switch (o->type) {
                        case 0:
                            o->unkC64 = 2;
                            o->unkC65 = 3;
                            o->unkC66 = Char_GetNetId(k);
                            serialize_actor_state_message_candidate(o, 8);
                            break;
                        case 1:
                            break;
                        }
                    }
                    o->unkC64 = 0;
                    o->unkC65 = 0;
                    o->unkC66 = Char_GetNetId(k);
                    o->status |= VER(0x80000, 0x8000000);
                    Char_StartAction(o, 1, 0xAC);
                    break;
                default:
                    Char_ClearJointRequest(o, k);
                    return VER(1, 0);
                }
                break;
            default:
                Char_ClearJointRequest(o, k);
                return VER(1, 0);
            }
            break;
        case 2:
            o->status &= ~VER(0x80000, 0x8000000);
            Char_StartAction(o, 1, 0);
            serialize_actor_state_message_candidate(o, 1);
            o->motionKind = 0;
            o->unk548 &= ~1;
            Char_StartActionSub(o, 1, 0, 1);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return 1;
        case 3:
            if (o->motionKind == 0x16) {
                Char_StartActionSub(o, 1, 0xA1, 2);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        case 4:
            if (o->motionKind == 0x16 && o->act[1] != 0xA2) {
                Char_StartAction(o, 1, 0xA2);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        default:
            return 0;
        }
        if (is_locally_controlled_actor(o) == 1) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        return 1;
    }
    return 0;
}

/* Step table entries 1 and 2 (turning on the spot). For a player, in order: confirm while busy, the condition
   change (for everyone), an empty check, obstacles, the action button, zones and idle, aiming, a second empty check,
   run, walk, back away, a turn button pressed and both turn buttons let go. Returns 1 once one starts.
   Both games. */
s32 Char_ChooseActionTurningOnSpot(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o) != 0) {
        return 1;
    }
    if (Char_CheckConditionChange(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingBeforeRun(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurnPressed(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurnReleased(o) != 0) {
        return 1;
    }
    return 0;
}

/* Step table entry 3 (walking). For a player, in order: confirm while busy, the condition change (for everyone),
   an empty check, obstacles, the action button, zones and idle, aiming, the quick turn, run, an empty check, back
   away, turning and the turn while walking. Returns 1 once one starts.
   Both games. */
s32 Char_ChooseActionWalking(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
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
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalkTurn(o)) {
        return 1;
    }
    return 0;
}

/* Step table entries 4 and 5 (turning while walking): the checks of walking, with the turn while walking before
   turning and the resume of walking last. Returns 1 once one starts.
   Both games. */
s32 Char_ChooseActionTurningWalking(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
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
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalkTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckResumeWalk(o)) {
        return 1;
    }
    return 0;
}

/* Step table entry 6 (running). For a player, in order: confirm while busy, the condition change (for everyone),
   an empty check, obstacles, the action button, zones and idle, aiming, the quick turn, back away, turning and the
   stop (Char_CheckStopTurn). Returns 1 once one starts.
   Both games. */
s32 Char_ChooseActionRunning(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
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
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStopTurn(o)) {
        return 1;
    }
    return 0;
}

/* Step table entries 7 and 8 (turning while running): the checks of running, with the stop before turning and the
   resume of running last. Returns 1 once one starts.
   Both games. */
s32 Char_ChooseActionTurningRunning(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStopTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckResumeRun(o)) {
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Forward is let go while walking: turns on the spot to the left (8) or right (4) with the entry of the floor's
   step set, unless a status flag is set (File 1 0x2000, File 2 0x800000; then a player goes through
   Char_CheckTurn). With no turn button held the move ends (sub-step 1 set to 0xFF). Returns 1 when it did either.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & CTRL_FORWARD)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
        case 4:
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
        if (!(o->status & 0x2000)) {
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
        if (!Char_StepAlwaysOne(o)) {
            return 0;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* With forward held, goes on walking: action 1, step 3 at sub-step 1. Returns 1 when it did.
   Both games. */
s32 Char_CheckResumeWalk(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 3, 1);
        return 1;
    }
    return 0;
}

/* With forward held, goes on running: action 1, step 6 at sub-step 1. Returns 1 when it did.
   Both games. */
s32 Char_CheckResumeRun(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 6, 1);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* While running: when forward is let go, turns on the spot to the left (8) or right (4) with the entry of the
   floor's step set or, with no turn held, ends the move (sub-step 1 set to 0xFF); when only run is let go, goes on
   at walking pace (step 3). Returns 1 when something started or ended.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & CTRL_FORWARD)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
        case 4:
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

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts the turn on the spot (entry 1 for a pressed 8, entry 2 for a pressed 4) of step set `set`. Returns 1 when
   a turn button was pressed.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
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

/* With both turn buttons (4 and 8) let go, ends the move: sub-step 1 set to 0xFF. Returns 1 when it did.
   Both games. */
s32 Char_CheckTurnReleased(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_TURN)) {
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/step_check_chains_f2.c. */
/* Step table entry 0x16: for a player, runs Char_CheckZonesAndIdle. Returns 1 when that started an action.
   File 1 only. */
s32 Char_CheckZonesInStep16(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}

/* Step table entry 0x15 (the quick turn that Char_CheckQuickTurn starts), from frame 6 of motion 0x200B on:
   obstacles, the action button, zones and idle, two empty checks, aiming, the quick turn, an empty check, run,
   walk, back away and turning. Returns 1 once one starts.
   File 1 only. */
s32 Char_ChooseActionQuickTurning(DrawObjFull *o) {
    if (o->motion != 0x200B) {
        return 0;
    }
    if (o->motionTracks[0].frame < 6.0f) {
        return 0;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterZonesB(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingBeforeRun(o, 0)) {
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

/* The confirm button's requests when the character may act: a reaction pending ends the checks; online, a request
   to a nearby character (Char_PickPlayerToHelp); a zone action
   (Char_DoZoneAction); a pick-up (action 1, step 0x16, or a message when pickUpAsked is 3); then a thing to open
   or push (actionAskedKind 1 starts step 0x36, 2 step 0x37, and the server is told). Returns 1 when one was taken.
   File 2 tests other status bits and does not look at health.
   Both games. */
s32 Char_CheckActionButton(DrawObjFull *o) {
    s32 a;
    u8 k;

    if (o->status & VER(0x3E8, 0x5E0)) {
        return 0;
    }
#ifndef VERSION_F2
    if (o->hp == 0) { /* File 2 does not look at health here */
        return 0;
    }
#endif
    switch (o->motionKind) {   /* match: a switch gives the original's branch to the next instruction */
    case 0x1A:
        k = 0;
        break;
    default:
        k = 1;
        break;
    }
    Char_TouchZones(o, k, 0);
    if (o->status & VER(0x4000, 0x1000000)) {
        Char_TouchZones(o, 2, 0);
    }
    if (o->reactionPending != 0) {
        o->doorPending = 0;
        o->pickUpAsked = 0;
        o->actionAsked = 0;
        return 1;
    }
    if (o->type == 0 && is_locally_controlled_actor(o) == 1 &&
        (a = Char_PickPlayerToHelp(o)) != 0) {
        start_substate_a1_and_publish_related_actor_request_candidate(o, a);
        o->doorPending = 0;
        o->pickUpAsked = 0;
        o->actionAsked = 0;
        return 1;
    }
    if (Char_DoZoneAction(o, 0) != 0) {
        o->pickUpAsked = 0;
        o->actionAsked = 0;
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->type == 0) {
        if (!(o->status & VER(0x80, 0x20)) && o->isNpc == 0) {
            switch (o->pickUpAsked) {
            case 1:
                o->pickUpAsked = 0;
                o->actionAsked = 0;
                if (o->act[1] == 0x1A) {
                    o->act[2] = 0x1E;
                } else {
                    Char_StartAction(o, 1, 0x16);
                }
                serialize_actor_state_message_candidate(o, 4);
                return 1;
            case 3:
                o->pickUpAsked = 0;
                o->actionAsked = 0;
                TimedText_ShowMode2For60(0xD);
                return 1;
            }
        } else {
            o->pickUpAsked = 0;
        }
    } else {
        o->pickUpAsked = 0;
    }
    if (o->actionAsked == 1) {
        o->actionAsked = 0;
        if (o->status & VER(0x88, 0x28)) {
            return 0;
        }
        switch (o->actionAskedKind) {
        case 1:
            if (is_session_submode_1_or_2() == 0 &&
                (s8)derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(o->unkCB0, o) == 0) {
                break;
            }
            Char_StartAction(o, 1, 0x36);
            o->act[3] = o->actionAskedArg;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 5, o->unkCB0);
            serialize_actor_state_message_candidate(o, 1);
            break;
        case 2:
            if (is_session_submode_1_or_2() == 0 &&
                (s8)derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(o) == 0) {
                break;
            }
            Char_StartAction(o, 1, 0x37);
            o->act[3] = o->standHeading >> 8;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 6, o->unkCB0);
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        return 1;
    }
    return 0;
}
