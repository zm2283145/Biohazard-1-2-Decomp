# Licker

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **licker**

**This folder:** Licker (type 0).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_PitchToSlope` | Pitches rot[0] to match the floor slope ahead while walking on the ground |
| `Licker_ChooseCloseAttack` | Selects the licker's attack or reposition step from its posture (floor, wall, ceiling), bearing, and vertical gap |

### [bearing.c](bearing.c)

| Function | What it does |
|---|---|
| `select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate` | Turn for a target far to the side |

### [licker.c](licker.c)

| Function | What it does |
|---|---|
| `dispatch_actor_61c3e0_primary_one` | Action 1 |
| `func_005EC6A0` | Action 1, step 11 |
| `func_005ED1A0` | Action 1, step 17 (File 2: step 14) |
| `tick_actor_61c3e0_primary_three_motion22` | Action 3, step 1 |
| `tick_actor_61c3e0_primary_three_motion23` | Action 3, step 2 |
| `tick_actor_61c3e0_primary_four_motion2c` | Action 4, step 3 |
| `tick_actor_61c3e0_primary_four_motion2d` | Action 4, step 4 |
| `tick_actor_61c3e0_primary_four_motion30` | Action 4, step 7 |
| `hide_actor_with_flags` | Action 5, step 5 |
| `route_actor_61c3e0_secondary_zero_or_four_by_health_candidate` | Goes on from falling down at step 0 or 4 of action 4: to step 2 or 6 without health, else to step 3 or 7 |
| `func_005F0900` | Sets the timers a step starts with, then picks its variant |
| `snap_actor_to_surface` | Keeps it on its surface: looks 50 out from it and 100 into it and moves the licker onto the point hit, when that has bits 0 and 20 of its kind set |
| `set_ballistic_timer` | Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down height below |
| `tick_related_actor_blended_motion` | A frame of o's motion with two layers at speed: both layers advance, layer 0 is mixed in by its blend position, and the pose is rebuilt; the result is layer 0's |
| `initialize_actor_61c3e0_motion` | Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else 0 |

### [licker_f1.c](licker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_cached_path_walk` | Action 1, step 1 |
| `tick_idle_wander` | Action 1, step 19 |
| `tick_scaled_height_action` | Action 2, step 2 |
| `tick_linked_scaled_action` | Action 2, step 3 |
| `tick_hidden_relocate` | Action 5, step 1 |
| `tick_height_drop` | Action 5, step 2 |
| `pick_response_action` | Picks the next action by how it should answer its target: it keeps its distance, goes for it, or attacks when close |
| `commit_surface_pose` | Turns its matrix as the licker is turned (with the wall or ceiling it holds on to, when it does), moves it by its own and the outside movement stored for this ... |
| `restore_motion_after_surface_transition` | Goes back to the motion of a step (the argument) after a change to another surface |
| `heading_to_target_aligned_turned` | The heading from the licker to a point, as seen on the surface it holds on to |

Drafts that do not match the game yet: `tick_surface_leap`.

### [licker_f2.c](licker_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005F93E0` | Turn step handler: starts motion 0xA or 0xB by the fourth action byte, turns toward the target until the timer at 0xE runs out and then chooses the next ... |
| `func_005F9600` | The same step handler, kept twice by the original program |
| `glide_actor_with_motion_to_stored_point` | Glides the actor to a stored point over 20 steps with motion 6 or 7, then restores the action bytes saved in the actor |
| `dispatch_step_5FA290` | Runs the handler for the actor's current step; on the first tick it shows the actor with full colour |
| `play_contact_motion_then_choose` | Starts one of two motions with a contact descriptor, waits for the animation (timed from a table) and then picks the next descriptor action |
| `dispatch_step_5FAB00` | Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health left and, on the first tick, showing it ... |
| `play_variant_motion_then_route` | Plays a motion chosen by the action's variant, waits for the animation to end, then routes to the health or motion follow-up |
| `dispatch_step_5FB3B0` | Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick, showing it with full colour |
| `play_turn_motion_then_transition` | Starts motion 0x29 (turning the actor around first when it was playing motion 0x23), waits for the animation, then starts action 4 step 3, or step 2 when the ... |
| `func_005FB7A0` | Step handler: step 0 starts motion 0x2C and activates the track banks, step 1 counts the timer at 0xE down and hands over to action 4, step 1 when it runs out; ... |
| `func_005FBBF0` | The same step handler with motion 0x30, handing over to action 4, step 5 |
| `fade_out_hidden_actor` | Fades the dead actor out over a second: its colour bytes scale down with the time left; when the time is up it starts action 5 step 1 and sets its enemy set's ... |
| `dispatch_step_5FBE10` | Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full colour |
| `do_nothing_step` | Step handler that does nothing |
| `func_005FBE90` | Empty function |
| `func_005FBEA0` | Empty function |
| `func_005FBEB0` | Empty function |
| `hide_actor_with_flags` | Hides the actor and sets its flags for a state that does nothing else |
| `func_005FD3D0` | Builds the actor's matrix from its rotation, applies its pending offsets to its position and clears them |
| `func_0062ECA0` | Builds the actor's matrix from its rotation, applies its pending offsets to its position and clears them |

