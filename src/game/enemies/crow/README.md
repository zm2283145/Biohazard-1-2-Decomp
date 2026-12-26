# Crow

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crow**

**This folder:** The crow (enemy type 5): crows stand about or fly, and take off and attack when someone stays near them.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions.c](actions.c)

| Function | What it does |
|---|---|
| `Crow_SpawnFeatherBurst` | Spawns the crow's feathers (effect 0xC6) at random places around its matrix: 2 to 4 on a hit (mode 0, flying out along its glide heading and slowing), 0 or 1 ... |
| `Crow_TakeHit` | Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death |
| `Crow_PeckGrabbedPlayer` | Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14 and 9), releases with grabAnswer 0x63 in ... |
| `Crow_DropToFloorAfterHit` | Step 7 of the hurt action: plays motion 0x13, and from its frame 16 falls (speed 8 down, gravity D_00239E48) to the floor straight below, or 2000 below its ... |

### [crow.c](crow.c)

| Function | What it does |
|---|---|
| `Crow_Init` | Action 0 of the crow: sets up its matrix, collision and hit spheres and timers |
| `Crow_RunMoveAction` | Action 1 of the crow, moving: looks for targets, then runs the step from the table |
| `Crow_MoveStep0` | Action 1, step 0: stands in motion 0 until its timer runs out and then moves on to another step |
| `Crow_MoveStep1` | Action 1, step 1: as step 0, but plays motion 1 once instead of waiting for a timer |
| `Crow_MoveStep2` | Action 1, step 2: as step 1, with motion 2 |
| `Crow_MoveStep6` | Action 1, step 6: as step 0, with motion 6 |
| `Crow_TakeOffStep` | Action 1, step 7: the crow takes off |
| `Crow_ChaseFlyStep` | Action 1, step 8: flies after its target (or the last spot where it saw one), banking around walls and holding its height until its step timer runs out and it ... |
| `Crow_ClimbAwayStep` | Action 1, step 10: climbs away, nose up, until it is 1500 units above its floor value, then goes to action 5, step 3 (hidden) |
| `Crow_GlideToSentPose` | Action 1, step 13: glides over 20 frames to the pose another machine sent, then takes its position, heading, action and timers |
| `Crow_Attack` | Action 2, attacking: runs the step from the table |
| `Crow_DivePeckStep` | Action 2, step 0: climbs, dives at the target's upper body to peck on contact, levels out, and returns to chasing in action 1, step 8 |
| `Crow_DiveLatchStep` | Action 2, step 1: climbs, dives at the target to latch on in action 2, step 2 when grabAnswer confirms contact, or pulls out and returns to chasing in action ... |
| `Crow_TargetContactActor` | Takes the player or NPC that the crow's contact record names as its target; returns 0 when there is none |
| `Crow_RunHurtAction` |  |
| `Crow_TakeOffAfterHitStep` | Action 3, step 0: plays motion 0x10, then takes to the air (action 1, step 8) with motion 7 from frame 20 |
| `Crow_HurtAndTakeOffStep` | Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 0x16 one after another, then takes to the air like step 0 |
| `Crow_Down` | Action 4, down: marks the crow as down and out of reach and runs the step from the table |
| `Crow_LieStep` | Action 4: lies in motion 0x15, which loops; phase 5 starts it again |
| `Crow_Waiting` | Action 5, away: runs the step from the table |
| `Crow_CircleStep` | Action 5, steps 0 and 1: hidden until its set starts, then flies in circles with motion 7, turning at the rate its parameters give |
| `Crow_HideStep` | Action 5, step 3: hides the crow, takes it out of play and marks its set |
| `Crow_ChooseAction` | Chooses what to do about its target: keeps flying (action 1, step 8) when the target is in a state it ignores, is in action 5 or is not noticed within 800 ... |
| `Crow_ReadStepForMatch` | Reads the phase of a moving crow with a target and drops it; it does nothing |
| `Crow_StartStepTimers` | Sets the timers that a step starts with: in action 1 a random time at step 0 and 2 to 10 seconds at step 8 |
| `Crow_StartHurt` | Starts action 3 for a hit of strength 0 to 2: steps 0 to 2 on the ground, steps 3 to 5 in the air |
| `Crow_StartStrongHurt` | Starts action 3 at step 6 on the ground or step 7 in the air |
| `Crow_ShowModelParts` | Shows one of the first two model parts and hides the other, by the motion and, for three motions, the frame |
| `Crow_MoveByMotionStep` | Moves the crow by what its motion moves it this frame, turned by its heading and scaled |

