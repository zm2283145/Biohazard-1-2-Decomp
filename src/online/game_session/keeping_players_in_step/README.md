# Keeping players in step

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [game session](..) > **keeping players in step**

**This folder:** Telling the other players of an online game what happens here, and acting on what they tell.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy_action_message_f2.c](enemy_action_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006EF530` | Writes the enemy's action, step and health into the message; its set keeps the health as well |
| `func_006EF560` | Applies that message to a set's enemy, which begins the step anew |

### [enemy_message_send_f1.c](enemy_message_send_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `publish_shared_record_message` | Sends the message at D_0071A000 to the other players, when the enemy is ours to run: with unkB9A set we must own the enemy itself, else the room it is in |
| `resolve_next_route_edge_pose` | When the enemy's route of rooms leads out of the room it is in, gives the door it takes, and the frame and place to go through it from, and returns 1; 0 ... |

### [enemy_messages.c](enemy_messages.c)

| Function | What it does |
|---|---|
| `resolve_active_entity_for_snapshot` | The enemy of set, for a message about it: marked (unkC98) and returned when it is in the current room and past its start (action 0) |
| `func_0060DE80` | Does nothing |
| `func_0060F2B0` | Empty function |
| `func_0060F2C0` | Empty function |
| `append_low_order_integer_bits` | Writes the low n (1-32) bits of v into the byte stream at p from bit `bit` (0-7) on; the bit it ends at goes to \*end |
| `read_low_order_integer_bits` | Reads n (1-32) bits from the byte stream at p from bit `bit` (0-7) on into \*out; the bit it ends at goes to \*end |
| `test_actor_room_owner_authority_when_session_submode_requires_it_candidate` | Whether enemy t is ours to run: always offline, online when we own its room |
| `encode_float_xyz` | Writes v's three coordinates as 18-bit integers into the bit stream at p (append_low_order_integer_bits) |
| `decode_three_signed18bit_xyz_fields_to_integer_words_candidate` | Reads three signed 18-bit integers from the bit stream at p into out (read_low_order_integer_bits) |
| `dispatch_actor_snapshot_pose_policy` | Runs the handler D_006DC7E0 holds for t's type |
| `test_actor_c94_bit8_clear` | Whether flag 8 of enemy t is clear |

### [enemy_messages_f2.c](enemy_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00615C30` | Tells whether the point is within `range` of the actor on the ground plane (X and Z) |
| `func_00615E80` | Motion events of things of kind 0x20: the sounds, attacks and camera shakes of each motion as its listed frames pass |
| `func_006E9AA0` | Counts a hit by player p[0] on the enemy set record a; returns 0 |
| `func_006EA670` | Copies the actor's position and heading into a network record and the shared message, its first four scores (0xC00) into the message and its timer, step and ... |
| `func_006EAD50` | Copies the actor's position as integers into a network record and the shared halfwords at D_0071A004, its heading likewise, its first four scores (0xC00) into ... |
| `func_006EB050` | Copies the actor's action bytes and two halfword groups into the shared message record, then its target (with bit 0x80 for an NPC) into that record and the ... |
| `func_006EB120` | Takes a free actor for a network record and fills its action bytes and halfwords from the message, then starts it from the message's byte 0x10 |
| `func_006EB1F0` | Copies the actor's action bytes and two halfwords into the shared message record, then packs two groups of its values after it |
| `func_006EB2C0` | Takes a free actor and fills its action bytes and halfwords from the message, then unpacks two groups of values that follow it |
| `func_006EB630` | Copies the actor's goal (0xC60) as integers and its byte at 0xC48 into a network record and the shared message |
| `func_006EBC80` | Copies the actor's heading and health into a network record, and with its action bytes, two timers and the record's byte 0x45 into the shared message |
| `func_006EBD20` | Creates the actor for a network message, with the message's heading, health, action bytes and two timers, and returns it (NULL when none is free) |
| `func_006EBE40` | Takes a free actor for a network record and fills its action bytes, heading and position from the message; for a record of type 1 it also keeps the position at ... |
| `func_006EBF20` | Like func_006ED9F0 for a message that also carries a byte at 0xB (kept in the record's byte 0x40) |
| `func_006ED330` | Copies the actor's two action bytes and two halfwords into the message, its heading and byte 0xB36 into the shared bytes, encodes its position into D_0071A00C ... |
| `func_006ED5F0` | Reads a position from the message into a network record, keeps the message's two bytes as the record's bytes 0x22 and 0x24, takes a free actor, puts it at that ... |
| `func_006ED9F0` | Like func_006ED5F0 for a message that carries a halfword at 2 (kept in the record's halfword at 0x3E) and the position from byte 4 |
| `func_006EDAE0` | Copies the actor's position, heading, goal at 0xC60, timer at 0xE, action bytes, node byte and motion id into a network record and the shared message bytes, ... |
| `func_006EDE40` | Copies the actor's position and heading into a network record and the shared halfwords, its two action bytes into the shared bytes, packs the rest with ... |
| `func_006EDF40` | Takes a free actor for a message that carries a position as halfwords: copies the position and heading to the record and the actor, starts the actor from the ... |
| `func_006EE220` | Copies the actor's position, heading, health, halfword at 0xC4C, step and the bytes at 0xB37, 0x13E, 0x141 and 0x148 to 0x14B into the shared message bytes and ... |
| `func_006EE350` | Takes a free actor for a message that starts action 3: copies the position, heading and health to the record and the actor, starts it in action 3 and copies ... |
| `func_006EE470` | Same record copy as func_006EF040, for another kind |
| `func_006EE890` | Copies the actor's position and heading into a network record and the shared halfwords, with its timer at 0x12, its two action bytes and the route node byte at ... |
| `func_006EE980` | Takes a free actor for a message that carries a position as halfwords and a route node at 0xE: copies the position and heading, takes the node's position as ... |
| `func_006EEB60` | Copies the actor's position as integers into a network record and the shared halfwords at D_0071A004, its heading and health likewise, and its four action ... |
| `func_006EF040` | Copies the actor's position as integers, its heading and its health into a network record, and the health and seven bytes (0xB37, 0x13E, 0x141, 0x148 to 0x14B) ... |
| `func_006EF170` | Copies the actor's position and heading into a network record, sets the health of both to -1, marks the record's byte 0x45 and copies the actor's step and its ... |
| `func_006EFA50` | Takes a free actor for a message that starts a player-bound actor: copies the position and heading to the record and the actor, starts it from the message's ... |
| `func_006EFB60` | Keeps the work record's byte 0x45 and the actor's byte unkC26, then clears bit 0x20 of the record's byte 0x45 |
| `func_006EFC20` | Takes a free actor for a network record, unless it is already in action 4, and starts it in action 4 with the step and the bytes from the message |
| `func_006EFCF0` | Like func_006EB630, and also copies the actor's second action byte to the shared bytes at D_0071A00C |
| `func_006EFF00` | Sets the actor's target: player id & 3 or, when bit 0x80 of the id is set, one of the ten NPCs |

### [item_remove_message_f2.c](item_remove_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006E71D0` | Removes the item the job names from its player's inventory, raises the flag the job's first value names, then ends the job |

### [online.c](online.c)

| Function | What it does |
|---|---|
| `prepare_actor_61c3e0_saved_snapshot_interpolation_when_distance_admitted_candidate` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 13, 18 to 20), neither its 0xBA3 nor its 0xCCB is ... |
| `enter_actor_61c3e0_primary_one_snapshot_interpolation_state_candidate` | Starts action 1, step 0x15 without saving where it starts |
| `start_substate_a1_and_publish_related_actor_request_candidate` | Puts o in action 1, substate 0xA1 (step 2 when p is an NPC) and makes the request between o and p known: p is asked by o, and the others are told |

### [online_f2.c](online_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `prepare_actor_61c3e0_saved_snapshot_interpolation_when_distance_admitted_candidate` | Prepares the way back to the saved position (interpolate_received_actor_transform...): returns 1, with the distance and turn to go and unkCE2 set beyond 200 ... |
| `func_00601C60` | Puts the actor in action 1, substate 0xB9, saves its start state, picks a random variant and publishes the change |
| `func_006709C0` | Counts one off the session counter for the current index |

### [online_2.c](online_2.c)

| Function | What it does |
|---|---|
| `initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled` | The message's 16 extra things (0x11A0 bytes each, type 10), cleared, when it has its characters |

Made by `tools/signs.py`.
