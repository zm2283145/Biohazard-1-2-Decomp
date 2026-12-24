# Room items

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **room items**

**This folder:** Items lying in the room: setting them up, placing and drawing them.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [room_items.c](room_items.c)

| Function | What it does |
|---|---|
| `ItemSlot_ClearAll` | Clears the item slots, the item types and their tables, and the picked-up bits |
| `ItemSlot_New` | A free item slot (not 0), set up for item id at place |
| `Item_LoadPlacesOnline` | Placements, online: per spot three picks {id, count, weight %} |
| `Item_LoadPlacesOffline` | Placements, offline: one {id, count} per spot (table 0x10 + difficulty) |
| `Item_LoadRoomFile` | The room's item file: {types, spots, gItemTypeProps}, each {offset, count} |
| `Item_LoadTypes` | Item types: {3, n, m, k, offsets of n \* 0x18 (gItemInfo), n \* 4, k \* 4, m \* 2} |
| `Item_LoadSpots` | Item spots ({3, n, n spots}): each fills the slot placed at its place |
| `copy_counted_resource_property_rows` | Copies p's {count, count 8-byte entries} to gItemTypeProps |
| `Item_GiveNpcItems` | Gives each player running an NPC model (below 0x99) the item D_006EF550 lists for it |
| `ItemObj_New` | A new thing for item id |
| `ItemObj_RemakeRoom` | The room's item things again (from the slots), and the items lying in this scenario |
| `ItemSlot_MakeObj` | Makes the thing of the item lying in slot e (again): placed, raised by its type or with its own pose (D_006EF3A0), and its collision |
| `ItemSlot_GetCorners` | Item e's footprint corners in the room (its shape turned by its heading, at its place) |
| `ItemSlot_MakeArea` | (Re)makes item e's pick-up area |
| `find_logical_resource` | The slot of the item at place (> 0) |
| `ItemPlace_Restore` | The item at place is placed again (flag 1, not 0x200000): its thing made if it hasn't one |
| `ItemPlace_Take` | The item at place is taken: no longer placed, its thing and its (unk20) gone |
| `ItemSlot_NewOwned` | A new item id (count of it) that character who holds |
| `ItemPlace_Show` | The item at place: shown (lying here: its thing made) |
| `enable_resource_alternate_create` | The item at place is placed again (flag 1) and, lying in this room, gets its pick-up area |
| `ItemPlace_IsTaken` | Whether the item at place has been taken |
| `ItemSlot_Free` | Frees slot i (flag 0x20000000: gone) |
| `Item_TakeFromHolder` | Item id is taken from whoever holds it (players 0-3, then NPCs) |
| `ItemPlace_SetGlint` | Flag 0x800 (0x400) of the item at place, and of its thing |
| `ItemPlace_SetNoGlint` | Sets or clears flag 0x400 (which stops the glint) of the item at place and its thing |
| `ItemPlace_PutBack` | The item at place is put (back) here: its thing made if it lies in this room |
| `ItemObj_GetTypeFlags` | The item type flags of mask that item thing o's type has |
| `ItemObj_UpdateGlint` | An item thing's glint (not for ids 0x12C-0x12E and 0x27A6): when its wait runs out it shines for 4 frames at its point (or off it by unk218 along rot), then ... |
| `ItemObj_Update` | Each frame of an item thing: a held one shows only while its holder is drawn in our room (and is put away when the holder is gone); a lying one glints (flag ... |
| `test_resource_contact_actor_selector_and_expected_boolean_candidate` | Whether character o passes zone test z (0 anyone, 1 player number, 2 character; z->want says whether it must match) |
| `Item_CanTake` | Whether character who (players 0-3, NPCs 4 on) may take item slot item: not a one-of-a-kind (0x8000000) it has, nor (scenario 0x23) one of the 0x34BC-0x34BE ... |

### [room_items_f1.c](room_items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `render_queued_resource_instance_with_position_state_candidate` | Draws a queued effect with the lighting it needs: a white copy of the first light, or the lights nearest it |
| `publish_actor_resource_contact_candidate_and_height_band_candidate` | Sets the pending pick-up and its height band on the character in an item spot |
| `allocate_resource_instance_with_delayed_update_callback_candidate` | Starts an item thing for model id with a delayed update, its animation frame halved at the game's slow speed |
| `rebind_resource_instance_content_and_indexed_blocks_candidate` | Points an item's thing at an item id: its update function and its bone matrices from the room's model |

### [room_items_f2.c](room_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `render_queued_resource_instance_with_position_state_candidate` | Draws a queued effect with the lighting it needs: a white copy of the first light, or the lights nearest it |
| `func_00565220` | Makes the thing of an item in a room: model id, update func_005677F0, its animation at `frame` (half of it at 30 frames a second), and x for func_005B1910 |
| `func_005657C0` | Clears the room's item tables for a new scene: the items, the item type and combination tables, the 0x81 default values (0x32 each), and the fact words; then ... |
| `func_00566D90` | Empty function |
| `allocate_resource_instance_with_delayed_update_callback_candidate` | Makes the thing of an item that starts later: model id, update activate_delayed_resource_instance_only_at_exact_zero_counter_candidate, its animation at ... |
| `rebind_resource_instance_content_and_indexed_blocks_candidate` | Points an item's thing at an item id: its update function, and its model's block set (File 1 finds the model's root and copies its bone matrices instead) |

### [room_items_2.c](room_items_2.c)

| Function | What it does |
|---|---|
| `initialize_scenario_resource_records_tables_and_actor_grants_candidate` | Clears and reloads the scenario's item slots (offline or online), gives free items their count and gives the NPCs their items |
| `release_marked_instance` | Takes a marked item object (flag 0x40000000) out of its slot and frees the slot when it is empty and may be freed |
| `activate_delayed_resource_instance_only_at_exact_zero_counter_candidate` |  |

### [room_items_3.c](room_items_3.c)

| Function | What it does |
|---|---|
| `render_or_enqueue_active_resource` | Draws the effects (0x250-byte objects): queued by distance, seen only by their owner, or lit by a white copy of the first light |

### [room_items_4_f2.c](room_items_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_CanTake` | Tells whether player or NPC `who` may pick up the item slot: the slot must be in use, the holder must not already carry a flagged copy, and the scene's ... |

### [room_items_5_f2.c](room_items_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReloadRoom` | Reloads the room's item data: runs the loader func_00565CF0 or func_00565B10 for the current room (by is_session_offline), then the item file's, and, when bit ... |
| `Item_LoadRoomFile` | Loads the room's item data file (by the image decoder in mode 0, from the scenario archive otherwise) and hands its three tables (item types, item spots, ... |
| `func_005677F0` | Counts a timer down and, when it reaches zero, switches the entry to its next update routine |

### [room_items_6_f2.c](room_items_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00565B10` | Loads the room's random placement file for a random variant and, for each group of three {id, count, weight}, rolls once and creates the one entry its weight ... |
| `func_00565CF0` | Loads the room's fixed placement file and creates an item slot for every entry that names an item; stops when the slots run out |
| `func_00566DA0` | In scene 0xF, counts down each item 0x2CF7 that lies in a room and runs func_0058A830 on it at 0 while the session is up |

Made by `tools/signs.py`.
