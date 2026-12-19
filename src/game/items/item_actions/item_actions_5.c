/* BOTH GAMES | game > items > item actions > item_actions_5.c */
/* GAME.BIN, shared by both games: taking the room item a player confirmed, into the hand or in place of one
   carried. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_0048C014[];     /* (online) players in the game */
extern u8 D_0048C015[];

s32 ItemSlot_TestFlags(u8 i, s32 mask);
u32 Char_GetItemRoom(DrawObjFull *o);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, s32 item);
s32 assign_resource_owner_then_remove_previous_owner_references_candidate(DrawObjFull *o, u8 mode, s32 owner,
                                                                        s32 item);
void remove_resource_position_marker(DrawObjFull *o, s32 slot);
s16 Item_GetCombineKind(u8 a, u8 b);
s8 apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate(DrawObjFull *o, u8 mode, s32 owner,
                                                                              u8 held, u8 item);
s8 exchange_world_resource_with_actor_owned_resource_and_journal_candidate(DrawObjFull *o, u8 kind, u8 item, u8 held);
s8 swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(DrawObjFull *o, u8 kind, u8 owner,
                                                                                 u8 item, u8 held);
void publish_unowned_item_position(void *unused, u8 slot);
void Char_AddItem(DrawObjFull *o, u8 slot);
void Char_AddExtraItem(DrawObjFull *o, u8 slot);
s8 get_resource_template_signed_byte(u8 item);
void FlagBank_Set(s32 flag);
s32 is_locally_controlled_actor(DrawObjFull *o);
void play_bank_sound_default(s32 id, s32 bank);

/* Sets the event flag of an item that has one, when our own character gets it. A macro: the original reads the
   item's id from its slot again for each call. */
#define FLAG_ITEM_OBTAINED(o, item)                                                 \
    if (is_locally_controlled_actor(o) == 1 && ItemSlot_TestFlags(item, 0x10)) {    \
        s8 flag = get_resource_template_signed_byte(item);                          \
        if (flag != -1) {                                                           \
            FlagBank_Set(flag);                                       \
        }                                                                           \
    }

/* Takes the room item `o` confirmed: straight into a free slot when `held` is 0, else combined with or swapped for
   the carried item `held`. Returns 0 when there is no room for it.
   Both games. */
s32 Item_TakeConfirmed(DrawObjFull *o, u8 held) {
    ItemSlot *slot = &gRoomItems[o->pickUpItem];
    u32 needed;
    u32 freed;
    u32 room;

    o->useItem = held;
    o->unkC80[0] = slot->index;
    if (o->type == 1) {
        return 0;
    }
    if (held == 0) {
        if (D_00389740[0] < 4 || o->character < 6) {
            needed = ItemSlot_TestFlags(slot->index, 0x20000) ? 2 : 1;
            if (Char_GetItemRoom(o) < needed) {
                return 0;
            }
        } else if (!count_category_special_bank_capacity_for_active_resource_content_candidate(o, slot->index)) {
            return 0;
        }
        if ((s8)assign_resource_owner_then_remove_previous_owner_references_candidate(o, 0, (u8)slot->owner,
                                                                                    slot->index) == 0) {
            return 1;
        }
        if (is_locally_controlled_actor(o) == 1) {
            play_bank_sound_default(7, 0);
        }
        remove_resource_position_marker(o, slot->index);
        goto give;
    }
    if ((D_0048C014[0] >= 2 && D_0048C015[0] == 1) || Item_GetCombineKind(held, slot->index) == 3) {
        switch (apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate(o, 0, (u8)slot->owner, held,
                                                                                            slot->index)) {
        case 2:
            remove_resource_position_marker(o, slot->index);
        case 1:
            if (is_locally_controlled_actor(o) == 1) {
                play_bank_sound_default(5, 0);
            }
        case 0:
            return 1;
        }
    }
    needed = ItemSlot_TestFlags(slot->index, 0x20000) ? 2 : 1;
    freed = ItemSlot_TestFlags(held, 0x20000) ? 2 : 1;
    room = Char_GetItemRoom(o);
    if (room + freed < needed) {
        return 0;
    }
    if (slot->owner == 0) {
        if (exchange_world_resource_with_actor_owned_resource_and_journal_candidate(o, 0, slot->index, held) == 0) {
            return 1;
        }
        remove_resource_position_marker(o, slot->index);
        publish_unowned_item_position(o, held);
        if (is_locally_controlled_actor(o) == 1) {
            play_bank_sound_default(8, 0);
        }
    } else {
        if (swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(o, 0, slot->owner,
                                                                                          slot->index, held) != 1) {
            return 1;
        }
        if (is_locally_controlled_actor(o) == 1) {
            play_bank_sound_default(8, 0);
        }
        goto swapped;
    }
give:
    if (D_00389740[0] >= 4 && o->character >= 6) {
        Char_AddExtraItem(o, slot->index);
    } else {
        Char_AddItem(o, slot->index);
    }
    FLAG_ITEM_OBTAINED(o, slot->index);
    return 1;
swapped:
    FLAG_ITEM_OBTAINED(o, held);
    return 1;
}

