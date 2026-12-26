# Keeping players in step

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [game session](..) > **keeping players in step**

**This folder:** Telling the other players of an online game what happens here, and acting on what they tell.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy_action_message_f2.c](enemy_action_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteStepHealthMsg72` | Message 72, write: puts the enemy's action, step and health in the message; its set keeps the health too |
| `Enemy_ApplyStepHealthMsg72` | Message 72, apply: puts a set's enemy in the action and step of the message with its health, and the step starts anew |

### [enemy_message_apply_f1.c](enemy_message_apply_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate` | Takes over a message of another player's machine about an enemy: what it says of place, health and target goes to the enemy's set, and, when that enemy is out ... |

### [enemy_message_send_f1.c](enemy_message_send_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_PublishNetMessage` | Sends the message at gNetMsg to the other players, when the enemy is ours to run: with its owner-check flag set (unknown, see unknowns.tsv) we must own the ... |

### [enemy_message_write_f1.c](enemy_message_write_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteMessage` | Writes the message of a kind (0x00 to 0x59) about an enemy into the outgoing message, after its kind, length and set, and keeps in the enemy's set what the ... |

### [enemy_messages.c](enemy_messages.c)

| Function | What it does |
|---|---|
| `Enemy_FindActiveOfSet` | Finds the enemy of a set for a message about it: marks and returns it when it is in the loaded room and past action 0; in another room it only takes the ... |
| `func_0060DE80` | Does nothing |
| `Enemy_UnusedFrameHookOne` | Does nothing |
| `Enemy_UnusedFrameHookTwo` | Does nothing |
| `append_low_order_integer_bits` | Writes the low n bits (1 to 32) of a number into a byte stream from the given bit; the bit it ends at goes to an output and the end of the stream is returned |
| `read_low_order_integer_bits` | Reads n bits (1 to 32) from a byte stream from the given bit into a number; the bit it ends at goes to an output and the end of the stream is returned |
| `Enemy_IsRunByThisMachine` | Tells whether this machine runs the enemy: always when playing offline, online only when it owns the enemy's room |
| `encode_float_xyz` | Writes the three coordinates of a position as 18-bit integers into the bit stream |
| `decode_int_xyz` | Reads three signed 18-bit integers from the bit stream; the pair of encode_float_xyz |
| `test_actor_c94_bit8_clear` | Tells whether flag 8 of the enemy's flags is clear; what the flag means is not known |

### [enemy_messages_f2.c](enemy_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_IsPointWithinRange` | Tells whether a point is within the given range of another on the ground plane (x and z) |
| `Enemy_ApplyKillCreditMsg4` | Message 4, apply: counts a kill for the player the message names |
| `Enemy_WritePlaceScoreMsg14` | Message 14, write: puts the enemy's position and heading in its set and the message, with its interest values, timer, step and four state bytes |
| `Enemy_WritePlaceScoreStepMsg19` | Message 19, write: puts the enemy's position and heading in its set and the message, with its interest values, step and target |
| `Enemy_WriteTargetMsg24` | Message 24, write: puts the enemy's action numbers, interest values and timers in the message, then its target (with bit 7 set for an NPC) in the message and ... |
| `Enemy_ApplyTargetMsg24` | Message 24, apply: takes a free enemy for the set, gives it the action numbers, interest values and timers of the message and makes it follow the target the ... |
| `Enemy_WriteInterestMsg25` | Message 25, write: puts the enemy's action numbers and two timers in the message, then packs two rows of its interest table after them |
| `Enemy_ApplyInterestMsg25` | Message 25, apply: takes a free enemy for the set, gives it the action numbers and timers of the message and unpacks two rows of its interest table |
| `Enemy_WriteGoalMsg30` | Message 30, write: puts the enemy's goal position and hidden step in its set and the message |
| `Enemy_WriteHealthActionMsg33` | Message 33, write: puts the enemy's heading and health in its set, and with its action numbers, two timers and one set byte in the message |
| `Enemy_ApplyHealthActionMsg33` | Message 33, apply: takes a free enemy for the set, gives it the heading, health, action numbers and two timers of the message and returns it (NULL when none is ... |
| `Enemy_ApplyActionPlaceMsg34` | Message 34, apply: takes a free enemy for the set and gives it the action numbers, heading and position of the message; for a set of type 1 it also keeps the ... |
| `Enemy_ApplyPlaceExtraMsg35` | Message 35, apply: as Enemy_ApplyPlaceValueMsg58, for a message that also carries one more byte, which the set keeps |
| `Enemy_WriteActionTargetMsg47` | Message 47, write: puts the enemy's two action numbers, two timers and heading in the message, then its packed position and target (with bit 7 set for an NPC), ... |
| `Enemy_ApplyPlaceRoomMsg51` | Message 51, apply: reads a position from the message into the set, takes a free enemy, puts it at that position in the room variant the message names and ... |
| `Enemy_ApplyPlaceValueMsg58` | Message 58, apply: as Enemy_ApplyPlaceRoomMsg51, for a message that carries one more value, which the set keeps |
| `Enemy_WriteRouteMsg59` | Message 59, write: puts the enemy's position, heading, goal, timer, action numbers and route node in its set and the message |
| `Enemy_WritePlaceActionMsg60` | Message 60, write: puts the enemy's position and heading in its set and the message, with its two action numbers and the interest table; enemy type 43 adds one ... |
| `Enemy_ApplyPlaceActionMsg60` | Message 60, apply: takes a free enemy for the message's position and heading, starts it from the two action numbers, restores its interest table and, for enemy ... |
| `Enemy_WriteHurtMsg62` | Message 62, write: puts the enemy's position, heading, health, step and hit bytes in its set and the message |
| `Enemy_ApplyHurtMsg62` | Message 62, apply: takes a free enemy for a message that starts action 3, gives it the position, heading, health and hit bytes of the message and puts it in ... |
| `Enemy_WriteHitBytesMsg63` | Message 63, write: puts the enemy's position, heading and health in its set, and its health and hit bytes in the message |
| `Enemy_WriteRouteStepMsg65` | Message 65, write: puts the enemy's position and heading in its set and the message, with its timer, two action numbers and route node; enemy type 43 adds one ... |
| `Enemy_ApplyRouteStepMsg65` | Message 65, apply: takes a free enemy for the message's position and heading, gives it the timer and route node, takes the node's position as its goal and ... |
| `Enemy_WritePlaceHealthActionMsg67` | Message 67, write: puts the enemy's position, heading and health in its set and the message, with its four action numbers |
| `Enemy_WriteHitBytesSameAsMsg63` | Does what Enemy_WriteHitBytesMsg63 does, for another enemy type |
| `Enemy_WriteDeadStartBytes` | Puts the enemy's position and heading in its set, sets the health of both to -1 and writes the enemy's step and hit bytes in the message; ... |
| `Enemy_ApplyTargetActionMsg87` | Message 87, apply: takes a free enemy for a message that starts an enemy bound to a player, gives it the position, heading and action numbers, binds it to the ... |
| `Enemy_WriteFollowMsg88` | Message 88, write: puts one set byte and the enemy's target number in the message, then clears the set's follow flag |
| `Enemy_ApplyDeadStartMsg89` | Message 89, apply: takes a free enemy for the set unless it is already in action 4, and starts it in action 4 with the step and hit bytes of the message |
| `Enemy_WriteGoalStepMsg90` | Message 90, write: as Enemy_WriteGoalMsg30, and also puts the enemy's step in the message |
| `Enemy_SetTargetByIdF2` | File 2's copy of Enemy_SetTargetById |

### [item_remove_message_f2.c](item_remove_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006E71D0` | Removes the item the job names from its player's inventory, raises the flag the job's first value names, then ends the job |

### [online.c](online.c)

| Function | What it does |
|---|---|
| `Licker_CheckSavedPose` | Tells whether a licker can glide to the pose another player sent: it has one in action 1 with an allowed step and is more than 10 and less than 500 units away |
| `Licker_EnterStep15` | Puts the licker in step 0x15 of action 1 without saving where it starts |
| `start_substate_a1_and_publish_related_actor_request_candidate` | Starts a request between two actors: the first goes into step 0xA1 of action 1 (sub-step 2 when the other is an NPC), the request is recorded on both and the ... |
| `Char_PickPlayerToHelp` | Picks a player within 100 units that this player can help: one standing, walking or in motion kind 3 that is in danger or dying |

### [online_f2.c](online_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Reaction2B_EnterStepB9` | Reaction 0x2B: puts the character in step 0xB9 of action 1, saves where it starts, picks a random variant and sends its state to the other players |
| `Scr_EndIfF2` | Scr_EndIfF2: room script command end if |

### [online_2.c](online_2.c)

| Function | What it does |
|---|---|
| `initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled` | Clears the 16 extra actors a message uses (each one a full actor record, type 10) and points the message's actor list at them; it does nothing while the ... |

Made by `tools/signs.py`.
