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
| `dispatch_related_actor_idle_turn_and_timed_wait_with_embedded_idle_policy_candidate` | Runs the handler for the actor's sub-action from the idle table jtbl_006D64A8 |
| `func_0057F400` | Idles in motion 0 until the wait ends, then moves the actor to action 1, sub-action 1 when a target within 400 units is admitted |
| `suppress_contact_queue` | Starts motion 0 on the related actor, counts down its wait, then returns it to action 1 |
| `dispatch_related_actor_attack_and_apply_pitch_blended_joint_scale_candidate` | Runs the handler for the actor's sub-action from the attack table jtbl_006D64C0 |
| `func_0057F680` | Plays an attack aimed up or down by the pitch blend, stretching the matrix of one model part by the scale at 0xC40, then goes back to action 1 |
| `related_actor_variant_motion_dispatch_with_class_flag_candidate` | Sets bit 0x10 of the actor's set record and runs the handler for its sub-action from jtbl_006D64D0 |
| `func_00580100` | Plays a reaction motion (0xB + act[3]), then picks the next action by health |
| `func_00580290` | Sets the actor's 0x301 flags and runs the handler for its sub-action from jtbl_23A850 |
| `RegisLicker_TongueSnare` | Action 2, step 1: shoots its tongue toward the target's bone with motion 5, rotates the head bone toward the goal and switches to step 2 if the target is snared |
| `RegisLicker_PullHeldVictim` | Action 2, step 2: holds the snared victim in motion 6 while scaling its tongue, then finishes the pull in motion 7 |
| `RegisLicker_TripleSlash` | Action 2, step 3: chains motions 8, 9 and 10 with paired hit descriptors (0x58/0x84, then 0x59/0x85) |

### [regis_licker_f1.c](regis_licker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `related_actor_motion14_then11_and_scenario_bit_publish_candidate` | Plays motion 0x14, then 0x11 |
| `service_related_actor_damage_admission_primary_state_and_pose_response_candidate` | The Regis Licker's frame: keeps its old angles, looks at its target, answers a hit, runs the function of its current action, moves it and tells the others what ... |
| `func_005802C0` | Plays motions 0x12, 0x13 and 0x10 in turn, the last one on the floor, then starts action 4, step 1 |

### [regis_licker_f2.c](regis_licker_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00584D10` | Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends |
| `func_00584D90` | Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends |
| `func_00585050` | Saves the actor's action, then moves it to action 2 or to action 1 by its timer and starts its counters |

### [regis_licker_2.c](regis_licker_2.c)

| Function | What it does |
|---|---|
| `set_related_actor_action_and_initialize_transition_candidate` | Starts action act at step step, keeping the old pair in unkBE8, and tells the others (unkC36 1) |
| `select_related_actor_motion_or_tick_when_already_selected_candidate` | Starts motion from frame start, blending by -16 into motion 6 and by 10 in action 1; the same motion just runs on |
| `initialize_related_actor_transition_counter_or_random_variant_candidate` | After an action starts: 60 frames' wait (unkE) when action 1 step 0 follows action 2 step 0; a random sub-step (0 to 2) for action 3 step 0 |
| `finish_related_actor_reaction_by_health_candidate` | After a hit: with no health left it starts dying (action 4, step 0), otherwise it picks what to do next |
| `initialize_related_actor_default_or_action_four_motion_candidate` | Starts motion 0x11 (in action 4, lying dead) or 0 at once |

### [regis_licker_2_f2.c](regis_licker_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00584F80` | Plays motion 0x14 to its end, then stays in motion 0x11 |
| `select_related_actor_motion_or_tick_when_already_selected_candidate` | Starts the given motion on the related actor with a blend that fits its action, or ticks its animation when the motion is already playing |
| `initialize_related_actor_default_or_action_four_motion_candidate` | Starts motion 0x11 when the actor is in action 4, otherwise motion 0 |

### [regis_licker_3_f1.c](regis_licker_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `related_actor_motion_e` | Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends |
| `related_actor_motion_f` | Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends |
| `reset_related_actor_action` | Saves the related actor's action and moves it to action 2 or to action 1, substate 0, as its wait says |
| `RegisLicker_ChooseNextAction` | Chooses the Regis Licker's next action from its damage threshold counter, target height, facing angle and range |

### [regis_licker_4.c](regis_licker_4.c)

| Function | What it does |
|---|---|
| `turn_to_heading` | Turns towards its target, 273 angle units a frame, until it nearly faces it, then picks what to do next |
| `tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50` | A frame of o's motion with two layers at speed: both layers advance, layer 0 is mixed in by its blend position and the model's root movement is used up |
| `RegisLicker_TryCloseSnare` | Checks whether a target below the Regis Licker is within 100 units and starts the tongue snare (action 2, step 1) |

### [regis_licker_5_f1.c](regis_licker_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_Init` | Sets the Regis Licker up: its matrix, shadow and draw flags, then its first action: lying dead, waiting as long as its set says, or standing |

Made by `tools/signs.py`.
