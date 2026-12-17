# Zombie

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **zombie**

**This folder:** Zombie (type 1).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_checks.c](action_checks.c)

| Function | What it does |
|---|---|
| `select_actor_height_and_related_flag_action_transition_candidate` | Choose an action from the target's height relative to the enemy |
| `test_actor_primary_four_motion_frame_transition_windows_candidate` | Only the motion belonging to the current step can pass the frame 90 check |

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ApproachDetourGoal` | Steps along its detour goal until facing a close target, timing out, arriving within 50 units, losing target lock, or switching to a slope step (7 or 8) |
| `Zombie_HoldSetOffset` | Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2, step 8 when grabAnswer 1 claims a candidate target |
| `Zombie_StandUp` | Plays recovery motion 0x25 (unkBA3 == 2) or 0x26, adjusts slope posture past frame 100, and routes to the matching step of action 4 by health and enemy-set ... |
| `Zombie_SwitchIdleByIncline` | Counts down t->timer1 before entering action 1, step 1, switching between flat (8), uphill (0xC), and downhill (0xE) idle motions as t->unkD45 changes |
| `Zombie_RunScriptOp` | Executes one decoded op (0..7) from the zombie's scripted command stream |
| `Zombie_ChaseInHomeCircle` | Chases the target while enforcing the variant's D_006E5380 home-circle radius |
| `Zombie_HoldDoorAndStepToSpot` | Holds motion 0x58 until the door opens or triggers, stepping toward spotPos |
| `Zombie_WaitSlopeAndCrossDoor` | Plays slope-matched wait motions until timer1 expires and crosses the linked door |
| `Zombie_ChooseBaseAction` | Selects category-0 idle, wall-probe, or pursuit step from target distance and probes |
| `Zombie_TickScriptWait` | Evaluates the active scripted command's completion condition (countdown, event flag, goal proximity, or door latch) and advances the zombie's script cursor ... |
| `Zombie_WaitInitialIncline` | Waits out the enemy set's initial D_006E5650 start delay while matching flat (8), uphill (0xC), or downhill (0xE) idle posture, then enters the zombie's ... |

### [effect_f2.c](effect_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00681470` | Alternate two motions for 15 ticks, fire the effect once at frame 138 of the next motion, then fade out |

### [entrance_f1.c](entrance_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0066EC90` | Shrink out of sight, then restore the enemy at one of four positions before showing it again |
| `func_00670230` | Hold the first frame until the set's delay runs out, then finish the motion and turn around |

### [fade_f2.c](fade_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0067E090` |  |
| `func_0067E100` |  |
| `func_0067E350` |  |
| `func_0067E3C0` |  |

### [paired.c](paired.c)

| Function | What it does |
|---|---|
| `func_0066CDB0` | Step 3 of the paired enemy action |

### [trigger.c](trigger.c)

| Function | What it does |
|---|---|
| `func_0067E8D0` |  |
| `func_0066F9B0` |  |
| `run_triggered_motion_36_8_57_58_chain_then_publish_flag_and_exit` | The set delays the entrance |
| `EvFlagIsSet` |  |
| `func_006707D0` | Step 11 in D_006E4B60 (D_007266B0 in File 2) |
| `f2_func_00680E20` |  |
| `wait_hidden_then_approach_route_point_with_four_clip_choices_and_hide` |  |
| `func_00672850` | The trigger makes the enemy appear |
| `func_00672D00` | Wait for the event flag and the delay, then drop to the floor and play the landing motion |

### [zombie.c](zombie.c)

| Function | What it does |
|---|---|
| `sample_first_route_point_with_unrestricted_following_node_candidate` | A point of route node a towards c, with no node after it asked for (-1) |
| `tick_actor_696300_pose_contact_state` | The zombie's frame: keeps its old position and angles, looks at its target, answers a hit, notes whether it stands on a floor of kind 0x81, runs the function ... |
| `func_00664570` | Tells the others about the zombie once: with message 2 for kinds 0 and 8 with byte 0xBA7 set, 1 for kind 1 in the rooms D_0023AD30 lists (elsewhere nothing), ... |
| `func_00664600` | Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action |
| `func_006657A0` | Action 1 of kind 6 (in File 2 of most kinds): runs the function of its current step |
| `func_006657C0` | Action 1 of kind 7 (in File 2 of kinds 3 and 4): runs the function of its current step and sets byte 0xBA5 |
| `func_00665910` | Action 1, step 0, sub-step 1 (File 2: also steps 0x15 and 0x16): plays its motion and goes back to idling when its wait, counted in loops of the motion, runs ... |
| `func_006659B0` | Action 1, step 0, sub-step 2 (File 2: also steps 0x15 and 0x16): waits a little; then it goes for its target when it still has one, else back to sub-step 1 |
| `func_00665A20` | Action 1, step 1: runs the function of its current sub-step |
| `func_00665A40` | Action 1, step 1, sub-step 0: starts walking to the next point of its route and, when its wait is longer than 600 frames, works out when this motion ends |
| `tick_route_walk_alternate_clip` | Action 1, step 1, sub-step 3: walks along its route, turning to the next point, until this motion ends; then the next walking motion starts and it goes back to ... |
| `dispatch_three_cycle_motion_five` | Action 1, step 5: runs the function of its current sub-step |
| `func_006665D0` | Action 1, step 5, sub-step 0: starts motion 5 (2 in File 2) at triple speed, three times over |
| `dispatch_short_idle_hold` | Action 1, step 6: runs the function of its current sub-step |
| `dispatch_target_facing_motion_46` | Action 1, step 9: runs the function of its current sub-step |
| `func_00666B20` | Action 1, step 9, sub-step 0: starts motion 0x46 (0x22 in File 2) with mode byte 0xBA3 at 1 |
| `func_00666F90` | Action 1, step 0xB: runs the function of its current sub-step |
| `tick_timed_motion_recheck_and_route` | Action 1, step 0xB, sub-step 2: waits a little; then it goes for its target when it has one, else back to sub-step 1 |
| `dispatch_motion_61_timed_action` | Action 1, step 0xC: lies in motion 0x61: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `tick_motion_61_duration` | Action 1, step 0xC, sub-step 1: lies there until its wait runs out, then gets up (action 4, step 4); when it has a target (flag 0x800) it goes on to the next ... |
| `tick_motion_61_recheck` | Action 1, step 0xC, sub-step 2: after a short wait it gets up (action 4, step 4) when it still has a target, else goes back to sub-step 1 |
| `dispatch_target_heading_detour` | Action 1, step 0xD: runs the function of its current sub-step |
| `enter_three_cycle_motion_five` | Action 1, step 0xD, sub-step 3: starts motion 5 (2 in File 2) at triple speed, three times over |
| `dispatch_program_destination` | Action 1, step 0xE: runs the function of its current sub-step |
| `dispatch_destination_approach` | Action 1, step 0x11: runs the function of its current sub-step |
| `dispatch_probe_interaction_alignment` | Action 1, step 0x12: runs the function of its current sub-step |
| `turn_to_probe_heading` | Action 1, step 0x12, sub-step 1: turns to the heading it has stored (0x9A), then starts motion 0x57 (0x32 in File 2) |
| `advance_motion_57_to_58` | Action 1, step 0x12, sub-step 2: when motion 0x57 (0x32 in File 2) ends, clears bit 0 of byte 0x115 and starts motion 0x58 (0x33) |
| `dispatch_return_to_variant_home` | Action 1, step 0x14: runs the function of its current sub-step |
| `dispatch_continuous_route_walk` | Action 1, step 0x17: runs the function of its current sub-step |
| `func_00669170` | Action 1, step 0x17, sub-step 0: heads for the next point of its route and starts walking (motion 5, 2 in File 2) |
| `dispatch_persisted_integer_position` | Action 1, step 0x18: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `dispatch_motion_33_cycle_wait` | Action 1, step 0x19: runs the function of its current sub-step |
| `dispatch_slow_turn_route_walk` | Action 1, step 0x1A: runs the function of its current sub-step |
| `dispatch_target_chase_motion_46` | Action 1, step 0x1B: runs the function of its current sub-step |
| `func_00669710` | Action 1, step 0x1B, sub-step 0: starts motion 0x46 (0x22 in File 2) after its target |
| `tick_chase_goal_and_turn` | Action 1, step 0x1B, sub-step 1: goes after its target, turning to it; picks what to do next when it faces the target within 100, and starts step 0x19 when it ... |
| `dispatch_paired_target_alignment` | Action 1, step 0x1D: sets flags 1 and 4 and runs the function of its current sub-step |
| `dispatch_motion_33_target_hold` | Action 1, step 0x1E: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `func_00669DD0` | Action 1, step 0x1E, sub-step 0: starts motion 0x33 (0x13 in File 2) with mode byte 0xBA3 at 1 |
| `hold_animation_and_enter_target_action` | Action 1, step 0x1E, sub-step 1: stays still until a target is within 150 straight ahead, then grabs at it (action 2, step 5) |
| `dispatch_motion_five_chase` | Action 1, step 0x1F: runs the function of its current sub-step |
| `func_00669EE0` | Action 1, step 0x1F, sub-step 0: goes after its target in motion 5 (2 in File 2) |
| `dispatch_motion_3c_turn_sequence` | Action 2, step 3: runs the function of its current sub-step |
| `dispatch_motion_47_reaction` | Action 2, step 5: runs the function of its current sub-step |
| `func_0066C1B0` | Action 2, step 5, sub-step 0: starts motion 0x47 (0x23 in File 2) with mode byte 0xBA3 at 1, ready to grab whoever it touches |
| `dispatch_target_half_turn_reaction` | Action 2, step 6: runs the function of its current sub-step |
| `dispatch_falling_motion_24` | Action 2, step 0xA: sets its flags to 0x2C, byte 0xBA5 to 1 and byte 0x32 to 0xFF, then runs the function of its current sub-step |
| `dispatch_motion_73_finish` | Action 2, step 0xB: sets its flags to 0xD and byte 0x32 to 0xFF, then runs the function of its current sub-step |
| `func_0066D550` | Action 2, step 0xB, sub-step 0: starts motion 0x73 (0x1B in File 2) without blending and clears bit 0 of byte 0x115 |
| `dispatch_primary_five_secondary_state` | Action 5 of this and other enemies, waiting: runs the function of its current step, then sets flag 0x100 |
| `hold_motion_38_until_roster_trigger` | Action 5, step 6: stays still in motion 0x38 (0x16 in File 2) until its enemy set may start (byte 0x2E), then, after that set's seconds (byte 0x41), starts ... |
| `func_00670410` | Action 5, step 9: hidden until its enemy set may start (byte 0x2E); then it lies in motion 0x61, from a random frame, for that set's seconds (byte 0x41) and ... |
| `Enemy_StepHidden` | Action 5, step 0x11: stays hidden and out of play |
| `func_00673C10` | Action 7, at a door: runs the function of its current step |
| `dispatch_timed_motion_zero_hiding_bank` | Action 7, step 2: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `func_00674D70` | Action 7, step 2, sub-step 0: starts motion 0 and a wait of two seconds |
| `Enemy_IsSecondForm` | Whether t's variant is marked (unk5) as a second form |
| `Enemy_ApplyPushes` | Applies t's two pushes; they last only one frame unless 0xD45 is set |

