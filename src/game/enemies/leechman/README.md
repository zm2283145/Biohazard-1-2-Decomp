# Leechman

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **leechman**

**This folder:** Leechman (type 27).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [leechman.c](leechman.c)

| Function | What it does |
|---|---|
| `tick_idle_motion_one_then_choose_next` | Starts idle motion 1, then chooses the actor's next idle substate when the animation ends or a related target appears |
| `tick_idle_wait` | Counts its calls, waits in idle, and reselects the attack, approach or wait policy when the timer ends |
| `Leechman_ChaseTarget` | Action 1, step 5 |
| `rotate_idle_motion_four` | Starts motion 4 and turns the actor 273 (1.5 degrees) per 60th of a second, then chooses its next move when the animation ends |
| `tick_idle_motion_nine` | Starts idle motion 9, then chooses the actor's next attack, approach or wait when the animation ends |
| `Leechman_ChaseItem` | Action 1, step 8 |
| `Leechman_ReachItem` | Action 1, step 9 |
| `func_0059C560` | Starts motion 0x25 and takes the nearest pickup away, then chooses an idle substate when the animation ends |
| `Leechman_WalkToPoint` | Action 1, step 11 |
| `func_0059D060` | Sets the actor's 0xC37 byte, shows it on the first step and runs the handler for its sub-action from jtbl_006D6F80 |
| `Leechman_SwipeTarget` | Action 2, step 0 |
| `dispatch_secondary_actor_reactions_and_tick_low_bit_selected_motion_seventeen_candidate` | Sets bit 0x10 of the actor's set record and its 0xC37 byte, shows it on the first step and runs the reaction handler for its sub-action |
| `func_0059DA00` | Plays motion 0x17 or 0x18 (by the low bit of 0xB1F), then moves the actor to action 1, sub-action 4, step 0xA |
| `dispatch_secondary_actor_recovery_and_pause_resume_motion_one_f_by_random_timer_candidate` | Clears the actor's 0xC37 byte, shows it on the first step and runs the recovery handler for its sub-action |
| `func_0059DC50` | Keeps the actor down in motion 0x1F, switching between holding still and moving at random times, until its wait ends and it moves to action 4, sub-action 1 |
| `tick_pause_recovery` | Lies in motion 0x20 until the state's own timer ends (then action 4, substate 3): the motion is held for half a second to a second, runs through once, and is ... |
| `dispatch_secondary_actor_hidden_states_and_clear_root_delta_on_initial_hidden_phase_candidate` | Sets the flags of an enemy out of play and runs its step from jtbl_006D6FB0 |
| `func_0059E5A0` | Hides the enemy, and on its first frame stops its movement |
| `Leechman_EnterAtPlace` | Action 5, step 1 |
| `switch_secondary_actor_to_target_policy_or_substate_seven_candidate` | Goes for the actor's target, or starts action 1, step 7 when the target has status 2; nothing in step 8 or without a target |
| `randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0` | In action 1, substate 2, sets the actor's phase byte to a random 0 or 1 |
| `select_secondary_actor_initial_motion` | Starts the secondary actor's first motion for its current action and substate |
| `copy_room_position_candidate_when_signed_index_in_range_candidate` | Copies a point of the room's point table to out; returns 1, or 0 when the room has no such point |
| `update_actor_peer_flag_mask_and_last_new_flagged_slot` | Notes in byte 0xD31, a bit each, which active players have status 2, and in 0xD32 the last one to get it (-1 when that one lost it) |
| `update_phase_fractions` | Counts the two wrapped phase counters down and publishes each as a fraction of its period on the owning actor |

### [leechman_f1.c](leechman_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `follow_heading_route_goal_with_limited_turn_and_timed_behavior_refresh_candidate` | Action 1, step 3 |
| `update_secondary_actor` | Runs the leechman for one frame: remembers where it was, answers a hit, sends it to action 5 when it is past step 0 in another room than its set says, runs its ... |
| `probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one` | In scenario 0x1C, room 0x20, on the machine that runs the room: whether the leechman walks into the room's object with entry 1 of the model table |
| `decide_room_resource_action_from_owner_peer_presence_and_candidate_rooms` | Whether it should leave its room (action 1, step 11); only the machine that runs the room decides |
| `reenter_secondary_actor_from_cached_room_point_selector_after_policy_delay_candidate` | Action 5, step 3 |
| `initialize_secondary_actor_5cb710_material_motion_defaults_and_room_restore_candidate` | Action 0 |
| `Leechman_RunAction1` | Action 1 |
| `tick_idle_motion_zero_with_boundary_timer_and_target_refresh_candidate` | Action 1, step 0 |

