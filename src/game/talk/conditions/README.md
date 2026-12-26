# Conditions

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [talk](..) > **conditions**

**This folder:** Conditions that decide which line or event is allowed.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [conditions.c](conditions.c)

| Function | What it does |
|---|---|
| `condition_compare_actor_unsigned_d14` | Compares a halfword at 0xD14 of an actor with the condition's value, by the condition's operator |
| `condition_compare_actor_unsigned_d16` | Compares a halfword at 0xD16 of an actor with the condition's value, by the condition's operator |
| `condition_compare_indexed_actor_d18` | Compares entry c->arg of the halfwords at 0xD18 of an actor with the condition's value, by the condition's operator |
| `condition_compare_active_other_actor` | Compares the number of other active characters with the condition's value, by the condition's operator |
| `condition_match_fixed_actor_excluded_status_to_operation_byte_candidate` | Talk condition: player arg is still in the game, or, negated, out of it |
| `condition_compare_nonnegative_fixed` | Compares the character p talks to (unkDC2) with the condition's value (operator 0: equal, 1: different); 0 for an NPC that belongs to a player and while p ... |
| `condition_find_nonnegative_linked_target` | Same code as TalkCond_TalksToNpc: the NPC in use that p talks to (unkDC2), compared with val |
| `condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate` | Talk condition: whether event flag arg is set |
| `condition_compare_actor_motion_action` | Talk condition: whether character o's unk54F is the condition's value |
| `condition_compare_global_byte_four_b_ae` | Compares the number of players with the condition's value, by the condition's operator |
| `condition_compare_actor_d32_to_selector` | Script condition: tests whether a byte of the actor equals the condition's argument (or differs, when the condition is negated) |
| `condition_compare_actor_unsigned_d30` | Compares a halfword at 0xD30 of an actor with the condition's value, by the condition's operator |
| `condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate` | Talk condition: whether a character other than me in the same room is within 800 of me by the condition's comparison; the condition's value 0 asks for the ... |
| `condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate` | Talk condition: whether a character other than me in the same room is within 200 of me by the condition's comparison; the condition's value 0 asks for the ... |
| `condition_compare_active_enabled_linked` | Counts the visible actors in the list gEnemyList that are not flagged 1 (unk548) and compares the count with the condition's value, by the condition's operator |
| `condition_compare_indexed_actor_fb0_byte` | Compares byte c->arg of those at 0xFB0 of an actor with the condition's value, by the condition's operator |
| `condition_compare_indexed_actor_d34` | Compares entry c->arg of the words at 0xD34 of an actor with the condition's value, by the condition's operator |
| `condition_compare_indexed_actor_d54` | Compares entry c->arg of the words at 0xD54 of an actor with the condition's value, by the condition's operator |
| `condition_compare_inventory_selector` | Tests whether the actor holds an item of kind c->arg: val 0 asks for none, any other value for one; operator 1 negates it |
| `condition_compare_actor_d33_to_word` | Script condition: tests whether a byte of the actor equals the condition's value (or differs, when the condition is negated) |
| `condition_compare_actor_packed_status` | 1 when the actor's health band and flags packed into one code, with 0x40 for holding an item of kinds 2 to 4, are the condition's value |
| `condition_compare_actor_packed_bit` | As condition_compare_actor_packed_status, with the second packing |
| `condition_compare_actor_bit` | As condition_compare_actor_packed_status, with the third packing |
| `condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate` | As condition_compare_actor_packed_status, with the fourth packing |
| `condition_compare_actor_signed_dcc_word` | Compares a word at 0xDCC of an actor with the condition's value, by the condition's operator |
| `condition_compare_unbounded_byte_bank` | Tests a flag in the byte bank and compares it with the condition's value |

