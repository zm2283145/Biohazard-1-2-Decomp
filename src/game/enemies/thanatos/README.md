# Thanatos

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **thanatos**

**This folder:** Thanatos Tyrant (type 43).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data.c](action_data.c)

### [door_f1.c](door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDoorBreakthrough` | Places Thanatos at its room-entry door or spawn spot, waits out the door interaction timer, plays breakthrough motion 0x12, and resets its room entry state ... |

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [thanatos.c](thanatos.c)

| Function | What it does |
|---|---|
| `count_frames_in_same_cell` | Counts the frames the actor stays inside one 8 by 8 cell of the room grid: the count restarts at 0 when it is not tracked or when it steps into another cell, ... |
| `Thanatos_StepRampValue` | Steps the value at 0x1B4 toward its limit and stops there |
| `Thanatos_IsInStrikeFrames` | Tests whether the first motion layer is inside the strike window of one of four motions (the frame range where the blow lands) |
| `Thanatos_Hurt` | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate |
| `Thanatos_Flinch` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `tick_actor_6f18a0_alternate_directional` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `enter_actor_6f18a0_primary_four_or_seven` | Puts the actor in action 7 or 4 (0xB in File 2) by its definition |

### [thanatos_f1.c](thanatos_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_UpdateScripted` | The update of a scripted Thanatos (one with a def entry), once a frame |
| `Thanatos_Init` | Action 0, step 0: sets it up when it appears and starts the action its spawn kind asks for |
| `Thanatos_LeapIntoRoom` | Its entrance: shows itself, leaps into the room and lands, setting event flags 0x9F and 0x42 and player flag 0x50 |
| `Thanatos_SetUp` | Action 0, setting up: runs the function of its current step |
| `Thanatos_Hidden` | Action 10: hides it and takes it out of play |
| `Thanatos_Roam` | Action 1, walking its route: runs the function of its current step |
| `Thanatos_RouteAheadStep` | Action 1, steps 2 and 3: goes from node to node, taking the one most nearly ahead each time, until it runs out of nodes or time |
| `Thanatos_ReturnHomeStep` | Action 1, step 4: heads back to its saved place, taking any other player it notices on the way as its target |
| `Thanatos_ChaseWalkStep` | Action 6, step 0: walks after its target, by the route map when something is in the way |
| `Thanatos_ChaseRunStep` | Action 6, step 1: runs after its target, swiping or leaping when it is in reach |
| `Thanatos_WanderStep` | Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100 |
| `filter_kind_by_distance` | Whether attack kind (1 to 3) still reaches its target: returns kind, or 0 when the target is further than 300, 150 or 200 |
| `Thanatos_GoToNextRoom` | Action 8, heading for the next room: runs the function of its current step |
| `Thanatos_ComeIntoRoom` | Action 9, coming into a room: takes it out of play and runs the function of its current step |
| `Thanatos_PlaceAtRoomEntry` | Puts it where it comes into the room: in rooms 0x51, 0x53, 0x56 and 0x5B at a fixed place and heading, returning 1 in 0x53 and 0x5B while event flag 0x3E or ... |
| `func_006C3940` | Action 9, step 1: comes into room 0x53 or 0x5B. From frame 26 of the motion it sets the room's event flag (0x3E or 0x6C) and shakes the camera; after the ... |
| `adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate` | Between frames 240 and 770 of the motion D_0070950A[0], turns it a quarter turn and clears the turn of bone 1 |
| `forward_actor_6f18a0_one` | Online, tells the others about this frame's event (unkC36) |
| `Thanatos_WaitIfNotRoomOwner` | When another player's console runs this enemy, makes it wait (action 5) for a random time and returns 1; else returns 0 |
| `func_006C4DA0` | Whether bit 0x40 of byte 0x143 is set |
| `tick_actor_6f18a0_primary_four` | Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and in motion 4 when it is far, then goes back ... |

### [thanatos_2.c](thanatos_2.c)

| Function | What it does |
|---|---|
| `func_006C4410` | Picks its next action anew and gives it back its usual shadow and collision sphere; one that another player's console runs waits instead |
| `Thanatos_Hide` | Starts action 10: hidden, without a shadow and out of play |

### [thanatos_3.c](thanatos_3.c)

