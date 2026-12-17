# Alpha hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **alpha hunter**

**This folder:** Alpha hunter, MA-124 (type 22).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aim_joints.c](aim_joints.c)

| Function | What it does |
|---|---|
| `AlphaHunter_StepAimJoints` | Clamps target aim angles to +-0x2FFF, steps D_0023BEC0's joint angles over framesLeft ticks, adds joint 22's animated Euler angles, and multiplies by the ... |

### [alpha_hunter.c](alpha_hunter.c)

| Function | What it does |
|---|---|
| `tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate` | Idles until its wait ends; when a target comes into range it waits a random reaction time and then goes for it if it is still there |
| `tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate` | Walks backward five units a frame while turning to face the target |
| `tick_actor_60f710_secondary_twelve_repeated_half_turn_animation_candidate` | Stands for 30 frames, turns half round with motion 0x1C and starts over |
| `dispatch_actor_60f710_primary_two_and_tick_merged_motion12_action_candidate` | Action 2 of a 0x60F710 actor: runs the handler for its sub-action |
| `func_005DFD40` | Turns toward the target: a large turn plays motion 0x1C first, then the actor turns at most 0x800 a frame, plays motion 0x12 and moves to action 1, sub-action 2 |
| `dispatch_actor_60f710_primary_three_and_tick_merged_recoil_variant_candidate` | Action 3 of a 0x60F710 actor: sets bit 0x10 of its set record and runs the handler for its sub-action |
| `func_005E07C0` | Plays motion 9, or one of motions 6 to 8 at random, then goes for a target in range or goes back to idling or roaming |
| `tick_actor_60f710_primary_three_secondary_four_exact_completion_recovery_candidate` | Plays reaction motion 0xC or 0xD, then moves the actor to action 4 with a sub-action picked by its health and alignment mode (0xBA3) |
| `tick_actor_60f710_primary_three_secondary_six_motion1e_or1d_terminal_variant_candidate` | Plays reaction motion 0x1E or 0x1D, then moves the actor to action 4 with a sub-action picked by its set record and alignment mode (0xBA3) |
| `dispatch_actor_60f710_primary_four_and_tick_merged_direction_two_restore_candidate` | Action 4 of a 0x60F710 actor: runs the handler for its sub-action |
| `func_005E1470` | Holds the first frame of motion 0xF until the actor's D_00386310 entry is 0xFF, then restores its health from its set record and moves it to action 4, ... |
| `tick_actor_60f710_primary_four_direction_one_restore_candidate` | Holds the first frame of motion 0xE until the actor's D_00386310 entry is 0xFF, then restores its health from its set record and moves it to action 4, ... |
| `dispatch_actor_60f710_primary_five_and_hide_merged_inactive_states_candidate` | Runs the enemy's step from jtbl_006DAF00 |
| `func_005E1AC0` | The same as Moth_Hide |
| `dispatch_actor_60f710_primary_seven_and_tick_merged_interaction_proxy_candidate` | Action 7 of a 0x60F710 actor: runs the handler for its sub-action |
| `func_005E3090` | Runs the handler for the actor's sub-action from jtbl_23AB48 |

### [alpha_hunter_f1.c](alpha_hunter_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `BitSet` | Whether flag `bit` of a word is set |
| `tick_roam_along_route` | Action 1, step 1 |
| `tick_approach_by_distance` | Action 1, step 3 |
| `tick_close_approach` | Action 1, step 4 |
| `tick_forward_hop` | Action 1, step 6 |
| `tick_turn_around` | Action 2, step 1 |
| `tick_turn_around_yaw_offset` | Action 2, step 3 |
| `tick_turn_around_response` | Action 2, step 5 |
| `tick_hit_recovery` | Action 3, step 2 |
| `tick_fade_out_and_relocate` | Action 4, step 4 |
| `tick_alpha_activation` | Action 10, step 2 |
| `tick_wait_for_scene_bit` | Action 10, step 3 |

