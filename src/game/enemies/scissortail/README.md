# Scissortail

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **scissortail**

**This folder:** The scissortail (enemy type 36): walking its route, turning away, closing in, and dropping from the ceiling.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions.c](actions.c)

| Function | What it does |
|---|---|
| `Scissortail_TurnAway` | Plays motion 6, then turns away from its target in motion 0x10 or 0x11 until its timer ends or it faces within 0x1000 of the opposite direction, before ... |
| `Scissortail_GoToProbePoint` | Walks in motion 8 toward the probe point in D_006DE6C0 selected by its step and probeIndex, then picks its target response once within 100 units |
| `Scissortail_DropInOnTarget` | Waits hidden until this machine owns the room and selects a target, then drops to the floor in motion 0x2C, plays landing motion 0x15, and chooses its next ... |
| `Scissortail_LeapInAndLand` | Enters at full health in motion 0x14 while advancing forward, snaps to floorY for landing motion 0x15, clears its set's respawn byte, and picks a target ... |
| `Scissortail_ClingToWall` | In action 5, step 0, probes forward for a climbable wall (flag 0x100001), aligns the scissortail's pose and quaternion to that surface, caches the hit point ... |
| `Scissortail_CheckRoom12Gate` | Probes forward type-C triggers in scenario 1, room 0x12 and latches probeActive from gEventFlags |
| `Scissortail_PitchToSlope` | Pitches rot[0] to match the floor slope ahead while walking on the ground |
| `Scissortail_ChooseTargetAction` | Chooses floor or wall attack/approach step from target range and bearing |

### [hit_shapes_f2.c](hit_shapes_f2.c)

**File 2 only.**

### [probes.c](probes.c)

### [probes_f1.c](probes_f1.c)

**File 1 only.**

### [reactions.c](reactions.c)

| Function | What it does |
|---|---|
| `Scissortail_LaunchOffWall` | Launches off its wall normal in motion 0x22, tilts downward into motion 0x23, and falls vertically onto floorY before entering action 4 |
| `Scissortail_KnockbackAndFall` | Knocked away from t->partner in motion 0x24: steps horizontally at 10 units per frame for 9 frames, then drops straight to floorY and enters action 4 |
| `Scissortail_StepBackAndFall` | Offsets the scissortail from t->partner along D_006DE710, travels 150 units away over its fall duration in motion 0x24, and enters action 4 on landing |
| `Scissortail_StepSurfaceTurn` | Plays surface-turn or flip motions and restores the queued step and alignment quaternion |

### [route_walk.c](route_walk.c)

| Function | What it does |
|---|---|
| `Scissortail_WalkRoute` | Walks along the scissortail's route in motion 8, steering toward the next route node or switching to step 3 on a wall when routes are absent, until its timer ... |

### [scissortail.c](scissortail.c)

