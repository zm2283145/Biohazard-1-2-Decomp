# Dog

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **dog**

**This folder:** Cerberus, the zombie dog (type 2).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_BiteHeldTarget` | Action 2, step 2 |
| `Dog_StepBallisticRecoil` | Action 3, step 4 |
| `Dog_LieDownAndTwitch` | Action 4, step 1 |
| `Dog_ChooseTargetAction` | Chooses the dog's next chase, circle, or leap-attack step from target status, distance, relative facing, and RNG |
| `Dog_TakeHit` | Applies incoming hit damage, sound, and enemy-set death state to the dog and selects its recoil, knockdown, or knockback slot response |

### [dog.c](dog.c)

| Function | What it does |
|---|---|
| `dispatch_actor_6055e0_primary_one_cached` | Action 1 |
| `tick_actor_6055e0_secondary_two_motion18` | Action 1, step 2 |
| `tick_actor_6055e0_secondary_three` | Action 1, step 3 (File 2: step 2) |
| `tick_actor_6055e0_secondary_six_motion_d` | Action 1, step 6 (File 2: step 5) |
| `tick_actor_6055e0_secondary_eight_motion` | Action 1, step 8 |
| `tick_actor_6055e0_secondary_ten_motion2` | Action 1, step 10 |
| `tick_actor_6055e0_secondary_eleven` | Action 1, step 11 |
| `func_005D5A00` | Action 1, step 13 |
| `func_005D5A10` | Action 1, step 14 |
| `tick_contact_sequence` | Action 2, step 1 |
| `tick_actor_primary_three_secondary_one` | Action 3, step 1 |
| `tick_actor_primary_three_secondary_two` | Action 3, step 2 |
| `tick_actor_primary_three_secondary_three` | Action 3, step 3 |
| `tick_get_up` | Action 4, step 2 |
| `tick_actor_primary_four_secondary_three` | Action 4, step 3 |
| `tick_actor_primary_four_secondary_four` | Action 4, step 4 |
| `tick_fade_out_dormant` | Action 4, step 5 |
| `choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate` | Starts action 1: idling (step 0) 7 times in 10, else step 1 |
| `choose_actor_6055e0_close_target_transition_by_current_motion_candidate` | Starts action 1 at step 3 |
| `select_health_or_counter_reaction_transition_candidate` | Picks what follows a hit |
| `seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate` | Picks the variant of the step (act[3]): at random in action 1 step 0 (of 2) and action 3 step 0 (of 3), by the side the target is on in action 1 steps 9 and 13 |
| `clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate` | Sets the timers a step starts with, then picks its variant |
| `set_ballistic_timer_scaled` | Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down height below |

### [dog_f1.c](dog_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `initialize_actor_6055e0` | Action 0 |
| `tick_approach_target` | Action 1, step 4 |
| `tick_ledge_recoil` | Action 3, step 5 |
| `tick_alternating_motion` | Action 5, step 4 |
| `tick_hidden_restore_spawn` | Action 5, step 5 |
| `accumulate_root_translation` | Moves the dog by its motion's movement this frame, turned and scaled as the dog is |
| `test_filtered_segment_along_selected_actor_displacement_length_candidate` | Whether a wall is within length of the dog in the direction it moves |
| `count_obstacle_turn_steps` | Looks 120 ahead for a wall |
| `start_wall_turn_motion` | Looks 150 ahead for a wall |

### [dog_f2.c](dog_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `dispatch_step_5DCAD0` | Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health left and, on the first tick, showing it ... |
| `play_variant_motion_then_follow_up` | Plays a motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up action |
| `func_005DCBF0` | For an actor that holds someone (0x11C): step 0 starts motion 0x1A and turns the actor to that player's back, step 1 plays the animation and makes the terminal ... |
| `dispatch_step_5DCFB0` | Runs the handler for the actor's current step; on the first tick it shows the actor with full colour |
| `play_motion_then_pick_follow_up` | Plays motion 0x1F with the actor's flags set, waits for the animation to end, then picks the health-dependent follow-up |
| `play_motion_22_then_pick_follow_up` | Plays motion 0x22 with the actor's flags set, waits for the animation to end, then picks the health-dependent follow-up |
| `dispatch_step_5DD7D0` | Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full colour |
| `hold_hidden_until_slot_armed` | Holds the actor hidden: step 0 hides it, step 1 starts action 5 step 1 once we own its room and the flag of its enemy set is raised |
| `relocate_actor_to_room_record` | Waits hidden: step 0 hides the actor; step 1, once we own the room and its enemy set's timer (D_00386310) is off, looks up a relocation record for the room, ... |
| `func_005DDF60` | Chooses the actor's next idle step: after step 4 of action 1 it goes to step 5, otherwise to step 0 (7 times in 10) or step 1 |
| `func_005DE670` | Chooses the actor's random variant byte in step 0: 0 or 1 in action 1, 0 to 2 in action 3 |
| `func_005DEE60` | Tells whether the actor is blocked when it moves `dist` along its direction vector at 0xC0 (the segment is tested on grid 0 with the 0x2FFFF mask); false for ... |

### [dog_2.c](dog_2.c)

| Function | What it does |
|---|---|
| `dispatch_actor_primary_three_and_tick_merged_variant_recoil_candidate` | Action 3 of a 0x6055E0-group actor: sets bit 0x10 of its set record, on the first step shows it at full colour, then runs the handler for its sub-action |
| `dispatch_actor_primary_four_and_tick_merged_motion26_terminal_transition_candidate` | Action 4 of a 0x6055E0-group actor: on the first step shows it at full colour, then runs the handler for its sub-action |
| `dispatch_actor_primary_five_and_tick_merged_owned_activation_gate_candidate` | Action 5 of a 0x6055E0-group actor: sets its 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action |
| `func_005D72E0` | Keeps the actor hidden until its set record is released (D_0071A05E), then, on the console that owns the room, tells the others and moves to action 5, ... |
| `func_005D64E0` | Plays a reaction motion (0x1C + act[3]), then picks the next action by health |
| `play_motion_22_then_pick_follow_up` | Plays motion 0x26 (0x22 in File 2), then picks the next action by health and the set record's flags |
| `func_005D5BD0` | On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DA900 |
| `tick_actor_6055e0_secondary_zero_wait_and_alternate_motion_candidate` | Idles in the motion in act[3] until its wait ends or a target comes into range; steps 5 and 6 play motion 0x10 first |
| `tick_actor_6055e0_secondary_seven_short_range_target_motion_candidate` | Moves with motion 7 while turning toward the target, until the wait ends or the target is more than 500 units away |
| `tick_actor_6055e0_secondary_twelve_timed_turn_then_saved_variant_candidate` | Plays motion 0x13, turning toward the target between frames 6 and 30, and from frame 34 moves to action 1 or 2 with the sub-action saved in act[3] |
| `tick_actor_primary_five_secondary_one_timed_motion8_then_resume_actions_candidate` | Plays motion 8 (7 in File 2) for as many seconds as byte 0xBAC, then releases the actor: tells the other consoles and picks its next action |
| `tick_actor_6055e0_secondary_nine_quarter_turn_target_orbit_candidate` | Circles the target with motion 6, a quarter turn to the side given by act[3], until the wait ends or the target is more than 800 units away |

### [dog_3.c](dog_3.c)

| Function | What it does |
|---|---|
| `switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate` | Starts a motion, blending into it over 10 frames in action 1 (except from 0xE, 0xF and 0x1F) and from 0x1F into 0x24 in action 3 |
| `select_health_and_runtime_slot_flag_terminal_transition_candidate` | Goes to action 4: step 5 when it is dead and its set says so (byte 0x44 is 1), else step 1 |
| `save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate` | Starts an action at a step |
| `clear_actor_upper_body_turn_interpolation_offsets_candidate` | Puts its upper body straight: clears the byte at 0xD01 and the four halfwords at 0xD04 (File 2: 0x18 higher) |
| `copy_cached_bearing_step_and_select_twelve_unit_motion_transition_candidate` | Starts to turn round to its target, with the motion for that side from frame 12, and keeps the angle in unk9A |
| `func_005DA220` | Starts to turn toward the side its target is on, by 0x139 a game frame (unk9A) |
| `initialize_actor_primary_four_motion_or_current_action_variant_candidate` | Starts the motion of a dog that has just been set up: lying down (motion 0x2B from frame 102) in action 4, else motion act[3] |

### [dog_4.c](dog_4.c)

| Function | What it does |
|---|---|
| `func_005D74E0` | An enemy hidden until its enemy set calls it while the room is ours; after the set's number of seconds it tells the others and enters action 5 step 3 |
| `interpolate_received_actor_transform_over_twenty_ticks_and_restore_command_state_candidate` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 5 (8 when it is more than 200 away), then takes over the action and timers ... |

### [dog_5_f2.c](dog_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005DD3E0` | Step handler of an enemy getting up: step 0 turns it by an amount that fits the motion it was in (a quarter turn back for 26, 0x16C1 forward for 30, half a ... |

### [dog_6_f2.c](dog_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005DD6A0` | Fade-out step handler of a dead enemy: step 0 clears its health and sets the timers to 60 ticks (over D_24B1D0); step 1 fades its colour to black and its alpha ... |

### [dog_7_f2.c](dog_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate` | Switches the character to another motion, blending 10 frames from most states (none between the paired motions 0x10 and 0x11), or keeps ticking the current one |

### [dog_8_f1.c](dog_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_enemy_with_animated_move` | Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells the other players when its action changed |
| `classify_floor_ahead` | Looks at the floor 60 units ahead in the direction the dog moves: 2 when that floor or the one it stands on is of kind 1, 1 when it is more than 5 higher or ... |
| `test_floor_drops_toward_target` | Whether the floor 60 units off in the target's direction (a quarter turn from it in action 2 step 2 and after action 3 step 4) is more than 20 below the dog |

### [dog_8_f2.c](dog_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `tick_enemy_with_animated_move` | Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells the other players when its action changed |
| `func_005DAF80` | Action 1 |
| `func_005DCC90` | Action 3, step 2 |
| `func_005DCD10` | Action 3, step 3 |
| `func_005DE040` | Picks the next action with its target within 200; from further away goes to action 1, step 2 |
| `initialize_actor_primary_four_motion_or_current_action_variant_candidate` | Starts the motion of a dog that has just been set up: lying down (motion 0x24 from frame 102) in action 4, else motion act[3] |

### [dog_9_f2.c](dog_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thing_RunIdleWait` | Waits in place in a turn-in-place motion; when it ends the character counts down, then picks its next action (earlier when its target leaves the front arc) |
| `Thing_RunSearchIdle` | Idles looking for a target: each frame it tries to pick one within 250 and starts the chase state when it finds one; counts the idle motion down otherwise |

### [dog_10_f2.c](dog_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005DD600` | Starts motion 0x23, then takes the health-based exit when the animation ends |
| `func_005DE500` | Picks the enemy's next action: 3 or 4, substate 3, when its health is gone or its damage count unkC2E has reached 1000; action 1, substate 4, with its target ... |

Made by `tools/signs.py`.