Drafts that do not match the game yet: `animate_random_start_flag_wait`.

### [zombie_f1.c](zombie_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00664D00` | Action 1, moving: keeps track of the players, looks for a target and runs the function for its kind |
| `func_00664D70` | Action 1 of kind 0: runs the function of its current step |
| `func_00664D90` | Action 1 of kind 1: runs the function unkD58 picks, then that of its current step |
| `func_00664DF0` | Kind 1: goes on to the next stage (unkD58) of its program for this room (the one for playing offline or online), skips as many of the program's commands as its ... |
| `latch_first_matching_region_event_then_dispatch_secondary_state` | Action 1 of kind 2: notes which of its zones it is in (unkD58) and whether that zone's event flag has been set (unkD5B, which stays set while it is in one), ... |
| `dispatch_secondary_state` | Action 1 of kind 3: runs the function of its current step and sets byte 0xBA5 |
| `dispatch_secondary_state_then_mark_actor` | Action 1 of kind 4: runs the function of its current step and sets byte 0xBA5 |
| `test_actor_region_membership` | Action 1 of kind 5: notes whether it is in its zone (0xD60), then runs the function of its current step |
| `func_00665810` | Action 1 of kind 8: runs the function of its current step |
| `func_00665830` | Action 1 of kind 9: runs the function of its current step |
| `func_00665850` | Action 1 of kind 10: runs the function of its current step |
| `func_00665870` | Action 1, step 0: runs the function of its current sub-step |
| `func_00665890` | Action 1, step 0, sub-step 0: starts an idling motion, a new one unless it comes from step 0 or 6 |
| `wait_route_walk_recheck_timer` | Action 1, step 1, sub-step 2: walks on for a short wait, then goes for its target when it still has one, else back to sub-step 1 |
| `dispatch_motion_b_wait_phases` | Action 1, step 2: sets its flags to 8 and runs the function of its current sub-step |
| `func_00665D90` | Action 1, step 2, sub-step 0: starts motion 0xB |
| `wait_motion_b_recheck_timer` | Action 1, step 2, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back to sub-step 1 |
| `dispatch_motion_d_wait_phases` | Action 1, step 3: sets its flags to 8 and runs the function of its current sub-step |
| `func_00665F70` | Action 1, step 3, sub-step 0: starts motion 0xD |
| `wait_motion_d_recheck_timer` | Action 1, step 3, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back to sub-step 1 |
| `dispatch_chase_phases` | Action 1, step 4: the chase: runs the function of its current sub-step |
| `func_00666140` | Action 1, step 4, sub-step 0: starts the chase with a motion picked from a table, or at once at speed 1.5 when it was chasing already |
| `decay_motion_rate_to_one_and_wait` | Action 1, step 5, sub-step 1: chases, slowing to normal speed, and goes back to idling when its wait runs out or it comes onto a slope (unkD45) |
| `tick_idle_hold_timers` | Action 1, step 6, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner, at the end of a loop of the motion, when it can |
| `dispatch_positive_direction_turn` | Action 1, step 7: sets its flags to 8 and runs the function of its current sub-step |
| `dispatch_negative_direction_turn` | Action 1, step 8: sets its flags to 8 and runs the function of its current sub-step |
| `dispatch_patrol_entry_loop_and_recheck` | Action 1, step 0xA: runs the function of its current sub-step |
| `align_to_stored_heading` | Action 1, step 0xD, sub-step 1: turns to the heading it has stored (0x10), three times as fast when unkC37 is set, then starts step 7 or 8 on a slope (unkD45) ... |
| `dispatch_positive_destination_turn` | Action 1, step 0xF: sets its flags to 8 and runs the function of its current sub-step |
| `dispatch_negative_destination_turn` | Action 1, step 0x10: sets its flags to 8 and runs the function of its current sub-step |
| `dispatch_home_limited_chase` | Action 1, step 0x13: the chase that stays near its home: runs the function of its current sub-step |
| `func_006685A0` | Action 1, step 0x13, sub-step 0: starts the chase near its home with a motion picked from a table, or straight at its target at speed 1.5 when it was chasing ... |
| `func_00668BC0` | Action 1, step 0x15: runs the function of its current sub-step |
| `func_00668E30` | Action 1, step 0x16: sets its flags to 5 and byte 0x32 to 0xFF, then runs the function of its current sub-step |
| `func_00668E60` | Action 1, step 0x16, sub-step 0: takes the heading to turn to (0x10) and the wait for the stage it is in (unkD58) and starts walking in motion 5; without a ... |
| `dispatch_motion_33_wait` | Action 1, step 0x1C: runs the function of its current sub-step |
| `tick_dual_wait_timers` | Action 1, step 0x1C, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner, at the end of a loop of the motion, when it ... |
| `approach_paired_route_goal_and_turn` | Action 1, step 0x1D, sub-step 1: steps to its route point and turns to the heading it has stored (0x9A), then starts motion 0x57; picks what to do next when ... |
| `dispatch_motion_33_countdown` | Action 1, step 0x24: runs the function of its current sub-step |
| `dispatch_motion_3d_reaction` | Action 2, step 4: runs the function of its current sub-step |
| `func_0066C600` | Action 2, step 7: sets its flags to 13 and runs the function of its current sub-step |
| `dispatch_motion_6d_half_turn_exit` | Action 2, step 9: runs the function of its current sub-step |
| `func_0066D150` | Action 2, step 9, sub-step 0: notes the heading to its target (0x10) and turns to it: in motion 0x71 when the target is well behind it, else in motion 0x6D, ... |
| `dispatch_motion_73_half_turn_exit` | Action 2, step 0xC: runs the function of its current sub-step |
| `func_0066D610` | Action 2, step 0xC, sub-step 0: notes the heading to its target (0x10) and turns to it: in motion 0x71 when the target is well behind it, else in motion 0x73, ... |
| `func_0066E140` | Action 4, down or getting up: runs the function of its current step |
| `func_0066F170` | Action 4, step 0xA: waits out of play for a new place, clearing bit 3 of byte 0x45 of its enemy set: runs the function of its current sub-step |
| `func_0066F1E0` | Action 4, step 0xA, sub-steps 0 and 4: forgets everyone and lies in motion 0x32 for 20 frames |
| `dispatch_motion_33_hidden_relocation` | Action 4, step 0xB: as step 10, with motion 0x33: runs the function of its current sub-step |
| `func_0066F4A0` | Action 4, step 0xB, sub-steps 0 and 4: forgets everyone and lies in motion 0x33 for 20 frames |
| `func_00672B60` | Action 5, step 0x1D: hidden until its enemy set may start (byte 0x2E) and that set's seconds (byte 0x41) are over; then it shows itself in motion 0xA for the ... |
| `dispatch_directional_interaction_bank` | Action 7, step 1: sets its flags to 8 and runs the function of its current sub-step |
| `func_006748D0` | Action 7, step 1, sub-step 0: starts motion 4 |
| `dispatch_proxy_guard_bank` | Action 7, step 3: runs the function of its current sub-step |
| `dispatch_roster_interaction_bank` | Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `dispatch_two_phase_actor_interaction` | Action 7, step 5: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `dispatch_actor_eight_phase_interaction` | Action 7, step 6: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `dispatch_actor_primary_seven_response` | Action 10, coming back into the room: runs the function of its current step |
| `choose_start_state_after_probe` | Picks how to idle: step 0x12 when there is a door in state 1 ahead; otherwise, at random, step 0, or 0x20 with byte 0xB9A set, and without it also step 1 on ... |
| `enter_hit_response_state` | Starts action 3 after a hit, at the step that suits its kind and how it was hit (byte 0x140); returns 1 for a hit of kind 2, which picks its mode byte 0xBA3 too |

