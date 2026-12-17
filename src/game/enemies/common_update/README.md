# Common update

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common update**

**This folder:** Turning, timers and which machine runs an enemy online.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [common_update.c](common_update.c)

| Function | What it does |
|---|---|
| `bind_cached_target` | With chance in 32, an enemy this machine runs turns on the one who hit it, when that is a player or NPC in its room, in the game and not poisoned (status 8): ... |
| `turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate` | Turns o toward the point `to` by at most step |
| `copy_actor_pose_to_snapshot` | Starts the next step of dst with the position and angles of src, and writes the position to its enemy set |
| `store_shared_control_byte_by_low8_index_candidate` | Stores a byte of D_00719F80 |
| `draw_difficulty_bucket_value` | Sets the timer of enemy set `owner` (D_00386310) to one of eight values at random, by the difficulty and kind |
| `apply_local_motion_offset_through_actor` | Moves a character by its motion's step (0x4E4), turned by its angles (the heading from 0x96), scaled along x and z unless 0x54A bit 3 is set, and times its ... |
| `mark_actor_contact_flag` | Marks t as holding on to its target (flag 0x20) and returns for how many frames: one of eight numbers of seconds at random, from one of four rows picked at ... |
| `find_first_active_player_index_from_actor_bb6_slot_list_candidate` | The first of the four players listed at 0xBB6 that is in play, or 0 |
| `compare_actor_snapshot_room_with_current_room_candidate` | Whether the enemy's set is in another room than the current one |
| `accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate` | Adds a hit to the enemy's knock-down counter (unkC2E): 200 for type 0x2B in any variant but its first, otherwise the table's points for the difficulty and what ... |
| `decrement_actor_c2e_timer` | Counts the knock-down counter down to 0, on every other frame |
| `restore_sparse_target_score_rows_from_four_compact_rank_words_candidate` | Sets the enemy's counts for each player and NPC (unkBF8) from four packed words of a message: which row in the top 3 bits, the count in bits 4 to 12, the ... |
| `admit_snapshot_response_mode_by_entity_class_state_and_record_flag_candidate` | Whether an enemy may act on a message of class cls |
| `func_0060F1C0` | Returns 0 |
| `func_0060F1D0` | Empty function |
| `dispatch_actor_snapshot_pose_application` | Runs the handler D_006DC970 holds for t's kind |
| `func_0060F220` | Empty function |
| `dispatch_actor_snapshot_room_interaction` | Runs the handler D_006DCB00 holds for t's kind |
| `func_0060F250` | Returns 0 |
| `dispatch_actor_snapshot_response_packet` | Runs the handler D_006DCC90 holds for t's kind |
| `func_0060F280` | Empty function |
| `dispatch_actor_snapshot_terminal` | Runs the handler D_006DCE20 holds for t's kind |
| `test_actor_current_player_target_score_against_class_threshold_candidate` | Whether t's count for its target, a player, has reached 4000 (type 1) or 250 (the others) |
| `actor_action_five_secondary_dispatch` | Action 5 of a player or NPC: sets its status flags, on the first frame lets go of the direction kept since the camera cut when it is played here, and runs the ... |

