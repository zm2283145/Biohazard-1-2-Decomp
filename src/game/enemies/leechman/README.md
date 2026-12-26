# Leechman

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **leechman**

**This folder:** The Leech Man (enemy type 27): choosing what to do next, and where it stands against its victim.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_offsets_f1.c](action_offsets_f1.c)

**File 1 only.**

### [leechman.c](leechman.c)

| Function | What it does |
|---|---|
| `Leechman_ChaseTarget` | Action 1, step 5 |
| `Leechman_ChaseItem` | Action 1, step 8 |
| `Leechman_ReachItem` | Action 1, step 9 |
| `Leechman_WalkToPoint` | Action 1, step 11 |
| `Leechman_SwipeTarget` | Action 2, step 0 |
| `Leechman_EnterAtPlace` | Action 5, step 1 |

### [leechman_f1.c](leechman_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_WalkAlongRouteStep` | Action 1, step 3: walks along the room's route points until its wait ends, it finds a target or an item to go for, or it runs into what step 13 is for |
| `Leechman_Update` | Runs the leechman for one frame: remembers where it was, answers a hit, hides it when it is in another room than its set says, runs its action, moves it by its ... |
| `Leechman_IsFacingDoor` | In scenario 0x1C, room 0x20, on the machine that runs the room: tells whether the leechman walks into the room's door |
| `Leechman_ShouldLeaveRoom` | Tells whether the leechman should leave its room (action 1, step 11) |
| `Leechman_EmergeAtSpawnPoint` | Action 5, step 3: comes out in a room: hidden above one of the room's points for a while, then appears with one motion and idles |
| `Leechman_Init` | Action 0 |
| `Leechman_IdleStep` | Action 1, step 0: stands still until its wait ends or it finds a target or an item to go for; from some entry points it plays one of two other motions first |

### [leechman_4_f1.c](leechman_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_UseDoorAction29` | Action 1, step 13 |
| `Leechman_StrikeDoor` | Action 1, step 14 |
| `Leechman_TakeHit` | Applies hit damage to a leechman, releases or interrupts a grab, and starts its stagger or knockdown reaction |

### [leechman_6_f1.c](leechman_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_Grab` | It moves into place over five frames, alternates two motions four times, then lets go |
| `Leechman_GrabMotion15` | The grab that starts at motion 15 |
| `Leechman_GrabMotion19` | The grab that starts at motion 19 |
| `Leechman_ReactToHit` | Leechman plays a hit reaction, then takes the recovery step for that same hit |

### [leechman_choose_action_f1.c](leechman_choose_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_PlayMotion` | Starts a motion, blending into it over 40 frames except into 5 (and from it into 6), 0xF to 0x16, 0x21 and 0x22 |
| `Leechman_ChooseIdleStep` | Idles (action 1), or leaves its room (step 11) when it should |
| `Leechman_ChooseAction` | Picks the next action toward its target: an attack (action 2) when it may and the target is in reach, else going for it (action 1, step 5, or 4 within 100), ... |
| `Leechman_StartAction` | Starts an action at a step |
| `Leechman_IsRoomClosed` | Whether the leechman may not come out in a room |

### [leechman_down_steps_f1.c](leechman_down_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_PlayTurnedMotionStep` | Action 4, step 5: plays that motion to its end, then goes to action 4, step 0 |
| `Leechman_PlayTurnedOtherWayMotionStep` | Action 4, step 7: plays that motion to its end, then goes to action 4, step 0 |
| `Leechman_GetUpStep` | Action 4, step 1: gets up with its first get-up motion, refilling its health if it had none, and goes back to idling (action 1, step 0) when the motion ends |
| `Leechman_GetUpAfterLieStillStep` | Action 4, step 3: gets up with its second get-up motion, refilling its health if it had none, and goes back to idling (action 1, step 0) when the motion ends |
| `Leechman_HoldTurnedStep` | Action 4, step 4: turns a quarter turn and holds the first frame of a motion until its wait runs out, then goes to action 4, step 5 |
| `Leechman_HoldTurnedOtherWayStep` | Action 4, step 6: turns a quarter turn the other way and holds the first frame of a motion until its wait runs out, then goes to action 4, step 7 |
| `Leechman_WaitToEmergeStep` | Action 5, step 2: stays hidden until its enemy set releases it and this machine runs the room, tells the other players, then goes to action 5, step 3 to come ... |

