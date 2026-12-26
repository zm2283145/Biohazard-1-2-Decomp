# Item actions

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **item actions**

**This folder:** Giving, taking and swapping items between characters and the room.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [item_actions.c](item_actions.c)

| Function | What it does |
|---|---|
| `copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate` | Copies the message that tells why an item cannot be used into a shared buffer (a different one for item 0x3201) and returns it |
| `get_resource_action_class_as_signed_byte_adapter_candidate` | likely: net_CheckScreenFade (low; automodellista exact match, but the code returns a weapon kind) |
| `Char_GetHeldWeaponKind` | The weapon kind of the item in o's hand (0 none) |
| `Char_TakeOutItem` | Takes item slot out of o's slots (Char_GetItemPlace: its place, bit 0x80 the extra ones); 1 if it wasn't there |
| `remove_actor_inventory_reference_and_detach_selected_instances_candidate` | o lets go of item slot (out of its hand too); 1 if it didn't have it |
| `Char_FindItemSlot` | The slot holding item id: the character's four (0xC84), then the 0x20 extra ones (0xC88) |
| `Char_GetItemPlace` | Where o keeps item slot: 0-3 its four, 0x80 + n the extra ones; 0xFF nowhere |
| `Char_GetItemRoom` | Room left in the character's four slots (an item with flag 0x20000 takes two) |
| `count_category_special_bank_capacity_for_active_resource_content_candidate` | Room for item (slot) in character 6's extra four, or character 7's three for each of the items 0x12C-0x12E |
| `build_selected_resource_eight_byte` | Copies the 8 bytes that o's current item slot's kind (its info's unk10) has in D_006D8AB0 to D_00389748; 0 when the item has none |
| `dispatch_selected_inventory_command` | Runs o's current effect (unkC84's entry D_00389740[0]) through its handler in D_006D8B30 and tells the others when o's unkD92 got set; 1 when there is no effect |
| `func_005C2370` | Returns 1 |
| `func_005C35C0` | Shows the text of the item in slot p[0] for 120 frames; 1 |
| `sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate` | Uses \*item at a spot with the server's say: puts the item in hand away, starts action 1 sub-action 0x24 and sends the use; then waits for button 0x10 (online, ... |
| `guard_mode_seven` | Returns 1 when the actor's flags block mode 7; otherwise lets the selected item's use command run |
| `func_005C3950` | Does nothing |
| `move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate` | Moves one of the item screen's cursors one step by the pad direction (1 less, 2 more): mode 0 the item (0 to 3), mode 1 the action (stopping at the last action ... |
| `exchange_world_resource_with_actor_owned_resource_and_journal_candidate` | Swaps the room item `item` for the carried item `held` of player o and tells the others: kind 0 runs only on o's own machine, kind 1 only on the other machines |
| `remove_item_object_for_actor` | Removes the room object of an item slot on behalf of an actor: mode 0 only when the actor is the local player, mode 1 only when it is not (any other mode ... |
| `remove_bank_item` | Removes an id from the auxiliary list of a group (from 1) and regroups that list |
| `publish_unowned_item_position` | Publishes the position of an item that nobody holds (class not 0, no owner) so the map can show it |
| `remove_resource_position_marker` | remove_first_position_record_id for item slot when it has no owner or o is its owner (a player's number + 1, an NPC's model + 5) |
| `test_byte_membership_in_eight_entry_inventory_menu_row_candidate` | Whether value is one of the eight entries in a row of the table D_006D8AB0 |
| `pickup_confirmation_ui_service` | Runs the item pick-up confirmation prompt, partner/NPC handoff checks, and pack-slot placement |
| `IdF32` |  |
| `VER_LABEL` |  |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` |  |
| `handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate` |  |

### [item_actions_f2.c](item_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005C5A20` | Copies one of two language texts (by the item in the slot) into a shared buffer and returns it |
| `Char_GetItemPlace` | Finds an item slot in the character's hand slots (0 to 3) or its pouch (0x80 and up); returns 0xFF when it is not there |
| `func_005C6CD0` | Returns 1 |
| `func_005C8220` | 1 when blocking test 7 applies to the actor, or when the item slot holds item 0x2CF4 and the bit of the actor's room (room + 0x40) is clear in D_0048AC10; ... |
| `func_005C8A00` | Does nothing for this kind of actor |
| `remove_item_object_for_actor` | Removes the object held in an item slot for an actor |
| `remove_bank_item` | Takes an item out of one of a player's auxiliary banks: mode 0 only works for our own player and mode 1 only for the others (returns -1 otherwise) |
| `remap_item_content` | Like remove_item_object_for_actor, but remaps the active item and puts the held one away when it is the same: mode 0 only works for the local player's actor, ... |

### [item_actions_2.c](item_actions_2.c)

| Function | What it does |
|---|---|
| `Char_AddItem` | Puts item slot in the first free of o's four (then Char_TidyItems) |
| `Char_AddExtraItem` | Item slot is added to p's extra slots |
| `Char_TidyItems` | Tidies p's slots: unkC84 (4: those with flag 0x20000 first, no repeats, packed) and unkC88 (from 1: flag 0x20000 first, packed; character 7: sorted into her ... |
| `test_selected_resource_template_flag_one_is_absent_candidate` | Whether item slot's type lacks flag 1 |

### [item_actions_3.c](item_actions_3.c)

| Function | What it does |
|---|---|
| `Char_DropHeldItems` | Drops what character o holds (a: 0 our own player only, 1 the others only, else any): puts away the item in hand, then once (0x2000000) drops the extra items ... |
| `clear_gameplay_ui_owner_gate_and_close_candidate` | Clears gGame.unk1E[0] and runs close_status_menu |
| `Char_UseItem` | o uses item (with other, from holder): mode 0 only for our own player, mode 1 only for the others (an NPC, type 1, always) |
| `func_005C41A0` | (Ours, when 0x48BF7E holds our player number + 1, 1-4) the map's request: done once func_006AC490 says so |

### [item_actions_4.c](item_actions_4.c)

| Function | What it does |
|---|---|
| `func_005C1270` | Uses item slot of o on p from the item screen, remembers it, and shows the message that tells whether it worked |
| `start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate` | Starts action 1 step 0x2F with the chosen item when the item's type and o's state allow it |
| `VER_LABEL` |  |

### [item_actions_5.c](item_actions_5.c)

| Function | What it does |
|---|---|
| `Item_TakeConfirmed` | Takes the room item `o` confirmed: straight into a free slot when `held` is 0, else combined with or swapped for the carried item `held`. Returns 0 when there ... |
| `take_from_owner` | Takes `item` away from the player who had it (`owner` is their number plus one) |
| `apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate` | Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another player's |

### [item_actions_6.c](item_actions_6.c)

| Function | What it does |
|---|---|
| `StartAction` | Starts action 1 sub-action `sub` for the player |
| `sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate` | Draws \*item (or keeps it, if already in hand) and waits for that animation |

### [item_actions_7.c](item_actions_7.c)

| Function | What it does |
|---|---|
| `assign_resource_owner_then_remove_previous_owner_references_candidate` | Player `o` picks up room item `item`, which player number `owner` (1-based, 0 nobody) was holding: the holder loses it |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` |  |

### [item_actions_8.c](item_actions_8.c)

| Function | What it does |
|---|---|
| `remap_item_content` | Remaps a special item's content and puts it away if it is the item in hand |
| `report_item_transfer` | Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the item taken from it and the item given to the ... |

### [item_select_use_action_f2.c](item_select_use_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_SelectUseAction` | Starts the action that goes with the item in the hand: a shot, a throw, a blow, loading, or something special to the character |

### [use_at_spot_and_swing_f2.c](use_at_spot_and_swing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_UseAtSpotWithServer` | Runs the use of an item at a spot, asking the server first when we play together |
| `Task_MoveItemAlongKeyCurves` | Moves an item in the room along two curves, how it turns and how high it is, while its owner's motion runs |

Made by `tools/signs.py`.