### [common_update_f2.c](common_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_actor_follow` | Once its set's flag 0x20 is raised, clears it and makes the player or NPC that number 0xC43 stands for the enemy's target, for as long as D_00737A90 gives its ... |
| `func_00614DD0` | Tells whether the actor in action 2 has the flag its kind checks: byte 0xD00 for kind 0x1A, bit 0x2000 of 0xCB0 otherwise |
| `copy_actor_pose_to_snapshot` | Starts the next step of dst with the position and angles of src, and writes the position to its enemy set |
| `func_00615170` | The first of the four players listed at 0xBCE that is in play, without status 0x40 or 0x100, or 0 |
| `func_00615C90` | Sets the actor's four bytes at 0xCE4 to 0xFF |
| `func_00615CB0` | Adds one, up to 100, to the per-slot counter at D_49010C when `a` is set, the actor's byte at 0x2B is not 1 and the attacker kind is 0 (the second pair of ... |
| `func_00615D30` | Clears the byte unkC2B the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest route point and event 0x1E |
| `move_actor_by_rotated_offset` | Unless the actor is within `range` of the target on the ground plane, moves it by the offset turned to face the target |
| `func_00617370` | Runs func_00595390 with 2 to the power `bit` once the actor's animation event crosses `frame` |
| `func_006173E0` | Action handler of a player or NPC: sets its status flags and runs the step (D_0071EA20) |
| `func_006174B0` | Puts a character back to standing (action 1, substate 0, motion 0x2050) and tells the others |
| `func_006E9A60` | Writes byte 0x14B of the actor into its message when byte 0x14A is 0; with 0x14A unset (0xFF), 0x149 and 0x148 |
| `func_006EA2E0` | Gives an enemy set the health of a message and, if its actor is here, the actor too; that resets the set's counter |
| `func_006EA340` | Writes the actor's set counter and its byte 0xBB6 into its message; the set keeps the byte as well |
| `func_006EA380` | Applies that message: the set's counter becomes one more than the sender's (at most 0xFE) and it takes the byte |
| `func_006EA3E0` | Writes the enemy's whole state: its position, heading, health and byte 0xBBB to its set, and those with its action and timers to the message |
| `func_006EAFE0` | Moves a set's actor to the x position of a message, in action 2, step 3, with bit 0 of its byte 0x115 set |
| `func_006EB390` | Writes the enemy's position and heading to its set, and its step, timer and byte 0xCFF to the message |
| `func_006EB400` | Puts a set's actor in the step of action 1 a message names, with its timer and byte 0xCFF. Returns it or NULL |
| `func_006EB560` | Puts a set's actor in action 3 with the position, heading, health and bytes of a message |
| `func_006EB6B0` | Gives a set the packed position of a message and its byte unk2A |
| `func_006EC020` | Writes the enemy's position, heading and byte unkBA3 to its set, then the message |
| `func_006EC250` | Writes the enemy's position, heading and byte unkBA3 to its set, then the message |
| `func_006EC4A0` | Writes the enemy's position and heading to its set, then the message |
| `func_006ED170` | Writes the enemy's position and heading to its set, then the message |
| `func_006ED570` | Writes the actor's number and its byte 0xC48 into its message; the set keeps the byte at 0x2A |
| `func_006ED6E0` | Writes the actor's number and byte 0x39 of its own set into its message; the given set keeps the byte |
| `func_006ED730` | Applies that message: the set takes its byte unk39 |
| `func_006ED7B0` | Gives a set the packed position of a message and clears its byte unk39 |
| `func_006ED810` | Puts a set's actor in action 2 as dead (health -1, for the set too) |
| `func_006ED940` | Writes the actor's bytes 0xCB7 and 0xCB6 into its message |
| `func_006ED960` | Applies that message to a set's actor |
| `func_006ED9B0` | Writes byte 0x40 of the actor's set into its message |
| `func_006ED9E0` | Applies that message to a set |
| `func_006EE520` | Gives a set and its actor the health of a message, and the actor its bytes and byte 0xD6D. Returns the actor or NULL |
| `func_006EEA70` | Writes the enemy's position, heading and health to its set, which is marked dead (bit 0 of unk45), and its byte 0xD00 to the message |
| `func_006EEAE0` | Puts a set's actor in action 4 as dead (health -1, for the set too), with byte 0xD00 from the message, and sets the set's byte 0x45 |
| `func_006EF0F0` | Gives a set and its actor the health of a message, and the actor its bytes and byte 0xD44 |
| `func_006EF240` | Puts a set's actor in action 4 as dead (health -1, for the set too) at the set's position, with its step and bytes from the message, and sets the set's byte ... |
| `func_006EF770` | Gives a set the packed position of a message and its byte unk2A |
| `func_006EFC10` | Writes the message func_006EF170 writes: a dead actor's place, step and bytes |
| `func_006EFD90` | Gives a set the packed position of a message and its byte unk2A |
| `func_006F0310` | Packs count 13-bit values of one of the actor's rows into the byte stream from the given bit and returns the end of the stream |
| `func_006F03B0` | Reads count 13-bit values from the byte stream into one of the actor's rows and returns the end of the stream |
| `func_006F0460` | Returns 0 |
| `func_006F0470` | Empty function |
| `dispatch_actor_snapshot_pose_policy` | Runs the handler jtbl_0074E790 holds for t's type |

### [common_update_3.c](common_update_3.c)

