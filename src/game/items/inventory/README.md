# Inventory

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **inventory**

**This folder:** Carried items: picking up, swapping, using up, sending to other players.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [carried_items_and_combining.c](carried_items_and_combining.c)

| Function | What it does |
|---|---|
| `ItemSlot_RemoveObj` | Removes item slot i's thing and pick-up area |
| `ItemSlot_PutAway` | Takes item slot i out of play: ItemSlot_RemoveObj, and flag 0x20000 cleared |
| `Combine_TopUp` | Combine kind: b's count tops up a's stack; 1, or 3 when b is used up (0: a is full already) |
| `func_00587F40` | Combine kind (File 2 only): b adds 8 to a's stack, up to a full one, and is used up (3); 0 when a is full already |
| `func_0058A890` | Takes the item in slot i out of the room when it is one of the three single-use ids (0x2CF7, 0x2B01, 0xA1) |
| `Combine_ChangeUseUp` | Combine kind: a becomes item arg, b is used up (3) |
| `Combine_ChangeKeep` | Combine kind: a becomes item arg, b stays (1) |
| `Item_FindCombine` | How items a and b combine (and its arg): character 4 carrying both has her own ways for some (classify_owner_inventory_199_special_resource_recipe_candidate); ... |
| `apply_owner_bank199_recipe_and_destroy_second_candidate` | Spends one of the herb case's charges (item 0x199) in the owner's inventory, turns a into item arg and uses b up; 3 when it did |
| `Item_GetCombineKind` | How item slots ia and ib combine (Item_FindCombine); 0 when either is empty |
| `Item_Combine` | File 2 still lacks names for three of the functions it calls |
| `ItemSlot_UseUp` | Uses up the carried item in slot i (ItemSlot_RemoveObj, and its thing) |
| `ItemSlot_ShowInHand` | Shows the carried item in slot i in its holder's hand (its thing, flag 0x20000); the thing |
| `ItemSlot_PickUp` | Player who picks up the item in slot i: 2 if Item_CanTake says no; else it's carried (its thing and collision go), 1 |
| `ItemSlot_Remove` | Removes item slot i: an owned one through ItemSlot_UseUp; else frees its room object and unk20 and clears the slot |
| `Combine_MergeStacks` | Combine kind: two stacks of one item become one (a filled first, the rest left in b); 1, or 2 when b is emptied and removed |
| `Combine_ChangeRemove` | Combine kind: a becomes item arg and b is removed (2) |
| `ItemSlot_TypeInfo` | Slot e's item type (the empty one, gItemInfo[0x80], for none) |
| `consume_matching_primary_inventory` | Uses one of the item the actor holds in its four hand slots when the item can be used up, and tells the others |
| `destroy_first_matching_inventory_content` | Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot |
| `transform_resource_to_template_half` | Turns an item slot into the item named in its type when its type allows it; returns 1 if it did |
| `replace_depleted_owned_resource` | Turns a used-up item into its replacement item with a full count, plays a sound and returns 1 |
| `remove_resource_id_and_regroup_auxiliary_list_candidate` | Takes id out of bank's list of 8 resource ids and regroups the rest by kind (4 kinds, at most 12 kept) |
| `regroup_active_auxiliary_resource_list_and_return_count_candidate` | Regroups bank's 8 resource ids by kind (kinds 3 down to 0, at most 12) and returns how many there are |
| `Item_AppendOwnedToBank` |  |

### [inventory.c](inventory.c)

