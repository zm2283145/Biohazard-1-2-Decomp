# Gamma hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **gamma hunter**

**This folder:** Gamma hunter (type 23).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_WalkRoute` | Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its water flag changes, or it touches a wall ... |
| `GammaHunter_CheckWaterEdge` | When the gamma hunter touches a wall while following a route, probes the floor ahead and at its route goal and switches to step 6 (or step 7 at node 0xC in ... |
| `GammaHunter_ApplyRootMotion` | Scales and rotates rootMove into vel for the active action/step and advances pos |
| `GammaHunter_UpdateWaterFloor` | Probes floor and water surfaces below the hunter and updates its water posture and collision sphere |
| `GammaHunter_GrabSwallowFront` | Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17 |
| `GammaHunter_GrabSwallowJump` | Runs the 5-step leaping grab-and-swallow sequence in motions 0x19..0x1C |
| `GammaHunter_StepSwallowPull` | Action 2, step 2 |
| `GammaHunter_TakeHit` | Applies incoming hit damage, hit-quadrant flag, sound, target rebind, and recoil or knockback slot state to the gamma hunter |

### [gamma_hunter.c](gamma_hunter.c)

| Function | What it does |
|---|---|
| `dispatch_nine_primary_one_states_after_contact_motion_update_candidate` | An enemy's action 1: its contact update, then its step from D_006D6250 |
| `primary_one_state3_select_idle` | Starts one of two idle motions, then chooses the actor's next state from its contact and target when the animation ends |
| `func_0057B020` | Runs the handler for the actor's sub-action from jtbl_006D6280 |
| `func_0057B040` | While the actor has a target, turns it to the target's back and plays motion 0xF with its contact descriptor, stretched (at most 2.5) to the height of one of ... |
| `primary_two_state7_descriptor10_contact` | Plays motion 0x10 with sound 0x6A of table 1, then returns the actor to action 1 step 3 |
| `dispatch_primary_three_and_state0_paired_response_descriptor_candidate` | Action 3: sets bit 0x10 of the actor's set record and runs the handler for its sub-action |
| `func_0057C040` | Plays one of two reaction motions (by the low bit of act[3]), from 0x1F when byte 0x188 is set and from 0x1D otherwise, then picks the next state |
| `tick_four_way_response` | Plays one of four reactions to a hit, by the byte at 0x188 and the side the hit came from, then picks the next state |
| `dispatch_primary_four_and_state0_descriptor2c_countdown_candidate` | Action 4: runs the handler for the actor's sub-action |
| `func_0057C840` | Keeps the actor down in motion 0x2C until its wait ends or, when it started with none, until its D_00386310 entry is 0xFF, then moves it to action 4, ... |
| `primary_four_state5_zero_health` | Starts motion 0x30 for an actor whose health is gone, then moves it to action 4, substate 3 when the animation ends |
| `primary_four_state8_zero_health` | Starts motion 0x33 for an actor whose health is gone, then moves it to action 4, substate 6 when the animation ends |
| `randomize_actor_family_secondary_variant_for_selected_states_candidate` | Picks one of two motion variants (act[3]) at random in action 1 steps 0, 2, 6 and 7 and action 3 step 0 |

### [gamma_hunter_f1.c](gamma_hunter_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `primary_one_state2_signed_fixed_yaw_step_with_timeout_candidate` | Action 1, step 2 |

### [gamma_hunter_f2.c](gamma_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00581CB0` | Starts motion 0x34 (restoring the actor's health if it was gone), then chooses its next state when the animation ends |
| `reset_actor_family_to_primary_one_with_random_idle_choice_candidate` | Saves the actor's state and moves it to action 1, picking its idle substate at random |
| `randomize_actor_family_secondary_variant_for_selected_states_candidate` | Sets the actor's variant byte to a random 0 or 1 in a few selected states |

### [gamma_hunter_2_f1.c](gamma_hunter_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `primary_four_state1_descriptor2e_restore_health_and_record_flags_candidate` | Gets up with motion 0x2E: a knocked-out enemy gets its full health back and its knock-down counter and set flags are cleared; at the end it chooses its next ... |
| `primary_four_state2_zero_health_and_descriptor2d_candidate` | Falls for good with motion 0x2D, health 0, then goes to action 4, step 0 |
| `primary_four_state3_descriptor2f_countdown_candidate` | Lies in motion 0x2F until its wait is over and then gets up (action 4, step 4) |
| `primary_four_state4_descriptor31_restore_health_and_flags_candidate` | Gets up with motion 0x31, the same way as from motion 0x2E |
| `primary_four_state6_descriptor32_countdown_without_contact_posthelper_candidate` | Lies in motion 0x32, the same way as in 0x2F, and then goes to action 4, step 7 |
| `primary_four_state7_descriptor34_restore_health_and_flags_candidate` | Gets up with motion 0x34, health and counters restored, then chooses its next state |

### [gamma_hunter_3.c](gamma_hunter_3.c)

| Function | What it does |
|---|---|
| `choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate` | Picks the next action toward its target |
| `set_actor_family_primary_substate_and_reinitialize_phase_timer` | Starts an action at a step |
| `select_actor_family_motion_descriptor_with_transition_specific_blend_candidate` | Starts a motion, with a blend time that depends on the action and the motion before it (some are negative) |
| `reset_actor_family_to_primary_one_with_random_idle_choice_candidate` | Starts action 1 at step 0, or, when it was there already, at step 1 at a chance of 7 in 10 (9 in 10 when unk188 is 0) |

### [gamma_hunter_4.c](gamma_hunter_4.c)

| Function | What it does |
|---|---|
| `select_actor_resume_motion` | Picks the motion descriptor an actor restarts with: in its action 4 by the sub-action (0x2C, 0x2F or 0x32; any other by the flag at 0x188), otherwise 3 or 0 by ... |
| `tick_family_side_step_turn` | A family actor turning toward its target: it starts the side-step motion (7 to 10, by byte 0x188 and the side the target is on) and turns by at most 163 or 182 ... |

### [gamma_hunter_5_f1.c](gamma_hunter_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `primary_two_state3_contact_descriptor13` | Plays motion 0x13 with a contact descriptor; returns to action 1 when it ends, or takes a candidate target and moves on when its flag is set |
| `primary_two_state5_contact_descriptor18` | Plays motion 0x18 with a contact descriptor; returns to action 1 when it ends, or takes a candidate target and moves on when its flag is set |

### [gamma_hunter_6_f2.c](gamma_hunter_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0057EBA0` | Action 1 |
| `primary_one_state2_signed_fixed_yaw_step_with_timeout_candidate` | Action 1, step 2 |

### [gamma_hunter_7_f2.c](gamma_hunter_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thing_RunRevive` | Gets the character up: plays the get-up motion 0x31, refills its health when it is empty and reports that, then picks the next state when the motion ends |
| `Thing_RunReviveTurn` | Same as the get-up state, for the variant that first turns the character around when it came from motion 0x2C and plays motion 0x2E |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `GammaHunter_IdleCycle` | Cycles between the gamma hunter's base idle motion and the alternate motion pair in D_006D62F0 until its loop count runs out or it picks a target |
| `GammaHunter_ChaseTarget` | Pursues the gamma hunter's target along route nodes in motion 6 (or 5 in water) until its timer expires, it closes within 120 units, or its water flag changes |
| `GammaHunter_FinishFall` | Plays the gamma hunter's knockdown motion for land or water and hit side, calls func_0057E760 past frame 30, and enters the matching down or dead step of ... |
| `GammaHunter_GlideToSavedSpot` | Glides the gamma hunter over 20 frames to slideEnd/slideHeading while matching land or water motion |

Made by `tools/signs.py`.
