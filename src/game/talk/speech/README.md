# Speech

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [talk](..) > **speech**

**This folder:** Choosing, saying and showing spoken lines.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [speech.c](speech.c)

| Function | What it does |
|---|---|
| `Talk_CheckInput` | NOT USED BY FILE 2: its own is in game/talk/speech/talk_start_and_choose_f2.c |
| `Talk_Update` | Each frame: our player (online: each) asks to talk or not (a computer partner by its unk1098), then the kind-3 entries, every character's talking, and the ... |
| `Talk_FindTalker` | The one talking (which: 1 the player, 2 the NPC) as model, when its 0xDC7 >= 0 is a |
| `S32Val` | Read through a call so the value is added last |
| `Talk_GetEntry` | Talk entry i of character who (8: the room's own, slot 4), from the room's speech data |
| `Talk_CheckEntry` | Whether talk entry e may be said by p: its conditions (anded or ored as e->ops say), not blocked by its entry for p's character, and (unk3 2) not said to this ... |
| `Talk_RunKind3` | Runs our character's kind-3 talk entries |
| `Talk_FindListener` | Who p talks to: the nearest shown character or NPC in front of it (within a quarter turn each way) in its game, unless the last one (unkDC5) is still within 300 |
| `read_selected_active_spk_metadata` | For our own player: unkA of the talk entry asked for (D_0071956A), else 0x63 |
| `Talk_PickReply` | Replies (kind 6): the first p's character may give now; 1 if it is to talk |
| `Talk_ChooseSpeech` | Says the first talk picked (gTalkWork.unkC4, by kind; kind 3 not for NPCs) that is due and whose listener can hear; once-only talks are used up |
| `Talk_Answer` | p answers o when o's last talk was to p (or to everyone): with one of the kind-4 entries o's talk lists as its replies |
| `Talk_AnswerLast` | Whether p answers someone who talked to it: our player answers the last talker (others answer us); NPCs answer unkB8, then unkB4 |
| `Talk_UpdateChar` | Each frame, character p's talking: its timers, and when it asks to talk (Talk_CheckInput), picks what to say: a reply, a call, or one of its entries |
| `return_without_actor_spk_trigger_side` | Empty (called with 1 or 2 by Talk_SayPicked) |
| `Talk_SayPicked` | Each frame after the talk is picked: says it (Talk_StartSpeech) when one was chosen; our player then waits a second (half online) before the next |
| `Speech_Alloc` | A free speech (marked in use, reset), or NULL |
| `Talk_ApplyFlags` | Applies the eight flag changes text kind lists in the speech data (top bit: set, else clear) |
| `Talk_StartSpeech` | Starts p's chosen talk entry (0xDB4) as a speech: near enough our player (800, a room apart only within 200 in height), its text from the room's speech data ... |
| `Talk_FindLine` | The start of line n of text |
| `Talk_GetLineLength` | The bytes of a line (to its end, '\n' or '\r') |
| `check_code` | 0 for the first byte of a two-byte (Shift-JIS) letter, else 1 |
| `Speech_Update` | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 ... |
| `Speech_Queue` | Puts a speech entry in a channel's queue of 16, keeping it ordered by timer |
| `Speech_UpdateAll` | Each frame (not in a replay of a message): ages the speeches, queues them per channel, keeps the one with the highest age on each and plays it, noting who ... |
| `Talk_CountSaid` | Counts how long each talk entry has been going (0 once it stops) |
| `Talk_IsSpeaker` | Whether one of the two speaking now (gTalkWork.unkB8, unkB4) is character id (by == 0) or the NPC of model id (+ 1) |
| `find_or_claim_first_free_spk_history` | Puts id in D_00717B20 unless it is there already: into the first free (negative) entry |

### [speech_f1.c](speech_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate` | After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every channel is past its last key it ends, writing ... |
| `bind_actor_or_common_spk_subtables` | Player slot's motion file p (kind 0: its two parts by the offsets at 0x10 and 0x14) |
| `choose_speech_history_key` | Makes the new speech the current history key when it was used less, or as often with a lower key |

### [speech_f2.c](speech_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `S32Val` |  |
| `func_00692860` | Reads the current room's entry of a table in the room script: Options.script + 0x60 holds offsets to rows, ending in -1, and the byte at 0x490105 picks the row |
| `func_00692990` |  |
| `func_00692AA0` | Resets the talk state: clears the talk table, the auxiliary record pool, marks the 32 speech history keys and the 1000 pool slots unused, zeroes both counters ... |
| `func_00692B90` | Resets the talk state: clears the auxiliary record pool, marks the 32 speech history keys and the 1000 pool slots unused, zeroes both counters and clears the ... |
| `func_00692D90` | Picks a random id for the actor: one of six when it carries the value at 0xBC8, one of three when the third argument is a real value, otherwise the table entry ... |
| `func_00693B50` | Runs the actor's func_00693D30 update: in mode 2 when byte 0xDD0 was raised, which it clears, and in mode 1 otherwise |
| `func_006946F0` | Looks through the 3000 talk entries of the local player's character kind and, for each real one of kind 3, passes it to func_00694970 and then chooses the ... |

### [speech_2.c](speech_2.c)

| Function | What it does |
|---|---|
| `tick_spk_text_task` | Task for a spoken line: waits its delay, shows the line and holds it for its time; ends early when the speaker display is switched off |
| `func_00685280` | Clears the scene's work tables and each player's counters |
| `reset_scene_auxiliary_work_pools` | The same without clearing gTalkWork |
| `zero_scene_auxiliary_sixteen_record_pool` | Clears the scene's auxiliary pool of sixteen records and its two lists |
| `copy_selected_spk_history_key_into_pending_category_three_candidate` | Copies the speaker key at 0x7195A4 to the one the history functions use |
| `increment_selected_spk_history_counter` | Counts one more use in the selected speaker's history, up to 9999 |
| `remove_text_bank_messages` | Removes the queued messages of every line of entry n of text bank 0 or 1, or (mode 2) of the one line the id resolves to |
| `draw_text_bank_entries` | Queues every line of entry d->n of text bank 0 or 1, one gap below the last, or (mode 2) the one line the id resolves to; returns the entry's table of line ... |

### [speech_2_f2.c](speech_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ClearBytes` |  |
| `tick_spk_text_task` | Task of a delayed text display: waits the delay, applies the bank's layout, keeps the text up for its timer, and ends the task early when the global flag byte ... |
| `tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate` | Drives a model slot's matrix from ten scripted curves (three rotations, a position offset and a sound on the last channel), and ends once every curve has ... |
| `func_006927D0` | Keeps where a loaded motion file p is for slot: its two tables (at the offsets in 0x10 and 0x14) for kind 0, the file itself otherwise; then notes which slot ... |
| `func_00693D30` | Empty function |
| `choose_speech_history_key` | Makes the new speech the current history key when it was used less, or as often with a lower key |

### [speech_3.c](speech_3.c)

| Function | What it does |
|---|---|
| `set_scene_auxiliary_work_bit_by_signed_index_candidate` | Script flag n on |
| `clear_scene_auxiliary_work_bit_by_signed_index_candidate` | Script flag n off |
| `lookup_scene_auxiliary_resource_index` | likely: Script_GetSceneVariant (high; the scene variant from script table 0x18; not applied: the main executable calls it) |

### [speech_4.c](speech_4.c)

| Function | What it does |
|---|---|
| `adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate` | Queues an entry of the text bank with its lines 0x16 apart, then applies its extra commands |

### [speech_5_f1.c](speech_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate` | After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every channel is past its last key it ends, writing ... |
| `tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate` |  |

### [speech_port_f2.c](speech_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Talk_CheckInput` |  |
| `Talk_Update` |  |
| `Talk_FindTalker` |  |
| `Identity_S32` | Gives back the number it is handed |
| `Talk_CheckEntry` |  |
| `Talk_RunKind3` |  |
| `Talk_FindListener` | Picks who character p talks to: the nearest shown player or non-player character in its room, less than 100 game units away and within 135 degrees each side of ... |
| `read_selected_active_spk_metadata` |  |
| `Talk_PickReply` |  |
| `Talk_ChooseSpeech` |  |
| `Talk_Answer` | Character p answers o when o's last line was to p (or to everyone): checks the kind-4 lines (replies) that o's line lists and chooses one |
| `Talk_AnswerLast` |  |
| `Talk_UpdateChar` |  |
| `return_without_actor_spk_trigger_side` |  |
| `Talk_SayPicked` |  |
| `Speech_Alloc` |  |
| `Talk_ApplyFlags` | Sets or clears the eight talk flags that a line (kind) lists in the speech data |
| `Talk_StartSpeech` |  |
| `Talk_FindLine` |  |
| `Talk_GetLineLength` |  |
| `check_code` |  |
| `Speech_Queue` |  |
| `Speech_UpdateAll` |  |
| `Talk_CountSaid` |  |
| `Talk_IsSpeaker` |  |
| `find_or_claim_first_free_spk_history` |  |

Drafts that do not match the game yet: `Speech_Update`.

### [speech_update_f2.c](speech_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Speech_Update` | Runs what someone says for a frame: fades a line in, shows its letters one by one, some of them spoilt for one who talks badly, and fades it out for the next |

### [talk_choice_conditions_f2.c](talk_choice_conditions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Talk_CheckEntryConditions` | Joins the six conditions of a line of talk with and / or, and notes the line for its slot when it may be said: not one that is used up or was answered too often |

### [talk_start_and_choose_f2.c](talk_start_and_choose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S32` | Returns its argument unchanged |
| `Talk_ApplyFlags` | Sets and clears the talk bits that go with line `kind`, up to eight of them |
| `Talk_Silence` | Forgets what the character was about to say |
| `Talk_GetEntryF2` | The talk entry for speaker `kind` (8: the room's own) and line `index`, from the second table when `second` is set; NULL when there is none |
| `Talk_StartSpeech` | Starts the speech that the character has picked, when it is near enough to ours to be heard |
| `Talk_CheckInput` | Reads the right stick: which of four ways to talk our character is to use |
| `Talk_UpdateChar` | Runs the talk of one character: its timers, whom it talks to, and an answer, or a line of its own that fits |
| `Talk_ChooseSpeechF2` | Chooses a line of the kinds that were found, the first kind first, and marks it as said |

### [talk_update_f2.c](talk_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Talk_Update` | Once a frame: what our characters say by the buttons and the others by what was sent, then the next line of every character and NPC. Runs when Game_UpdateFrame ... |

Made by `tools/signs.py`.
