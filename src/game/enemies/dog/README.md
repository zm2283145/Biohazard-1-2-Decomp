# Dog

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **dog**

**This folder:** Cerberus, the zombie dog (enemy type 2): how it runs at a player, leaps, bites and bounces off.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_offsets.c](action_offsets.c)

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_BiteHeldTarget` | Action 2, step 2 |
| `Dog_StepBallisticRecoil` | Action 3, step 4 |
| `Dog_LieDownAndTwitch` | Action 4, step 1 |
| `Dog_ChooseTargetAction` | Chooses the dog's next chase, circle, or leap-attack step from target status, distance, relative facing, and RNG |
| `Dog_ChooseNextAction` | Starts the dog's next action: idles while it wants its target less than 250 (unless it was in action 1, step 5), else by what its target's contact asks: ... |
| `Dog_TakeHit` | Applies incoming hit damage, sound, and enemy-set death state to the dog and selects its recoil, knockdown, or knockback slot response |

### [dog.c](dog.c)

| Function | What it does |
|---|---|
| `Dog_RunMoveAction` | Action 1 of the dog, moving: looks at the players and the enemies, picks a target in steps 4 to 12, shows the dog on the first frame of a step and runs the ... |
| `Dog_MoveStep2` | Action 1, step 2: plays motion 0x12, then goes on to the step in the action's fourth number |
| `Dog_MoveStep3` | Action 1, step 3: plays motion 4, then picks the next action |
| `Dog_MoveStep6` | Action 1, step 6: plays motion 0xD, then goes on to the step in the action's fourth number |
| `Dog_MoveStep8` | Action 1, step 8: with a target, plays motion 0xB, then picks the next action |
| `Dog_WatchTargetStep` | Action 1, step 10: watches its target with motion 2 |
| `Dog_WatchTargetLoopStep` | Action 1, step 11: the same as step 10 with motion 3, which loops |
| `Dog_EmptyMoveStep13` | Action 1, step 13: does nothing |
| `Dog_EmptyMoveStep14` | Action 1, step 14: does nothing |
| `Dog_LungeAndGrabStep` | Action 2, step 1: lunges at its target with motion 0x16 and, when it gets hold of a player or NPC, goes to step 2; otherwise it plays motion 0x17 and picks the ... |
| `Dog_ThrowBackStep` | Action 3, step 1: is thrown back by a hit with motion 0x1F, turned away from the attacker, then falls over (step 5) when it is tilted, else goes down |
| `Dog_RecoilStep` | Action 3, step 2: plays motion 0x20, then gets over the hit or goes down (File 2's copy is Dog_RecoilStepF2) |
| `Dog_FallDownStep` | Action 3, step 3: plays motion 0x21, then falls over (step 5) when it is tilted, else goes down (File 2's copy is Dog_FallDownStepF2) |
| `Dog_GetUpStep` | Action 4, step 2: gets up with motion 0x28, with its full health back when it had none left, then goes to action 1: a turn when the target is well to the side, ... |
| `Dog_DownStep3` | Action 4, step 3: goes down with motion 0x29, then lies there (step 1) or is dead (step 5) |
| `Dog_DownStep4` | Action 4, step 4: goes down with motion 0x2A, then lies there (step 1) or is dead (step 5) |
| `Dog_FadeAwayStep` | Action 4, step 5: the dead dog fades out over a second, then goes to action 5, step 5, and tells the other players |
| `Dog_PickIdleStep` | Starts action 1 by choosing a step: idling (step 0) 7 times in 10, else roaming (step 1) |
| `Dog_StartMoveStep3` | Starts action 1 at step 3; coming from motion 0x11 it starts step 2 first, which goes on to step 3 |
| `Dog_ChooseAfterHit` | Picks what follows a hit: with no health left, or its knock-down counter at 1000, the dog goes down; otherwise it goes to action 1, step 5 |
| `Dog_PickStepVariant` | Picks the variant of the step: at random in action 1 step 0 (of 2) and action 3 step 0 (of 3), by the side the target is on in action 1 steps 9 and 13 |
| `Dog_StartStepTimers` | Sets the timers that a step starts with, then picks its variant |
| `Dog_StartJumpTimer` | Starts a jump: keeps its speed and gravity and sets its timer to the number of frames it takes to come down from the given height |

### [dog_f2.c](dog_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_RunHurtActionF2` | File 2's version of Dog_RunHurtAction: also marks the dog when it has no health left |
| `Dog_FlinchF2` | File 2's version of Dog_Flinch: plays a motion chosen by the variant, waits for it to end, then goes to the follow-up action |
| `Dog_TurnBackToAttackerStepF2` | File 2's version of Dog_ThrowBackStep: step 0 starts motion 0x1A and turns the dog to the back of the one who hit it; step 1 plays the animation and makes the ... |
| `Dog_RunDownActionF2` | File 2's version of Dog_RunDownAction: also marks the dog when it has no health left |
| `Dog_PlayHurtMotionF2` | File 2: plays motion 0x1F with its flags set, waits for the animation to end, then picks the follow-up that its health decides |
| `Dog_PlayFallMotion` | File 2's copy of Dog_PlayFallMotion: plays the dog's fall motion 0x22 (File 1 plays 0x26), then goes down with Dog_StartDown, which picks the step by its ... |
| `Dog_RunHiddenActionF2` | File 2's version of Dog_RunHiddenAction: sets the dog's flags and, on the first tick, its full colour |
| `Dog_WaitForSignalStepF2` | File 2's version of Dog_WaitForSignalStep: step 0 hides the dog; step 1 starts action 5, step 1 once this machine owns the room and the flag of its set is ... |
| `Dog_HiddenReturnStepF2` | File 2's version of Dog_HiddenReturnStep: step 0 hides the dog; step 1, once this machine owns the room and the timer of its set is off, finds a place for it ... |
| `Dog_PickIdleStepF2` | File 2's version of Dog_PickIdleStep: after step 4 of action 1 it goes to step 5, otherwise to step 0 (7 times in 10; its first stage becomes 10 when it comes ... |
| `Dog_PickStepVariantF2` | File 2's version of Dog_PickStepVariant: the variant is 0 or 1 in action 1 and 0 to 2 in action 3 |
| `Dog_IsPathBlockedF2` | File 2's version of Dog_IsPathBlocked: tests the segment on grid 0; false for no distance or no direction |