### [conditions_f2.c](conditions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005CB440` | Compares the u16 at 0xD18 of p with val, by the comparison the condition names (==, !=, &lt;, >, &lt;=, >=) |
| `func_005CB4F0` | Compares the u16 at 0xD1A of p with val, by the comparison the condition names (==, !=, &lt;, >, &lt;=, >=) |
| `func_005CB690` | Script condition: counts the other visible actors in this actor's room and compares the count with the record's value by the record's operator |
| `func_005CB9C0` | Script condition: compares the record's value with the character of the player the actor talks to (0xDD2); fails for an NPC (0xDD7 not negative) and for nobody |
| `func_005CBA60` | The same condition as func_005CB9C0, for the second kind of script record |
| `func_005CBB00` | Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not) |
| `func_005CBBB0` | Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not) |
| `func_005CC6C0` | Compares the frame count at 0xD2C of p, in seconds, with val, by the comparison the condition names |
| `func_005CC760` | Compares the frame count at 0xD30 of p, in seconds, with val, by the comparison the condition names |
| `func_005CC800` | Whether byte 0x54B of p is arg (val set), or is not arg (val 0) |
| `func_005CC840` | Script condition: compares the record's value with byte 0x54B of the character the actor talks to (a player by 0xDD2, or an NPC through Npc_FindByModel when ... |
| `func_005CC9D0` | Compares the u16 at 0xD34 of p with val, by the comparison the condition names (==, !=, &lt;, >, &lt;=, >=) |
| `pack_actor_health_d14_and_ba0_status` | Packs a character's state into one number: 0x100 plus its range of the u16 at 0xD18 (below 400, below 600 or above), plus 3, 6 or 9 for its health (below 20%, ... |
| `pack_actor_health_d14` | Packs a character's state into one number: 0x200 plus its range of the u16 at 0xD18 (below 200, below 800 or above), plus 3, 6 or 9 for its health (below 20%, ... |
| `pack_actor_health_d14_and_ba0_hundred` | Packs a character's state into one number: 0x300 plus its range of the u16 at 0xD18 (below 400, below 800 or above), plus 3, 6 or 9 for its health (below 20%, ... |
| `func_005CD590` | Whether p's packed state (its counter at 0xD18 by 300 and 700, its health and its status; 0x40 added when one of the item tests 2, 3 and 4 passes) is val |
| `func_005CD640` | Whether p's packed state (its counter at 0xD18 by 400 and 600, its health and its status; 0x40 added when one of the item tests 2, 3 and 4 passes) is val |
| `func_005CD6F0` | Whether p's packed state (its counter at 0xD18 by 200 and 800, its health and its status; 0x40 added when one of the item tests 2, 3 and 4 passes) is val |
| `func_005CD7A0` | Whether p's packed state (its counter at 0xD18 by 400 and 800, its health and its status; 0x40 added when one of the item tests 2, 3 and 4 passes) is val |
| `func_005CDB80` | Returns 0 |
| `f2_func_005CDB90` | Script condition: whether an active, visible enemy of the record's kind is in the list (those with flag 1 at 0xCB0 do not count) |
| `func_005CDC10` | Script condition: the same test on the high 16 bits of the word |
| `func_005CDC80` | Script condition: compares the record's value with what func_006BBCB0 returns; fails when that is negative |
| `func_005CDD50` | Script condition: compares the record's value with the low 16 bits of the word get_open_file_page returns; fails when there is none (-1) |

### [conditions_2.c](conditions_2.c)