| Function | What it does |
|---|---|
| `classify_floor_basis_up_heading_relative_to_work_yaw_candidate` | How thing t stands on the slope of the floor under p: -1 across it, 0 along it, 1 facing down it (by the turn from its heading to the slope's, D_0023AC80); 0 ... |
| `Thing_TurnBy` | Turns t (rot[1]) by diff when within step either way (1), else by step towards it (0) |
| `update_surface_and_probe_signed_offset_state_candidate` | Finds the floor under t, and whether the point it leans on is over a slope: s[1] 0 is 18 ahead of it, -1 18 behind it, 1 its middle |
| `consume_category_pending_target_rebind_and_restore_score_hold_candidate` | Once its set's flag 0x20 is raised, clears it and makes the player or NPC that number unkC26 stands for the target of t, for as long as D_006F7B20 gives its ... |
| `clear_work_byte45_bit20_candidate` | Clears flag 0x20 of an enemy set |
| `Enemy_TakeNoticedTarget` | When t owns the room, already holds flag 0x20, is not scripted, and notices its partner within sightRange, binds that player or NPC as t->target with interest ... |
| `Thing_GetHeldObject` | Who or what hit t: the character, enemy or object that bytes 0x14A (its kind) and 0x14B (its number) name, else bytes 0x148 and 0x149 |
| `dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate` | Answers a hit: remembers who or what hit t, runs the handler for the kind of hit (0x141) with a, and calls clear_class_zero_actor_d2c_word_candidate for the ... |
| `walk_secondary_actor_list_apply_collision_and_surface_state_candidate` | Moves every enemy: by what carries it (0x54A bit 5) or into the walls, then onto its floor |
| `choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate` | One of the ids in list at random (0xFFFF ends it), out of the first 16 that lookup_actor_motion_variant_through_current_descriptor_adapter_candidate accepts ... |
| `pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate` | Returns 1 once a second for an enemy that is ours to run (unkC39 counts the frames), 0 otherwise |

### [common_update_4.c](common_update_4.c)

| Function | What it does |
|---|---|
| `apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate` | Takes the damage at 0x138 off t's health, unless it can't die (0x7FFF) |
| `bind_actor_target_from_packed_group_and_slot_byte_candidate` | Makes NPC who & 0x7F (bit 0x80 set) or player who the target of t |
| `refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate` | Moves t along a route of the given group (any group when unkB9A is set): from the node at its feet when restart is 0, else on to the next node once it is ... |
| `maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate` | Keeps t on its way to its target |
| `draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate` | Sets t's set's timer (D_00386310) to a random one of the 8 for kind |

### [common_update_5_f1.c](common_update_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `transform_local_offset_by_actor_yaw` | Gives the world position of an offset from the actor, turned by the actor's heading |

### [common_update_7_f2.c](common_update_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `bind_cached_target` | An enemy without a target takes the candidate it remembers (0x11C), with a chance of `chance` in 32, when the two are in the same room and the candidate is in ... |

### [common_update_8_f2.c](common_update_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate` | Picks the route node the actor heads for, on the start (restart 0) or once it is within 50 of its route point, and tells the others about a new one unless ... |

### [common_update_9_f2.c](common_update_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate` | File 2's version: subtracts the stored damage from a character's health; on death it records the attacker and kills it when this machine owns the room, ... |

### [common_update_10_f2.c](common_update_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006EABC0` | Copies the actor's position as integers, its heading and the bytes at 0xD39, 0xD3D, 0xC43 and 0xD3E into a network record and the shared message |
| `func_006EAC90` | Creates the actor for a position message with byte values and copies the message into it; returns it (NULL when none is free) |
| `func_006EB460` | Copies the actor's position, heading and health into its enemy set and, with five more bytes and a halfword, into the record that goes to the other players |
| `func_006EE020` | Same copy as func_006EF5F0 for a kind that sends the timer at 0xE, its action and its step |
| `func_006EEDC0` | Copies the actor's position and heading into its enemy set and, with its four action bytes and four more bytes, into the record that goes to the other players |
| `func_006EF330` | Copies the actor's position as integers, its heading and its health into a network record; the shared message takes the position, heading, action and the byte ... |
| `func_006EF5F0` | Copies the actor's position as integers and its heading into a network record and the shared message, which also takes its timer at 0x12, its step and the byte ... |
| `func_006EF6B0` | Creates the actor for a position message, copies the message's position, rotation and byte values into it and puts it in action 2; returns it (NULL when none ... |
| `func_006EF7E0` | Decodes a network record's position from the stream and takes its byte 0x40, health (0x1C) and byte 0x45 from stream bytes 7 to 0xA; clears byte 0x39 when the ... |
| `func_006EF970` | Copies the actor's position, heading and action bytes into its enemy set and into the record that goes to the other players, then calls func_006F04C0 for the ... |
| `func_006EFB80` | Creates the actor for a network record, makes it follow the player src[0] names and returns it (NULL when none is free) |

### [common_update_11_f2.c](common_update_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006EA2C0` | Writes the actor's health into its message; the set keeps it as well |
| `func_006EAFC0` | Writes the actor's x position into its message |
| `func_006ED870` | Writes the actor's timers, byte 0xC43 and action into its message; the set keeps the actor's health |
| `func_006ED8D0` | Applies that message to a set's actor |
| `func_006EF5D0` | Applies a message with a set's counter |

### [common_update_12_f2.c](common_update_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006EBDD0` | Writes the actor's four action bytes, heading and encoded position into the shared message |
| `func_006ED5A0` | Copies a byte into a record and into the record found for it; returns the record, or NULL when none is found |
| `func_006ED740` | Copies the actor's position as integers into a network record and encodes it into the shared message |
| `func_006EF880` | Decodes a network record's position from the stream and takes its byte 0x40, health (0x1C) and byte 0x45 from stream bytes 7 to 0xA |
| `func_006EF900` | Decodes a network record's position from the stream and takes its bytes 0x2A and 0x40 from stream bytes 7 and 8 |

Made by `tools/signs.py`.
