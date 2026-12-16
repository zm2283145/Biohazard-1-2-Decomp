# Giant bee

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant bee**

**This folder:** Giant bee (type 6).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_WanderInAir` | Action 1, step 9 |
| `GiantBee_DieInAir` | Action 3, step 10 |
| `GiantBee_TakeHit` | Answers a hit, starts the hurt or death reaction, and marks its enemy set dead when killed |

### [contact.c](contact.c)

| Function | What it does |
|---|---|
| `func_006A9F50` |  |
| `select_actor_6c_contact_action_from_route_and_response_policy_candidate` |  |
| `func_006A8750` |  |
| `run_actor_6c_six_phase_floor_descent_or_short_delay_reaction_candidate` |  |

### [flight.c](flight.c)

| Function | What it does |
|---|---|
| `GiantBee_SwoopAndBob` | Action 1, step 11 |
| `GiantBee_GlideStopAndGo` | Action 1, step 15 |
| `GiantBee_StingDive` | Action 2, step 1 |

### [giant_bee.c](giant_bee.c)

| Function | What it does |
|---|---|
| `wait_actor_6c_motion_zero_cycles` | Plays motion 0 a number of times |
| `walk_actor_6c_until_timer_route_policy` | Moves the actor in motion 1, steering it off floors, ceilings and walls, until its wait ends or a target appears |
| `play_actor_6c_motion_two_to_frame_48` | Plays motion 2 and, from frame 48, moves the actor to action 1, substate 4 |
| `play_actor_6c_mode_three_motion` | Plays motion 3, then turns the actor around and sends it to action 1, substate 4 when the animation ends |
| `play_actor_6c_alternate_shape_motion_then_enter_alignment_one_candidate` | Plays motion 5 holding the pose, then saves its state and builds the alignment quaternion when the motion ends |
| `rotate_actor_6c_yaw_by_signed_100` | Plays motion 1 while turning the actor 0x100 units a frame to one side, then saves its state when its wait ends |
| `wait_actor_6c_policy` | Holds motion 2 from frame 48; when the wait is over and a target is in reach, waits 10 frames per unit of byte 0xBB1 and goes to the next action |
| `play_actor_6c_motion_zero` | Plays motion 0, counts down the actor's wait and chooses its path action when a target appears |
| `func_00694C90` | Flies the actor up or down 8 units a frame in motion 8 to 150 units above the height D_006FC1EC, plays motion 0x17 and saves its state |
| `func_00694E10` | Hovers in motion 2 around the point D_006FC1E8: turns toward it, moves 5 units a frame up or down to stay 200 to 250 above its height and, when the wait runs ... |
| `func_00695640` | Runs the handler for the actor's current substate |
| `mark_actor_6c_record_reaction_bit` | Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate |
| `func_00695D10` | Plays motions 0x12 and 0x13 one after the other, then moves the actor on |
| `play_actor_6c_motions_12_13` | Plays motions 0x12 and 0x13 one after the other, then moves the actor to action 3, substate 6 |
| `play_actor_6c_motion_e_with_floor_clamp` | Plays motion 0xE, keeps the actor from sinking below the floor height, and moves it to action 1, substate 4 when the animation ends |
| `play_actor_6c_motion_15_and_return` | Plays motion 0x15, then returns the actor to its state when the animation ends |
| `dispatch_actor_6c_fade_secondary` | Sets the actor's flags, puts 0xFF in its byte 0x32 and runs the handler for its current substate |
| `func_00696AA0` | Fades the actor out: holds motion 0x14 for 20 frames, then lowers its colour by 8 a frame and hides it |
| `func_00696F70` | Hides the actor until byte 0x2E of its enemy set is set, then moves it to action 1, substate 9 with the set's seconds to wait |
| `func_00697360` | Runs the handler for the actor's current substate |
| `func_00697380` | Shows the actor in white, 400 units above the height at D_006FC1EC, and puts it in action 1, substate 0xD |
| `save_actor_6c_state` | Saves the actor's action and substate, resets the rest and runs the handler for its variant |
| `func_00697430` | Picks the actor's next mode (at random unless it came from certain states), puts it in action 1 and sets its timers |
| `choose_actor_6c_primary_one_secondary_e` | Puts the actor in action 1, substate 0xE and resets its timers |
| `ensure_actor_6c_motion_without_blend` | Starts the given motion without a blend when it is not playing already, then ticks the animation |
| `calculate_actor_6c_target_heading` | Returns the heading from the actor to a point: in the world on the floor (mode 0), else in the frame turned by the rotation from the actor's surface to the ... |

### [giant_bee_f1.c](giant_bee_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `evaluate_actor_6c_primary_one_policy` | Action 1 |
| `func_00694B70` | Action 1, step 12 |
| `func_00696270` | Action 3, step 7 |
| `func_00696450` | Action 3, step 8 |
| `func_00696620` | Action 3, step 9 |
| `play_actor_6c_motion_15` | Action 4, step 1 |
| `dispatch_actor_6c_secondary_restore` | Action 5 |
| `hide_actor_6c_and_set_restore_flags` | Action 5, steps 0 and 1 |
| `start_surface_alignment` | Action 5, step 3 |
| `enter_surface_alignment_wait` | Action 5, step 4 |
| `choose_actor_6c_path_action` | Starts the way to its target: action 1, step 3 from a wall, else step 2 |
| `select_actor_6c_variant_contact_action_after_peer_policy_gate_candidate` | Picks the next action of a bee that stays near one point (unk4 is 1): attacks a target in reach, at random in one of two ways, unless that is a player in a ... |
| `variant_e_transition_field_reads` | Does nothing: what is left of it only reads t->act[2] |
| `select_hit_reaction` | Starts action 3 at the step for a hit it survives, by what it holds on to and, on the floor or in the air, how hard the hit was (parts2[0], 0 to 2) |

### [giant_bee_f2.c](giant_bee_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00694B70` | Action 1, step 12 |
| `func_006A8960` | Remembers the height of the kind 0x81 floor below a falling bee, and in unkC whether there is one |
| `func_006A89E0` | Plays sound 0xD once when the bee reaches the floor func_006A8960 found |
| `func_00696620` | Action 3, step 9 |
| `func_006A94F0` | Action 4, step 1 |
| `func_006A97D0` | Action 5 |
| `func_006A9820` | Action 5, steps 0 and 1 |
| `func_006A9AC0` | Action 5, step 4 |
| `choose_actor_6c_path_action` | Starts the way to its target: action 1, step 3 from a wall, else step 2 |
| `func_006ABD90` | Builds its tilt from the surface it holds on to and moves it for this frame |

