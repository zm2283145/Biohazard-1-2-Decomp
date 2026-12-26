# Movement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **movement**

**This folder:** Standing, walking, running, turning and aiming from the controls.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_checks.c](action_checks.c)

| Function | What it does |
|---|---|
| `Char_CheckWalk` | Starts walking when forward is held: the walking step of step set `set`. Returns 1 when it started |
| `Char_CheckRun` | Starts running when forward and run are held, unless the character is dying (status flag 8): the running step of step set `set`. Returns 1 when it started |
| `Char_CheckNothingBeforeRun` | An empty check: it never starts anything and always returns 0 |
| `Char_CheckBackAway` | Starts backing away when back is held: entry 9 of step set `set`, or entry 5 (a turn) while a status flag is set (File 1 0x80, File 2 0x20, in set 0; what the ... |
| `Char_CheckAim` | Starts aiming (action 2) when an aim button is held: 0x400 aims at the nearest target, 0x40 at nothing |
| `Char_CheckQuickTurn` | Starts the quick turn (step 0x15) when run is pressed while back is held |
| `Char_CheckReload` | Starts step 0x38 when button 0x800 is pressed while the item in hand is below its capacity and the inventory holds more of it |
| `Char_CheckConfirmWhileBusy` | Starts step 0xB7 when the confirm button (0x20) is pressed while a status flag is set (File 1 0x80, File 2 0x20; what the flag and the step mean is not settled) |
| `Char_CheckStickFlick` | Starts step 0x11 when the left stick is flicked up and step 0x3C when it is flicked down, unless the character's motion is already that step's |
| `Char_CheckNothingAfterCondition` | An empty check: it never starts anything and always returns 0 |
| `check_action_button_for_local_player` | Runs Char_CheckActionButton when the confirm button (0x20) is pressed, except for our own player while button 0x8000 is pressed and the map request ... |
| `Char_CheckNothingAfterStickFlick` | An empty check: it never starts anything and always returns 0 |
| `Char_CheckNothingAfterZonesA` | An empty check: it never starts anything and always returns 0 |
| `Char_CheckNothingAfterZonesB` | An empty check: it never starts anything and always returns 0 |
| `Char_CheckMarkRunAim` | For Mark (character 1) when he is our own player: starts action 2 at step 0x15 (File 2: 0x1F), sub-step 1 set to 10, when run and an aim button (0x40 or 0x400) ... |
| `Char_CheckObstacle` | File 2 still differs |
| `Char_DoZoneAction` | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that D_006DD9B0 gives for it (while a status flag is set ... |
| `Char_CheckZonesAndIdle` | What a character does where it stands: touches the zones around it, starts a pending reaction or door (a pending door in motion 0x16 starts step 0xDD when it ... |
| `Char_CheckTurn` | Starts a turn from the turn buttons (8 turns left, 4 right) with the entries of step set `set`. Standing: turns while a button is held |
| `Char_CheckStandActions` | Step table entries 0 and 0x46 (standing): the first of a player's possible actions that starts |
| `Char_CheckConditionChange` | Starts step 0x62 (the change of condition) when the character's condition is not the one its motion started with |
| `Char_HandleJointRequest` | Takes a pending joint action request (unkC64 2; unkC65 says which of kinds 1 to 4) and reacts |
| `Char_ChooseActionTurningOnSpot` | Step table entries 1 and 2 (turning on the spot) |
| `Char_ChooseActionWalking` | Step table entry 3 (walking) |
| `Char_ChooseActionTurningWalking` | Step table entries 4 and 5 (turning while walking): the checks of walking, with the turn while walking before turning and the resume of walking last |
| `Char_ChooseActionRunning` | Step table entry 6 (running) |
| `Char_ChooseActionTurningRunning` | Step table entries 7 and 8 (turning while running): the checks of running, with the stop before turning and the resume of running last |
| `Char_CheckWalkTurn` | Forward is let go while walking: turns on the spot to the left (8) or right (4) with the entry of the floor's step set, unless a status flag is set (File 1 ... |
| `Char_CheckResumeWalk` | With forward held, goes on walking: action 1, step 3 at sub-step 1 |
| `Char_CheckResumeRun` | With forward held, goes on running: action 1, step 6 at sub-step 1 |
| `Char_CheckStopTurn` | While running: when forward is let go, turns on the spot to the left (8) or right (4) with the entry of the floor's step set or, with no turn held, ends the ... |
| `Char_CheckTurnPressed` | Starts the turn on the spot (entry 1 for a pressed 8, entry 2 for a pressed 4) of step set `set`. Returns 1 when a turn button was pressed |
| `Char_CheckTurnReleased` | With both turn buttons (4 and 8) let go, ends the move: sub-step 1 set to 0xFF. Returns 1 when it did |
| `Char_CheckZonesInStep16` | Step table entry 0x16: for a player, runs Char_CheckZonesAndIdle |
| `Char_ChooseActionQuickTurning` | Step table entry 0x15 (the quick turn that Char_CheckQuickTurn starts), from frame 6 of motion 0x200B on: obstacles, the action button, zones and idle, two ... |
| `Char_CheckActionButton` | The confirm button's requests when the character may act: a reaction pending ends the checks; online, a request to a nearby character (Char_PickPlayerToHelp); ... |

### [action_checks_f2.c](action_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_CheckWalk` | Starts walking when forward is held: the walking step (entry 3) of the step list for the ground it is on (`set`: 0 ordinary floors, 1 water, 2 after a climb; ... |
| `Char_CheckRun` | Starts running when forward and run are held: the running step (entry 6) of the step list for the ground it is on (`set`, as in Char_CheckWalk) |
| `Char_CheckBackAway` | Starts backing away when back is held: entry 9 of the step list for the ground it is on (`set`, as in Char_CheckWalk) |
| `Char_CheckTurnPressed` | Starts a turn on the spot when a turn button is pressed: entry 1 of the step list for the ground it is on (`set`, as in Char_CheckWalk) for right (button 8), ... |
| `Char_CheckTurn` | Starts a turn while a turn button is held or pressed, by the kind of motion the character is in: on the spot, walking, running (a walking turn while status ... |
| `resume_turn_step_from_held_button` | While the player steers with the stick (status bit 0x800000), a held turn button (right 8, left 4) starts the turn on the spot again from the step list `dir` ... |
| `Char_CheckStopTurn` | While running: when you let go of forward, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from what it is ... |
| `Char_CheckWalkTurn` | When you let go of forward while walking, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from its motion kind: ... |
| `Char_CheckZonesAndIdle` | What a character does where it stands: it touches the zones around it, starts a pending reaction or door, takes a zone action, or leans against a pushable ... |

### [action_checks_port_f2.c](action_checks_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_CheckObstacle` | Looks at what is in front of the character and, when you press confirm (0x20) there, starts the move for it |

### [movement_2.c](movement_2.c)

| Function | What it does |
|---|---|
| `Char_StepClip101CRelease` | Evaluates movement, interaction, and release transitions once clip 0x101C reaches frame 6 |
| `Char_PrioritizeControls` | Evaluates prioritized player control checks while excluding the character matching D_0048BF7E[0] |

### [step_check_chains.c](step_check_chains.c)

| Function | What it does |
|---|---|
| `Char_ChooseActionBackingAway` | Step table entry 9 (backing away) |
| `Char_ChooseActionTurningBackingAway` | Step table entries 10 and 11 (turning while backing away): the checks of backing away, with the release of back before turning and the resume of backing away ... |
| `Char_ChooseActionStep0C` | Step table entry 12 (what the step is is not settled; it plays motion 0x2004): confirm while busy, the condition change (for everyone), an empty check, ... |
| `Char_ChooseActionSteps0D0E` | Step table entries 13 and 14 (turns of step 0xC): the checks of step 0xC, then back to it while forward is held (Char_ResumeStep0C) |
| `Char_CheckNothingInStep19` | Step table entry 0x19: its only check is an empty one, so this always returns 0 |
| `Char_CheckZonesInStep39` | Step table entry 0x39: for a player, runs Char_CheckZonesAndIdle |
| `turn_actor_yaw_to_stick_heading` | Turns the character's heading (rot[1]) by 0x800 a frame while a turn button is held (8 one way, 4 the other), and snaps it to the stick's heading once it is ... |
| `Char_CheckStep2CInterrupt` | Step table entry 0x2C: in sub-step 2 equal to 1, when the motion has covered the move left (moveSum against rootMove) and any direction or button (0xF3F) is ... |
| `Char_ChooseActionStopping` | Step table entry 0x32 (the stop after a run that Char_CheckStep0CEnd ends): obstacles, the action button, zones and idle, two empty checks, aiming, the quick ... |
| `Char_ChooseActionSteps0F1034` | Step table entries 0xF, 0x10 and 0x34, for players only: the action button, zones and idle, then the lift-floor zone transitions (Char_StepLiftZones) |
| `Char_CheckStepEndButton` | Step table entries 0x3E to 0x40: when button 0x10 is pressed, sets sub-step 2 to 0xFF to end the step and tells the others (message 1) |
| `Char_ChooseActionReadyTurningOnSpot` | Step table entries 0x4B and 0x4C, the turn on the spot of step set 1 (set 1 runs from step 0x4A to 0x55; what stance it is is not settled, called 'ready' here ... |
| `Char_ChooseActionReadyWalking` | Step table entry 0x4D (walking in set 1): an empty check, obstacles, the action button, zones and idle, an aim button (0x440) pressed starts step 0x59, run, ... |
| `Char_ChooseActionReadyTurningWalking` | Step table entries 0x4E and 0x4F (turning while walking in set 1): the checks of step 0x4D with forward let go before turning, then step 0x4D again at sub-step ... |
| `Char_ChooseActionReadyRunning` | Step table entry 0x50 (running in set 1): an empty check, obstacles, the action button, zones and idle, an aim button (0x440) pressed starts step 0x59, back ... |
| `Char_ChooseActionReadyTurningRunning` | Step table entries 0x51 and 0x52 (turning while running in set 1): the checks of step 0x50 with the turn after them, then step 0x50 again at sub-step 1 while ... |
| `Char_ChooseActionReadyBackingAway` | Step table entry 0x53 (backing away in set 1): obstacles, zones and idle; an aim button (0x440) pressed starts step 0x59, run with back held (the quick turn) ... |
| `Char_ChooseActionReadyTurnBackAway` | Step table entries 0x54 and 0x55 (turning while backing away in set 1): obstacles, zones and idle; an aim button (0x440) pressed starts step 0x59, with back ... |
| `Char_CheckObstacleInStep3A` | Step table entry 0x3A: in sub-step 2 equal to 2, treats the confirm button as pressed and, for a player, runs Char_CheckObstacle |
| `Char_TouchZonesAndAct` | Touches the zones around the character and takes a zone action if there is one (Char_DoZoneAction), telling the others (message 3) |
| `Char_ResumeBackAway` | With back held, goes on backing away: action 1, step 9 at sub-step 1 |
| `Char_ResumeStep0C` | With forward held, goes on with step 0xC at sub-step 1 |
| `wait_for_item_action_confirmation` | Step table entry 0x24, an item action that waits for the server: puts the item in hand away once it was used, asks the server for the new one (sub-step 1 0 ... |
| `resume_turn_step_from_held_button` | With a status flag set (File 1 0x2000, File 2 0x800000), a held turn button (8 or 4) starts the turn on the spot of step set `dir` at sub-step 1 |
| `Char_CheckStep0CEnd` | Ends step 0xC. Forward let go: in danger or on a kind 1 floor sub-step 1 is set to 0xFF, otherwise step 0x32 starts |
| `Char_StepLiftZones` | Steps 0xF, 0x10 and 0x34 on lift floors: checks forward and back against Zone_CheckLiftFloor to move between steps 0xF, 0x10, 0x34, 0x35 and 0x63 or run a ... |

### [step_check_chains_f1.c](step_check_chains_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_WaitForServerAnswer` | Step table entry 0x36: takes the server's answer (serverAnswer, for request requestId) |
| `Char_CheckBackAwayRelease` | Back is let go while backing away: turns left (8) or right (4) with the entry of the floor's step set when a turn button is held, otherwise ends the move ... |

### [step_check_chains_f2.c](step_check_chains_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_ChooseActionBackingAway_f2` | Step table entry 9 (backing away) |
| `Char_CheckZonesInStep16` | Step table entry 0x16 (File 2's own copy): for a player, runs Char_CheckZonesAndIdle |
| `Char_CheckZonesInStep39_f2` | Step table entry 0x39: for a player, runs Char_CheckZonesAndIdle |
| `Char_CheckStep2CInterrupt_f2` | Step table entry 0x2C, File 2's own copy: as in File 1, but it also sets motion 0x2050 going, tells the others (message 1) and runs the action at once |
| `Char_ChooseActionReadyBackingAway_f2` | Step table entry 0x53 (backing away in set 1): obstacles, zones and idle; an aim button (0x440) pressed starts step 0x59, run with back held (the quick turn) ... |
| `Char_ChooseActionReadyTurnBackAway_f2` | Step table entries 0x54 and 0x55 (turning while backing away in set 1): obstacles, zones and idle; an aim button (0x440) pressed starts step 0x59, with back ... |
| `Char_WaitForServerAnswer` | Step table entry 0x36: takes the server's answer (serverAnswer, for request requestId) |
| `Char_CheckBackAwayRelease` | Back is let go while backing away: turns left (8) or right (4) with the entry of the floor's step set when a turn button is held, otherwise ends the move ... |

Made by `tools/signs.py`.