| Function | What it does |
|---|---|
| `tick_motion_variant_loop` | Idles with the motion kept in act[3] for a number of loops, unless a target comes within 250 |
| `tick_timed_turn` | Turns at a fixed rate to the side act[3] gives until the timer ends or a target comes within 250 |
| `tick_motion_hold_reselect` | Holds the motion kept in act[3] and reacts again when the timer ends or the target is more than a quarter turn off |
| `tick_motion_turn_10` | Turns on the spot (motion 0x10 or 0x11 by the side) until it nearly faces its target or the timer ends, then the step kept in act[3] |
| `tick_motion_2f` | Lies down with motion 0x2F, its 600 frame timer set, then goes to action 1 step 2; from sub-step 2 it plays motion 6 and starts over |
| `tick_motion_2e` | Comes up from 150 below its floor height with full health and motion 0x2E, then picks the base state |
| `tick_motion_25` | Falls with motion 0x25 (turned by 0xE39 after motions 0x23 and 0x24), then goes to action 4, step 2 when dead and step 1 otherwise |
| `tick_motion_28` | Gets up with motion 0x28, its health restored if it had run out, then flinches or falls again |
| `tick_motion_26` | Falls dead with motion 0x26, then goes on to step 4 or 3 of action 4 by its enemy set |
| `tick_motion_27` | Lies down with motion 0x27 until the timer ends; with a timer below 0 it lies dead until its gEnemySetTimer entry is 0xFF. Both lead to action 4 step 1 |
| `tick_motion_2a` | Waits hidden until it gets a target, then appears with motion 0x2A, tells the others and starts action 1 step 0x10 |
| `tick_motion_2b` | Holds motion 0x2B until it gets a target, then gets up with motion 0x1A from frame 156 and reacts to a target or picks the base state |
| `tick_motion_2d` | As tick_motion_2a, from 150 below its floor height with motion 0x2D; then it reacts to a target within 250 or picks the base state |
| `tick_motion_08` | Waits hidden until it gets a target, then holds motion 8 for 300 frames and reacts to a target within 250 or picks the base state |
| `select_terminal_motion` | Starts the motion that fits the current action: 0x27 in action 4, 0x29, 0x2B or 0 in action 5, otherwise the one kept in act[3] |
| `heading_to_target_aligned` | Returns the heading from the actor to a point: in the world in alignment mode 0, or in the frame turned by the actor's alignment in mode 1 |

### [scissortail_2.c](scissortail_2.c)

| Function | What it does |
|---|---|
| `dispatch_actor_655d40_substates` | Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame, and runs the handler for its current phase |
| `run_actor_motion7` | Starts motion 7, then picks the actor's base state when the animation ends, or reacts to a target |
| `dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback` | On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DE630 |
| `play_target_motion_then_respond` | While the actor has a target, plays attack motion 0x12 with its contact descriptor, then picks its response |
| `mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion` | Sets bit 0x10 of the actor's set record, on the first step shows it at full colour, then runs the reaction handler for its sub-action |
| `Scissortail_Flinch` | Plays a reaction motion (0x1C + act[3]), then picks the next action by health |
| `dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path` | On the first step shows the actor at full colour and clears its alignment mode (0xBA3), then runs the recovery handler for its sub-action |
| `dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence` | Sets the actor's 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action from jtbl_006DE680 |
| `func_00627B10` | Waits in motion 0x29 until the actor has a target and a surface ahead to attach to, then plays motion 0xA, tells the other consoles and moves to action 1, ... |
| `Scissortail_SetStepTimers` | Sets the timers an enemy starts its action and step with: actions 1 and 2 by step, action 4 steps 0 and 3 (-1 when dead) and action 5 step 6 by the difficulty; ... |
| `snap_actor_to_support` | Puts an actor on the surface under it: traces from its position along its support direction (100 units sideways, 1 up or down) and, when the hit surface is ... |
| `set_actor_primary_one_secondary13_and_clear_nested_phases` | Starts action 1, step 0x13 without saving where it starts |
| `request_actor_65dcb0_primary_motion_sound_crossing_schedules_candidate` | Plays the sounds of the 65dcb0 actor's primary motions as their listed frames pass |

### [scissortail_3_f1.c](scissortail_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix` | Turns it to the surface it clings to (its normal at 0xD00, the quaternion at 0xD18) and rebuilds its matrix |

### [scissortail_4.c](scissortail_4.c)