### [dog_2.c](dog_2.c)

| Function | What it does |
|---|---|
| `Dog_Setup` | Action 0: sets a new dog up and starts the action its set asks for: hidden or asleep (action 5), down (action 4, step 1) or up and about (action 1) |
| `Dog_ChaseStep` | Action 1, step 4: runs at its target, turning a little each frame |
| `Dog_RushTargetStep` | Action 1, step 5: rushes toward the target in motion 8, steering around walls or turning around when the target is behind it, and chooses the next action once ... |
| `Dog_TumbleOffLedgeStep` | Action 3, step 5: falls over an edge in the target's direction, if there is one: rolls down along the floor with motion 0x24 until the floor ahead is level or ... |
| `Dog_AmbushRestStep` | Action 5, step 4: rests, with motions 0x14 and 0x15 in turn, until its set may start |
| `Dog_HiddenReturnStep` | Action 5, step 5: stays hidden after it died, with its health back, until its set's timer has run out; then it comes back at the room's place for it, resting ... |
| `Dog_MoveByMotionStep` | Moves the dog by what its motion moves it this frame, turned and scaled as the dog is |
| `Dog_IsPathBlocked` | Tells whether a wall is within the given distance of the dog in the direction it moves |
| `Dog_CountWallTurnFrames` | Looks 120 units ahead for a wall |
| `Dog_StartWallTurn` | Looks 150 units ahead for a wall |
| `Dog_PitchToSlope` | Pitches rot[0] to the floor's slope 60 units ahead while the dog moves |

### [dog_action_dispatchers.c](dog_action_dispatchers.c)