| Function | What it does |
|---|---|
| `tick_actor_6f18a0_primary_three_fixed` | Plays motion 0x10 (turning the actor around when one motion had passed frame 40), then moves it on at the motion's event bit 0x40 |

### [thanatos_4.c](thanatos_4.c)

| Function | What it does |
|---|---|
| `func_006C4300` | Starts motion from frame start, blending by blend, with each layer's motion bank as variation set has it |

### [thanatos_5_f1.c](thanatos_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_Chase` | Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it has no target |
| `Thanatos_CountTargetApartFrames` | Counts up how long the two sides have stood in different zones of the room (scenarios 0x50 and 0x56 only) and clamps the count to three seconds |

### [thanatos_6_f1.c](thanatos_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_TurnAndWaitStep` | Action 1, step 1: turns round with motion 7, then waits for a target (action 5) |
| `func_006C0840` | Starts action 7 (sub-step 0xFF) at the place and heading it has saved (0xD14, 0xD4C) |
| `Thanatos_IsRouteSetToSavedPlace` | Whether its route point (unkC44) is the place saved at 0xD14 |
| `Thanatos_IsRouteSetToDoor` | Whether its route point (unkC44) is where to stand for the door it is heading for (0xABC) |
| `Thanatos_Wait` | Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step |
| `func_006C23B0` | Action 7: runs the function of its current step, or picks another action when it has no target |
| `Thanatos_FindPlayerBehind` | Which of the four players it would notice within 500 behind it (turned half round for the test), or -1 |
| `test_actor_6f18a0_cached_target_range` | When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than 200 away |

Drafts that do not match the game yet: `func_006C0BE0`.

### [thanatos_7_f1.c](thanatos_7_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_SetTurnToPoint` | Sets the turn rate (0x9A) and the frame count (0xC) needed to face point p |
| `func_006C21E0` | Maps the frame of motion 0xC8 (low byte, bits 0x7E, so the 0x8C case never comes up) to 0x18, 0x1A, 0x28 or 0x2A; 0 for other frames or when the target is ... |
| `func_006C31B0` | Advances the record route of this actor's slot, samples its first route point and updates the actor's record position from the resolved descriptor with a ... |
| `Thanatos_PauseAfterEntryStep` | Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls func_006C4410 and Enemy_ForgetTargets when it ends; runs the actor's animation and sets ... |
| `Thanatos_PickCalmAction` | Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's state check refuses |
| `Thanatos_PickSpottedAction` | As Thanatos_PickCalmAction for a three-step row: also copies the row's fourth byte into the actor and clears the last step |
| `Thanatos_PickAttack` | As Thanatos_PickSpottedAction, also timing its next move from the actor's step row; for a player in danger (condition 2) step 2 becomes step 1 |

### [thanatos_8_f1.c](thanatos_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_WaitStep` | Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of func_006C0BE0: starts the follow-up action ... |
| `Thanatos_StrikeStep` | Action 2, steps 0, 1 and 3: strikes at its target with the step's motion, turning after it when it leaves its view |
| `Thanatos_Attack` | Runs the handler for the actor's sub-action and sets player flag 0x50 |
| `Thanatos_IsPathToTargetBlocked` | Tells whether something blocks the line from the actor to its current target (D_0023BFF4) |

### [thanatos_get_room_floor_band_f1.c](thanatos_get_room_floor_band_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_GetRoomFloorBand` |  |
| `Thanatos_TakeHit` |  |
| `Thanatos_OpenAndCrossDoor` |  |

### [thanatos_stagger_and_hold.c](thanatos_stagger_and_hold.c)

| Function | What it does |
|---|---|
| `Thanatos_StaggerAndHold` |  |

### [thanatos_turn_and_watch.c](thanatos_turn_and_watch.c)

| Function | What it does |
|---|---|
| `Thanatos_TurnAndWatchTarget` | Plays motion 0x14 and watches the target: once it is far enough away and out of view, turns toward it until it is in view again |

### [thanatos_walk_to_door.c](thanatos_walk_to_door.c)

| Function | What it does |
|---|---|
| `Thanatos_WalkToDoorStep` | Action 8, step 0: walks to the door to the next room, from route point to route point, and starts step 1 when it gets there |

Made by `tools/signs.py`.