| Function | What it does |
|---|---|
| `Scissortail_SetAction` | Starts action act at step step, keeping the old pair in unkBE8, with that step's timers, and tells the others (unkC36 7) |
| `Scissortail_BuildMatrixAndMove` |  |
| `Mot_ChangeBlend` | The frames to blend into motion over, from the motion being left (blend when none applies) |
| `select_category_motion_with_previous_state_blend_and_special_initial_frame_policy` | Starts motion with the blend and start frame that suit the change; the same motion just runs on |
| `run_phase_a_motion6_then_clear_phase_after_positive_completion` | Sub-steps 10 and 11: motion 6 to its end, then back to sub-step 0 |
| `select_actor_target_response_then_adjust_approach_turn_and_restore_phase` | Picks what to do about its target |
| `select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase` | Idles: action 1 at step 0 or, when it was already idling, at random step 0, 1, 3 or (mostly) 2; coming from a run (step 5) it starts at sub-step 10 |
| `derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity` | Starts a jump or fall: from its upward speed v (0xAC), the height h to fall and the gravity step, works out how many frames it takes (unkE) |
| `map_signed_response_kind_to_motion8_9_or_zero_and_activate` | Starts motion 8 (k 2, 6, 10 or 0x10), 9 (k 7 or 0xB) or 0 from its beginning |
| `Scissortail_FollowSurfaceEdge` | Probes the lower height bound and three surface segments ahead of a clinging scissortail, turning or wrapping around corners at step 15 (File 2: step 11) or ... |

### [scissortail_5_f1.c](scissortail_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `chase_target_using_motion8_route_goal` | Starts motion 8 and turns the actor towards its route's goal (its target where the room has no route nodes) while its wait runs; picks its next response when ... |
| `chase_target_using_motion9_route_goal` | As chase_target_using_motion8_route_goal, with motion 9 and its turn and animation speeds |
| `retreat_with_motion8_opposite_target` | Starts motion 8, turns the actor away from its target while its wait runs, then picks its next response |
| `retreat_with_motion9_opposite_target` | Starts motion 9, turns the actor away from its target while its wait runs, then picks its next response |
| `hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate` | Keeps an enemy with byte 0xC37 set hidden, outside action 1, step 0xD; in our own room it tries every 10 seconds, with one chance in two, to go to step 0xE |
| `admit_room_owned_actor_record_flag_then_select_related_target_by_score` | Looks for a target for an enemy in our own room whose set is triggered; returns 1 when it has one |

### [scissortail_6.c](scissortail_6.c)

| Function | What it does |
|---|---|
| `tick_variant_motion_hold` | Plays motion 3 plus its last action byte until its wait ends or the target is more than a quarter turn off its heading, then picks a new response to the target |
| `play_reaction_motion20_until_completion_then_select_health_dependent_recovery` | Plays motion 0x20 to its end, then recovers by the health left |
| `play_reaction_then_enter_action_4` | Plays motion 0x21 to its end, then starts action 4, step 0 |
| `tick_motion_08_short` | Plays motion 8 for three seconds with full health restored, then picks the next action by whether a target is near |
| `choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy` | After a reaction: a dead actor starts action 4, step 2, one in step 1 goes back to action 1, step 0, any other may flinch |

### [scissortail_7.c](scissortail_7.c)

| Function | What it does |
|---|---|
| `admit_near_actor_contact_target_and_cache_delta_bearing_and_close_range_flag` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 11), and neither its 0xBA3 nor its 0xCCB is set, ... |
| `interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 8 (9 when it is more than 200 away), then takes over the action and timers ... |
| `Scissortail_LeapAttack` | Attack step 1: crouches (motion 0x13), and when its wait runs out leaps toward where it faces (motion 0x14), covering 300 or 700 units (act[3] 0 or 1) over the ... |
| `Scissortail_LeapDownAttack` | Attack step 2, as Scissortail_LeapAttack from a wall or ceiling: waits out its crouch plus the motion's length, then springs off (motion 0x14) at 15.625 units ... |
| `Scissortail_GrabTarget` | Attack step 3: grabs its target |

### [scissortail_8.c](scissortail_8.c)

| Function | What it does |
|---|---|
| `accumulate_aligned_root_translation` | Moves the actor by its motion's root translation, turned by its rotation (and its alignment in modes 1 and 2) and scaled |

### [scissortail_9_f1.c](scissortail_9_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target` | Moves it onto the surface found next to it, plays motion 8 for two seconds and then goes for a target or idles |