| Function | What it does |
|---|---|
| `TalkCond_Random` | Kind 0xE: a random 0-9 against val (op c->not: ==, !=, &lt;, >, &lt;=, >=) |
| `TalkCond_PartnerState` | Kind 0x16: the state (0xBA0) of the one p talks to (0xDC2: a player, or an NPC by id) |
| `TalkCond_Health` | Kind 0x13: p's health against val (op c->not: ==, !=, &lt;, >, &lt;=, >=) |
| `TalkCond_TimerRunning` | Kind 0: timer arg is running (or not, as val says) |
| `TalkCond_TimerValue` | Kind 1: timer arg (in seconds) against val, while it runs |
| `condition_compare_actor_unsigned_d28` | Kind 0x17: p's 0xD28 in seconds against val (op c->not: ==, !=, &lt;, >, &lt;=, >=) |
| `condition_compare_actor_unsigned_d2c` | Kind 0x18: p's 0xD2C in seconds against val (op c->not: ==, !=, &lt;, >, &lt;=, >=) |
| `TalkCond_TalksToNpc` | Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not) |
| `TalkCond_TalksToPlayer` | Kind 0xA: p talks to the player numbered val (or not) |
| `TalkCond_PartnerFloor` | Kind 0x1A: the one p talks to stands on floor kind val (0x54F) |
| `TalkCond_PartnerHealth` | Kind 0x14: the health of the one p talks to (read as a player's even for an NPC) against val |
| `TalkCond_HasItem` | Kind 2: p has item arg (or not, val 0) |
| `TalkCond_InRoom` | Kind 0x10: p's room is val (or not) |
| `TalkCond_State` | Kind 0x15: p's state (0xBA0): 0 fine (none of 0xB3), 1, 2, 4 0x10, 5 0x20, 6 0x80 (or not) |
| `TalkCond_CommandTarget` | Kind 0x30: the character of the other player p's 0x80 talk command names is val (or not) |
| `TalkCond_CharacterNear` | Kind 0x2C: whether another character in p's room is within (op c->not) arg across the floor; val 0 asks for none |
| `TalkCond_ThingWithin800` | Kind 0x11: whether a (shown, test_actor_c94_bit8_clear) thing is within (op c->not) 800 of p across the floor, as val says |
| `TalkCond_ThingWithin` | Kind 0x12: whether a (shown, test_actor_c94_bit8_clear) thing is within (op c->not) arg of p across the floor, as val says |
| `TalkCond_TalkCommand` | Kind 0x2E: p's talk command (0xDA9) is val (or not); none, or 0x80 ones, never |
| `TalkCond_Check` | A talk (or event) condition (8 bytes: its kind first) for p: each kind's check; 0xFF is always true |

### [conditions_3.c](conditions_3.c)

| Function | What it does |
|---|---|
| `S32Val` | Reads a value through a call so the original's load order comes out (see the match notes) |
| `AddHealthBand` | Adds the health step to a code: none below 2 percent, then 3, 6 or 9 up to 20, 50 and above |
| `pack_actor_health_d14_and_hundred` | Packs the actor's health band and a few flags into one code |
| `pack_actor_health_d14_hundred` | Packs the actor's health band and a few flags into one code (second variant) |
| `pack_actor_health_hundred` | Packs the actor's health band and a few flags into one code (third variant) |

### [conditions_4_f2.c](conditions_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005CB7D0` | Talk condition: compares the number of other characters in the game with val, as `not` says |
| `func_005CCA80` | Talk condition: whether the distance to another character in the speaker's room compares with 800 units as `not` says; the other way round when val is 0 |
| `func_005CCC30` | Talk condition: whether the distance to another character in the speaker's room compares with 200 units as `not` says; the other way round when val is 0 |

### [conditions_5_f2.c](conditions_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `check_health_percent_condition` | Script condition: compares the actor's health percentage with the record's value by the record's operator (equal, not equal, less, greater, at most, at least) |
| `check_target_health_condition` | Script condition: compares the health percentage of the character the actor talks to (a player by its place, or an NPC) with the record's value by the record's ... |
| `check_visible_actor_count_condition` | Script condition: counts the visible actors in the list that are not flagged 1 and compares the count with the record's value by the record's operator |

### [conditions_partner_and_health_port_f2.c](conditions_partner_and_health_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TalkCond_Random` |  |
| `TalkCond_PartnerAction` |  |
| `TalkCond_Health` |  |
| `TalkCond_TimerRunning` |  |
| `TalkCond_TimerValue` |  |
| `condition_compare_actor_unsigned_d28` |  |
| `condition_compare_actor_unsigned_d2c` |  |
| `TalkCond_TalksToNpc` |  |
| `TalkCond_TalksToPlayer` |  |
| `TalkCond_ListenerMotionKind` |  |
| `TalkCond_PartnerHealth` |  |
| `TalkCond_HasItem` |  |
| `TalkCond_InRoom` |  |
| `TalkCond_State` |  |
| `TalkCond_PartnerState` |  |
| `TalkCond_CommandTarget` |  |
| `TalkCond_CharacterNear` |  |
| `TalkCond_ThingWithin800` |  |
| `TalkCond_ThingWithin` |  |
| `TalkCond_TalkCommand` |  |
| `TalkCond_Check` |  |
| `TalkCond_CheckF2` | Whether condition c of a line of talk holds for p: by its kind (c[0]), with five kinds File 1 does not have (0x31 to 0x35: an enemy kind in the room, the open ... |

### [pack_actor_health_status.c](pack_actor_health_status.c)

| Function | What it does |
|---|---|
| `AddHealthBand` | Adds the health band to a status class: nothing under 2 percent, then 3, 6 or 9 from 2, 20 and 50 percent |
| `pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate` | Packs the actor's counter class (thresholds 300 and 700), health class (thresholds 2, 20 and 50) and status bits into one value |

Made by `tools/signs.py`.