### [leechman_2_f1.c](leechman_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_motion_twenty_one` | Starts motion 0x21, then sends the actor to action 4 when the animation ends |
| `tick_motion_twenty_two` | Starts motion 0x22, then sends the actor to action 4 when the animation ends |
| `restore_secondary_actor_health_slot` | Starts motion 0x1E and restores the actor's health slot, then returns it to action 1 when the animation ends |
| `restore_secondary_actor_health_slot_d` | Starts motion 0x1D and restores the actor's health slot, then returns it to action 1 when the animation ends |
| `quarter_turn_into_motion_twenty_one` | Turns the actor a quarter turn and starts motion 0x21, then moves it to action 4, substate 5 when its wait runs out |
| `reverse_quarter_turn` | Turns the actor a quarter turn the other way and starts motion 0x22, then moves it to action 4, substate 7 when its wait runs out |
| `wait_hidden_for_room_authority_slot` | Keeps the actor hidden until its room's owner is this player and its record is active, then sends it to action 5, substate 3 |

### [leechman_3_f1.c](leechman_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0059CEB0` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 2 (3 when it is more than 200 away), then takes over the action and timers ... |
| `hide_secondary_actor_until_long_room_wait_then_publish_reentry_state_two_candidate` | An enemy hidden for a minute (3600 frames) in a room that has positions, then told to the others as set state 2 and put in action 5 step 1 |
| `refresh_related_target_and_resource_choice_then_return_either_success_candidate` | Looks for a target (within 250) and for an item to go for; returns whether it found either |
| `choose_nearest_resource_action_or_cached_same_room_related_actor` | An enemy that goes for the nearest item on the floor (action 1 step 8), or else for the player it remembers when they are in the room |
| `remove_first_room_unowned_resource_3200_if_nonzero_slot_candidate` | Removes the first type 0x3200 item lying in a room; returns 1 when there was one |

### [leechman_4_f1.c](leechman_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_secondary_idle_turn_wait` | A secondary actor turning on the spot while idle: it starts turn motion 7 or 8 (by act[3]) and turns 273 (1.5 degrees) per 60th of a second until its wait runs ... |
| `tick_actor_enter_and_leave_room_point` | An actor that arrives at the room point nearest to it, plays its motion and then leaves: step 0 starts motion 6, finds the nearest point and moves the actor ... |
| `Leechman_UseDoorAction29` | Action 1, step 13 |
| `Leechman_StrikeDoor` | Action 1, step 14 |
| `tick_secondary_attack_turn_state` | A secondary actor's attack turn: it starts motion 14 and turns toward its target by the clamped step while it plays; at the end it picks its next approach or ... |
| `func_0059F200` | Sets the timers an enemy starts its action and step with: action 1 by step (step 0 from D_006D7020), action 4's even steps below 8 by the difficulty; then ... |
| `Leechman_TakeHit` | Applies hit damage to a leechman, releases or interrupts a grab, and starts its stagger or knockdown reaction |
| `find_nearest_room_point` | Finds the point of the current room's point table that is nearest to an actor, within 10000 units, copies it to `out` and returns its number; returns -1 for a ... |

### [leechman_5_f1.c](leechman_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate` | Starts a motion, blending into it over 40 frames except into 5 (and from it into 6), 0xF to 0x16, 0x21 and 0x22 |
| `choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate` | Idles (action 1), or leaves its room (step 11) when it should |
| `choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate` | Picks the next action toward its target: an attack (action 2) when it may and the target is in reach, else going for it (action 1, step 5, or 4 within 100), ... |
| `save_actor_primary_state_replace_it_and_initialize_new_state_timer` | Starts an action at a step |

### [leechman_6_f1.c](leechman_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `reject_room_1b_or_nonvariant_two_room20` | Whether the leechman may not come out in a room |
| `Leechman_Grab` | It moves into place over five frames, alternates two motions four times, then lets go |
| `Leechman_GrabMotion15` | The grab that starts at motion 15 |
| `Leechman_GrabMotion19` | The grab that starts at motion 19 |
| `Leechman_ReactToHit` | Leechman plays a hit reaction, then takes the recovery step for that same hit |

### [leechman_7_f1.c](leechman_7_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `choose_room_position_candidate_nearest_resource_actor_or_random_candidate` | Picks the point of a room where a leechman comes out: the nearest to an item of kind 0x3200 (modes 0 and 1), to a player in danger (2) or to any player (3), or ... |

Made by `tools/signs.py`.