### [scissortail_10_f1.c](scissortail_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_FindAimTarget` | Aims at the nearest enemy o can see within range, ahead of it and at about its height, and returns it (0: none) |

### [scissortail_11.c](scissortail_11.c)

| Function | What it does |
|---|---|
| `update_aligned_actor` | The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves it and keeps it ... |
| `Scissortail_Init` | Action 0 of the scissortail: sets up its model matrix, collision spheres, wall or floor posture, and starting action (hidden in action 5, dead in action 4, or ... |
| `fade_actor_out_with_sound` | Fades it out over a second, with sound 0x11; then starts action 5, step 6, notes 7 in its enemy set and tells the others |
| `relocate_actor_to_room_slot` | Hides it with full health, then, once gEnemySetTimer has no entry for its set, puts it at its respawn point (number 0xBB5) and starts the step of action 5 that ... |
| `choose_state_from_response` | Picks the next action from what it can do to its target: come closer, wait near it or attack, at random for some of the answers |
| `flinch_when_wounded` | On the floor with byte 0xC38 set, one that is ours to run sometimes starts action 1, step 0xD: 4, 8, 20 or 80 times in 100, more often the less health it has ... |
| `select_variant_for_step` | Picks act[3], the variant of the current action and step: at random for most, by which side its target is on for action 1 step 9, by the distance to its target ... |
| `probe_sideways_and_turn` | Looks for a wall a quarter turn to one side of yaw |
| `Scissortail_CanStepSideways` | Probes a sideways segment on the scissortail's surface; when the probe drops below its floor height or misses a supporting surface, starts a turn or retreat ... |
| `enter_probe_state_by_distance` | When it has reached a probe point, starts action 1 at step 0x12 (within 100 of the point) or 0x11 and returns 1 |
| `apply_item_use_result` | Character o uses an item |
| `Scissortail_TakeHit` | Answers a hit on the scissortail: notes the attacker, plays the hit effect and sound and applies the damage (a kill or a knockdown marks its enemy set) |
| `Scissortail_TurnFromWallAhead` | Turns the scissortail away from a wall or a drop ahead of it: probes a segment ahead along its velocity (and a parallel one set off by its side vector) and, on ... |
| `Scissortail_StepOntoWall` | On a wall contact ahead, starts climbing onto the wall: turns toward the wall's face (or an eighth turn to either side of it when the side probe is clear), ... |
| `func_0062CF10` | Fires the character's held firearm from its bone matrix: applies muzzle offset and per-character spread, spawns the shot, muzzle flash, shell ejection, sound ... |

### [scissortail_follow_surface_port_f2.c](scissortail_follow_surface_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_surface_turn` | Remembers what the scissortail was doing and starts turning onto another surface, at the given piece of its surface-turn step (Scissortail_StepSurfaceTurn) |
| `Scissortail_FollowSurfaceEdge` |  |
| `Scissortail_TurnOntoWallAhead` | Turns the scissortail onto the wall it walks into: straight up it, or by an eighth to one side first when it meets the wall at a slant and that side has room |

### [scissortail_init_f2.c](scissortail_init_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_InitF2` | Sets it up: its size by its kind, the wall it hangs on, its health, and its first action by its set |

### [scissortail_init_hit_and_walls_port_f2.c](scissortail_init_hit_and_walls_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_Init` |  |
| `Scissortail_StepOntoWall` |  |
| `select_variant_for_step` |  |
| `Scissortail_CanStepSideways` |  |

### [scissortail_update_port_f2.c](scissortail_update_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_Update` | The scissortail's frame: runs once a frame for each scissortail in the room |
| `Scissortail_TakeHit` | The scissortail takes a hit: the damage, what it lets go of, and the action it goes to by what it was doing |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [wall_probe.c](wall_probe.c)

| Function | What it does |
|---|---|
| `Scissortail_ProbeNearestWall` | Probes four cardinal segments around the scissortail, writes the nearest wall normal and hit point when requested, and returns the signed heading delta toward ... |

Made by `tools/signs.py`.