### [alpha_hunter_f2.c](alpha_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005EA840` | Roaming step handler: step 0 starts motion 1 and picks a route goal |
| `func_005EA9D0` | The same idle step handler for the kind that uses the func_005F0C30 motions; it picks its next target action when the timer runs out |
| `dispatch_step_5EB9D0` | Sets the actor's 0xC4A byte to 1 and runs the handler for its current step |
| `turn_to_heading_then_play_motion` | Turn-and-play action: step 0 picks the heading to the target and starts motion 0x12, step 1 turns toward it between frames 6 and 15, step 2 waits for the ... |
| `func_005EBB50` | Step handler that turns during motion 0x13: step 0 picks the heading (measured to the target when byte 0xC42 is 2, otherwise from the stored bearing) and ... |
| `func_005EBCA0` | The same turning handler with motion 0x14, turning between frames 154 and 172 |
| `func_005EBDF0` | The same turning handler with motion 0x15, turning between frames 28 and 68; at the end it starts motion 0, turns the actor by another 0x5000 and picks its ... |
| `func_005EC2E0` | The same turning handler with motion 0x1F, turning between frames 20 and 36 |
| `dispatch_step_5EC430` | Sets flag 0x10 of the actor's enemy set, clears its 0xC4A byte and runs the handler for its current step |
| `play_random_motion_then_choose_action` | Starts a random or fixed motion, waits for the animation, then picks the next target action or an idle or roam state |
| `func_005ECD50` | Step handler: step 0 starts motion 0x1D; step 1 runs func_005F1A50 after frame 100 while byte 0x174 is 1 and starts motion 0x22 when the animation ends; step 2 ... |
| `func_005ED810` | Step handler: step 0 sets byte 0xBBB to 2, switches off its set's timer in D_00386310 and starts motion 0xF, then 0x10 over it; step 1 returns to action 1 when ... |
| `start_slot_restore_action` | Entry action with steps 0, 1 and 3: starts motion 0xE, then waits until its enemy set's timer (D_00386310) is off, restores its health from its enemy set's ... |
| `func_005EDAD0` | The same step handler with byte 0xBBB = 1 and motions 0xE and 0x11 |
| `dispatch_step_5EDE50` | Clears the actor's 0xC4A byte and runs the handler for its current step |
| `reset_hidden_state_flags` | Hides the actor and sets its flags |
| `wait_then_idle_action` | Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay in seconds, then plays out the animation ... |
| `dispatch_step_5EFB70` | Clears the actor's 0xC4A byte and runs the handler for its current step |
| `enter_route_node_state_with_rotation` | One-shot entry state: hides the actor, copies its enemy set's byte 0x43 to 0x24 and the low 3 bits of 0x41 to 0x3E, restarts its motion, looks up its route ... |
| `func_005F0D60` | Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already the actor's motion, in which case it only ... |

### [alpha_hunter_2.c](alpha_hunter_2.c)

| Function | What it does |
|---|---|
| `choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate` | Starts action 1 at step 1 (roam) or, one time in four, step 0 (idle), and tells the other players |
| `choose_actor_60f710_next_target_action_or_secondary_three_candidate` | With a target: idles or roams when its count for the target (unkBF8) is under 250; else, unless AlphaHunter_TryStartAttack starts something, goes for it ... |
| `switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0` | Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just runs on |
| `save_actor_60f710_state_transition_and_select_event_code_candidate` | Starts action act at step, keeps the old pair in unkBE8 and tells the other players (event 0x20 for action 10, else 1) |
| `request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0` | Starts motion with no blend; the same motion just runs on |
| `func_005E3A90` | Clears the work block: not running, and all its angles 0 |
| `func_005E3AF0` | Aims t's work block at its target when it has one near (under 2000) and ahead (within 0x6000), else straight; starts it (0x44 = 8) when it isn't running; ... |
| `turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate` | Turns t toward the point `to` by at most step |
| `set_actor_60f710_primary_one_secondary_three_and_reseed_candidate` | Goes for its target: action 1, step 3 |
| `select_actor_60f710_primary_three_strong_reaction_by_airborne_hitclass_candidate` | Starts action 3 for a strong hit: step 7 in the air (unkBA5 set), else step 5, 6 or 2 by the byte at 0x140 |
| `test_actor_60f710_selected_primary_three_reaction_secondaries` | Whether t is in action 3 at step 2, 4, 5, 6 or 7 |
| `test_actor_60f710_primary_four_secondary_zero_or_two` | Whether t is in action 4 at step 0 or 2 |
| `test_actor_60f710_late_primary_four_motion_recovery_window_candidate` | Whether t, in action 4, is past frame 56 of motion 0x10 (step 1) or frame 50 of motion 0x11 (step 3) |

### [alpha_hunter_2_f2.c](alpha_hunter_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005EA630` | Action 1: looks for its target and runs the step |
| `func_005EA690` | Action 1, step 0 |
| `func_005EAF40` | Action 1, step 5 |
| `tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate` | Action 1, step 8 |
| `func_005EB980` | How far a must turn to face target (0 without one) |
| `tick_actor_60f710_primary_three` | A step of action 3 |
| `func_005ED630` | Goes back to its target: action 1, step 3 |
| `dispatch_step_5ED640` | Action 4: clears the byte at 0xC4A and runs the step |
| `func_005EF360` | Empty function |
| `func_005EFCD0` | Shows the enemy and lets it walk on the spot for a time from D_0071CFD0, picked by its set, then chooses to idle or roam |
| `func_005F01B0` | Starts action 3: by the byte at 0x140 step 0, 1 or 2, or in the air (byte 0xBBD set) step 3 or 7 |
| `func_005F0250` | Whether a new hit is stronger than the one it is answering: the byte at 0x140 against its step, 0 or 1, of action 3 |
| `set_actor_60f710_primary_one_secondary_three_and_reseed_candidate` | Goes for its target: action 1, step 3 |
| `switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30` | Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just runs on |
| `probe_along_yaw_offset` | Looks for a wall within reach of a, yawOffset to the side of its heading |
| `func_005F18F0` | Actions 6, 8 and 9 |
| `func_005F1950` | Clears the byte unkC2B the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest route point and event 0x1E |
| `func_005F19D0` | Turns the model nodes of the work block's two turns, and clears both unless the floor is of kind 1 |
| `func_005F1D50` | Brings the first angle of both turns back toward 0, by 0x200 a frame |

