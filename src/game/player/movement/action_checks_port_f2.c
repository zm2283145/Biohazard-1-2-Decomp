// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > movement > action_checks_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* How a player character decides what to do next, part 1: the single checks, and the check lists for standing and for
   steps 1 to 8 (turning, walking, running).

   A character's action is four bytes in act[]: the action (act[0]: 1 moving about, 2 aiming ...), its step (act[1])
   and two sub-steps (act[2], act[3]; sub-step 0xFF ends the step and the character stands). Each frame, beside action
   1's current step, the game runs that step's control check from the table gActionOneStepChecks (D_006DDB30 in File 1,
   D_0071ED30 in File 2). A control check is a list of single checks. Each single check tests the controls: either it
   starts another action (Char_StartAction) and answers 1, or it answers 0 and the next one runs. A check guarded by
   `o->type == ACTOR_TYPE_PLAYER` is for player characters (the players and the computer's partners); the condition
   change also runs for other people.

   Which function runs beside each step (the rest are in step_check_chains.c):
     0 and 0x46   standing                    Char_CheckStandActions
     1, 2         turning on the spot         Char_ChooseActionTurningOnSpot
     3            walking                     Char_ChooseActionWalking
     4, 5         turning while walking       Char_ChooseActionTurningWalking
     6            running                     Char_ChooseActionRunning
     7, 8         turning while running       Char_ChooseActionTurningRunning
     0x15         the quick turn              Char_ChooseActionQuickTurning

   The steps the checks start come from gWalkStepSets (walk_step_sets.h), one list of steps for each kind of ground;
   "entry 3 of step set `set`" is the walking step of the list for the ground the character is on. The lists: set 0
   (steps 0 to 0xE) on ordinary floors,
   set 1 (steps 0x4A to 0x55) on floors of kind 3 (water, as a good guess: the Gamma Hunter lets go into step 0x4A on
   it), set 2 (steps 0x74 to 0x7C) for the way of moving after a climb. Controls: CTRL_ names in ctrl_bits.h (forward
   1, back 2, left 4, right 8, run 0x10, confirm 0x20, aim 0x40 and 0x400, use item 0x800). Distances are in game
   units. Frames: the game runs at 30 a second, with gOptions.halfRate set; counts written halfRate ? A : B use A (B is
   the same time in sixtieths of a second, for File 2's COLLECTION at 60).
   Other words: a "piece" is a step's progress number (act[2]); a check that "stops" the character marks its step's
   piece as 0xFF, finished, and the character stands. "Answers 0": the check started nothing, so the next one runs.
   Status bits (in the character's status): 8 dying; 0x80 (File 2: 0x20) one bit whose use is not known yet; 0x2000
   the player steers with the stick.

   How the games differ: File 2's own copies of the checks that differ are in action_checks_f2.c.

   Games: Both games.
   Versions: Japanese. */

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
#include "enums/condition.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "action_checks_decls.h"
#ifdef VERSION_F2
#include "action_checks_f2_names.h"
#endif

/* The standing step's checks: each starts its action (1 when it did). */

/* Starts walking when forward is held: the walking step (entry 3) of the step list for the ground it is on (`set`; see
   the file top). You see the character start to walk. Runs inside the control checks of standing and turning. Returns
   1 when it started. Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */

/* Starts running when forward and run are held: the running step (entry 6) of the step list for the ground it is on
   (`set`). You see the character break into a run. Not while dying (status bit 8, the zero condition). Runs inside the
   control checks of standing, turning and walking. Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2's copy also stops for status bit 0x20 (mask 0x28).

   Games: File 1 only.
   Versions: Japanese. */

/* An empty check: it never starts anything, so the next check runs. In the control checks it sits between the quick
   turn and the run. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */

/* Starts backing away when back is held: entry 9 of the step list for the ground it is on (`set`). You see the
   character step backwards. While status bit 0x80 is set (what it is for is not known yet) it starts entry 5 instead,
   a turn on the spot. Runs inside the control checks of standing, turning and walking. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c (its status bit is 0x20).

   Games: File 1 only.
   Versions: Japanese. */

/* Starts aiming (action 2) when an aim button is held: CTRL_AIM (0x400) aims at the nearest target
   (Char_PickAimTarget), CTRL_AIM_FREE (0x40) at nothing. You see the character raise its weapon. Not while dying or
   with one of two more status bits set (0x98: 8 dying, 0x10 and 0x80 not known yet), and only with nothing in hand or
   a weapon the weapons table marks as one you can aim. Runs inside the control checks of standing and moving.
   Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */

/* Starts the quick turn (step 0x15: the character spins round to face the other way) when run is pressed while back is
   held. Not while dying or with one of two more status bits set (0x98, as in Char_CheckAim), not with no health left
   (condition 3), and only with nothing in hand or a weapon the weapons table marks as allowing the quick turn. Runs
   inside the control checks of standing, walking and backing away. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */

/* Starts step 0x38, the reload, when use item (CTRL_USE_ITEM, 0x800) is pressed while the weapon in hand is below its
   capacity and the inventory holds more ammunition for it (test_resource_below_capacity_and_available_compatible_inventory_quantity). Step 0x38 runs Char_StepReload, which
   loads the weapon from what the character carries: you see the character reload. Not while status bits 0x98 are set
   (as in Char_CheckAim). Runs in the standing check. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */

/* Starts step 0xB7 when confirm (0x20) is pressed while status bit 0x80 is set. What the bit and the step are is not
   known yet, so what the player sees is not known either. It is the first check of most moving steps. Returns 1 when
   it started.
   Name: worked out from what it does.

   How the games differ: File 2's status bit is 0x20.

   Games: Both games.
   Versions: Japanese. */

/* Starts step 0x11 when the left stick is flicked up and step 0x3C when it is flicked down, unless the character's
   character is already doing that step's move (what others see it doing, motionKind, is 0x1E for step 0x11 and 0x42
   for step 0x3C). Step 0x11 holds one animation over the standing one and step 0x3C plays one animation, then stands;
   which moves these are is not known yet. The flick's direction is the stick's angle in quarters of a turn (0x10000 is
   a full turn). Not while status bits 0x98 are set or while button 0x80 (one of the shoulder buttons; which one is not
   checked) is held. Runs in the standing check. Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */

/* An empty check: it never starts anything, so the next check runs. In the control checks it sits right after the
   condition change. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */

/* The action button's check: when confirm (0x20) is pressed, runs Char_CheckActionButton (doors, zones, pick-ups,
   helping a partner). For our own player it does nothing in a frame when button 0x8000 (one of the controller's
   buttons; which one is not checked) is pressed too, unless the map is up (a value in game memory names the player
   whose map is open). People who are not players skip the button test. Runs inside the control checks of standing and
   moving. Returns 1 when the action button started something.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */

/* An empty check: it never starts anything, so the next check runs. In the standing check it sits after the stick
   flick.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */

/* An empty check: it never starts anything, so the next check runs. It is the first of two empty places right after
   Char_CheckZonesAndIdle. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */

/* An empty check: it never starts anything, so the next check runs. It is the second of two empty places right after
   Char_CheckZonesAndIdle. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */

/* Starts Mark's own special action when you play Mark and hold run and an aim button (0x40 or 0x400) together: action
   2, step 0x15, started at piece 10 (the eight characters' own specials are action 2's steps 0x14 to 0x1B, one for
   each character; Mark's is 0x15). You see Mark start his special move. Not while status bits 0x98 are set. Runs in
   the standing check. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2's step is 0x1F (its specials are steps 0x1E to 0x25) and it tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */

/* Looks at what is in front of the character and, when you press confirm (0x20) there, starts the move for it.

   What the player sees: at a low obstacle the character climbs it; pushing forward against a wall for a second can
   start that wall's zone action.
   When the game runs it: inside the control checks of standing, turning, walking and running.
   In: o, the character. Out: 1 when an action started, else 0.
   Steps:
     1. Not while dying (status bit 8) or on a floor of kind 1.
     2. Look ahead (Char_ProbeAhead): 55 game units, 75 in danger, behind it while backing away (motion kind 2).
     3. By what is there (the look answers with the marks of the wall or ledge it met), with confirm pressed and the
        character lined up with it (prepare_contact_alignment, within an eighth of a turn and 50 units): marks 4 and
        0x10 start steps 0x13 and 0x47 (walk to the spot and play one long move there, such as climbing up); marks 8
        and 0x20 start steps 0x14 and 0x3B (the same with no shadow; not while status bit 0x4000 is set and
        Grid_ExitHalfHeight says no); marks 0x40 and 0x800 start step 0x56 (walk to the spot and play one move, then
        step 0x4A), 0x80 and 0x200 step 0x57 (the same with another move), 0x100 step 0x58 (a drop down into water).
        Each also tells the other players (update kind 6).
     4. Look 96 units ahead for a wall (mark 2). Our own player pushing forward against it, facing it to within an
        eighth of a turn, counts frames in wallPush; after one second of pushing (30 frames at 30 a second) it touches
        the zones there and runs the zone action (Char_DoZoneAction).
   Name: worked out from what it does.

   How the games differ: File 2 runs its original machine code for this function; this C does not rebuild it yet.

   Games: Both games.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckObstacle(DrawObjFull *o) {
    f32 v[3];
    f32 d;
    f32 a;
    s32 k;
    u16 w;

    /* step 1: not while dying, nor on a floor of kind 1 */
    if (o->status & 8) {
        return 0;
    }
    if (o->floorKind == 1) {
        return 0;
    }
    /* step 2: look 55 units ahead (75 in danger; behind it while backing away) */
    if (o->condition == CONDITION_DANGER) {
        d = 75.0f;
    } else {
        d = 55.0f;
    }
#ifdef VERSION_F2
    k = (u16)Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -d : d);
#else
    k = Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -d : d);
#endif
#ifdef VERSION_F2
    if (o->motionKind == 0x16) {
        return 0;
    }
#endif
    /* step 3: confirm at an obstacle starts its move */
    switch (VER((u16)k, k)) {
    case 4:
    case 0x10:
        if ((o->ctrl.pressed & CTRL_CONFIRM) &&
            VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
#ifdef VERSION_F2
            if (Grid_FindOccupantUnder(&o->pushObject, o->pos)) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 6, o->pushObject);
            }
#endif
            if (k == 4) {
                Char_StartAction(o, 1, 0x13);
            } else {
                Char_StartAction(o, 1, 0x47);
            }
            serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 8:
    case 0x20:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
#ifndef VERSION_F2
            if ((o->status & 0x4000)
                    && !(s8)Grid_ExitHalfHeight(&o->actor)) {
                break;
            }
#endif
            if (VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
#ifdef VERSION_F2
                if (Char_IsAheadClear(o)) {
                    if (!is_session_submode_1_or_2() && !(s8)(s32)Grid_GetHalfValue(o->pushObject, o)) {
                        break;
                    }
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 5, o->pushObject);
                }
#endif
                if (k == 8) {
                    Char_StartAction(o, 1, 0x14);
                } else {
                    Char_StartAction(o, 1, 0x3B);
                }
                serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
                return 1;
            }
        }
        break;
    case 0x40:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x56);
            serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 0x100:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x58);
            serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 0x80:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x57);
            serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