| Function | What it does |
|---|---|
| `Dog_RunHurtAction` | Action 3 of the dog, hurt: raises the hurt flag of its set, shows it at full colour on the first step and runs the step from the table |
| `Dog_RunDownAction` | Action 4 of the dog, down: shows it at full colour on the first step and runs the step from the table |
| `Dog_RunHiddenAction` | Action 5 of the dog, hidden: sets its flags, restores its full colour on the first step and runs the step from the table |
| `Dog_WaitForSignalStep` | Keeps the dog hidden until its set is released, then, on the machine that owns the room, tells the others and goes to action 5, step 1 |
| `Dog_Flinch` | Plays a flinch motion (0x1C plus the variant), then picks the next action by its health |
| `Dog_PlayFallMotion` | Plays the dog's fall motion 0x26 (File 2's copy, in dog_f2.c, plays 0x22), then goes down with Dog_StartDown, which picks the step by its health and its set's ... |
| `Dog_Attack` | Action 2 of the dog, attacking: on the first step shows it at full colour, then runs the step from the table |
| `Dog_LeapAttackStep` | Action 2, step 0: leaps at the target with motion 0x14, rebounds off a hit character or blocking wall in motion 0xC, lands in motion 0x15, and returns to ... |
| `Dog_MoveStep0` | Action 1, step 0: idles in the motion the variant gives until its wait ends or a target comes into range; steps 5 and 6 play motion 0x10 first |
| `Dog_MoveStep7` | Action 1, step 7: moves with motion 7, turning toward the target, until the wait ends or the target is more than 500 units away |
| `Dog_TurnToTargetStep` | Action 1, step 12: plays motion 0x13, turning toward the target between frames 6 and 30, and from frame 34 moves to the step saved with it |
| `Dog_WakeUpStep` | Action 5, step 1: plays motion 8 (7 in File 2) for as many seconds as its parameter says, then releases the dog: tells the other machines and picks its next ... |
| `Dog_CircleTargetStep` | Action 1, step 9: circles the target with motion 6, a quarter turn to the side the variant gives, until the wait ends or the target is more than 800 units away |

### [dog_change_motion_f2.c](dog_change_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_ChangeMotion` | File 2's version of the function that starts a motion |

### [dog_chase_and_lunge_f2.c](dog_chase_and_lunge_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Its value as it is: the original adds two of the three sums in the other order |
| `Dog_ChaseStepF2` | Runs after its target; its time being up, the target close ahead or too far away, it chooses what to do next |
| `Dog_StepTurnRound` | Turns round to its target in one motion (frames 6 to 30), then goes on with an action it had chosen: a move, or from step 10 an attack |
| `Dog_StepTurnAndLunge` | Turns to its target, lunges at it, and holds it when it catches it |
| `Dog_ChooseNextAction` | Chooses the next step: without a target that interests it, an idle one; after an attack at close range a short move; else by distance, with a turn put before ... |
| `Dog_MoveByMotionStep` | Moves the dog by its motion's step, turned by its heading and scaled by its size; while it leaps it keeps to the height of the floor |
| `Dog_BiteHeldTarget` | Holds on to a target that lies on the floor and bites it four times, until it is kicked off or the target gets free |
| `Dog_RoamStepF2` | Walks along its route until its time is up, then picks another idle step; a target it notices makes it choose what to do |
| `Dog_StepRunToTarget` | Runs at its target; when it has run past it, it turns to it and runs on |

### [dog_choose_and_return_f2.c](dog_choose_and_return_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_SetStepAndTell` | Sets how the enemy's set stands, here and for the others |
| `Dog_ChooseAction` | Chooses its next action by how far its target is and how it stands to it: a bite, a leap, a run, or a walk round one who is out of the game |
| `Dog_DropInStepF2` | Comes back with full health: jumps in, falls to the floor and goes on with its step 4 |

### [dog_fade_away_f2.c](dog_fade_away_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_FadeAwayStepF2` | File 2's version of Dog_FadeAwayStep: step 0 clears its health and starts a 60-tick timer; step 1 fades its colour and opacity as the timer runs down, then ... |

### [dog_fall_from_wall_f2.c](dog_fall_from_wall_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_RunAttackActionF2` | Action 2: at its start the dog is shown in full colour with its shadow, then the step runs |
| `Dog_LeapAndFallStepF2` | Leaps; when it touches a character or something is in its way in the air it turns round and falls to the floor there, else it lands where the leap ends |

### [dog_get_up_f2.c](dog_get_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_GetUpStepF2` | File 2's version of Dog_GetUpStep: step 0 turns the dog by an amount that fits the motion it was in, starts motion 0x21, sets its set's timer to 0xFF, gives it ... |