### [leechman_find_target_f1.c](leechman_find_target_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_GlideStep` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 2 (3 when it is more than 200 away), then takes over the action and timers ... |
| `Leechman_HideForAWhileStep` | Action 5, step 4: stays hidden for a minute in a room that has leechman points, then tells the other players and goes to action 5, step 1 |
| `Leechman_FindTargetOrItem` | Looks for a target within 250 units and for an item to go for; returns whether it found either |
| `Leechman_ChooseItemOrPlayer` | Goes for the nearest item lying about (action 1, step 8) or, when there is none, for the player it remembers when that player is in the room; returns whether ... |
| `Room_RemoveFirstResource3200` | Removes the first unowned resource of type 0x3200 in a room; returns 1 when there was one |

### [leechman_leave_room_f1.c](leechman_leave_room_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_TurnWhileIdleStep` | Action 1, step 2: turns on the spot while idle, 1.5 degrees a frame, until its wait runs out (then it picks an idle step) or it finds a target or an item to go ... |
| `Leechman_LeaveRoomStep` | Action 1, step 12: leaves its room: moves to the room's nearest leechman point, plays one motion, tells the other players it has moved to room 0x23 and goes to ... |
| `Leechman_GrabAttackStep` | Action 2, step 1: reaches for its target with one motion, turning toward it; when the motion ends it chooses its next action, and when the target answers the ... |
| `Leechman_SetStepTimers` | Sets the timers an enemy starts its action and step with: action 1 by step (step 0 from D_006D7020), action 4's even steps below 8 by the difficulty; then ... |
| `Leechman_FindNearestRoomPoint` | Finds the room's leechman point nearest to the leechman, within 10000 units, copies it to `out` and returns its number; returns -1 for a room that is closed or ... |
| `Leechman_PickSpawnPoint` | Picks the point of a room where a leechman comes out: nearest to a certain item (modes 0 and 1), to a player (2 and 3), or at random; returns its number, or ... |

### [leechman_run_action1_f1.c](leechman_run_action1_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_RunAction1` | Action 1 |

### [leechman_steps_f1.c](leechman_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_ListenStep` | Plays its first idle motion, then chooses its next idle step when the motion ends or a target appears |
| `Leechman_WaitStep` | Waits in idle; when its wait ends it chooses between attacking, approaching and waiting again |
| `Leechman_TurnInPlaceStep` | Turns on the spot, 1.5 degrees a frame, while its turning motion plays; when the motion ends it chooses its next move |
| `Leechman_LungeStep` | Plays one motion (probably an attack) and, when it ends, chooses between attacking, approaching and waiting |
| `Leechman_TakeItemStep` | Plays one motion and takes the nearest item lying around, then chooses an idle step when the motion ends |
| `Leechman_Attack` | Action 2, attacking: sets its unkC37 byte to 1 (meaning not known), shows the leechman on its first step and runs the attack step it is in |
| `Leechman_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte and its unkC37 byte to 1 (meanings not known), shows the leechman on its first step and runs ... |
| `Leechman_Flinch` | Action 3, step 0: flinches with one of two motions (by the side it was hit on), then goes back to moving: action 1, step 4, in its sub-phase 10 |
| `Leechman_Down` | Action 4, being down: clears its unkC37 byte (meaning not known), shows the leechman on its first step and runs the step it is in |
| `Leechman_LieDownStep` | Action 4, step 0: lies down, switching between holding still and moving at random times, until its wait ends; then goes to action 4, step 1 |
| `Leechman_LieStillStep` | Lies in one motion, holding it still for a second or so, running it once and holding it again for a few seconds, until its timer ends; then goes to action 4, ... |
| `Leechman_Hidden` | Action 5, hidden: takes the leechman out of play and runs the step it is in |
| `Leechman_StayHidden` | Hides the enemy, and on its first frame stops its movement |
| `Leechman_NoticeTarget` | Goes for its target, or starts action 1, step 7 when the target is in the state the leechman reacts to; does nothing without a target |
| `Leechman_RollTurnSide` | In action 1, step 2, picks at random which way it turns (0 or 1) |
| `Leechman_SetStartMotion` | Starts the first motion the leechman plays for its current action and step |
| `Leechman_GetSpawnPoint` | Copies one of the room's points where a leechman can come out; returns 1, or 0 when the room has no such point |
| `Leechman_TrackFlaggedPlayers` | Notes, one bit per player, which active players are in the state the leechman reacts to, and which one entered it last |
| `Leechman_UpdatePulses` | Counts two repeating timers down and publishes each as a fraction of its period |

### [room_points_f1.c](room_points_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

Made by `tools/signs.py`.
