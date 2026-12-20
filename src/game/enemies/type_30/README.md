# Type 30

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 30**

**This folder:** Enemy type 30, not identified.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [flight.c](flight.c)

| Function | What it does |
|---|---|
| `set_category_scale` |  |
| `initialize_actor_60bd20` |  |
| `set_flight_rate` | The height above the landing threshold and then the playback rate share a field |
| `start_flight` |  |
| `reset_flight_record` |  |
| `move_in_flight` |  |
| `tick_actor_60bd20_secondary_zero_ballistic_entry_and_health_reset_candidate` | Use the flight time to set the playback rate, then switch to motion 7 on landing |
| `tick_actor_60bd20_primary_two_secondary_two_ballistic_contact_retry_candidate` | Try to attach to the target during the jump |
| `update_attachment` |  |
| `tick_actor_60bd20_primary_two_secondary_one_latched_contact_and_release_candidate` | The last action byte packs the attachment in two nibbles |
| `select_nearest_free_target_model_attachment_slot_candidate` | Facing the same way opens slots 3 through 9 |
| `set_attachment_pitch` |  |
| `func_005DDFB0` | The last four slots lie midway between two bones |
| `func_005DD8A0` | A hit early in the attachment shortens the hold without changing actions |
| `Type30_LeapAtTarget` | Action 2, step 0: leaps toward its target, attaches in mid-air when a target bone slot opens, or lands into action 1 step 4 |
| `Type30_FallFromTarget` | Action 3, step 2: falls backward from the held partner to the floor with motion 13, then enters action 4 at step 0 or step 3 by health |

### [flight_offsets.c](flight_offsets.c)

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [type_30.c](type_30.c)

| Function | What it does |
|---|---|
| `dispatch_actor_60bd20_primary_one_target` | Updates the actor's contact, looks for a target in phases 4 to 7, shows it on its first frame, and runs the handler for its current phase |
| `tick_actor_60bd20_secondary_one_motion0` | Plays motion 0, counts down its wait, picks a random step when the wait runs out and reacts to a target |
| `tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate` | Idles in motion 1 until a target comes into range or the wait ends, then plays motion 2 and picks a step at random |
| `Enemy30_ApproachStep` | Starts motion 3, counts down the actor's wait, and chooses its approach or contact state when the wait runs out or the target is close |
| `Enemy30_TurnToTargetStep` | Starts motion 3, turns the actor toward its target each frame, and chooses its approach or contact state when the wait runs out or it faces the target |
| `Enemy30_Attack` | Shows the actor on its first frame at its resource scale and runs the handler for its current phase |
| `dispatch_actor_60bd20_primary_three` | Marks the actor's set, shows it on its first frame at its resource scale, and runs the handler for its current phase |
| `tick_actor_60bd20_primary_three` | Starts a motion chosen by the actor's substate argument, then picks its next move from health, counters or target when the animation ends |
| `tick_actor_60bd20_primary_three_recoil` | Starts the recoil motion, turns the actor away from the player that hit it, then picks its next state from its health when the animation ends |
| `Enemy30_Die` | Shows the actor on its first frame and runs the handler for its current phase |
| `tick_actor_60bd20_primary_four_flags` | Starts motion 0xF, turns the actor around and clears its counters, then returns it to primary state 1 when the animation ends |
| `tick_actor_60bd20_primary_four_secondary` | Starts motion 0x11, then hands the actor on to its health-based exit when the animation ends |
| `tick_actor_60bd20_primary_four_resume` | Starts motion 0x12 and clears the actor's counters, then chooses its approach or contact state when the animation ends |
| `Enemy30_SetStepTimers` | Sets the timers an enemy starts its action and step with: action 1 steps 1 to 7 and action 3 step 0; then picks the motion variant |

### [type_30_f1.c](type_30_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_enemy_updated_by_action` | The enemy's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves it and tells the ... |
| `seed_actor_variant` | Picks act[3], the variant of the current action and step: at random for action 1 step 6 and action 4 steps 3 and 7, by the distance to its target for action 2 ... |