### [giant_bee_2.c](giant_bee_2.c)

| Function | What it does |
|---|---|
| `select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate` | Starts a motion, blending into it over 10 frames except in action 0 and, in action 1, from motions 5, 9 and 10 and into 3 |
| `save_actor_6c_state_and_initialize_requested_action_candidate` | Starts an action at a step |
| `turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate` | Turns it toward the point D_006FC1E8 when unk4 is 1, else toward its target |
| `add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate` | Turns it by the angle a, at most 0xCCD a call; an angle of 0x38E (5 degrees) or less is left |
| `select_actor_6c_primary_three_special_alignment_reaction_candidate` | Starts action 3 at step 9 from the floor, 7 from a wall and 10 from the ceiling or in the air (unkBA3) |
| `save_actor_6c_state_and_dispatch_variant_contact_action_candidate` | Picks the next action toward its target, in the way unk4 says |
| `select_actor_6c_primary_one_variant_default_four_or_e_candidate` | Flies on: action 1, step 14 when unk4 is 1, else step 4 |

Drafts that do not match the game yet: `initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate`.

### [giant_bee_2_f2.c](giant_bee_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A6050` | Action 1 |
| `consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate` | Turns its matrix as the enemy is turned (with the wall or ceiling it holds on to, when it does), moves it by its own and the outside movement stored for this ... |
| `trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate` | Looks for a wall within len of the enemy, at an angle to its heading |

Drafts that do not match the game yet: `initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate`.

