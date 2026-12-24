# Character select

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **character select**

**This folder:** Character select: the lookups behind the select screen and the record pages.

Built into SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

See also:

- [src/menus/title_screen](../title_screen): the offline select screen is in title.c
- [src/online/lobby/rooms_and_floors](../../online/lobby/rooms_and_floors): choosing a character online

## Files here

### [chardata_path_tables_f2.c](chardata_path_tables_f2.c)

**File 2 only.**

### [custom_actor_tables_f1.c](custom_actor_tables_f1.c)

**File 1 only.**

### [enemy_type_tables_f1.c](enemy_type_tables_f1.c)

**File 1 only.**

### [enemy_type_tables_f2.c](enemy_type_tables_f2.c)

**File 2 only.**

### [held_curve_tables_f1.c](held_curve_tables_f1.c)

**File 1 only.**

### [held_curve_tables_f2.c](held_curve_tables_f2.c)

**File 2 only.**

### [npc_asset_tables_f1.c](npc_asset_tables_f1.c)

**File 1 only.**

### [npc_asset_tables_f2.c](npc_asset_tables_f2.c)

**File 2 only.**

### [scores_stats_and_restore.c](scores_stats_and_restore.c)

| Function | What it does |
|---|---|
| `func_0034B080` | Finds the pair in D_00358EE8 whose second byte is x and returns its first byte; -1 when there is none |
| `func_0034B0C0` | Finds the pair in D_00358EE8 whose first byte is x and returns its second byte; -1 when there is none |
| `func_0034BBC0` |  |
| `func_0034CA70` | 0 only while D_00389696 is set, record 4 is chosen and file 1's second count for it is 1 |
| `func_0034CAD0` | The other score: calc_scenario_score's sum scaled by D_00359B50, D_00359B70, the flags, the time factor of k, and D_00239CF0 while gGame.unkC6 bit 0, rounded |
| `calc_scenario_score` | The scenario's score: points, 10 a fact (and 500 while D_00389696), scaled by D_00359B60, the time factor of k and a bonus, rounded |
| `get_slot_share_percents` | Each slot's share of gScoreRecords.unk18 in percent into out[1..7]; out[0] gets what is left of 100 |
| `func_0034CF90` | How many players are in play (none unless D_00389696 is set) |
| `func_0034D020` | Save file n's ratio of its 48 records' second counts to their first ones, in percent |
| `can_show_player` | Whether player p may be shown: not while Char_IsOutOfGame or status bit 0x80 (File 2: 0x20) holds, unless flag 0x20000000 is set |
| `Plays` | The sum of file n's records' first counts |
| `func_0034D120` | File n's eight unk1C88 tallies as percentages into out[1..7]; out[0] gets what is left of 100 |
| `func_0034D2B0` | File n's nine unk1CD0 counts, each in percent of the sum of its records' first counts |
| `func_0034D3C0` | File n's four unk1CAC tallies as percentages of their sum |
| `func_0034D4C0` | File n's unk1CA8 over the sum of its records' first counts, at most 100 |
| `func_0034D570` | The percent of the scenario's events found (gScoreRecords.found); 100 when it has none |
| `func_0034D610` | How much of scenario n's item list is found, in percent |
| `are_all_items_found` | Whether every item of every scenario (five) is found |
| `get_play_time_factor` | The factor of the time played (frames) for mode and k: the band is the first whose time it reaches |
| `func_0034D9C0` | Fills the got list (D_0035D370) at the end of a game from the system save: the descriptions seen in whole groups, which characters and record slots have ... |
| `add_found_documents_to_save` | Finds the documents the items got show, flags in D_003896A8 the ones new to the system save, and adds them to it |
| `restore_saved_players` | Takes the first three players and the scene flags back from the saved game state |
| `restore_saved_world` | Takes the rest of the saved game state back: the flags, the room's things, enemies, items, doors and the three players' unk3A |
| `capture_game_state` | Puts the whole game state into gSuspendedGame: the flags, the rooms' entry states and timers, the records, the first three players, the room's things, the ... |
| `copy_record_log` | Copies the record log into D_008B4C40 (D_0023C28C entries); of its entries with id 0x26 only the last, put at the end |

### [submain_const_tables_f1.c](submain_const_tables_f1.c)

**File 1 only.**

### [submain_const_tables_f2.c](submain_const_tables_f2.c)

**File 2 only.**

### [submain_extra_tables_f1.c](submain_extra_tables_f1.c)

**File 1 only.**

### [submain_extra_tables_f2.c](submain_extra_tables_f2.c)

**File 2 only.**

### [submain_ptr_tables_f1.c](submain_ptr_tables_f1.c)

**File 1 only.**

### [submain_ptr_tables_f2.c](submain_ptr_tables_f2.c)

**File 2 only.**

### [submain_table_data_f1.c](submain_table_data_f1.c)

**File 1 only.**

### [submain_table_data_f2.c](submain_table_data_f2.c)

**File 2 only.**

### [time_band_tables_f2.c](time_band_tables_f2.c)

**File 2 only.**

### [unlock_step_tables_f1.c](unlock_step_tables_f1.c)

**File 1 only.**

### [unlock_step_tables_f2.c](unlock_step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
