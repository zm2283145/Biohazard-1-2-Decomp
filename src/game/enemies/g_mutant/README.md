# G mutant

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **g mutant**

**This folder:** G-Mutant (type 29).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_Init` | Initializes a G-Mutant instance: picks an active player target, builds its initial matrix and collision capsules, clears its work buffers, and starts action 4 ... |
| `GMutant_HeavyHitSequence` | Plays the heavy-hit motion sequence from D_006E0650 or D_006E065E (by hit side) until sentinel 0x7FFF, clearing accumulated stun on recovery |
| `GMutant_DeathSequence` | Records the kill, sets scenario 0x23 flag 28, zeroes hit points, and plays the two-part death motion sequence from D_006E0680 or D_006E0688 |
| `GMutant_ChaseAlongRoute` | Follows its target along route waypoints, pivoting in place with motion 4 or 5 when the waypoint lies outside its forward cone and switching to action 2 when ... |
| `GMutant_TakeHit` | Applies an incoming hit: determines the hit side, doubles weak-point damage, updates enemy set health, and selects death (action 4), flinch/stagger (action 3), ... |
| `GMutant_RunPendingCues` | Services pending cue bits in cueMask: bit 0 spawns room-local pose work, bit 1 starts the next reaction motion from D_0023ACD8 or D_0023ACE0, and bit 2 ... |

### [g_mutant.c](g_mutant.c)

| Function | What it does |
|---|---|
| `test_any_type1e_primary_five_record_in_fifty_slot_actor_pool_candidate` | Whether one of the 50 things is of kind 0x1E and in action 5 |
| `activate_first_type1e_primary_five_pool_record_at_position_yaw_countdown_candidate` | Puts the first thing of kind 0x1E in action 5 at pos with a heading and a wait; returns 1 when there was one |
| `func_00656040` | Puts the actor in action 1 when its room authority check fails; returns 1 if it did |
| `func_00656330` | Looks for a target and starts pattern 0 at its last step for it, otherwise runs the handler for the actor's current phase |
| `func_006563B0` | Frees every motion layer and plays motion 0 (bank motion 0x6E), then picks the next pattern when it ends |
| `func_00656820` | The same with motion 1 (bank motion 0x69), at the speed D_0023BF20 |
| `tick_wait_then_pick_pattern_b` | The same as func_00656820, but the animation runs at speed 1, or stands still while D_0023BF20 is below 1, and any result ends it |
| `test_frame_in_open_window` | Tells whether the actor's current frame lies in one of the windows of its action (0xA, the action may be interrupted) or outside them (0) |
| `func_00656C80` | Runs the handler for the actor's current substate |
| `func_00656CA0` | Starts motion 7, then picks the actor's next state when the animation ends |
| `func_00656E60` | Plays motion 6, then hands over to the next action |
| `func_00657A40` | Sets the actor's flags, runs the handler for its current phase and asks for event 0x59 when its counter runs out |
| `func_00659410` | When a move is pending and the actor's motion matches, steps through an eight-entry motion table and starts the next motion |
| `resolve_state_one_pattern_sentinel_and_update_literal_cursor` | @bug: the cursor is cleared while it is below 5, so it never gets past 0 |
| `func_00659E20` | Looks behind the actor (its heading turned half a circle) for one of the four players; returns the first one it notices and waits 180 frames before looking ... |
| `func_00659F10` | Returns the id of the damage stage the actor is in, from its health percentage |
| `test_primary_motion_matches_two_owned` | Tells whether the actor's current motion is one of two reaction motions |

### [g_mutant_f1.c](g_mutant_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00656A00` | Action 1, step 5 |
| `func_00656D70` | Action 2, step 1 |
| `func_00656F00` | Action 3 |
| `func_00658420` | Action 5, step 2 |
| `func_00658630` | Moves the enemy by its motion's movement this frame, turned and scaled as the enemy is |
| `forward_actor_6f18a0_transition_code` | In an online session, tells the other players about the enemy's new action |
| `func_0065A0C0` | Returns 0 |
| `enter_actor_twenty_step_pose_correction` | Starts action 6, the glide to a stored place |