### [giant_bee_3_f1.c](giant_bee_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate` | Builds its tilt from the surface it holds on to and moves it for this frame |
| `integrate_actor_6c_rotated_oscillating_local_displacement_candidate` | Swoops: moves it along its heading by an offset that swings up and down every 12 frames and speeds up to 40 a frame, but not through the floor below it |

### [giant_bee_4_f1.c](giant_bee_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00695660` | Class 6C ground-strike sequence (act[2] 0 to 4): rises and turns toward its target, launches along its heading, then turns around when the last motion ends |

### [giant_bee_4_f2.c](giant_bee_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00695660` | Action 2 |
| `integrate_actor_6c_rotated_oscillating_local_displacement_candidate` | Swoops: moves it along its heading by an offset that swings up and down every 12 frames and speeds up to 40 a frame, but not through the floor below it |

### [giant_bee_5_f2.c](giant_bee_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `F32Val` | Returns v; only there for the order in which the caller loads it |
| `advance_actor_6c_horizontal_heading_parameter_toward_target_candidate` | Flies on level, in the direction unk9A, and turns that by at most 0x3D7 toward the target unless the target is near or almost ahead |
| `func_006998C0` | Bobs up and down: mode 0 starts it from row idx of D_0023B088 and D_0023B080, any other mode moves it one frame on |

### [giant_bee_6_f1.c](giant_bee_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `F32Val` | Returns v; only there for the order in which the caller loads it |
| `consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate` | Turns its matrix as the enemy is turned (with the wall or ceiling it holds on to, when it does), moves it by its own and the outside movement stored for this ... |
| `trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate` | Looks for a wall within len of the enemy, at an angle to its heading |
| `advance_actor_6c_horizontal_heading_parameter_toward_target_candidate` | Flies on level, in the direction unk9A, and turns that by at most 0x3D7 toward the target unless the target is near or almost ahead |
| `func_006998C0` | Bobs up and down: mode 0 starts it from row idx of D_0023B088 and D_0023B080, any other mode moves it one frame on |

### [giant_bee_7_f2.c](giant_bee_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A8AC0` | Action 3, step 7 |
| `func_006A8CB0` | Action 3, step 8 |
| `start_surface_alignment` | Action 5, step 3 |
| `select_hit_reaction` | Starts action 3 at the step for a hit it survives, by what it holds on to and, on the floor or in the air, how hard the hit was (parts2[0], 0 to 2) |

### [relocate.c](relocate.c)

| Function | What it does |
|---|---|
| `fade_actor_6c_then_wait_for_record_relocation_and_restore_health_candidate` | Fade out, then wait for the room's relocation record before restoring health and resuming the action |

### [turn_surface.c](turn_surface.c)

| Function | What it does |
|---|---|
| `GiantBee_TurnOnSurface` | Action 1, step 7 |

### [update_f1.c](update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_Update` | Runs one frame of the giant bee: updates target tracking, answers pending hits, dispatches the current action, clamps wall and ceiling height limits, commits ... |
| `GiantBee_Init` | Places the giant bee in the room: sets its collision sphere, floor and ceiling bounds, posture alignment on walls or ceilings, or dead/hidden state from its ... |

### [wall.c](wall.c)

| Function | What it does |
|---|---|
| `steer_actor_6c_from_vertical_bounds_or_normal_flagged_surface_candidate` | Scale the lookahead by the actor's size and limit each turn to its current turn rate |
| `save_surface_turn` |  |
| `start_surface_turn` |  |
| `resolve_actor_6c_aligned_surface_edges_or_restore_previous_position_candidate` | Follow the surface around a corner, or return to the last supported position |
| `turn_onto_wall` |  |
| `enter_actor_6c_primary_seven_on_forward_surface_contact_candidate` | Probe one unit inside the actor's radius before committing to the turn |
| `find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate` | Trace along both horizontal axes |
| `descend_to_floor` |  |
| `descend_actor_6c_with_forward_root_motion_until_ground_or_surface_candidate` | Move forward while descending |
| `adjust_pursuit_height` |  |
| `pursue_actor_6c_related_target_with_alignment_oscillation_and_height_policy_candidate` | Steer toward the target while bobbing between the floor and the ceiling |

Made by `tools/signs.py`.