| Function | What it does |
|---|---|
| `recreate_resource_instance` | Rebuilds the item object of a slot: removes the old one, creates a new one and copies the slot's flags; returns it or NULL |
| `deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate` | Deploys a type 0x3201 item when fewer than 11 type 0x3200 items are live; returns 4, or 0 when it did not |
| `test_owned_resource_use_by_template_flag_priority_candidate` | Whether the held item in a slot may be used, by the test for its type's flag (4, 1, 8, 0x40, the first one set) |
| `merge_matching_owned_pair_unless_either_at_capacity_candidate` | Puts b's count onto a when both hold the same item and neither is full |
| `swap_pair_quantities` | Swaps the counts of two item slots when b is not full and a is not empty; always 1 |
| `fill_first_quantity` | Moves as much of the second slot's quantity as fits into the first; returns 0 if nothing moved, 1 if some moved and 3 if the second slot was used up |
| `replace_pair_content_with_reverse_type14_followup_candidate` | Turns item a into id; when b combined with it then gives result 0x14, b turns into what that names |
| `apply_active_resource_pair_recipe_types_three_four_candidate` | Tries to combine two active item slots by their recipe: merges the stacks or changes and removes one; returns the result |
| `transfer_resource_quantity` | Moves up to amount of src's count to dst, as far as dst has room; returns 0 when nothing moved, 1 when some did and 3 when that used src up |
| `swap_positive_resource_quantity` | Swaps the counts of two item slots when a is not full and b is not empty; returns 1 when it did |
| `transfer_resource_quantity_to_capacity` | The same as transfer_resource_quantity |
| `use_resource_instance` | Uses up one of an item slot's quantity (unless free use is on) and sets up its use vectors; returns 0, 1 when used up, or 2 |
| `configure_resource_instance_use_vectors` | Sets the flags and two vectors of an item object that is being used |
| `start_item_action_nine` | Puts a room item where its holder stands, 90 units up, sets its byte 0x2C to 9 and makes its area |
| `lookup_resource_compatibility_type_and_extra_halfword_candidate` | Looks up a combination for the item and the given partner id; returns its result type and writes its extra value |
| `get_content_property_zero_scaled` | The same for the unsigned property at 0, over 100; 0.5 for ids out of range |
| `get_content_property_unsigned_half_two` | Returns the halfword at 2 of the property record of an item type, found from the item id (ids of 10000 and up map to 500 plus the last two digits) |
| `get_content_property_unsigned_half_four` | Returns the halfword at 4 of the property record of an item type, found from the item id (ids of 10000 and up map to 500 plus the last two digits) |
| `get_content_property_signed_half_six` | Returns a content's signed property at 6 in gItemTypeProps, over 100 (ids from 10000 up map to 500 + id % 100); 0 for ids out of range |
| `route_resource_operation_message_with_xyz_candidate` | In an online session, sends a type 9 message with an item slot, two operation bytes and a position |
| `dispatch_routed_resource_operation` | In an online session, runs the item operation (use, transform, remove, convert) for the player the message names |
| `remove_type3200_and_route_operation_four_candidate` | Frees an item slot if it holds a type 0x3200 item and passes operation 4 on for it |
| `release_and_destroy_resource` | Takes the object of an item slot out and frees the slot when it holds a type 0x3200 item |
| `find_unowned_flagged_resource_id_by_group_and_content_candidate` | Returns the first active, unowned, flagged item slot of the given group and content, or 0 when there is none |

### [inventory_f1.c](inventory_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ClassifyUse` | The use result of an item from its type flags: 1 for the usable kinds, 2 otherwise |
| `update_resource_quantity_cost_and_classify_use_result_candidate` | Takes the use cost off an item's count (more for some characters) and classifies the result: 3 when it ran out, 1 when its type is used up, else 2 |
| `replace_first_content_and_redistribute_pair_quantities_candidate` | Gives a the item and as much of b's count as a full stack holds; a's old count goes to b as the item matching a's old id (0x17-0x1B), or the overflow stays in ... |
| `consume_or_transform_resource_by_template_flags_candidate` | Uses up one of the item in the slot, or turns the item into the one its type names |
| `apply_owned_resource_quantity_pair_operation_candidate` | Moves quantity between two owned items according to how they combine; returns what the transfer returned |