### [licker_2.c](licker_2.c)

| Function | What it does |
|---|---|
| `dispatch_actor_61c3e0_primary_two_and_tick_merged_motion18_19_action_candidate` | Action 2 of a 0x61C3E0 actor: on the first step shows it at full colour, then runs the handler for its sub-action |
| `dispatch_actor_61c3e0_primary_four_and_tick_merged_ground_recovery_candidate` | Action 4 of a 0x61C3E0 actor: on the first step shows it at full colour and clears its alignment mode (0xBA3), then runs the handler for its sub-action |
| `dispatch_actor_61c3e0_primary_three_and_tick_merged_recoil_candidate` | Action 3 of a 0x61C3E0 actor: sets bit 0x10 of its set record, on the first step shows it at full colour, then runs the handler for its sub-action |
| `dispatch_actor_61c3e0_primary_five_and_tick_merged_owner_activation_wait_candidate` | Action 5 of a 0x61C3E0 actor: sets its 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action |
| `func_005EDBB0` | Plays attack motion 0x18 or 0x19 (by act[3]) with its contact descriptor, then picks the next action |
| `func_005EEC80` | Puts the actor on its surface height and plays motion 0x29 (turned half round when it was in motion 0x23), then picks the next action by its health |
| `func_005EF5A0` | Waits in its idle motion until its set record is released (D_0071A05E), then, on the console that owns the room, tells the others and starts idling |
| `func_005EE410` | Plays a reaction motion (0x1F + act[3]), then picks the next action by health |
| `tick_actor_61c3e0_primary_one_secondary_eight_motion_completion_selection_candidate` | Plays the idle motion for the actor's alignment mode (0xBA3) once, then picks the next action |
| `tick_actor_61c3e0_primary_one_secondary_nine_timed_opposite_side_step_candidate` | Side steps with motion 0xB or 0xA (by act[3]) until the wait ends, then picks the next action |
| `tick_actor_61c3e0_primary_one_secondary_zero_idle_loop_candidate` | Idles until the wait, counted in loops of the motion, ends or a target comes into range |
| `tick_actor_61c3e0_primary_one_secondary_seven_bearing_side_step_candidate` | Side steps with motion 0xA or 0xB (by act[3]) while turning toward the target, until the wait ends |
| `tick_actor_61c3e0_primary_one_secondary_four_target_bearing_alignment_candidate` | Turns the actor toward its target with motion 0xC or 0xD until it nearly faces it or the wait ends, then moves to the sub-action saved in act[3] |

### [licker_3.c](licker_3.c)

| Function | What it does |
|---|---|
| `choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate` | Picks the next action toward its target, unless scenario 2 wants it elsewhere (start_room23_mask_action) |
| `transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0` | Starts an action at a step |
| `request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810` | Starts a motion, with a blend of -6 into 0x15 to 0x17 and of 10 frames in action 1, except from a few motions |
| `tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate` | The stages act[2] 10 to 13 that several steps share |
| `select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate` | Idles, unless scenario 2 wants it elsewhere (start_room23_mask_action): action 1 at step 0, or from there at random at step 0, 1, 2 or 3 |
| `clear_actor_61c3e0_compact_tracking_history_fields` | Clears the byte at 0xD33 and the six halfwords at 0xD36 (File 2: 0x18 higher) |
| `route_actor_61c3e0_health_or_motion_completion_candidate` | Goes on after a hit |

### [licker_3_f2.c](licker_3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005ED1A0` | Starts motion 7 and runs the actor's idle animation, picking an idle variant when it becomes active |
| `tick_actor_61c3e0_primary_three_motion23` | Plays recoil motion 0x23 and, when it ends, moves the actor on to its ground state |
| `func_005FB890` | Starts motion 0x2D, then moves the actor to action 4, substate 7 or 6 by its health when the animation ends |
| `route_actor_61c3e0_health_or_motion_completion_candidate` | Routes the actor by its health and motion: to its dying state, a recovery state or its next action |
| `initialize_actor_61c3e0_motion` | Starts motion 0x2C or 0x30 in action 4, by substate, or motion 0 otherwise |

### [licker_4.c](licker_4.c)

| Function | What it does |
|---|---|
| `tick_wait_then_reset` | Stands with motion 6 for 300 frames, then clears its enemy set's state byte, tells the others and starts action 1 |
| `tick_motion_select_turn` | Walks (motion 0xA or 0xB) and turns towards its target until the timer ends |
| `tick_turn_to_target` | Turns its back on the target (motion 0xC or 0xD), then goes on to step 0xB when the timer ends or it faces away |
| `tick_spin_in_place` | Turns on the spot to the side act[3] gives until the timer ends, then idles, unless a target comes within 250 |
| `fade_out_hidden_actor` | Fades a dead enemy out over a second, then sets its enemy set's state byte to 2, tells the others and enters action 5 step 1 |
| `tick_hidden_signal` | Stays hidden until its enemy set's signal byte is set, shows motion 6 for a number of seconds, tells the others and hides again |

