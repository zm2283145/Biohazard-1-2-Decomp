# Regis licker

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **regis licker**

**This folder:** Regis Licker (type 20).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_and_aim.c](hit_and_aim.c)

| Function | What it does |
|---|---|
| `RegisLicker_TakeHit` | Applies hit damage to the Regis Licker, frees any grabbed victim, triggers knockback or flinch and marks 500-HP thresholds in timer0 |
| `RegisLicker_AimTongueSlash` | Aims the Regis Licker's tongue slash by pitch toward the target's bone, blending motions 4 and 250 for mid-angles and setting its reach scale at 0xC40 |

### [regis_licker.c](regis_licker.c)

| Function | What it does |
|---|---|
| `RegisLicker_RunIdleAction` | Action 1 (idle): runs the step in act[1]: 0 idle, 1 turn to face the target, 2 wait unhittable |
| `RegisLicker_IdleStep` | Action 1, step 0 |
| `RegisLicker_WaitInvulnerableStep` | Action 1, step 2 |
| `RegisLicker_RunAttackAction` | Action 2 (attacking): runs the step in act[1] |
| `RegisLicker_PitchedAttackStep` | Action 2, step 0 |
| `RegisLicker_RunHurtAction` | Action 3 (hurt): marks its enemy set as hurt and runs the step in act[1] |
| `RegisLicker_Flinch` | Action 3, step 0 |
| `RegisLicker_RunDownAction` | Action 4 (down): makes it unhittable and runs the step in act[1] |

### [regis_licker_3_f1.c](regis_licker_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `related_actor_motion_e` | Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends |
| `related_actor_motion_f` | Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends |
| `reset_related_actor_action` | Saves the related actor's action and moves it to action 2 or to action 1, substate 0, as its wait says |

### [regis_licker_4.c](regis_licker_4.c)

| Function | What it does |
|---|---|
| `RegisLicker_TryCloseSnare` | Checks whether a target below the Regis Licker is within 100 units and starts the tongue snare (action 2, step 1) |

### [regis_licker_5_f1.c](regis_licker_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_Init` | Sets the Regis Licker up: its matrix, shadow and draw flags, then its first action: lying dead, waiting as long as its set says, or standing |

### [regis_licker_actions.c](regis_licker_actions.c)

| Function | What it does |
|---|---|
| `RegisLicker_SetAction` | Starts an action at a step: remembers the old action, sets the step's timers and tells the others |
| `RegisLicker_StartMotion` | Starts a motion from a frame, blending -16 into motion 6 and 10 frames in action 1; a motion that is playing already plays on |
| `RegisLicker_SetStepTimers` | Sets what a step starts with: a wait of one second (60 frames) when it goes from attacking back to idling, and a random variant (0 to 2) for the reaction step |
| `RegisLicker_AfterHitStep` | Goes on after a hit: with no health left it starts dying (action 4, step 0), otherwise it picks what to do next |
| `RegisLicker_StartFirstMotion` | Starts the motion of a Regis Licker that has just been set up: lying dead (motion 0x11) in action 4, else motion 0 |
| `RegisLicker_TripleSlash` | Action 2, step 3: chains motions 8, 9 and 10 with paired hit descriptors (0x58/0x84, then 0x59/0x85) |

### [regis_licker_actions_f2.c](regis_licker_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RegisLicker_CollapseStep` | Action 4, step 0 |
| `RegisLicker_StartMotion` | Starts a motion from a frame, blending -16 into motion 6 and 10 frames in action 1; a motion that is playing already plays on |
| `RegisLicker_StartFirstMotion` | Starts the motion of a Regis Licker that has just been set up: lying dead (motion 0x11) in action 4, else motion 0 |

### [regis_licker_choose_next_action_f1.c](regis_licker_choose_next_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_ChooseNextAction` | Chooses the Regis Licker's next action from its damage threshold counter, target height, facing angle and range |

### [regis_licker_flinch_f2.c](regis_licker_flinch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RegisLicker_FlinchSecondStep` | Action 3, step 1 |
| `RegisLicker_FlinchThirdStep` | Action 3, step 2 |
| `RegisLicker_ChooseAttackOrMove` | Picks action 2 (step 3) when its attack timer is set, else action 1; resets the step bytes first |

### [regis_licker_init_f1.c](regis_licker_init_f1.c)

**File 1 only.**

### [regis_licker_pull_held_victim_f1.c](regis_licker_pull_held_victim_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_TongueSnare` | Action 2, step 1: shoots its tongue toward the target's bone with motion 5, rotates the head bone toward the goal and switches to step 2 if the target is snared |
| `RegisLicker_PullHeldVictim` | Action 2, step 2: holds the snared victim in motion 6 while scaling its tongue, then finishes the pull in motion 7 |

### [regis_licker_turn_and_motion.c](regis_licker_turn_and_motion.c)

| Function | What it does |
|---|---|
| `RegisLicker_TurnToFaceTargetStep` | Action 1, step 1 |
| `RegisLicker_TickBlendedMotion` | Plays one frame of the Regis Licker's motion with two layers: both advance, layer 0 is mixed in by its blend position, and the model's root movement is used up |

### [regis_licker_update_f1.c](regis_licker_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_CollapseStep` | Action 4, step 0 |
| `RegisLicker_Update` | Runs the Regis Licker for one frame: keeps its old angles, looks at its target, answers a hit, runs the function of its current action, moves it and tells the ... |
| `RegisLicker_FallToFloorStep` | Action 4, step 0 (File 1) |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