### [inventory_f2.c](inventory_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00588340` | Moves up to a given amount from one item slot to another within the second slot's capacity; returns 0, 1, or 3 when the source is used up |
| `func_00588F90` | Uses the item once: some turn into another item, some count down and go when empty |
| `func_00589150` | Takes a carried item away for good, counting it for the player when it is the counted one |
| `func_00589890` | Returns unk2 of the gItemTypeProps entry for an item id (ids from 10000 on use 500 plus their last two digits); 0 when the id has none |
| `func_00589920` | Returns unk4 of the gItemTypeProps entry for an item id (ids from 10000 on use 500 plus their last two digits); 0 when the id has none |
| `func_0058A4D0` | The point in front of the actor where an item is put down, on the floor there |
| `func_0058A5D0` | Puts a used item 0xA0, 0x2B02 or 0x2CF4 down in the room at a point, turned into its placed form (File 1's convert_item_3201_to_3200, with three items) |
| `f2_func_0058A9A0` | Sets off a placed item 0xA1: its sound, flash and light, once |
| `f2_func_0058AA70` | Tells the session that a placed item 0xA1 has burnt out, then frees it |
| `func_0058AB30` | Burns out a placed item 0xA1 and frees it |

### [inventory_2_f2.c](inventory_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005870D0` | Returns 1 |
| `func_005870E0` | Returns 1 |
| `func_005870F0` | Whether the character can use an item, for the three that are limited by what lies in its room: 0xA0 while there are under ten 0xA1, 0x2B02 under ten 0x2B01 ... |
| `func_005871D0` | Returns 1 |
| `func_005877E0` | Changes an item slot into the given item (setting its count to 5 for item 0x72); returns 1 when the item is valid |
| `func_00588650` | Places a room item on its owner (a player, or the one Npc_FindByModel finds), 90 above it, and makes it an area |
| `destroy_first_matching_inventory_content` | Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot |
| `get_resource_template_signed_byte` | Returns a byte of an in-use item slot's type, or -1 when the slot is not usable |
| `func_0058A920` | When the slot holds item 0xA1, tells the others (operation 6) and runs f2_func_0058A9A0 on it |

### [inventory_3.c](inventory_3.c)

| Function | What it does |
|---|---|
| `exchange_world_and_owned_resource_metadata_candidate` | Puts the carried item `held` where the room item `item` lies and gives `item` to held's owner |
| `apply_resource_health_status_effects_and_local_followups_candidate` | Applies the type's effect bits (ItemInfo.unkA[0]) to user: 1 heals (300 under status 8, else D_006D62B8[item id]), 2/4/8 set a status flag, 0x10 and 0x20 act ... |
| `remap_active_resource_content_zero_one_b` | Changes item 0, 1 or 0xB in an active slot to item 0x1C5, 0x1C8 or 0x1C6; returns 1 when it did, else 0 |
| `Item_TypeOfId` | By item id (ids from 10000 are id % 100 + 500) |
| `ItemSlot_GetInfo` | The type info of the item in slot i |
| `ItemSlot_TestFlags` | The flags of item slot i's type that are in mask; 0 for an empty slot |
| `ItemSlot_UseOne` | Uses one of item slot's count for o; at 0 the item leaves o's inventory and its slot |
| `ItemSlot_FindOwned` | The first item slot in use with flag 1 that holds item id and has an owner; out gets the owner's number |
| `ItemSlot_ChangeItem` | Turns the carried item in slot i into item id (with its count, ItemSlot_GetFullCount); 1 if done |
| `ItemSlot_SetItem` | Slot e now holds item id: its type, and its thing in the room's look |
| `func_00584790` | The weapon kind of item slot i's type; -1 for an empty slot |
| `func_00584800` | Byte 0xF of item slot i's type; 0 for an empty slot |
| `get_resource_template_signed_byte` | The byte at 0xA of item slot i's type when the type has flag 0x10; -1 otherwise |
| `ItemSlot_GetFullCount` | A full stack of the item in slot i (item 0x3717: 1200, or 600 with option unkC) |
| `ItemSlot_GetClass` | The class of item slot i by its type's flags: 1 (flag 4), 2 (flag 1), 3 (flag 2), else 4; 0 for an empty slot |
| `set_resource_instance_high_flag` | Sets (on 0) or clears the top flag of item slot i's room object |
| `ItemObj_FindNearestPickup` | The nearest pickup (kind 0x3200, active, its item present) to pos within 100 in height: its place into out and its item slot returned; 0 when none |
| `tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate` |  |
| `record_local_actor_resource_recipe` | After combining (kind, giving item arg), the file notes it unlocks for o's character (Log_EventRecordWithValues): character 3's (kinds 15/16) and 4's (17-19), ... |

### [inventory_4.c](inventory_4.c)

| Function | What it does |
|---|---|
| `resource_effect_mask40_returns_zero` | Returns 0 |
| `resource_use_flag4_admission_returns_one` | Returns 1 |
| `resource_use_flag1_admission_returns_one` | Returns 1 |
| `resource_use_flag40_admission_returns_one` | Returns 1 |
| `consume_or_transform_matching_primary_inventory_content_candidate` |  |
| `remove_compact_and_destroy_actor_resource_candidate` | Uses up item slot that o carries, logging it for our player, and closes the gap in o's items |
| `route_resource_operation_state_message_candidate` | In an online session, sends a type 9 message with an item slot and two operation bytes |
| `count_active_type3200_instances` | Counts the active type 0x3200 item objects in the list |
| `record_local_owner_resource_effect_event_candidate` | Logs the use of our player's item: event 0x1F with the other character when it was used on somebody else, otherwise event 1 to 4 by the effect bits in mode |

### [inventory_5.c](inventory_5.c)

| Function | What it does |
|---|---|
| `convert_item_3201_to_3200` | Turns a room item of id 0x3201 into an unowned item of id 0x3200 in the actor's room at a point (2 units above it) and, if that room is the one on screen, ... |
| `Char_HasItemMatchingSelector` | Tests whether a character carries an item matching selector 0..7 across its four main slots (and Yoko's 32 extra slots when character == 6): herbs, medicines, ... |

### [inventory_6_f1.c](inventory_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `consume_type19a_quantity` | Uses up one of a type 0x19A item, turning the target slot into the item given; returns 0, 1, or 2 when it was used up |

### [inventory_7.c](inventory_7.c)

| Function | What it does |
|---|---|
| `classify_owner_inventory_199_special_resource_recipe_candidate` | While the owner carries a kit with uses left, items `a` can turn item `b` into another one: returns 0x11 with the new id in `result`, or 0 |

### [inventory_8_f2.c](inventory_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0058AC30` | Counts the items with the given id that lie in the given room: in use, with flag 1 and carried by nobody |

### [inventory_9_f2.c](inventory_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00586F60` | Takes step - 1 off the item's count, leaving at least 1 |
| `Item_Combine` | Combines item slots ia and ib (both carried): Item_FindCombine says how, each way its function; 0 nothing, 2 ia used up, 3 ib used up (as the combining ... |
| `func_00587840` | Gives a the item made from its own and as much of b's count as a stack holds; a's old count goes to b as the item matching a's old id, else the overflow stays ... |
| `func_00587B30` | Turns the target's item into the one made with item 0x195 and sets its count; 1 when it did |
| `func_00587C20` | A recipe that also takes one of the item 0x199 the owner carries: turns a into the result and uses up b; 3 when done |
| `apply_owned_resource_quantity_pair_operation_candidate` | Moves quantity between two owned items according to how they combine (File 1's apply_owned_resource_quantity_pair_operation_candidate); returns what the ... |
| `use_up_item_charge` | Uses up one charge of the item in a slot: 0 when the slot is empty, 2 while charges are left (or the start byte has bit 0, which keeps them), 1 when the last ... |

### [inventory_10_f2.c](inventory_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `apply_owned_resource_quantity_policy` | Uses up one of a carried item whose type has flag 1, as func_00586CC0 answers |
| `apply_owned_resource_effect_by_exact_template_mask_candidate` | Uses a carried item on a character: healing items (type flag 4) through func_00586940, those of flag 8 through func_00586DD0, taking one off the count |
| `func_00586940` | Uses a healing item's effect on a character (File 2 only): heals (300, or the item's own amount by table; three quarters of it in the mode D_0048C026 bit 3 ... |
| `func_00586FD0` | Whether a carried item can be used by the character, as the check for its type answers (type flag 4, 1, 8 or 0x40); 0 for an empty or used-up slot |
| `func_0058A200` | In an online session, runs the item operation for the player the message names (File 1's dispatch_routed_resource_operation, with two more operations) |
| `func_0058B220` | Logs the use of our player's item (File 1's record_local_owner_resource_effect_event_candidate) |

### [inventory_10_port_f2.c](inventory_10_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `apply_owned_resource_quantity_policy` |  |
| `apply_owned_resource_effect_by_exact_template_mask_candidate` |  |
| `Item_ApplyHealing` |  |
| `Item_CanUse` |  |
| `Item_RunRemoteOperation` |  |
| `Item_LogUseEventF2` |  |
| `ItemSlot_UseUpShots` | Uses up `shots` of what is left in a weapon that keeps count; empty, it is marked so |

### [inventory_11_f2.c](inventory_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00587A50` | Swaps the counts of two item slots |
| `func_0058A460` | Takes one from the count of an item slot that holds item 0x2B01; with none left, hands the slot to func_0058A830 |
| `func_0058A830` | Asks for operation 4 on an item slot in use and lets func_0058A890 take its item out of the room |

### [inventory_12_f2.c](inventory_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00587DC0` | A room item of kind 0x19A being tended: sets the item (c) on b, gives b its timer (kind 0x17 clears it; 0xA0 sets 300 or 600 by the byte at 0x3137AC), arms it ... |
| `func_00586CC0` | How a room item is dealt with this frame: 2 (nothing) while bit 0 of 0x491366 is set; otherwise its count drops by 2 (4 without item 0x1A3) for types with flag ... |

### [inventory_13_f2.c](inventory_13_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_FindCombine` | Finds how items a and b combine: returns the kind, with its argument in arg, or 0 |

### [item_pair_action_f1.c](item_pair_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate` | What comes of combining the items in two slots, when it takes an action of the character's: 0 nothing, 0xFF it can't be done now (the item to fill is full, ... |

### [item_pair_action_port_f2.c](item_pair_action_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_FindPairAction` | Works out which loading action two combined items need |

Made by `tools/signs.py`.