### [dog_hurt_steps_f2.c](dog_hurt_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_LieDownStepF2` | File 2: plays motion 0x23 with its flags set, then takes the exit that its health decides |
| `Dog_ChooseAfterHitF2` | File 2's version of Dog_ChooseAfterHit |
| `Dog_StepBallisticRecoilF2` | File 2's copy of Dog_StepBallisticRecoil: knocked away from the one who hit it (0x1D, then 0x1E in the air) at 10 a frame, the speed kept at 0xD24, and down on ... |
| `Dog_LieDownAndTwitchF2` | File 2's copy of Dog_LieDownAndTwitch: lies down (motion 0x24, turned by the motion it fell with), twitching now and then (0x20) until its timer runs out, when ... |

### [dog_idle_steps_f2.c](dog_idle_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_IdleWaitStepF2` | File 2: waits in place in one of two idle motions (2 or 3; 2 for kind 0x41) |
| `Dog_SearchIdleStepF2` | File 2: idles looking for a target |

### [dog_motion_and_actions.c](dog_motion_and_actions.c)

| Function | What it does |
|---|---|
| `Dog_ChangeMotion` | Starts a motion, blending into it over 10 frames in action 1 (except from motions 0xE, 0xF and 0x1F) and from motion 0x1F into 0x24 in action 3; File 2's rule ... |
| `Dog_StartDown` | Goes to action 4: step 5 when the dog is dead and its set says so, else step 1 |
| `Dog_StartAction` | Starts an action at a step, keeping the previous pair |
| `Dog_StraightenUpperBody` | Puts the dog's upper body straight by clearing its turn offsets |
| `Dog_UpdateHeadTrack` | Aims the dog's upper body straight ahead (0), toward its target (1), or 34 degrees left/right (2/3), sets the interpolation frame count when switching, and ... |
| `Dog_StartTurnToTarget` | Starts to turn round to its target, with the motion for that side from frame 12, and keeps the angle |
| `Dog_StartTurnToTargetSide` | Starts to turn toward the side its target is on, by a set angle a game frame |
| `Dog_StartSetupMotion` | Starts the motion of a dog that has just been set up: lying down (from frame 102 of its lying motion) in action 4, else the motion in the action's fourth number |

### [dog_slope_f2.c](dog_slope_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_PitchToSlope` | Pitches the dog to the floor under its front, by the height there; level when the step is too high or too low |

### [dog_update_f1.c](dog_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_Update` | Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells the other players when its action changed |
| `Dog_ClassifyFloorAhead` | Looks at the floor 60 units ahead in the direction the dog moves: 2 when that floor or the one it stands on is of kind 1, 1 when it is more than 5 higher or ... |
| `Dog_IsDropAheadTowardTarget` | Tells whether the floor 60 units off in the target's direction is more than 20 below the dog |

### [dog_update_f2.c](dog_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_Update` | Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells the other players when its action changed |
| `Dog_RunMoveActionF2` | File 2's version of Dog_RunMoveAction: the target is picked in steps 3 to 7 |
| `Dog_RecoilStepF2` | File 2's version of Dog_RecoilStep: plays motion 0x1B, then picks what follows with Dog_ChooseAfterHitF2 |
| `Dog_FallDownStepF2` | File 2's version of Dog_FallDownStep: plays motion 0x1C, then goes to action 4 |
| `Dog_ChooseByDistance` | Picks the next action when the target is within 200 units; from further away it goes to action 1, step 2 |
| `func_0058B640` | Dog_Update's copy for another enemy (its hit, timers and step tables are its own: func_0058D7B0, func_0058D640, D_007186C0): no slope pitch, a call to ... |

### [dog_wait_and_glide.c](dog_wait_and_glide.c)

| Function | What it does |
|---|---|
| `Dog_WaitOutDelayStep` | A dog hidden until its enemy set calls it while this machine owns the room; after the number of seconds the set gives it tells the others and enters action 5, ... |
| `Dog_GlideToSentPose` | Glides the dog over 20 frames to the pose another player sent, walking with motion 5 (8 when it is more than 200 away), then takes over the action and timers ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
