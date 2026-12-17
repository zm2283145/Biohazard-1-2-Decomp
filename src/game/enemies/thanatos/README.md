# Thanatos

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **thanatos**

**This folder:** Thanatos Tyrant (type 43).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [door_f1.c](door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDoorBreakthrough` | Places Thanatos at its room-entry door or spawn spot, waits out the door interaction timer, plays breakthrough motion 0x12, and resets its room entry state ... |

### [thanatos.c](thanatos.c)

| Function | What it does |
|---|---|
| `count_frames_in_same_cell` | Counts the frames the actor stays inside one 8 by 8 cell of the room grid: the count restarts at 0 when it is not tracked or when it steps into another cell, ... |
| `func_006BEDC0` | Steps the value at 0x1B4 toward its limit and stops there |
| `func_006C1150` | Tests whether the first motion layer is inside the strike window of one of four motions (the frame range where the blow lands) |
| `func_006C3BD0` | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate |
| `func_006C3C20` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `tick_actor_6f18a0_alternate_directional` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `enter_actor_6f18a0_primary_four_or_seven` | Puts the actor in action 7 or 4 (0xB in File 2) by its definition |
| `Thanatos_StaggerAndHold` | Plays stagger motions 0xC and 0x13, holds motion 0x19 for a difficulty-scaled duration, and recovers in 0x18 |

### [thanatos_f1.c](thanatos_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006BEE60` | Action 0, setting up: runs the function of its current step |
| `func_006BF790` | Action 10: hides it and takes it out of play |
| `func_006BF7B0` | Action 1, walking its route: runs the function of its current step |
| `func_006BF7D0` | Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100 |
| `filter_kind_by_distance` | Whether attack kind (1 to 3) still reaches its target: returns kind, or 0 when the target is further than 300, 150 or 200 |
| `func_006C2B20` | Action 8, heading for the next room: runs the function of its current step |
| `func_006C2B40` | Action 8, step 0: walks to the door to the next room, from route point to route point, and starts step 1 when it gets there |
| `func_006C3480` | Action 9, coming into a room: takes it out of play and runs the function of its current step |
| `func_006C3770` | Puts it where it comes into the room: in rooms 0x51, 0x53, 0x56 and 0x5B at a fixed place and heading, returning 1 in 0x53 and 0x5B while event flag 0x3E or ... |
| `func_006C3940` | Action 9, step 1: comes into room 0x53 or 0x5B. From frame 26 of the motion it sets the room's event flag (0x3E or 0x6C) and shakes the camera; after the ... |
| `adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate` | Between frames 240 and 770 of the motion D_0070950A[0], turns it a quarter turn and clears the turn of bone 1 |
| `forward_actor_6f18a0_one` | Online, tells the others about this frame's event (unkC36) |
| `func_006C45B0` | When another player's console runs this enemy, makes it wait (action 5) for a random time and returns 1; else returns 0 |
| `func_006C4DA0` | Whether bit 0x40 of byte 0x143 is set |
| `tick_actor_6f18a0_primary_four` | Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and in motion 4 when it is far, then goes back ... |

### [thanatos_2.c](thanatos_2.c)

| Function | What it does |
|---|---|
| `func_006C4410` | Picks its next action anew and gives it back its usual shadow and collision sphere; one that another player's console runs waits instead |
| `func_006BF240` | Starts action 10: hidden, without a shadow and out of play |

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
| `func_006C1530` | Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it has no target |
| `func_006C4DB0` | Counts up how long the two sides have stood in different zones of the room (scenarios 0x50 and 0x56 only) and clamps the count to three seconds |

### [thanatos_6_f1.c](thanatos_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006BFD40` | Action 1, step 1: turns round with motion 7, then waits for a target (action 5) |
| `func_006C0840` | Starts action 7 (sub-step 0xFF) at the place and heading it has saved (0xD14, 0xD4C) |
| `func_006C08F0` | Whether its route point (unkC44) is the place saved at 0xD14 |
| `func_006C0950` | Whether its route point (unkC44) is where to stand for the door it is heading for (0xABC) |
| `func_006C09B0` | Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step |
| `func_006C23B0` | Action 7: runs the function of its current step, or picks another action when it has no target |
| `func_006C4A00` | Which of the four players it would notice within 500 behind it (turned half round for the test), or -1 |
| `test_actor_6f18a0_cached_target_range` | When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than 200 away |
| `Thanatos_TurnAndWatchTarget` | Plays motion 0x14 and turns toward D_0023BFF4 until the target enters the view cone |
| `Thanatos_GetRoomFloorBand` | Maps a world y coordinate in room 0x50 or 0x56 to floor band 0..2, or -1 outside those bands |
| `Thanatos_TakeHit` | Applies incoming hit damage, runs the hit reaction callback, and sets defeat or flinch actions |
| `Thanatos_OpenAndCrossDoor` | Opens or enters the target door in motions 0x17, 0x12, and 3 while sliding toward saved |

Drafts that do not match the game yet: `func_006C0BE0`.

### [thanatos_7_f1.c](thanatos_7_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006C1270` | Sets the turn rate (0x9A) and the frame count (0xC) needed to face point p |
| `func_006C21E0` | Maps the frame of motion 0xC8 (low byte, bits 0x7E, so the 0x8C case never comes up) to 0x18, 0x1A, 0x28 or 0x2A; 0 for other frames or when the target is ... |
| `func_006C31B0` | Advances the record route of this actor's slot, samples its first route point and updates the actor's record position from the resolved descriptor with a ... |
| `func_006C3B20` | Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls func_006C4410 and func_006050D0 when it ends; runs the actor's animation and sets player ... |
| `func_006C44D0` | Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's state check refuses |
| `func_006C4640` | As func_006C44D0 for a three-step row: also copies the row's fourth byte into the actor and clears the last step |
| `func_006C4730` | As func_006C4640, also timing its next move from the actor's step row; for a player in danger (condition 2) step 2 becomes step 1 |

### [thanatos_8_f1.c](thanatos_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006C0A30` | Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of func_006C0BE0: starts the follow-up action ... |
| `func_006C0D50` | Runs the handler for the actor's sub-action and sets player flag 0x50 |
| `func_006C4AC0` | Tells whether something blocks the line from the actor to its current target (D_0023BFF4) |

Made by `tools/signs.py`.