#ifdef NON_MATCHING    /* 8 words off (both switch operand registers): the original sign-extends the recipe's answer once for
                          the switch and again in each case, which this compiler only does with the odd (s8)(u8) */
extern u8 gGamePlayerNo[];         /* our character */
extern DrawObjFull gPlayers[];

s32 apply_active_resource_pair_recipe_types_three_four_candidate(u8 a, u8 b);
void ItemSlot_RemoveObj(u8 i);
s8 ItemSlot_PickUp(u8 item, u8 who);
void Char_TidyItems(DrawObjFull *o);
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 index, u8 id);
void regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 index);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void report_item_transfer(DrawObjFull *o, s32 owner, u8 item);
void show_local_player_obtained_item_text(s32 item, u8 slot);

/* Takes `item` away from the player who had it (`owner` is their number plus one).
   Both games. */
static inline void take_from_owner(DrawObjFull *o, s32 owner, u8 item) {
    DrawObjFull *other;

    if (gPlayers[(u8)owner - 1].status & 0x5E4) {
        remove_resource_id_and_regroup_auxiliary_list_candidate((u8)owner - 1, item);
        regroup_active_auxiliary_resource_list_and_return_count_candidate((u8)owner - 1);
    } else {
        o->motionKind = 0x3E;
        other = &gPlayers[(u8)owner - 1];
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(other, item);
        Char_TidyItems(other);
    }
}

/* Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another
   player's. Returns 0 when the two do not combine, -1 when the request is not ours to run.
   Both games. */
s8 apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate(DrawObjFull *o, u8 mode, s32 owner,
                                                                              u8 held, u8 item) {
    s8 result = 0;
    s32 kind;

    if (o->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    kind = apply_active_resource_pair_recipe_types_three_four_candidate(held, item);
    switch ((s8)(u8)kind) {
    case 0:
        return 0;
    case 1:
        result = (s8)kind;
        o->motionKind = 0x3E;
        if (Char_GetItemRoom(o) == 0) {
            if (owner != 0) {
                ItemSlot_RemoveObj(item);
            }
        } else if (ItemSlot_PickUp(item, o->kind) == 1) {
            Char_AddItem(o, item);
            Char_TidyItems(o);
            if (owner != 0) {
                take_from_owner(o, owner, item);
            }
            report_item_transfer(o, owner, item);
        }
        break;
    case 2:
        result = (s8)kind;
        if (owner != 0) {
            take_from_owner(o, owner, item);
        }
        show_local_player_obtained_item_text(gRoomItems[held].itemId, o->kind);
        report_item_transfer(o, owner, held);
        break;
    }
    if (mode == 1) {
        return result;
    }
    o->itemEvents |= 0x100;
    o->itemA = held;
    o->itemB = item;
    o->itemHolder = owner;
    return result;
}
#endif