### [licker_5_f1.c](licker_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_61c3e0_primary_four_motion2a` | Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends |
| `tick_actor_61c3e0_primary_four_motion2e` | Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends |
| `tick_actor_61c3e0_primary_four_motion2b` | Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends |
| `tick_actor_61c3e0_primary_four_motion2f` | Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends |
| `tick_actor_61c3e0_primary_one_secondary` | Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next action |
| `tick_actor_61c3e0_primary_one_motion7` | Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next action |

### [licker_6_f1.c](licker_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200 away), then takes over the action and timers ... |
| `start_room23_mask_action` | In scenario 2, room 0x23, event flag 0x85, 0x86 or 0x87 puts an actor in action 1, substate 0x12 with the flag's number in act[3], unless it is busy (act[1] ... |

### [licker_7.c](licker_7.c)

| Function | What it does |
|---|---|
| `tick_idle_with_tracking` | Idles for a number of motion cycles, starting a random look around every one to two seconds; goes for a target when one is near, else picks another idle when ... |

### [licker_8.c](licker_8.c)

| Function | What it does |
|---|---|
| `tick_hit_reaction_start` | Plays motion 4 (5 in alignment mode 2), blended in when it comes from motion 0x21, until its wait ends, then picks the next action; phase 2 restarts the motion ... |

### [licker_9.c](licker_9.c)

| Function | What it does |
|---|---|
| `tick_scaled_drop` | Drops the actor onto the floor: plays motion 0x12, then 0x13 stretched to the length of the fall, lands in motion 0x14 and picks the next action |

### [licker_10.c](licker_10.c)

| Function | What it does |
|---|---|
| `tick_scaled_target_action` | An attack that reaches for the target: plays the motion chosen by its distance and stretches one bone by the scale at 0xC40 |

### [licker_11.c](licker_11.c)

| Function | What it does |
|---|---|
| `tick_surface_drop` | Drops the actor onto the floor: plays motion 0x26, then 0x27 while it falls, until its timer ends or it is at the floor's height, then enters action 4 |

### [licker_12_f1.c](licker_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_scaled_goal_action` | A scaled action toward a goal: takes its goal from the variant byte, plays the motion at the animation set's speed, and when it ends either reseeds the idle ... |
| `integrate_root_translation` | Turns the actor's root translation by its rotation (and its alignment quaternion in the aligned modes), scales it, and adds the scaled result to the actor's ... |
| `get_oriented_heading` | In alignment mode 2, turns a fixed direction by the actor's yaw and its quaternion and returns the angle from the origin to the result; in every other mode ... |

### [licker_12_f2.c](licker_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `func_005F8810` | Action 1 |
| `func_005F90A0` | Action 1, step 5 |
| `func_005F9240` | Action 1, step 6 |
| `func_005FAC20` | Action 3, step 1 |
| `f2_func_005FD210` | Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the wall or ceiling it holds on to |
| `snap_actor_to_surface` | Keeps it on its surface: looks 50 out from it and 100 into it and moves the licker onto the point hit, when that has bits 0 and 20 of its kind set |
| `func_005FF790` | Hides the licker in scenarios 0x15 to 0x17 while the event flag with the number of the room we see is set |
| `get_oriented_heading` | Which way it faces: its heading, or on the ceiling a fixed direction (D_006DBDA0) turned by its heading and its tilt |

### [licker_13_f1.c](licker_13_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate`.

### [licker_14_f2.c](licker_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005FB4F0` | Action 4, step 1 |
| `func_005FB940` | Action 4, step 5 |
| `transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950` | Starts an action at a step |
| `func_005FFA60` | Builds its tilt from the surface it holds on to and moves it for this frame |

Drafts that do not match the game yet: `probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate`.

### [licker_15_f2.c](licker_15_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `tick_hidden_signal` | Waits hidden until its slot's record flag is set, then shows the character and plays motion 6; a delay scaled from its byte unkBAC[5] follows, after which the ... |
| `select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate` | Starts the idle step of action 1 and, when it was the plain idle, picks one of three variants at random; then reseeds the timers |

### [licker_16_f2.c](licker_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40` | Starts motion from frame start: blend -6 for 0x15-0x17, 10 for a walking enemy's ordinary changes; the same motion just runs on |
| `func_005FF800` | Returns the heading from the actor to a point, by what it stands on (byte 0xBBB): the ordinary heading for 0, or for 1 and 2 the heading in a frame turned by ... |

### [reactions.c](reactions.c)

| Function | What it does |
|---|---|
| `Licker_TurnToSurface` | Turns toward the nearest cardinal wall or the saved reference vector before advancing to wall climb |
| `Licker_RecoilAndFall` | Pushes the licker horizontally away from its attacker in motion 0x28 and drops it to the floor |
| `Licker_StepHeadTrack` | Interpolates clamped head-track angles toward target and updates bone 15 and 21 transforms |
| `Licker_StepRandomHeadTrack` | Steps the licker's random two-axis head-look cycle (cmd 1 starts a look, cmd 2 returns to neutral, cmd 0 holds) |

Made by `tools/signs.py`.