### [zombie_f2.c](zombie_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005E5020` | Action 1, moving: keeps track of the players and runs the function of its current step |
| `func_005E5080` | Action 1, step 0: idles in motion 0 until its wait, counted in loops of the motion, runs out |
| `func_005E5380` | Action 1, step 2: stands in motion 0, looking at its target, until its wait runs out; after 30 frames func_005E9800 may end it sooner |
| `f2_func_005E5490` | Action 1, step 3: goes after its target in motion 1, looking at it |
| `func_005E5620` | Action 1, step 4: goes after its target in motion 2, looking at it |
| `f2_func_005E5BC0` | Action 1, step 7: goes after its target in motion 1, looking at it, for 60 frames, and then picks what to do about it |
| `glide_actor_to_stored_point` | Action 1, step 8: slides to a saved place over 20 frames (position and heading in equal parts), in motion 1, or 2 when it is far, then goes back to the saved ... |
| `dispatch_step_5E5ED0` | Action 2, attacking: shows it and runs the function of its current step |
| `turn_to_target_then_play_motion` | Action 2, step 0: attacks in motion 0xF, or 6 by its random variant (0xC), turning to its target between frames 6 and 16; then starts action 1, step 7 |
| `dispatch_step_5E6640` | Action 3, hurt: sets flag 0x10 of its enemy set and runs the function of its current step |
| `bind_target_and_play_motion` | Action 3, step 0: turns to whoever hit it and plays motion 0xA; then it dies (action 4, step 0) when it has no health left, goes for a target it can reach, or ... |
| `func_005E6890` | Action 3, step 2: the same as step 1 |
| `dispatch_step_5E68A0` | Action 4, dying or down: runs the function of its current step |
| `func_005E6CB0` | Action 4, step 1, sub-step 4: plays its motion until its wait runs out, then starts step 4 when byte 0x44 of its enemy set is 1, else step 5 |
| `func_005E73F0` | Action 4, step 5: stays hidden |
| `func_005E7450` | Action 5, steps 0 and 1: stays hidden and out of play |
| `update_item_wait_state` | Action 5, step 2: hidden in motion 0, having taken its enemy set's byte 0x43 as the door to come out of (byte 0x24), until the set may start (byte 0x2E); then ... |
| `update_item_wait_state_b` | Action 5, step 3: hidden until its enemy set may start (byte 0x2E) and that set's seconds (byte 0x41) are over; then it shows itself in motion 0xD, setting ... |
| `dispatch_step_5E7790` | Action 7, at a door: runs the function of its current step |
| `dispatch_step_5E77B0` | Action 7, step 0: runs the function of its current sub-step |
| `advance_substep_and_start_tracks` | Sub-step 0 of action 4 step 1 and of action 7 step 0: shows it and starts motion 1 |
| `func_005E7FA0` | Sub-step 0xC of action 4 step 1 and of action 7 step 0: walks to the standing place for the door (0xABC), and goes on to sub-step 9 when its motion ends |
| `func_005E8990` | Action 7, step 3: comes out of a door (its enemy set's byte 0x24): stands where the door puts it and walks in motion 1 for 40 frames, then idles |
| `dispatch_step_5E8AB0` | Action 10, coming back into the room: runs the function of its current step |
| `enter_route_node_state_from_slot` | Action 10, step 0: hidden in motion 0, takes its enemy set's byte 0x43 as the door to come out of (byte 0x24), heads its route for the nearest node, tells the ... |
| `func_005E8D90` | Idles: keeps the old action and step and starts action 1 at random step 0 or 1, or sometimes 5 with byte 0xBB2 set |
| `func_005E9140` | Sets how long the step it is starting waits: at random 60 to 150 frames for action 1 step 1 and 30 or 60 for step 2; step 6 takes the heading to turn to ... |
| `func_005E9660` | Starts action 3 after a hit: step 0 for a hit of kind 0 (byte 0x140), step 1 for kinds 1 and 2 |
| `func_005E9730` | Sends it through door x into another room: moves its set on along its route, takes the point of route node `node` there, stores where it comes out, with one of ... |
| `func_005E9AC0` | Whether it is dead and byte 0x44 of its enemy set is 1 |
| `func_005E9B10` | When the saved action is 1, at step 0 to 5, works out the way and the turn to the saved place, and whether it is more than 200 away |
| `func_005E9BF0` | Starts action 1, step 8: sliding to the saved place |
| `aim_actor_turn_at_target` | With track set, keeps its head turned to its target while that is within 2000 and less than 0x6000 to either side; otherwise turns it back to the front |
| `try_probe_turn_to_target` | When its target has status 0x800 and is within 150, looks for a door between them; one in state 2 makes it turn to the door (action 1, step 6, its heading in ... |
| `func_005EA0B0` | Clears the countdown at 0xD58 |
| `func_005EA0C0` | Counts the countdown at 0xD58 down to 0 |
| `func_00675780` | Action 1 of kind 7: runs the function of its current step and sets byte 0xBA5 |
| `func_006762D0` | Action 1, step 7: does nothing in File 2 |
| `func_006762E0` | Action 1, step 8: does nothing in File 2 |
| `func_00676410` | Action 1, step 0xA: runs the function of its current sub-step |
| `func_00677170` | Action 1, step 0xF: does nothing in File 2 |
| `func_00677180` | Action 1, step 0x10: does nothing in File 2 |
| `func_006776F0` | Action 1, step 0x13: runs the function of its current sub-step |
| `func_00679D20` | Action 2, step 1: holds its target: runs the function of its current sub-step, or picks another action when the target leaves motion 0xB0, being held, during ... |
| `emit_type_one_visual_effect` | Shows contact effect 0 ten units in front of the bone others look at (0x15, or 0xE for the second form), facing back at the zombie |
| `func_0067A710` | Action 2, step 2: runs the function of its current sub-step, or starts action 1, step 0x1C when the target leaves motion 0xB0, being held, during sub-steps 2 ... |
| `f2_func_0067AC40` | Action 2, step 4: does nothing in File 2 |
| `func_0067B130` | Action 2, step 7: sets its flags to 0xD, clears flag 0x2000 and runs the function of its current sub-step |
| `func_0067BCE0` | Action 2, step 9: runs the function of its current sub-step |
| `func_0067D000` | Action 4, down or getting up: runs the function of its current step |
| `f2_func_0067E570` | For steps File 2 does not use: picks what to do next |
| `func_0067FE80` | Action 5, step 0xF: does nothing in File 2 |
| `func_0067FE90` | Action 5, step 0x10: does nothing in File 2 |
| `func_00683450` | Action 7, step 1: sets its flags to 8 and runs the function of its current sub-step |
| `func_00683840` | Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `func_00684350` | Action 7, step 5: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `func_00684510` | Action 10, coming back into the room: runs the function of its current step |

Drafts that do not match the game yet: `f2_func_005E6050`, `func_005E6320`, `func_005E9A70`.

### [zombie_2.c](zombie_2.c)

| Function | What it does |
|---|---|
| `func_006666F0` | Starts the actor's motion (re-picking it unless its last substate was 6) and a one-second wait |
| `face_target_or_enter_state_two_five` | Moves the actor to action 2, substate 5 when its target is close, otherwise turns it toward the target |
| `func_00666FB0` | Moves to the next phase, sets the wait to its enemy set's seconds and plays the motion its last action byte names |
| `tick_timed_motion_until_expiry` | Ticks the actor's animation and counts down its wait, then routes it on; moves it to its next step when it has a target within 300 units |
| `func_006671B0` | Moves to the next phase, sets a wait of 30 frames per unit of byte 0xBB1 and starts a motion at a random frame |
| `func_00667980` | Checks whether the path to the actor's goal is blocked, picks its next point and starts its motion |
| `func_00668A40` | Moves to the next phase, takes its goal from the row of D_006E5380 its byte 0xBA7 names and starts a motion |
| `tick_continuous_route_walk_goal_turn` | Heads for the current route goal, turns the actor toward it and steps its animation |
| `func_00669250` | Shows the actor where its enemy set places it and starts motion 0 |
| `tick_restored_pose_wait_timer` | Ticks the actor's animation and counts down its wait; at zero, moves it on when it has a target within 230 units |
| `func_006693C0` | Moves to the next phase and starts motion 0x33 (0x13 in File 2) |
| `tick_motion_33_cycles_until_expiry` | Ticks the actor's animation and counts down its wait at each loop, then moves it on when the wait runs out |
| `wait_motion_33_nonpositive_recheck_timer` | Counts down the actor's wait and, when it ends, sends the actor to its authority state or back to the previous step |
| `func_00669530` | Moves to the next phase, starts a motion and heads for the current route goal |
| `tick_slow_turn_route_recheck_and_route` | Ticks the actor's animation while turning it toward its route goal at a slow rate, then routes it on when its wait ends |
| `func_00669960` | Makes the route node nearest the actor's target its goal and starts motion 0, or routes the actor on when it has no target |
| `tick_motion_59_until_positive_result` | When the actor's animation reaches its end, hands the actor on to its next action |
| `initialize_idle_clip` | Starts the actor's idle motion, then moves it to action 2, substate 6 once its flag is set |
| `tick_motion_33_until_countdown` | Ticks the actor's animation and counts down its wait, then moves the actor on |
| `apply_signal_dependent_small_health` | Waits while the enemy and its target are linked: link byte 4 or 7 ends it at the cost of 10 health (1 is always left); when the wait runs out the enemy ends it ... |
| `func_0066BF20` | Moves to the next phase, clears the actor's stop bit, starts a motion and saves its facing |
| `turn_to_saved_target_yaw_by_step_800` | Turns the actor toward the heading at 0x10 in steps of 0x800 and, when it is there, moves to the next phase |
| `tick_profile_third_rate_motion` | Steps the animation at a rate set by the actor's profile and, at its end, selects the next action |
| `func_0066C2C0` | Starts one of two turning motions by whether the target lies behind the actor |
| `start_spawn_row_approach` | Starts an actor's approach to its enemy set's place: arms a six second timer, raises its event flag if it is still down and sets the speeds that bring it to ... |
| `func_0066D3C0` | Starts a fall: moves to the next phase with a downward speed of 12, plays its motion from frame 50 and makes the contact effect |
| `hold_animation_and_accelerate_actor` | Moves the actor down with its animation held, 4.5 faster each frame up to 300; on the floor it moves to the next phase |
| `clear_falling_flag_and_tick_recovery` | Clears the falling flag and steps the animation; at its end enters the next state |
| `mark_roster_reaction_flag` | Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate |
| `func_0066D890` | Binds the actor's cached target and plays the motion its parameter names, then routes the actor on when the animation ends |
| `initialize_directional_reaction_21_or_22` | Binds the actor's cached target and plays motion 0x21 or 0x22 (0xB or 0xC in File 2) by byte 0xB1F, then routes the actor on |
| `force_recovery_flags_play_motion_25` | Sets the actor's recovery flags, plays motion 0x25 (0x3E in File 2), then enters action 4, substate 8 |
| `start_motion_4b_at_frame_forty_six` | Plays motion 0x4B (0x27 in File 2) from frame 46, then enters action 4, substate 9 |
| `play_motion_37_then_clear_pose_mode` | Plays motion 0x37 (0x15 in File 2) and clears the actor's owner mark, then returns it to action 1, substate 0 when the animation ends |
| `play_motion_52_clear_owner_binding` | Starts motion 0x52 (0x2E in File 2), clears the actor's owner mark, then returns it to action 1, substate 0 when the animation ends |
| `play_motion_38_in_pose_mode_zero` | Starts motion 0x38 (0x16 in File 2), clears the actor's owner mark, then returns it to action 1, substate 0 when the animation ends |
| `play_motion_3a_plus_variant` | Starts motion 0x3A (0x17 in File 2) plus byte 0xBB1, clears its owner mark, then returns it to action 1, substate 0 when the animation ends |
| `set_hidden_phase_two_and_tail_select_motion_32` | Hides the actor in phase 2 and starts motion 0x32 (0x12 in File 2) |
| `hold_motion_33_until_roster_trigger` | The same in motion 0x33 (File 2: 0x13), going to action 4, substate 0xC |
| `hold_motion_32_until_roster_trigger` | Holds the actor still in motion 0x32 (File 2: 0x12) until its enemy set is triggered (byte 0x2E), waits the set's delay in seconds (byte 0x41) and goes to ... |
| `hold_variant_motion_3a_or_3b` | Holds motion 0x3A or 0x3B (0x17 or 0x18 in File 2), by byte 0xBB1, until byte 0x2E of the actor's enemy set is set, waits the set's seconds, then enters action ... |
| `hold_motion_32` | The same in motion 0x32 (File 2: 0x12), going to action 1, substate 9; the trigger also passes event 0x32 on to the other players |
| `select_motion_33_then_directly_handoff` | Starts motion 0x33 (0x13 in File 2) and goes straight to action 1, substate 0x1E; its later phases wait for the enemy set's byte 0x2E, then for the set's ... |
| `publish_action_request` | Sets the actor's flags, publishes its action record and puts it in action 1, substate 0xB |
| `show_motion_eight` | Shows the actor, starts motion 8 and then holds it |
| `func_006732E0` | Waiting step of an enemy that drops in: hides it until byte 0x2E of its enemy set is set, waits the set's seconds, then shows it in action 2, substate 0xA |
| `func_00673800` | Waiting step of an enemy that stands in view: plays motion 0 until byte 0x2E of its enemy set is set, waits the set's seconds, then enters action 1, substate ... |
| `func_00673C30` | Runs the handler for the actor's current phase |
| `func_00673C50` | Moves to the next phase, sets a flag, starts a motion and clears a state byte |
| `finish_motion_57_into_58` | When the actor's animation ends, starts motion 0x58 (0x33 in File 2) and sets the actor's sideways speed |
| `finish_motion_59_into_next_phase` | Steps the animation and, when it ends, moves to the next phase and starts motion 0 |
| `advance_motion_and_hide_only` | Steps the animation and hides the actor when its countdown runs out |
| `advance_actor_animation_and_wait_counter` | Steps the animation and, when a countdown ends, enters the next state |
| `enter_actor_interaction_motion58` | Moves to the next phase, clears the actor's stop bit and starts motion 0x58 |
| `choose_actor_initial_substate_nineteen` | Picks substate 0x19 or 0x1A at random, puts the actor in action 1 and publishes the change |
| `randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate` | In action 1, substate 0xD, phase 0, gives an actor with a target a random wait from 0 to 7 |
| `func_00679460` | Picks a random value from a list and returns it reduced by 0x6E, or 0 |
| `test_hit_response_below_limit` | Tells whether an actor in action 3 is in substate 0 or 1 and the hit it has to answer (byte 0x140) is above that number |
| `test_actor_primary_four_substates_zero` | Tells whether the actor is in action 4, substate 0, 2, 0xA or 0xB |

### [zombie_3.c](zombie_3.c)

| Function | What it does |
|---|---|
| `save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180` |  |
| `route_actor_authority_to_alternate_control_bank_or_local_default_candidate` | Unless test_actor_room_owner_authority_when_session_submode_requires_it_candidate hands t to its kind's handler (D_006E5770), action 1 step 0 (0x18 for kind 6, ... |
| `route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260` | A thing that isn't ours to run waits (action 2 step 7 for kind 6, 1 step 0x19 for kind 9, else 1 step 0); ours runs its kind's handler from D_006E57A0 |
| `turn_actor_yaw_by_signed_error_with_bounded_step_candidate` | Turns t by turn when it is within step either way (1), else by step towards it (0) |
| `func_006651B0` | Tries func_00665240 until Zombie_RunScriptOp says it worked, counting the tries (unkD7B, kept in its enemy set too); unkC36 0x34 |
| `func_00678E60` | Starts motion (mode 1: configure_one_animation_track_from_category_motion_descriptor_candidate's way); the same motion just runs on |
| `clear_actor_c2b_and_publish_position_dependent_action_record_candidate` |  |
| `test_actor_nonpositive_health_and_roster_status_one_candidate` | Whether t is down (unk544) and its set's entry is 1 |
| `reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880` | t's colour back to opaque white |
| `save_actor_prior_state_then_route_initial_authority_bank_candidate` | route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 for another state: the old action is kept first; a thing that isn't ... |
| `test_actor_related_target_vertical_and_state_action_admission_candidate` | Whether t can go for its target: known for long enough (unkBF8 >= 4000), t not idle or in action 2, the target not more than 100 above it, not in a state that ... |
| `turn_actor_toward_world_position_with_bounded_step_candidate` | turn_actor_yaw_by_signed_error_with_bounded_step_candidate with the turn from t's heading to the direction of pos |
| `publish_actor_category_dependent_c36_event_selector_candidate` | Sets t's unkC36 for event n (0 ours only, by unkBA4; kind 6 has its own), unless unkB9C |
| `func_00679280` | func_00678E60 from frame start, with fewer special blends |
| `func_00679370` | func_00678E60 without blending |
| `enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate` | Action 3: step 6 (kind 6), 8 (9), else by its 0x140 (0: 2, 1: 3, 2: func_00679510), with unkBA3 |
| `route_actor_target_gate_to_controlled_reset_or_category_idle_candidate` | route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 when Enemy_TakeNoticedTarget says so for unkD55; else action 1 ... |
| `decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate` | Brings both pushes' v back toward 0 by 200: up (from below) when unkD45 is 1, else down |
| `test_actor_primary_three_substates_two_three_four_six_eight_candidate` | Whether t is in action 3 at step 2, 3, 4, 6 or 8 |
| `test_actor_state_outside_specific_primary_three_four_actions_candidate` | Whether t is neither in action 3 at step 2, 3, 4, 6 or 8 nor in action 4 at step 0, 2 or 7 to 11 |

### [zombie_4.c](zombie_4.c)

| Function | What it does |
|---|---|
| `FlagTest` | Returns bit n of a flag array |
| `tick_direct_target_chase_entry` | Ticks the actor's animation, turns it toward its target and routes it on when it faces the target close by or has lost its flag |
| `step_roster_approach` | Moves the actor along its offset while its motion plays and, at frame 18, starts the next motion at its saved position |
| `func_0066CC60` | Keeps the actor at a fixed offset, turned to its heading, from its enemy set's place and plays its entry animation, then starts its next motion |
| `choose_initial_motion` | Plays the motion func_00679430 picks until byte 0x2E of the actor's enemy set is set, waits the set's seconds, then routes the actor on |
| `rotate_local_forty_unit_x_offset` | Rotates a 40-unit sideways offset by the actor's interaction facing and makes it the actor's speed |
| `turn_to_interaction_yaw` | Turns the actor toward its interaction facing and, when it is there, puts it on its interaction point and moves to the next phase |
| `choose_actor_category_six_control` | Saves the actor's action and moves it to action 1, substate 0x18 or action 2, substate 7, by its event flag |

### [zombie_5.c](zombie_5.c)

| Function | What it does |
|---|---|
| `play_motion_33_for_ten_service_updates` | Plays motion 0x33 (0x13 in File 2) for ten updates, then routes the actor on |
| `tick_slow_turn_route` | Walks the actor toward its route goal until its wait ends, then routes it on; with flag 0x800 set it moves to the next phase |

### [zombie_6.c](zombie_6.c)

| Function | What it does |
|---|---|
| `func_0066F250` | Holds the animation still while the actor's timer runs, then moves to the next phase |

### [zombie_7.c](zombie_7.c)

| Function | What it does |
|---|---|
| `func_0066F290` | Lowers the actor's colour by 8 a frame while its animation stands still; at 0 hides it, clears its list of targets and moves to the next phase |

### [zombie_8.c](zombie_8.c)

| Function | What it does |
|---|---|
| `func_00679430` | One of D_0023AE38's ids that pass for t (choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate), less 100; 0 when none |

### [zombie_9.c](zombie_9.c)

| Function | What it does |
|---|---|
| `enter_actor_primary_four_response` | Puts the actor in action 4: the substate follows from its bytes 0x4 and 0xBA3 and whether it has health left |

### [zombie_10_f1.c](zombie_10_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `IdF32`, `choose_home_circle_state`.

### [zombie_11_f1.c](zombie_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00665240` | Kind 1: reads the next command of its program (0xD5C) and the command's one to four values |
| `tick_motion_b_until_timer_flag` | Action 1, step 2, sub-step 1: plays motion 0xB and goes back to idling when its wait, counted in loops of the motion, runs out or it is off the slope (unkD45 ... |
| `tick_motion_d_until_timer_flag` | Action 1, step 3, sub-step 1: plays motion 0xD and goes back to idling when its wait, counted in loops of the motion, runs out or it is off the slope (unkD45 ... |
| `func_00666850` | Action 1, step 7, sub-step 0: starts motion 0xC when it moves fast (unkC37), else 0xB |
| `tick_positive_turn_clip_apply_bounded` | Action 1, step 7, sub-step 1: turns towards its target as it goes, half as fast unless unkC37 is set, until its wait runs out or unkD45 is no longer 1; then it ... |
| `func_006669C0` | Action 1, step 8, sub-step 0: starts motion 0xE when it moves fast (unkC37), else 0xD |
| `tick_negative_turn_clip_apply_bounded` | Action 1, step 8, sub-step 1: turns towards its target as it goes, half as fast unless unkC37 is set, until its wait runs out or unkD45 is no longer -1; then ... |
| `tick_patrol_entry_then_motion_result` | Action 1, step 0xA, sub-step 1: turns to the next point of its route while its first motion plays, then starts the one picked for it (0xD62); on a slope ... |
| `func_00667370` | Action 1, step 0xD, sub-step 0: starts the chase: for its target, or for a route point when a wall blocks the way |
| `decelerate_motion_and_admit_action` | Action 1, step 0xD, sub-step 4: chases, slowing to normal speed, and attacks its target when it can; picks what to do next when its wait runs out or it comes ... |
| `advance_region_sequence_motion_69` | Action 1, step 0x16, sub-step 2: when its motion ends, starts motion 0xA |
| `count_region_sequence_motion_cycles` | Action 1, step 0x16, sub-step 3: plays its motion as many times as it has to, then starts motion 0x36 |
| `func_00669840` | Action 1, step 0x1C, sub-step 0: starts motion 0x33 |
| `tick_motion_57_then_select_motion_58` | Action 1, step 0x1D, sub-step 2: steps to its route point and starts motion 0x58 when motion 0x57 ends; picks what to do next when its target is gone or loses ... |
| `func_0066A6F0` | Action 1, step 0x24, sub-step 0: starts motion 0x33 |
| `interpolate_saved_xyz_and_yaw` | Action 1, step 0x25: slides to a saved place over 20 frames (position and heading in equal parts), in motion 5, or 8 when it is far, then goes back to the ... |
| `dispatch_paired_action_secondary_state` | Action 2, the grab: runs the function of its current step, which needs a target except for step 11 |
| `dispatch_first_paired_motion_bank` | Action 2, step 0: holds its target: runs the function of its current sub-step, or picks another action when the target leaves motion 0xB0, being held, during ... |
| `advance_first_paired_transition_clip` | Action 2, step 0, sub-step 4: when its motion ends, starts motion 0x5F, four times over |
| `finish_first_paired_clip` | Action 2, step 0, sub-step 6: plays its motion to the end; at its mark (0x10) it loses 500 health, but keeps at least 1, and shows contact effect 0 |
| `maintain_first_paired_exit_offset` | Action 2, step 0, sub-step 7: stays at a fixed place (D_006E5480) beside its target and, when its motion ends, goes on to sub-step 6 with motion 0x52 |
| `dispatch_second_paired_motion_bank` | Action 2, step 1: holds its target the other way: runs the function of its current sub-step, or picks another action when the target leaves motion 0xB0, being ... |
| `initialize_second_paired_bank_wait_timer` | Action 2, step 1, sub-step 0: sets a wait of one second |
| `advance_second_paired_transition_clip` | Action 2, step 1, sub-step 4: when its motion ends, starts motion 0x5F, four times over |
| `finish_second_paired_clip` | Action 2, step 1, sub-step 6: plays its motion to the end; at its mark (0x10) it loses 500 health, but keeps at least 1, and shows contact effect 0 |
| `maintain_second_paired_exit_offset` | Action 2, step 1, sub-step 7: stays at a fixed place (D_006E54E0) beside its target and, when its motion ends, goes on to sub-step 6 with motion 0x52 |
| `dispatch_third_paired_bank` | Action 2, step 2: runs the function of its current sub-step, or starts action 1, step 0x1C when the target leaves motion 0xB0, being held, during sub-steps 2 ... |
| `initialize_third_paired_bank_wait_timer` | Action 2, step 2, sub-step 0: sets a wait of one second |
| `advance_third_paired_clip` | Action 2, step 2, sub-step 2: when its motion ends, starts motion 0x63, four times over |
| `clear_control_bit20_and_tick` | Action 2, step 2, sub-steps 4 and 5: clears flag 0x20 and, when its motion ends, starts action 1, step 0x24 |
| `func_0066C070` | Action 2, step 4, sub-step 0: starts motion 0x3D, ready to grab whoever it touches |
| `tick_profile_reaction_then_route` | Action 2, step 4, sub-step 1: grabs whoever it touches (step 0, or 1 by byte 0xB1F) with sound 0xE, or picks another action when its motion ends |
| `tick_motion_47_then_authority_route` | Action 2, step 5, sub-step 1: grabs whoever it touches (step 2) with sound 0xE, or picks what to do next when its motion ends |
| `tick_half_turn_entry_then_reverse_yaw` | Action 2, step 6, sub-step 1: when its motion ends, turns it half round and starts motion 0x72 |
| `tick_motion_72_until_frame_twelve` | Action 2, step 6, sub-step 2: from frame 12 of motion 0x72, starts motion 0x3D |
| `finish_half_turn_reaction` | Action 2, step 6, sub-step 4: grabs whoever it touches (step 0, or 1 by byte 0xB1F) with sound 0xE, or picks another action when its motion ends |
| `dispatch_roster_paired_bank` | Action 2, step 8: runs the function of its current sub-step, or starts step 7 when the target leaves motion 0xB0, being held, during sub-steps 2 to 4 |
| `initialize_roster_paired_wait_timer` | Action 2, step 8, sub-step 0: sets a wait of one second |
| `finish_roster_paired_transition` | Action 2, step 8, sub-step 4: when its motion ends, sets its target's answer byte (0xB1E) to 2 and hides (action 5, step 0x11), telling the others |
| `finish_motion_71_reverse_yaw` | Action 2, step 9, sub-step 1: when motion 0x71 ends, turns it half round and starts motion 0x72 |
| `tick_motion_72_to_frame_twelve` | Action 2, step 9, sub-step 2: from frame 12 of motion 0x72, starts motion 0x6D |
| `tick_motion_6d_and_turn_to_saved_yaw` | Action 2, step 9, sub-step 3: turns to the heading it noted (0x10) |
| `finish_motion_71_reverse_yaw_and_select` | Action 2, step 0xC, sub-step 1: when motion 0x71 ends, turns it half round and starts motion 0x72 |
| `tick_motion_72` | Action 2, step 0xC, sub-step 2: from frame 12 of motion 0x72, starts motion 0x73 |
| `tick_motion_73_at_one_and_half_and_turn` | Action 2, step 0xC, sub-step 3: turns to the heading it noted (0x10) while its motion plays at 1.5 times its speed |
| `force_control_override_play_motion_1b` | Action 3, step 5: plays motion 0x1B, then picks what to do next |
| `play_motion_36_with_initial_held_tick` | Action 4, step 3: gets up in motion 0x36, without blending, and idles (action 1, step 0); on a slope the pushes on it fade from frame 50 |
| `lookup_room_relocation` | Action 4, steps 0xA and 0xB, sub-step 3: hidden until D_00386310 has no entry for its set; then, if the room has a respawn point for it (number 0xBB5), it goes ... |
| `play_motion_36_with_zero_start_blend` | Action 4, step 0xC: gets up in motion 0x36, blending into it, and idles (action 1, step 0); on a slope the pushes on it fade from frame 50 |
| `wait_hidden_for_trigger` | Action 5, step 0x1A: hidden until its enemy set may start (byte 0x2E); then it lies in motion 0x61, from a random frame, for that set's seconds (byte 0x41) and ... |
| `func_006741A0` | Action 7, step 0, sub-step 3: after a wait, goes through the door (switch 0xAD0) into the next room; a switch of kind 0 makes it pick what to do next instead, ... |
| `expire_interaction_flag_delay` | Action 7, step 0, sub-step 5: after a wait, starts motion 8 and sets the door (switch 0xAD0) going |
| `probe_forward_class_one` | Action 7, step 1, sub-step 2: looks 60 ahead for a zone of kind 1: for one of type 7 it starts motion 0xC, 0xE or 8, by the slope (unkD45), for two seconds; ... |
| `func_00674E50` | Action 7, step 3, sub-step 0: starts motion 0 |
| `probe_forward_proxy_guard` | Action 7, step 3, sub-step 1: looks 60 ahead for a zone of kind 4: one of type 1 to 7 makes it start step 0; with none it picks what to do next |
| `advance_actor_animation` | Action 7, steps 4 and 6, sub-step 7: waits for the switch of its enemy set (byte 0x24): in state 1 or 6 it shows its shadow and goes back to sub-step 1 with ... |
| `choose_actor_initial_substate` | Kind 5, picking how to idle: step 1 when it is in its zone (0xD60), else step 0xA |
| `select_actor_substate` | Picks the step of action 1 for going to its target: 7 or 8 on a slope (unkD45), else 4 |
| `func_00679490` | Action 3, step 0: picks one of the motions for a hit at random, from one of two lists by where the hit landed (0xB1F) |
| `func_00679510` | Picks one of the motions for a hit that knocks it down, at random from one of two lists by where the hit landed (0xB1F): action 3 step 4, or action 1 step 0 ... |

### [zombie_11_f2.c](zombie_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `IdS32` |  |
| `func_005E6180` | Plays motion 3, turns the actor half a turn and plays motion 4, then moves it to action 1, substate 2 |
| `func_005E6280` | Plays motion 7 with bit 0 of the byte at 0x115 cleared, then sets it again and moves the actor to action 1, substate 2 |
| `func_005E6790` | Shows the actor and binds its cached target, plays one of two motions, then routes the actor by its health when the animation ends |
| `func_005E6C50` | Runs the handler for the actor's current phase, then sets its flags (unk54A to 0xF, 0x200 in unkC94) and its byte 0x32 to 0xFF |
| `func_005E7820` | Turns the actor to its door heading (next phase when done) and moves it toward the door's standing place |
| `func_005E7C40` | Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and starts motion 0 |
| `func_005E7CA0` | Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0) |
| `func_005E7DB0` | Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3 |
| `func_005E7E20` | Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and starts motion 0 |
| `func_005E7E80` | Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0) |
| `func_005E8BC0` | Shows the actor, starts motion 1 and a 40-frame wait and sends its route from the nearest node, then moves it on when the wait ends |
| `func_005E8CB0` | Shows the actor, plays motion 0xD and sends its route from the nearest node, then moves it on when the motion ends |
| `func_005E8E70` | Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player |
| `func_005E90D0` | Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in action 10, 1 otherwise) |
| `func_005E96C0` | Applies t's two pushes; they last only one frame unless 0xD3D is set |
| `func_00667370` | Starts the actor's approach: heads for the target, or for a route point when something blocks the line to it, and plays motion 2 for a turn of a quarter or ... |
| `func_006776A0` | When the actor's animation reaches its end, hands the actor on to its next action |
| `func_00679DC0` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `func_0067A200` | When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4 |
| `func_0067A7B0` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `func_0067A8F0` | When the animation reaches its end, moves to the next phase and starts motion 0x25 with a count of 4 |
| `func_0067AE40` | When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41 |
| `func_0067B680` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `func_0067BD00` | Starts one of two turning motions by whether the target lies behind the actor |
| `func_0067BDA0` | When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41 |
| `func_0067C150` | When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state |
| `func_0067C260` | When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41 |
| `f2_func_0067C2D0` | Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1B |
| `func_0067CD10` | Starts motion 0x3F, then routes the actor to its authority handler when the animation ends |
| `func_0067E520` | Runs the actor's handler for its current substate and marks it with flag 0x100 |
| `func_0067FEA0` | Hides the actor: its flags at 0x546 become 0x1F, its bytes 0x32 and 0xBBD 0xFF and 1, and bits 0, 3 and 9 of 0xCB0 are set |
| `wait_hidden_for_trigger` | Hidden wait: after the row's seconds it shows the actor on motion 0x2F at a random frame (0 to 69); when its timer ends it enters state 1/0xC |
| `func_00682350` | Shows the actor in motion 0x13 until its enemy set is triggered, then counts down the set's wait and moves it to action 1, substate 0x22 |
| `func_006824A0` | Shows the actor in motion 0x12 until its enemy set is triggered, then counts down the set's wait and moves it to action 1, substate 0x23 |
| `func_006829C0` | Plays motion 0 and switches func_00688440's per-frame work on and off with pad button 0x100; switching it off runs func_00688410 and starts motion 2, then 0 |
| `func_00682B30` | Turns the actor to the heading at 0xAC8 (next phase when done) and moves it toward the point at 0xD60 |
| `func_00682EE0` | Sets the actor's control value to 14, moves to the next phase and starts motion 0 |
| `func_00682F30` | Ticks the actor's animation and moves it to its next step by the state of its door (0xAD0) |
| `func_00683030` | Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3 |
| `func_006830A0` | Moves to the next phase and starts motion 0x32 |
| `func_00683CE0` | Moves to the next phase and starts motion 0 |
| `func_00683D20` | Moves the enemy to its next step by the state of the door its enemy set names (D_0071A054) |
| `func_00683DB0` | Moves to the next phase, sets a 30-frame countdown, selects the scene matrix program and starts motion 0 |
| `func_00683E10` | Steps the animation and, when a countdown runs out, jumps to phase 11 |
| `func_00683E60` | Moves to the next phase and starts motion 0x32 |
| `func_006844B0` | Steps the animation and, when a countdown ends, enters state 1 |
| `func_00684DD0` | Puts the actor in action 1, step 0x17 |
| `func_00685220` | Saves the actor's previous state and enters state 1 with parameter 4 |
| `func_00679510` | Picks the actor's next substate at random from one of two lists and plays a sound |
| `func_00687720` | Returns 1 when the actor has a target no more than a hundred units above it, without any of the flags 0x8DC8 and with a score (0xC00) of at least 4000, and is ... |
| `test_actor_primary_three_substates_two_three_four_six_eight_candidate` | Whether the actor is in action 3 at step 2, 3, 4, 5, 7 or 9 (File 2 numbers its steps one higher from step 5 on) |
| `f2_func_00688010` | Tells whether the actor is out of health and its enemy set's byte 0x44 is 1 |
| `reset_actor_four_target_selection_bytes_to_ff_candidate_00688060` | Sets the actor's four bytes at 0xCE4 to 0xFF |
| `test_actor_state_outside_specific_primary_three_four_actions_candidate` | Whether the actor is neither in one of those action 3 steps nor in action 4 at step 0, 2 or 7 to 11 |
| `func_006883F0` | Puts the actor in action 1, step 0x25 |

### [zombie_12_f1.c](zombie_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_route_walk_goal_turn_timer` | Turns the actor toward its route goal while it walks; routes it on when its wait ends and may start another motion |
| `tick_patrol_loop_with_every_pass_timeout` | Turns the actor toward its route goal while it walks and routes it on when its wait ends or it comes to a slope |
| `tick_patrol_recheck_clip_and_return` | Turns the actor toward its route goal while the patrol animation plays, then routes it on when it ends |
| `finish_destination_motion` | When the actor's animation reaches its end, hands the actor on to its next action |
| `func_00667B90` | Checks whether the path to the actor's goal is blocked, picks its next point and starts one of two walking motions |
| `func_00667D90` | Checks whether the path to the actor's goal is blocked, picks its next point and starts one of two other walking motions |
| `tick_motion_58_probe_state_and_move_five_units_toward_goal` | Plays motion 0x58 and, unless it ends its second state with a target the actor can act on, probes ahead: without a hit it starts motion 0x59, with one it walks ... |
| `finish_probe_interaction_motion` | When the actor's animation reaches its end, hands the actor on to its next action |
| `tick_direct_home_destination` | Sets the actor's home as its goal, steps the animation and turns toward it, ending when the actor is there |
| `complete_region_motion_36` | When motion 0x36's animation reaches its end, hands the actor on to its next action |
| `hold_motion_33` | Plays motion 0x33 and waits for the target to be near, then counts down a wait and moves the actor to action 4 |
| `hold_motion_32_until_scaled_target` | Plays motion 0x32 and waits for the target to be near, then counts down a wait and moves the actor to action 4 |
| `initialize_first_paired_bank_wait_timer` | Moves to the next sub-step and sets a one-second wait scaled by the frame rate |
| `tick_reaction_until_default_related` | Ticks the actor's reaction and moves it to action 1, substate 6 when it ends, or takes a candidate target |
| `finish_motion_6d_set_stop_bit` | When the animation reaches its end, sets bit 0 of the actor's part byte 33 and picks its next action for the session mode |
| `tick_motion_73_at_one_and_half` | When the animation (run at 1.5 speed) reaches its end, sets bit 0 of the actor's part byte 33 and restores its start state |
| `finish_motion_73_at_one` | When the animation (run at 1.5 speed) reaches its end, sets bit 0 of the actor's part byte 33 and picks its next action for the session mode |
| `start_recovery_motion_29` | Starts motion 0x29, then sends the actor to action 4 by its health when the animation ends |
| `play_directional_reaction` | Plays motion 0x21 or 0x22 by the byte at 0xB1F, then motion 0x29, and sends the actor to action 4 by its health |
| `func_0066F650` | Calls route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 with its arguments |
| `func_00673970` | Plays motion 0x33, waits for the actor's record to be active and then for its timer, then moves the actor to action 1, substate 0x22 |
| `func_00673AC0` | Plays motion 0x32, waits for the actor's record to be active and then for its timer, then moves the actor to action 1, substate 0x23 |
| `tick_motion_zero_and_reenter_bound_wait` | Ticks the actor's animation and, by the state of its interaction slot, starts a waiting or a result motion |
| `route_actor_interaction_status` | Moves the actor to a waiting or result step by the state of its interaction slot |
| `advance_actor_wait` | Steps the animation and counts a wait down; when it ends, moves to step 1 and starts motion 8 |
| `advance_actor_completion_to_next_phase` | When the animation reaches its end, moves the actor to the next phase and starts motion 0 |
| `advance_actor_four_motion_completions` | Plays motion 0xA four times with the actor shown, then puts it in action 4, substate 0xC |
| `choose_actor_probe` | Sends the actor to action 1, substate 0x12 when a probe ahead of it hits something, otherwise picks a random mode by its slope |
| `set_actor_primary_one_substate_seventeen` | Puts the actor in action 1, substate 0x17 |
| `choose_actor_random_incline_initial` | Picks the actor's first mode at random (or by its slope), puts it in action 1 and publishes the change |
| `choose_actor_probe_or_random_incline` | Sends the actor to action 1, substate 0x12 when a probe ahead of it hits something, otherwise picks a random mode by its slope |
| `enter_actor_primary_one_substate_four` | Puts the actor in action 1, substate 4 |
| `test_target_inside_zone_rect` | Tells whether the thing stands inside the rectangle the actor selected from the room's rectangle lists; an actor with none selected accepts everything |
| `advance_actor_route_and_publish_randomized_interaction_transition_candidate` | Advances the actor's record route (marking its roster flag for type 1), samples the first route point for the node, publishes a random (0 to 7) interaction ... |

### [zombie_13_f2.c](zombie_13_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00675CC0` | First step of a chase: sets the motion speed from D_249280 and picks the motion from D_006E5230 |
| `func_00675DF0` | Chase step: plays its motion at the chase speed, keeps its goal and turns toward it |
| `func_00675F30` | Chase step after func_00675DF0: the same, but when flag 0x800 is gone it goes to state 1 step 5, or step 0 when the stored motion is 2, and it also picks the ... |
| `func_00676430` | First step of a walk: picks its motion from D_007268C0 by the timer at 0xC and byte 0xBC5, or keeps the stored one after state 1 step 0xA. Motion 2 starts at ... |
| `func_00676C90` | Action handler: turns the actor toward the heading at 0x10, three times as fast and with a faster animation once the mark at 0xC55 is set; when the turn is ... |
| `func_00676D50` | Chase step: plays its motion at the chase speed and counts the timer at each end of it, starting the stored motion after motion 3 |
| `func_00676F20` | Action handler: slows the animation by D_249310 a frame down to 1.0; hands over to the category control handler when the animation has ended often enough ... |
| `f2_func_00677320` | Walks the enemy toward its goal at 0xC60: goes to action 1 step 0x12 when the door ahead (probed 100 units out at height 110) is in lock state 1, and picks the ... |
| `func_006775C0` | Step at a door: while the door ahead (probed 150 units out at height 110) is in lock state 1 it keeps the enemy within 40 of the point at 0xC60 and lets ... |
| `func_00677710` | First step of a straight chase: like func_00675CC0 at speed 1.5, except that after state 1 step 0x13 it goes on with step 2 and takes the target's own position ... |
| `func_00679B60` | Step of an enemy shaken off: from the frame at 0x10 on it loses 500 health once (down to 1 at the least) with a visual effect |
| `func_00679E00` | The same grab step as func_00679520 with its own place beside the target |
| `func_00679F20` | The same step as func_00679640, after func_00679E00 |
| `f2_func_0067A010` | Grab step: keeps the enemy at its place beside the target and follows the target's answer (byte 0xB36): 5 enters state 3 step 5, 3 starts motion 0x28 turned ... |
| `func_0067A270` | The same holding step as func_00679990, for the grab that func_00679E00 starts |
| `func_0067A440` | The same step as func_00679B60, for the grab that func_00679E00 starts |
| `func_0067A7E0` | Grab step: waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x24 beside the target and answers it with 0x62 |
| `func_0067AF20` | Attack step: answer 1 (byte 0xB36) that func_0057E600 accepts starts the grab, with a sound and state 2 step 0 or 1 by the side the target is on (0xB37) |
| `func_0067B030` | The same attack step at the speed from D_006F4DC8, without the turn; it picks the next action when the motion ends |
| `func_0067B6B0` | Waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x3B at an offset from the place of its enemy set and answers the target with 0x62 |
| `func_0067BBD0` | Moves the enemy by a fixed offset turned to its heading while its motion plays; when the motion ends, raises flag 1 of its set and enters state 4 step 8 |
| `func_0067C5D0` | Action handler of a fall: clears flag 8 of the enemy's set |
| `func_0067C710` | The same steps as func_0067C5D0, with motion 0x11 from its first frame |
| `func_0067DBA0` | Action handler: steps 0 and 1 start motion 0x12 or 0x13 and go to step 5; step 5 shrinks the actor's height scale and, once it reaches the limit, hides the ... |
| `func_0067FEE0` | Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets a timer of as many seconds as the set's ... |
| `func_00680080` | Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets a timer of as many seconds as the set's ... |
| `func_00683550` | Step of an enemy that looks for a door: probes a 50 unit sphere 70 units ahead |
| `func_00683670` | Step of leaving through a door: waits out the timer, then looks up the other side of the door at 0xAD0 and goes there through func_00687650 |
| `func_00684150` | Entrance step: sets the timer from D_00726CF0 by the halfword at 0x3E of its set, starts motion 0x1B from frame 22, attaches contact descriptor 0x93 and picks ... |
| `func_00684390` | Entrance step of an enemy coming out of a door: shows it with the attached effect (and the growing model when its set has flag 8), puts it at the place and ... |
| `func_00684680` | Entrance action handler: step 0 shows the enemy with the attached effect and motion 3, sets its set's halfword at 0x3E to the set's byte 0x41 modulo 8 and ... |
| `func_006847D0` | Entrance action handler: step 0 shows the enemy with the attached effect and starts motion 0x14; motions 3 and 0x37 follow, and after them it goes to state 4 ... |
| `func_00684B40` | Entrance action handler: step 0 shows the enemy with the attached effect and motion 6; step 1 goes to state 4 step 0xC after four passes of the motion |
| `func_00684D10` | Action handler: probes the point (0, 110, 120) from the actor's heading; when it hits something the actor enters action 1 step 0x12, otherwise step 0 or 10 at ... |
| `func_00684F40` | Action handler: probes the point (0, 110, 120) from the actor's heading; when it hits something the actor enters action 1 step 0x12, otherwise step 0 or 10 at ... |
| `func_00685070` | Picks the next idle step: state 1 step 0x12 when the door ahead (probed 120 units out at height 110) is in lock state 1; otherwise step 0 or 1 at random, or 0 ... |
| `func_006854E0` | Picks the next action when there is a target: state 2 step 0xC if func_00687720 allows it and the enemy notices the target within 150; otherwise state 1 step 4 ... |
| `func_00685810` | Picks the next action toward the target |
| `func_00686D10` | Action handler: picks a random id from one of two lists (by the byte at 0xB37), turns it into a variant (0x12D, 0x12E, 0x136, 0x137: 0 to 3) and starts step 0 ... |

### [zombie_14_f1.c](zombie_14_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_chase_entry` | Chases the target while the entry animation plays; leaves the chase when the target is near and ahead, flag 0x800 is clear or the actor comes to a slope, else ... |
| `tick_chase_loop_timeout` | Chase tick that loops its motion: steers to the goal; near the goal and facing it, or on a state change, hands over to the category handler; otherwise picks ... |
| `approach_program_destination` | Ticks the animation, then (unless the vertical/state admission and the height transition apply) turns toward the stored destination; within 50 units it routes ... |
| `func_006680F0` | Like approach_program_destination, but probes ahead of the actor first and enters state 1 step 0x12 when the probe reports a hit |
| `func_00668D70` | The same walk as approach_program_destination, run while the animation is not in its second state or the admission tests fail |
| `align_to_region_heading` | Turns toward the region's heading, starting motion 0x69 when the turn completes, and moves five units toward the stored destination until it is within five ... |
| `tick_paired_probe_until_state_differs` | While the paired actor (0x24) has bit 29 set, probes ahead and walks toward the goal while the probe state is 2; otherwise starts motion 0x59 |
| `wait_partner_b0` | Waits for the partner to reach state 0xB0, then starts motion 0x3E at a spot beside it; times out after the actor's wait |
| `align_first_paired_bank_over_five_calls` | Moves the actor a fifth of its offset each call for five calls while its first motion plays, then starts the next motion |
| `maintain_first_paired_close_offset` | Keeps the actor beside its partner at a close offset and plays the motions that go with the link state |
| `maintain_first_paired_far_offset` | Keeps the actor beside its partner at a far offset and plays the motions that go with the link state |
| `wait_partner_b0_then_prepare_motion_42` | Waits for the partner to reach state 0xB0, then starts motion 0x42 at a spot beside it; times out after the actor's wait |
| `align_second_paired_bank_then_motion_65` | Moves the actor a fifth of its offset each call for five calls while its second motion plays, then starts motion 0x65 |
| `maintain_second_paired_close_offset` | Keeps the actor beside its partner at a second close offset and plays the motions that go with the link state |
| `maintain_second_paired_far_offset` | Keeps the actor beside its partner at a second far offset and plays the motions that go with the link state |
| `emit_type_one_visual_effect` | Emits a type 1 visual effect at the translation of model node 0x15 (0xE when bit 0 of 0xB9B is set), moved ten units forward along the actor's heading and ... |
| `wait_partner_b0_then_snap_rotated_offset` | Waits for the partner to reach state 0xB0, then starts motion 0x48 and snaps the actor to a spot beside it; times out after the actor's wait |
| `func_0066CB30` | Waits for the partner to reach state 0xB0, then starts motion 0x6F at a spot beside it; times out to action 2, substate 7 |
| `step_back_four_units_then_finish` | Moves the actor four units back along its facing while its animation plays and finishes the step when it ends |
| `tick_recover_to_state_4_3` |  |
| `func_00673CA0` | Turns toward the stored yaw and moves five units toward the stored point until it is within five units, then ticks the animation |
| `tick_interaction_pose_hold` | Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends |
| `play_motion_chain_36_8_68` | Shows the actor, plays motions 0x36, 8 and 0x68 in turn and moves it to action 4, sub-action 0xC |
| `advance_actor_timed_motion8_then68_sequence_with_room_specific_skip_candidate` | Shows the actor in motion 8 for 180 frames' time and then puts it back in its start state; when the first three scenario halfwords are all 1 it plays motions 8 ... |
| `func_00677880` | Picks the next action 1 sub-action of an actor on a marked route: 0x15 to head for its route point or 0x16 within 50 units of it; off the route, by the ... |
| `choose_category_four_state` | Category 4: moves to action 2, sub-action 0xC when the actor can act on its target and notices it within 150 units, otherwise picks an action 1 sub-action from ... |
| `choose_category_five_state` | Category 5: picks an action 1 sub-action from the target's metric and distance, unless the tests for acting on the target take over |
| `choose_state_by_target_distance` | Picks an action 1 sub-action: 0x19 when the target's metric is below 0xFA0, otherwise 0x1B or 0x1C by whether the target is more than 150 units away, unless ... |
| `write_actor_roster_status_selected_scenario_flag_candidate` | Looks up the roster record's scenario flag id (table D_006E57E0 by its sub-index and the D_006E57D0 slot) and sets it through EvFlag_PutAsOurs with on |
| `Zombie_ChooseHomeAction` | Chooses lunge, return-to-home, or distance-based pursuit after a reset |

### [zombie_14_f2.c](zombie_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00667F80` |  |
| `func_00679C40` | Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E |
| `func_0067A520` | Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E |
| `func_0067AEB0` | Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1C |
| `func_0067BE10` | Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1A |
| `func_0067BE80` | Steps the animation and turns the actor toward its saved facing, moving on when the turn is done |
| `func_0067BEE0` | When the animation reaches its end, sets the actor's stop bit and picks its next action for the session mode |
| `func_0067C340` | Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done |
| `func_0067C3A0` | When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and picks its next action for the session mode |
| `f2_func_0067D8B0` | Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends |
| `lookup_room_relocation` | Flags the actor as relocating and hides it; when its roster row has no owner (0xFF) it looks up the room relocation record, restores position, heading and ... |
| `func_0067E430` | Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends |
| `tick_interaction_pose_hold` | Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends |

### [zombie_15_f1.c](zombie_15_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `step_actor_five_units_toward_horizontal` | Moves the actor five units toward a goal on the ground plane, unless it is already within the threshold |
| `tick_profile_rate_target_chase_and_select_direction_or_timeout_state` | Chases the goal while turning toward it, then picks the action 1 sub-action that follows from the 0x800 flag and the actor's direction (0xD45), or hands the ... |
| `func_0066EE30` | Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner allows and the slot is free, refills hp, shows it ... |
| `func_0066EFE0` | Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x33, counts 20 frames, then lowers the colour bytes by 8 per frame until zero and hides the actor |
| `func_0066F7D0` | Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set, waits the row's seconds, then saves the state ... |
| `func_006705B0` | Hidden-actor wait (act[2] 0 to 4): waits for its record row and the row's seconds, then plays motions 0x56 and 0x24 with the hidden flag cleared and enters ... |
| `hide_motion_one_until_triggered_delay` | Like the motion 0 version but starting with motion 1; it ends by routing the actor to its category's control handler |
| `hide_until_roster_trigger_delay` | Hides the actor until its record row is set and the row's seconds pass, then plays motion 0xA for four cycles and enters state 4/0xC |
| `force_hidden_actor_until_triggered_delay` | Keeps the actor hidden until its record row is set and the row's seconds pass, then shows it and routes to the initial authority bank |
| `hide_for_triggered_delay_then_motion_36` | Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x36 and motion 0x68 and enters state 4/0xC |
| `hide_motion_zero_until_trigger_delay` | Hidden-actor wait with motion 0 (act[2] 0 to 3): hides the actor until its record row is set, waits the row's seconds, shows it playing motion 8 for byte ... |
| `func_00673430` | Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds, then enters state 2/0xB |

### [zombie_16_f2.c](zombie_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlagIsSet` |  |
| `func_0067CB60` | Action handler for a hit reaction: step 0 starts motion 0x2C (when the timer at 0xE is set) or 0x21; step 1 runs the animation and, when it ends, enters action ... |
| `func_0067F170` | Action handler: step 0 starts motion 0x18, step 1 waits for the flag of the actor's enemy set and takes its delay from the set, step 2 counts the delay down, ... |
| `func_0067F330` | Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the flag of the actor's enemy set, then shows the ... |
| `func_0067F4E0` | Action handler: step 0 starts motion 0x42 and puts the actor at z 9410; step 1 waits for the flag of the actor's enemy set and takes its delay from the set; ... |
| `func_0067FCB0` | Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the flag of the actor's enemy set, then shows the actor, starts the attached ... |
| `f2_func_00680AB0` | Action handler: like func_0067FCB0 with the hiding step starting motion 0 and the effect started at the end of the delay; step 3 saves the actor's prior state ... |
| `func_006812C0` | Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set and publishes the action record; step 1 ... |
| `func_00673030` | Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set and publishes the action record; step 1 ... |
| `func_00673560` | Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion 0x33 at a random frame; step 1 waits for ... |
| `func_00684960` | Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips ahead to step 2 (in room 1, variant 1 ... |
| `func_00686FB0` | Sets the actor's action 3: step 7 for kind 6 (rank 2), step 9 for kind 9 (rank 1), otherwise a step by the byte at 0x140 (rank 1 or 2); the rank is stored at ... |

Drafts that do not match the game yet: `func_00683140`.

### [zombie_17_f1.c](zombie_17_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00666C40` | Picks the actor's next motion from a table and starts it |
| `func_00668200` | Probes ahead of the actor; on a hit it records the target point and turns toward it, otherwise it routes to the category's default state |
| `func_00668BE0` | Takes the next point of the actor's route table as its goal, checks the path and starts the walking motion |
| `func_00674260` | Wait tick of a scene-interaction actor: runs its animation and, by the scene slot's interaction status, starts the matching reaction sequence (act[2] 3 or 5) |
| `func_006759F0` | Shows the actor at its saved position and starts the walking motion for its slope |
| `func_006761F0` | Hides the actor, resets its roster slot and target bytes, and after 10 frames puts it in action 7, substate 6 |

### [zombie_18_f2.c](zombie_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005E9C10` |  |
| `func_00676100` | Slows the actor's motion by D_249310 a frame down to normal speed; when the timer at 0xE has counted enough passes of it, saves the state and starts the next ... |
| `func_00676230` | Counts two timers down |
| `func_0067B5E0` | The same as func_006CB3E0 for another enemy kind, which enters state 2 step 7 instead of running the handler |
| `func_0067BB30` | Plays the motion out, then answers the target with 2 (byte 0xB36), enters state 5 step 0x11, sets byte 0xC48 to match and sends the action record |
| `func_00683340` | Plays the motion and picks the next step by the state of the door at 0xAD0: 3 for states 1 and 6, 6 for states 2 to 4 |
| `func_00683480` | Moves the enemy to its next step, starts motion 0 and sets unkC37 |
| `func_00687650` | Takes the first route point of a node for the actor, advances its set's route, stores the arrival with a random one of eight offsets and enters state 7 step 2 |
| `func_00688410` |  |

### [zombie_19_f1.c](zombie_19_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_positive_destination_turn` | Steps the animation and turns the actor toward its destination in the positive direction until it faces it |
| `tick_negative_destination_turn` | Steps the animation and turns the actor toward its destination in the negative direction until it faces it |
| `func_00667F80` |  |
| `func_0066E160` | Actor tick (act[2] = 0 to 6): starts the motion, counts its timers down (re-entering state 4 once the room owner allows it) and, at step 3, refills hp and ... |
| `func_00675020` | Start of a scene-interaction actor: places it at its saved position (plus a random sideways offset), then picks its action step (act[2]) from the pending ... |
| `func_00675D40` | Start of a linked scene-interaction actor: like func_00675020 but first resolves the linked endpoint (bank and id) and, for bank 0, triggers a zone 60 units ... |

### [zombie_20_f2.c](zombie_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005E7B10` | Sets the actor's flags and a 90-frame wait, starts its motion and picks its scene program |
| `func_005E7B80` | Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads nowhere, its usual choice for bank 0, ... |
| `func_005E7D40` | Sets the actor's flags and a 30-frame wait, starts its scene program and motion |
| `func_005E7F20` | Starts motion 5 and moves the enemy toward the point at 0xABC by the offset D_0071CD50, unless it is within 5 units of it |
| `func_00677100` | Ticks the actor's animation and, unless f2_func_00687AD0 takes over, turns it toward the point at 0xC60 and routes it to its handler once it is within 50 units ... |
| `func_00682E20` | Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads nowhere, its usual choice for bank 0, ... |
| `func_00684DF0` | Picks a random variant, puts the actor in action 1 with its saved substate and publishes the change |
| `func_00679430` | Picks a random id from a fixed list for the actor; a pick is returned 100 lower, 0 means none |

### [zombie_21_f1.c](zombie_21_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00673030` | Action handler: step 0 hides the actor and, once its row flag is set, takes the delay from the row and publishes the action record; step 1 counts the delay ... |
| `EvFlagIsSet` |  |
| `func_00673560` | Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion 0x58 at a random frame; step 1 waits for ... |

### [zombie_22_f2.c](zombie_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00676530` | Step of a walk: steers the actor toward its route goal (0xC60) and starts the motion stored at 0xD7A when the current one ends |
| `func_006765C0` | Step of a walk: steers toward the route goal (0xC60) and counts the timer at 0xE down |
| `func_00676660` | The same walk step for a motion that closes the walk: when it ends, flag 0x800 at 0xCB0 starts the alternate control route, otherwise it goes back to step 2 |
| `func_0067ACD0` | Plays the action out and picks the next one when the motion ends |
| `func_00682D90` | Starts motion 3 with a timer of 120 ticks (over D_24B1D0) and picks the scene program for the door at 0xAD0 |
| `func_00683BF0` | Starts motion 3 with a timer from D_00726CF0, chosen by the halfword at 0x3E of its set |
| `func_00684530` | Action handler of a hidden enemy: step 0 copies its set's byte 0x43 to 0x24 and byte 0x41 (modulo 8) to the halfword at 0x3E and starts a 10 frame wait, step 1 ... |
| `func_00687D20` | 1 when the actor is in action 3 and the count at 0x140 is above the action's step (0 or 1 only), otherwise 0 |

### [zombie_23_f1.c](zombie_23_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00678750` | Reacts to a hit on an enemy that is in a hit-reaction action: reports the hit, takes its damage and picks its next reaction from its action and step |

Drafts that do not match the game yet: `func_006782F0`.

### [zombie_24_f2.c](zombie_24_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00668200` | Probes ahead of the actor; on a hit it records the target point and turns toward it, otherwise it routes to the category's default state |
| `func_0066EE30` | Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner allows and the slot is free, refills hp, shows it ... |
| `func_0066EFE0` | Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x13, counts 20 frames, then lowers the colour bytes by 8 per frame until zero and hides the actor |
| `func_0066F7D0` | Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set, waits the row's seconds, then saves the state ... |
| `hide_for_triggered_delay_then_motion_36` | Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x14 and motion 0x37 and enters state 4/0xC |
| `func_00673430` | Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds, then enters state 2/0xB |

### [zombie_25_f2.c](zombie_25_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `f2_func_00682FC0` | Sets the actor's flags and a 30-frame wait, starts its scene program and motion 0 |
| `func_0067AA80` | Plays the motion out with flag 0x20 of unk54A off, then sends the enemy to action 1, substate 0x24 |

Made by `tools/signs.py`.
