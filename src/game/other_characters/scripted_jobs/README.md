# Scripted jobs

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **scripted jobs**

**This folder:** Scripted jobs of computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [npc_follow_through_door.c](npc_follow_through_door.c)

| Function | What it does |
|---|---|
| `Npc_FollowThroughDoor` |  |

### [scripted_jobs.c](scripted_jobs.c)

| Function | What it does |
|---|---|
| `advance_actor_phase_1150_and_clear_fd0_fd2_fd3` | Starts NPC n's next step: unkFD0 cleared, the step count up |
| `Npc_IsNearSpot` | Whether the NPC is within 170 of spot i |
| `refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate` | Whether it has a player to follow: online only for its owner (test_registry_entity_owned_by_current_local_actor), it looks (Npc_FindWantedTarget) every 8 ... |
| `Npc_GetFollowedPlayer` | The player it follows (0x1020, 1-based; 0 none): while held (0xBA0 & 0x80000) the one holding it (0xC66), else it lets go of one that's down (0xBA0 & 0x1E0) ... |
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
| `func_006F8330` | Sets unk32 to 0xFF and steps its saved-position restore sequence |
| `func_006F8340` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006F8350` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006F8360` | Steps the actor's retry sequence |
| `func_006F8370` | Empty function |
| `func_006F8730` | Clears the actor's transition bytes and counts one more transition |
| `func_006F8750` | In states 0x3F and 0x41 the actor starts a new transition and sends it; state 0x41 also sets flag 0x4000 |
| `func_006F8AF0` | Within 20 units of its goal the actor sends a new transition (state 0xD when it is in state 0x41), or sends the exit transition 0xA while state 0x3F and global ... |
| `func_006F8C00` | Once the actor's first pose has finished it returns to state 0 and sends a new transition |
| `func_006F8C80` | Counts the timer down; when it runs out, sets event flag 0x5D, starts pose 0x65C in state 8 and sends a new transition |
| `func_006F8D40` | Starts pose 0x654 in state 8 at a fixed spot while the first pose is not running |
| `func_006F91F0` | Waits for the global flag 0x10 (set once the actor passes z 6300), then plays its scripted step 0xAD and sends a new transition 0xA |
| `func_006F92F0` | The same wait for global flag 0x10 without the transition: it returns the actor to state 0 |
| `func_006F93C0` | Starts a fresh transition and sends it when the actor is more than 40 units from the point it saved |
| `func_006F9940` | Returns 1 |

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
| `Npc_WalkTo` | Sets where an NPC walks: straight to a point, or by way of the next route point while the way is blocked |
| `func_006F98C0` | Has the NPC stop following player unk103E - 1 (state 0) once the two are in different rooms; returns 1 |
| `refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate` | Looks for the player the NPC follows, at most once in eight frames after a change; returns whether it has one |

Made by `tools/signs.py`.