### [type_30_f2.c](type_30_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `update_actor_frame` | Per-frame update of an actor: saves its position and rotation, clears its transient flags, updates its target relation and timers, runs the handler of its ... |
| `func_005E1D20` | Moves the actor to its saved position and heading over 20 frames, playing motion 4 (far) or 3 (near), then puts its saved action back |
| `update_target_approach_state` | State handler for a hidden enemy that comes back for its target: step 0 hides it with no health and clears its set's byte 0x2A, step 1 waits for byte 0xC48 and ... |
| `pick_random_step` | Remembers the current action and step, enters action 1 and picks the next step: 1 or 3 after step 2, otherwise one of four ids from a table |
| `seed_actor_variant` | Seeds the fourth action byte for the current action: 0 or 1 at random for action 1 step 6, a distance class (0 to 2) for action 2 step 0, the low nibbles of ... |
| `update_swinging_turn` | Turns the actor toward `yaw` by a clamped amount, with a sideways yaw bias that swings back and forth: a countdown flips its direction each time it runs out |
| `Enemy30_HideInFlaggedRooms` | The same check as Licker_HideInFlaggedRooms, kept by another unit of the original program |

### [type_30_2.c](type_30_2.c)

| Function | What it does |
|---|---|
| `switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate` | Starts motion, blending by 10 in action 1 (except from motions 7, 0xC and 0xF) and, in action 2, from motion 8; the same motion just runs on |
| `choose_actor_60bd20_target_approach_or_contact_state_candidate` | Picks what to do about its target |
| `save_actor_60bd20_previous_state_and_reset_seed_transition_candidate` | Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36 1) |
| `initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0` | Starts a jump or fall: from its upward speed v (0xD04), the height h to fall and the gravity step, works out how many frames it takes (unkE) |
| `select_actor_60bd20_secondary_specific_health_exit_candidate` | After a hit that knocked it down (step 0 or 4): action 4 at step 2 or 6 when it is dead, 1 or 5 when it is alive |
| `select_actor_60bd20_health_counter_recovery_or_target_decision_candidate` | After a hit: dead it starts action 4 at step 7, and alive but worn down (unkC2E at 1000) at step 4; otherwise it picks what to do about its target |
| `derive_actor_60bd20_symmetric_ballistic_duration_and_vertical_step_candidate` | Starts a jump that rises for n whole frames: n from the speed v, the height h and the gravity step, the upward speed (0xD04) n times the step |

### [type_30_3.c](type_30_3.c)

| Function | What it does |
|---|---|
| `IdS32` |  |
| `func_005DB7E0` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 3 (4 when it is more than 200 away), then takes over the action and timers ... |
| `tick_shrink_timer` | Shrinks a dead enemy away over a second (its height scale runs to 0), then moves it to action 5 |
| `tick_fade_timer` | As tick_shrink_timer, without clearing its health |
| `Enemy30_ComeBack` | An enemy hidden without health until its state byte is set again; when its timer then ends it goes for a target within 250 or stands |
| `pick_random_step` | Remembers the current action, picks the next step (a table entry, or 1 or 3 in step 2), and restarts the action |
| `update_swinging_turn` | Turns the actor towards a yaw relative to its heading, with a bias that swings to the other side every two seconds; the step of both follows from the limit |

### [type_30_4.c](type_30_4.c)

| Function | What it does |
|---|---|
| `tick_chase_turn` | Runs at its target in swinging turns; picks the next state when the timer ends or the target is within 150 |
| `start_chase_rotated` | Stands with motion 0 until the timer ends; coming from action 4 step 1 it is first moved by a fixed offset turned to its heading |
| `tick_roam` | Roams in swinging turns around a random bias until the timer ends, unless a target comes within 250 |

### [type_30_5_f1.c](type_30_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_60bd20_primary_four_effect` | Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends |
| `tick_actor_60bd20_primary_effect` | Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends |

### [type_30_6.c](type_30_6.c)

| Function | What it does |
|---|---|
| `tick_offset_start` | Plays motion 0xE, then picks the exit its health allows; coming from action 3, substate 1 or 2, it first moves by a fixed offset turned to its heading |

### [type_30_7_f1.c](type_30_7_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `initialize_actor_60bd20` | Sets up a 0x60BD20-group actor: its rotation matrix, shadow, collision and look state and the scale of its category, then action 1 when its saved state is set, ... |

### [type_30_8_f2.c](type_30_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy30_FallWithEffectsStep` | Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends |
| `Enemy30_FallOtherWayStep` | Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends |

### [type_30_9_f2.c](type_30_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate` | Starts the given motion with a blend that fits the actor's action, or ticks its animation when the motion is already playing |

Made by `tools/signs.py`.
