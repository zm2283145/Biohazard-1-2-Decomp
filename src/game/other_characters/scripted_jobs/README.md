# Scripted jobs

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **scripted jobs**

**This folder:** Jobs a room's script gives the computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [npc_follow_through_door.c](npc_follow_through_door.c)

| Function | What it does |
|---|---|
| `Npc_FollowThroughDoor` |  |

### [npc_follow_through_door_port_f2.c](npc_follow_through_door_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_FollowThroughDoor` |  |

### [npc_walk_to_room_spot_f2.c](npc_walk_to_room_spot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_WalkToRoomSpot` | Walks to the spot of the room, one for room 0x41 and one for the others, for as long as a scripted action does not extern union { u8 _non_gp[16]; struct { u8 ... |

### [scripted_jobs.c](scripted_jobs.c)

| Function | What it does |
|---|---|
| `advance_actor_phase_1150_and_clear_fd0_fd2_fd3` | Starts NPC n's next step: unkFD0 cleared, the step count up |
| `Npc_IsNearSpot` | Whether the NPC is within 170 of spot i |
| `refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate` | Whether it has a player to follow: online only for its owner (test_registry_entity_owned_by_current_local_actor), it looks (Npc_FindWantedTarget) every 8 ... |
| `Npc_GetFollowedPlayer` |  |
| `clear_script_roster_selector_on_room_mismatch_and_return_one_candidate` | Lets go of its player once they're in different rooms; always 1 |
| `test_unsigned_target_byte_54f_against_unreachable_mask_and_return_one` | Always 1 (a byte tested against 0x20000000) |
| `Npc_StopFollowing` | Stops following (telling the others if it's ours) and isn't held any more |
| `Npc_WalkToPlayer` | Walking up to player p: aims at where they stand (or, past a wall or with the 0x78th part flag, Nav_NextPoint's way round), and stops within 100 or blocked |
| `Npc_WalkTo` | Walking to `to`: as Npc_WalkToPlayer, stopping within 50 |
| `Npc_FollowPlayer` | Following its player (0x1020): stays put near (100), walks up (Npc_WalkToPlayer) further away, and gives up past 300 |
| `tick_actor_sixteen_phase_fixed_position_command_script_candidate` | An NPC's scripted job (0x1150): each step calls advance_actor_phase_1150_and_clear_fd0_fd2_fd3 once it's done |
| `dispatch_actor_eight_command_states_and_run_common_post_steps_candidate` |  |
| `initialize_actor_command_state_one_and_mark_slot_record_candidate` | State 0: its record marked, everything reset, then state 1 (shown unless it is gone) |
| `admit_and_publish_actor_command_state_two_then_route_motion_candidate` | State 1: on to state 2 (in the network modes once test_registry_entity_owned_by_current_local_actor allows it) |
| `set_actor_selector_32_ff_and_tail_enter_command_625930_candidate` |  |
| `tail_enter_actor_command_625c50_candidate` |  |
| `tail_enter_actor_command_625670_candidate` |  |
| `tail_route_actor_motion_from_field_10a4_candidate` |  |
| `actor_command_state_four_noop` |  |
| `classify_actor_command_admission_or_tick_6bc590_candidate` | State 2: alive (Npc_GetLifeState 0), or on to state 3 (1) or 4 (dead) |

### [scripted_jobs_f1.c](scripted_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SetActorMode` | Unless the actor is held, moves it to a mode (restarting its actions if the mode changes) and shows it |
| `test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate` | Tells whether an active player of kind 1 is in the same room as the actor and has none of the flags 0x1F0 |
| `test_script_position_or_global_flag8_without_flag20000_candidate` | 1 when the script position test passes, or when bit 3 of gEventFlags is set and bit 17 is clear |
| `test_actor_signed_fcc_equals_zero` | Tells whether the NPC's byte at 0xFCC is zero |
| `test_near_script_position` | Tells whether the actor is within 100 units of the fixed script position or script flag bit 3 is clear |
| `steer_actor_toward_indexed_fixed_script_position_candidate` | Walks the actor to the idx-th of three fixed script positions (D_006FB690), kept as its goal at 0x1124; unless flag 0x80000 is set it also shows the actor and, ... |
| `start_scripted_motion` | Starts an actor's scripted motion: turns it as the kind says, puts it in mode 0xD and queues the publication; once the publication is done it puts the actor ... |
| `complete_script_phase_near_fixed_position_or_publish_when_bit8_clear_candidate` | Within 250 units of the fixed script position: queues the publication mode and finishes; otherwise, unless bit 3 of D_0048AFEC is set, publishes the actor ... |
| `tail_follow_script_roster_target_6bcba0` | Calls Npc_FollowPlayer with its arguments |

### [scripted_jobs_f2.c](scripted_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F8330` | State 5 (File 1's set_no_hit_timer_and_restore_saved_pose): makes the character impossible to hit (no-hit timer 0xFF) and restores its saved pose step by step |
| `func_006F8340` | State 6 (File 1's Npc_StepRoomTransfer): walks the character along its route into the next room |
| `func_006F8350` | State 3 (File 1's step_wait_for_life_to_settle): waits for the character's life to settle |
| `func_006F8360` | State 7 (File 1's step_conversation_turn_with_cycle): runs the character's conversation turn |
| `func_006F8370` | State 4 (File 1's Npc_StepDead), a dead character: does nothing |
| `func_006F8730` | File 2's Job_AdvanceNpcStep: moves a scripted character on to the next phase of its job (its phase number, byte 0x1168) and clears the phase's own step counters |
| `func_006F8750` | File 2: one phase of the scripted character's job |
| `func_006F8AF0` | File 2: one phase of the scripted character's job, every frame |
| `func_006F8C00` | File 2: one phase of the scripted character's job, every frame: once its turn or motion has finished (byte 0xFE8 back to 0), it stands (way 0), starts an ... |
| `func_006F8C80` | File 2: one phase of the scripted character's job, every frame: counts its wait (timer0, frames at 30 a second) down; then sets event flag 0x5D, plays scripted ... |
| `func_006F8D40` | File 2: one phase of the scripted character's job, every frame: walls do not stop it (move flag 1) |
| `Npc_WalkFixedRoute` | Until the global flag 0x10 is set, walks the actor along six fixed points, to the nearest one when its way is blocked, and on to action 0xD at the end; with ... |
| `func_006F91F0` | File 2: one phase of the scripted character's job, every frame |
| `func_006F92F0` | File 2: one phase of the scripted character's job, every frame: the same wait for player flag 0x84 as func_006F91F0 (it sets the flag past 6300 game units ... |
| `func_006F93C0` | File 2: one phase of the scripted character's job, every frame: when the character is more than 40 game units from the place it was going to (its goal, kept ... |
| `func_006F9940` | File 2: answers whether bit 0x800 of a character's motion kind (the byte at 0x54B of its record) is clear; like File 1's motion_kind_bit_29_clear |

Drafts that do not match the game yet: `func_006F89F0`.

### [scripted_jobs_2_f1.c](scripted_jobs_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `test_actor_within_20_of_script_position_1124_candidate` | Tells whether the actor is within 20 units of its script goal (0x1124) |
| `test_script_position_or_global_flag20000_candidate` | Tells whether the actor has reached its script position or global flag 0x20000 is set |

### [scripted_jobs_3_f2.c](scripted_jobs_3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F80B0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006F8380` | While the NPC is well, runs its own step and its retry record; otherwise sets its state (3 hurt, 4 dead, with event flag 0x50 and its health cleared) and tells ... |
| `func_006F8DE0` | Sets bit 0 of the actor's flags at 0x546 |
| `func_006F98C0` | Has the NPC stop following player unk103E - 1 (state 0) once the two are in different rooms; returns 1 |

Made by `tools/signs.py`.