### [alpha_hunter_3.c](alpha_hunter_3.c)

| Function | What it does |
|---|---|
| `tick_actor_60f710_secondary_ten_motion18` | Starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer |
| `tick_actor_60f710_secondary_five_motion2` | Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame |
| `tick_actor_60f710_secondary_nine_motion6` | Starts motion 6, then chooses the actor's next target action when the animation ends |
| `tick_actor_60f710_primary_two_secondary` | Starts motion 0x14, turns the actor toward its target for the first 128 frames of it, then chooses its next move when the animation ends |
| `tick_actor_60f710_primary_three` | Starts motion 0xA or 0xB, then sends the actor to a dying or recovery state by its health when the animation ends |
| `tick_actor_60f710_primary_four_direction` | Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the actor to action 1, step 0 |
| `tick_actor_60f710_primary_four_motion` | The same with motions 0xE and 0x11, with byte 0xBA3 at 1 instead of 2 |
| `tick_actor_60f710_primary_three_variant` | Starts motion 0x1D, then goes to action 4: step 4 when byte 0x44 of the actor's set is 1, else step 2 |
| `select_actor_60f710_primary_three_soft` | Puts the actor in action 3: step 3 when byte 0xBA5 is set, else the kind of hit (0x140) |
| `select_actor_60f710_primary_four_health` | Puts the actor in action 4 and picks its substate from its health and its saved state |
| `initialize_actor_60f710_idle_motion` | Sets a wait and starts one of two idle motions at random |

### [alpha_hunter_4.c](alpha_hunter_4.c)

| Function | What it does |
|---|---|
| `dispatch_actor_60f710_primary_one_cached_target_and_thirteen_states_candidate` | Action 1: looks for its target and runs the step |
| `tick_standing_aim` | Action 1, step 2 |
| `tail_actor_60f710_primary_three_secondary_nine_to_secondary_three_transition` | Action 3, step 9 |
| `func_005E29D0` | Action 7, step 2 |
| `clear_actor_60f710_timers_and_seed_primary_one_secondary_countdowns_candidate` | Sets the timers a step starts with: steps 0 to 4 of action 1 last a while (unkE), and the last three also wait a second (unkC) |
| `probe_along_yaw_offset` | Looks for a wall within reach of o, yawOffset to the side of its heading |
| `decrement_two_positive_actor_60f710_workspace_action_cooldowns` | Counts down the two cooldowns at 0x5C of the work block |
| `func_005E47F0` | Actions 6, 8 and 9 |

### [alpha_hunter_5.c](alpha_hunter_5.c)

| Function | What it does |
|---|---|
| `tick_door_pose` | Comes in through a door: placed at the door's spot and heading, it plays motion 1 for 30 frames, then idles or roams |
| `tick_recoil` | Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks the next action |

### [alpha_hunter_6_f2.c](alpha_hunter_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `BitSet` | Whether flag `bit` of a word is set |
| `tick_wait_for_scene_bit` | Action 10, step 3 |

### [alpha_hunter_7_f2.c](alpha_hunter_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `choose_actor_60f710_next_target_action_or_secondary_three_candidate` | Picks the next action when the character has a target: an idle or roaming step while its score for the target is below 250, else a new target step |

### [alpha_hunter_8_f2.c](alpha_hunter_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10` | Starts the motion without blending, or steps the animation when the actor is already in it |

### [glide.c](glide.c)

| Function | What it does |
|---|---|
| `glide_actor_with_received_transform` | Glides the actor to its stored position and yaw over 20 frames with motion 1 or 3, then restores its saved action and timers |

### [hops_f1.c](hops_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_BackHop` | Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the floor, plays landing motion 5, and chooses ... |
| `AlphaHunter_TurnAndPounce` | Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and motion finish, plays recovery motion 0x17, and picks its ... |
| `AlphaHunter_RiseAndDropIn` | Waits for its enemy set to trigger and its start delay to expire, rises upward while playing motion 4, leaps forward along its facing direction, and lands with ... |

### [target_attack_f1.c](target_attack_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_TryStartAttack` | Checks whether the hunter owns the room and can attack its target, choosing a close slash (fatal when the target is at a quarter health or below), a mid-range ... |

Made by `tools/signs.py`.