### [g_mutant_f2.c](g_mutant_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00656A00` | Action 1, step 5 |
| `func_00656D70` | Action 2, step 1 |
| `func_006683D0` | Action 3 |
| `func_006578A0` | Action 3, step 4 |
| `func_00657DC0` | Action 5 |
| `func_00658420` | Action 5, step 2 |
| `func_00658630` | Moves the enemy by its motion's movement this frame, turned and scaled as the enemy is |
| `func_0066B3A0` | In an online session, tells the other players about the enemy's new action |
| `func_0066B3E0` | Would measure how far it is from its stored place and heading, as func_0069E210 does for the caterpillar |
| `func_0066B480` | Returns 0 |
| `f2_func_0066B490` | Starts action 6, the glide to a stored place |

### [g_mutant_2.c](g_mutant_2.c)

| Function | What it does |
|---|---|
| `func_00658760` | Starts a motion, with the motion banks of one variation on its layers |
| `func_00659BF0` | Runs the effect of the hit it took (D_006F74F0 by parts2[1]) and clears the attacker's frame count (unkD2C) |
| `test_reaction_substate_and_phase_for_alternate_death_route` | Whether it is in step 2 at act[2] 2 or 3, or in step 4 at act[2] 0 or 1 |

Drafts that do not match the game yet: `select_actor_state_one_pattern_with_health_weighted_rejection`.

### [g_mutant_3.c](g_mutant_3.c)

| Function | What it does |
|---|---|
| `func_00658520` | Picks the next action, with its shadow and drawing values (unk1A8 to unk1BC) back to normal: action 5 when unkC30 is set, else action 1 with nothing remembered ... |
| `func_006567C0` | Brings the second motion layer over to the motion of the first |
| `func_00655FD0` | Whether it may act: no news for the other players waiting (unkC36) and, online, our machine runs its room |

### [g_mutant_4_f2.c](g_mutant_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00659BF0` | Runs the handler for the actor's part type with code 0x1D and clears a value of the player |

### [g_mutant_5_f1.c](g_mutant_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00656F60` | Action 3, step 0 |
| `func_00657070` | Action 3, step 1 |
| `select_actor_state_five_pattern_and_random_route_hold` | Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random wait and the next route point in the ... |
| `interpolate_actor_pose_correction` | Action 6 |

### [g_mutant_5_f2.c](g_mutant_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00668430` | Action 3, step 0 |
| `func_00668540` | Action 3, step 1 |
| `func_00668F80` | Action 4, all steps but 1 |
| `func_006690D0` | Action 4, step 1 |
| `select_actor_state_five_pattern_and_random_route_hold` | Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random wait and the next route point in the ... |
| `func_0066B4B0` | Action 6 |

### [g_mutant_6_f1.c](g_mutant_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006578A0` | Held-object step (act[2] 0xFF, 0, 1 and others): picks up the held object, clears the per-bone flags and plays the motion chosen by byte +0xD27, then counts ... |
| `func_00657CD0` | Death step (act[2] 0xFF/0, then others): on entry it counts the hit, sets hp to -1, clears the per-bone flags and plays motion 0x13; afterwards it only runs ... |
| `func_00657DC0` | Follows the player through route nodes while the player is hidden (re-plans every 600 frames or when within 40 units), else tracks the player's position; then ... |
| `probe_disabled_target_pose_correction_admission` | Measures the vector from the stored point to the actor and the heading difference; records the near (up to 200) or far band when the distance is under 500 and ... |

### [g_mutant_7_f2.c](g_mutant_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00658760` | Starts the motion on the actor with the given blend, or only advances it if it already plays that motion |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `GMutant_WalkAlongRoute` | Walks along its route nodes, advancing to the next node within 40 units and turning toward its current waypoint until the pattern timer expires |
| `GMutant_StaggerSequence` | Steps through the stagger motion pairs in D_006E0670 until sentinel 0x7FFF, holding on step 2 for a difficulty-scaled timer before resuming |

Made by `tools/signs.py`.