### [crow_attack_steps_f2.c](crow_attack_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackStep0` |  |
| `Crow_AttackSetUp` |  |
| `func_005B7A30` |  |
| `func_005B7DE0` |  |
| `Crow_AttackStep1` |  |
| `Crow_PeckGrabbedPlayer` |  |
| `Crow_PeckGrabbedPlayer2` | The second copy of the crow holds on to the player it caught and pecks: three pecks (motions 14 and 9) kept at the player's head by Enemy_StayAtTargetHead, ... |
| `Crow_ChooseNextMoveStep` |  |
| `Crow_TakeOffOrChooseNextStepF2` |  |
| `Crow_StartActionF2` |  |
| `Crow_EnterStepD` |  |
| `TentacleTip_Update` |  |
| `TentacleTip_Init` |  |

### [crow_drop_f2.c](crow_drop_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_DropToFloorF2` | Falls from the air after a hit, to the floor or far below it, and goes to action 4 there |
| `Crow_DropToFloorCopyF2` | As Crow_DropToFloorF2, for the second kind of crow |

### [crow_flight_steps_f2.c](crow_flight_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_TurnFromWall` | Turns it away from a wall, to the side of `turn` |
| `Crow_TurnFromWallFast` | Crow_TurnFromWall, by a third more |
| `Crow_Bank` | Leans it into its turn: `way` 1 to one side, else to the other |
| `Crow_StepFlyAtTarget` | Flies about its target, or where it lost it, away from walls and between two heights, leaning as it turns |
| `Crow_StepFlyRoute` | Flies from nav point to nav point in the same way until it finds a target |

### [crow_idle_steps_and_helpers.c](crow_idle_steps_and_helpers.c)

| Function | What it does |
|---|---|
| `Crow_MoveStep3` | Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come within 250 units |
| `Crow_MoveStep4` | Action 1, step 4: the same as step 3, with motion 4 |
| `Crow_FindFloorBelow` | Returns the height of the floor under the crow when something blocks the line 3000 units straight down from it, else -1 |
| `SetVector` | Sets the x, y and z of a vector |
| `Actor_BuildRotationFromTurns` | Builds the rotation matrix for three angles, in units of 0x10000 to a full turn |

### [crow_motion_and_next_step.c](crow_motion_and_next_step.c)

| Function | What it does |
|---|---|
| `Crow_SetMotion` | Changes motion only when the crow is playing a different one |
| `Crow_ChooseNextMoveStep` | Goes on to another step of action 1 and tells the other players: from steps 0 to 6 one or two on, at random, in the round of three that the crow's variant ... |
| `Crow_TakeOffOrChooseNextStep` | With a target, takes off (action 1, step 7), or goes on to the next move step when its interest in the target is under 250 and its timer is clear |
| `Crow_StartAction` | Starts an action at a step, keeps the old pair and tells the other players |

### [crow_second_copies_f2.c](crow_second_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_DescendAndLand2` | The second copy of Crow_DescendAndLand |
| `Crow_DiveAndLand2` | The second copy of Crow_DiveAndLand |
| `Crow_WaitReleaseTakeOff2` | The second copy of Crow_WaitReleaseTakeOff |

### [crow_start_f2.c](crow_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StartF2` | Sets up a crow: its shapes and its first step: sitting, in the air, or dead when its set was |
| `Crow_StartCopyF2` | As Crow_StartF2, for the second kind of crow |

### [crow_step_fly_about_f2.c](crow_step_fly_about_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StepFlyAbout` | Flies about without a goal: turns now and then, stays at its height, and keeps clear of walls |

### [crow_step_follow_target_f2.c](crow_step_follow_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StepFollowTarget` | Flies after its target, at the height of its head, until it is near enough to attack or has lost it |

### [perch_and_landing.c](perch_and_landing.c)

| Function | What it does |
|---|---|
| `Crow_IdlePeckOrLook` | Plays motion 5 or 0x1B once at random before picking the next idle step, or waits out its reaction timer when it notices a target |
| `Crow_DescendAndLand` | Levels the crow's roll and pitch while descending at 4.5 units a frame, switches to landing motion 8 near the floor, and enters action 1, step 0 once landed |
| `Crow_DropAndTakeOff` | Drops to its recorded floor height during motion 0x1A while accelerating upward, then switches to motion 7 and climbs into action 1, step 8 once its upward ... |
| `Crow_RecoilAndFlyOff` | Slides along glideYaw during the first half of hurt motion 0x12 and reverses direction for the second half, then starts motion 7 from frame 20 and enters ... |
| `Crow_DiveAndLand` | Dives from motion 0x19, lands on groundY in motions 0x14 and 0x16, and resumes step 8 |
| `Crow_WaitReleaseTakeOff` | Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts motion 7 from frame 20, picks a route ... |
| `Crow_RoamFlyStep` | Action 1, step 12: flies from route node to route node while banking around walls and holding cruising altitude, switching to chase flight at step 8 as soon as ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