#ifndef VERSION_F2
    case 0x800:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x56);
            serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 0x200:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x57);
            serialize_actor_state_message_candidate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
#endif
    }
    /* step 4: pushing against a wall 96 units ahead for a second runs its zone action */
    w = Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -96.0f : 96.0f);
    if (w != 2) {
        o->wallPush = 0;
    }
    if (w != 0) {
        switch (w) {
        case 2:
            if (is_locally_controlled_actor(o) == 1 && !(o->status & VER(0x90, 0x28))) {
                if (o->ctrl.cur & CTRL_FORWARD) {
                    v[0] = -1.0f * o->probeNormal[0];
                    v[1] = -1.0f * o->probeNormal[1];
                    v[2] = -1.0f * o->probeNormal[2];
                    /* facing the wall to within an eighth of a turn */
                    a = flvecInnerProduct((f32 *)&o->forward[0], v);
                    if (a < func_00340100(0x2000)) {
                        o->wallPush = 0;
                    } else {
                        o->wallPush++;
                        if (o->wallPush >= (gOptions.halfRate ? 30 : 60)) {
                            Char_TouchZones(o, 1, 5);
                            o->wallPush = 0;
                            if (Char_DoZoneAction(o, 0)) {
                                serialize_actor_state_message_candidate(o, 3); /* (online) tell the other players' machines (update kind 3) */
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

/* Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that the
   game's table of zone actions gives for that action and for b. While status bit 0x80 is set only some actions are
   allowed (0x2F, 0x30, 0x20, 0x1F, 7, 0x29, 0x1A, 2 and 1). For a door (actions 1 and 2) with b 0 it then starts step
   0x17 at the door, else step 0x18 (walk to the door's spot and play the door's own animation).
   What the player sees: the character opens the door, climbs, picks up or does whatever the zone is for.
   When the game runs it: from the action button, the zone check and the wall push, and from the partners' and the
   people's way-finding.
   In: o, the character; b, which column of the table (0 for a player at the controls). Out: 1 when it acted. With b 0
   and a player not in action 1, it stops instead and tells the other players' machines it has left its room
   (announce_own_player_left_room); offline a computer partner is taken through the door with it.
   Name: worked out from what it does. Draft: not yet rebuilt byte for byte; 2 machine words still come out in another
   order in both games, and the game runs the original machine code meanwhile.

   How the games differ: File 2 also lets a character in action 2 step 0x32 through, and its status bit is 0x20.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
#endif

/* What a character does where it stands: it touches the zones around it, starts a pending reaction or door, takes a
   zone action, or leans against a pushable object.
   When the game runs it: inside nearly every control check of action 1.
   In: o, the character. Out: 1 when an action started (or a reaction is pending), else 0.
   Steps:
     1. Touch the zones round it (Char_TouchZones, kinds 7 and 1).
     2. A reaction pending: drop any door request and answer 1.
     3. A door request in motion kind 0x16: start step 0xDD when it has an action.
     4. A zone action (Char_DoZoneAction): tell the other players (update kind 3).
     5. A count kept in the character (unkBBD; only Char_TouchZones raises it) grows each frame it walks into a
        pushable object; when it did not grow this frame it starts again from 0. After two-thirds of a second of
        pushing (20 frames at 30 a second) while walking or running (motion kinds 1 and 3), and with status bits 0x90
        clear, start step 0xAE (leaning on the object) for up to 30 seconds, and send message 3 naming the room object
        it pushes.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */

/* Starts a turn from the turn buttons (left 4, right 8) with the turning steps of the step list for the ground it is
   on (`set`). By what the character is doing (its motion kind, one number for each list): standing (0, 0x21, 0x2D)
   turns while a button is held. Walking (1, 0x22, 0x2E), backing away (2, 0x23, 0x2F), running (3, 0x24) and step
   0xC's move (4): a press starts the turn, and a held button keeps it going (the turn starts again past its opening
   piece). With status bit 0x2000 set (the player steers with the stick) only the held form runs. Backing away with
   status bit 0x80 set turns on the spot instead. You see the character turn left or right. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2 has this function too; its assembly is not rebuilt from this C yet.

   Games: File 1 only.
   Versions: Japanese. */
