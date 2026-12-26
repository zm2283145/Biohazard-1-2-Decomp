# Game flow

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **game flow**

**This folder:** Starting a game, changing rooms, event flags, record points, the results.

Built into GAME.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [flags_and_messages/](flags_and_messages) | Event flags, and asking for a line of text | 36 |
| [game_setup/](game_setup) | Starting a game, loading and releasing models, messages | 61 |
| [messages/](messages) | Messages (the cutscenes that play when players change rooms): loading, playing and their actors | 49 |
| [room_change/](room_change) | Changing rooms, and the results screen | 80 |

## Files here

### [door_zones.c](door_zones.c)

| Function | What it does |
|---|---|
| `has_bit` | Tells whether a word of door flags has a door's bit |
| `Zone_OnDoorTouched` | Works out what a door without another side does when someone touches it: the character's action, whether the door opens, and where the character stands |
| `collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate` | Works out what a door between two rooms does when someone steps up to it: like Zone_OnDoorTouched, but the lock is changed on both sides, and a player who ... |

### [play_phase_f2.c](play_phase_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_RunPlay` | Runs a frame of play: the game, or only the menus over it; goes to the status phase, or leaves play when the scenario ends, a message is up or the game is left |

### [record_log.c](record_log.c)

| Function | What it does |
|---|---|
| `clear_record_log` | Empties the record log: clears every node and puts all of them back on the free list |

### [records.c](records.c)

| Function | What it does |
|---|---|
| `TestBit` | The same test as BIT through a word pointer: the event conditions use one form for the items' flags and the other for the scene flags |
| `test_event_condition` | Whether one of event e's two conditions holds now: always (0), an item held by this player (2, 7, 12), a scene flag (3, 4, 13, 14), a flag bank bit (5), the ... |
| `alloc_record_node` | Takes a free node, clears it and adds it to the end of the log; NULL when none is free |
| `drop_low_level_records` | Makes room in the log: raises the dropped level by one (up to 9) and releases every record at or below it, the lowest levels first |
| `log_event_record` | Logs event id at the time played so far, at level 9 |
| `Log_EventRecordWithValues` | Logs event id now with two values, unless the log already dropped its level |
| `award_scenario_event` | Marks event e done and adds its points to the score |
| `func_0034B260` | Once a frame: the scenario's events whose two conditions hold now, awarded once |
| `trigger_scenario_event` | The scenario's second event table, when something calls for op: awards its events with condition 1 on op |
| `release_record_node` | Takes n out of the log's list and back among the free nodes; 0 when all of them are free already |

Made by `tools/signs.py`.
