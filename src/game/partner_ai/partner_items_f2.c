/* FILE 2 ONLY | game > partner ai > partner_items_f2.c */
/* SINGLE.BIN, File 2: how the computer-controlled partner handles items for the capsule shooters (the guns that fire
   medicine) and for its own pockets. Partner_RankCapsuleShooter scores a shooter for the weapon choice,
   Partner_ChooseCapsuleMedicine picks what to load an empty one with, and Partner_TakeItem puts an item into a free
   slot, making room first when it has to. File 1's twin of Partner_TakeItem is in picking_up_items.c. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* How a capsule shooter ranks when the partner chooses the weapon to hold (lower is better, CAPSULE_RANK_NONE is not at
   all): a shooter with a capsule left ranks only when the lead player needs what it fires: the blue one's recovery
   medicine when the player's health is at or under 60%, the red one's hemostat when the player bleeds, the green
   one's antidote when the player is poisoned, the white one's antivirus when the virus is over 30%. item is a slot in
   the table of item slots (gRoomItems).
   File 2 only. */
/* match: the virus count is converted as an unsigned number. The caller (weapons.c) sees the slot as a byte, the
   function reads it as an int and cuts it itself. */
u8 Partner_RankCapsuleShooter(DrawObjFull *o, s32 item) {
    f32 health;
    u8 rank = CAPSULE_RANK_NONE;

    if (gRoomItems[(u8)item].count <= 0) {
        return rank;
    }
    switch (gRoomItems[(u8)item].itemId) {
    case ITEM_CAPSULE_SHOOTER_BLUE:
        health = (f32)gPlayers[0].hp / (f32)gPlayers[0].maxHp;
        if (health <= D_002492A4) {
            rank = CAPSULE_RANK_RECOVERY_MEDICINE;
        }
        break;
    case ITEM_CAPSULE_SHOOTER_RED:
        if (gPlayers[0].status & PARTNER_STATUS_HEMOSTAT) {
            rank = CAPSULE_RANK_HEMOSTAT;
        }
        break;
    case ITEM_CAPSULE_SHOOTER_GREEN:
        if (gPlayers[0].status & PARTNER_STATUS_ANTIDOTE) {
            rank = CAPSULE_RANK_ANTIDOTE;
        }
        break;
    case ITEM_CAPSULE_SHOOTER_WHITE:
        if ((f32)(u32)gPlayers[0].virus / (f32)(u32)gVirusMax[gPlayers[0].character] > D_00249154) {
            rank = CAPSULE_RANK_ANTIVIRUS;
        }
        break;
    }
    return rank;
}

/* The partner takes the item (an item number) into a free item slot, or into Yoko's extra slots. With none free it
   first discards one of its own items (the last one whose unk15 is 0 and whose priority is above 0), then takes it. A
   place above 0 is where the item lay: ItemPlace_Take (ItemPlace_Take) marks it taken. Returns 1 when it was taken.
   File 1's twin is in picking_up_items.c.
   File 2 only. */
/* match: room and extra stay s16 and are summed as s16. The extra items are numbered from 1, so slot i is
   extraItems[i + 1]. */
s32 Partner_TakeItem(DrawObjFull *o, s32 kind, s16 place) {
    s8 how = 0;
    s16 room;
    s16 extra;
    s8 from;
    u8 drop;
    s32 i;

    room = Char_GetItemRoom(o);
    extra = o->character == CHARACTER_YOKO
            ? (s16)count_category_special_bank_capacity_for_active_resource_content_candidate(o, (u8)kind) : 0;
    if ((u8)kind == 0) {
        return 0;
    }
    if (room + extra <= 0) {
        from = 0;
        drop = 0;
        for (i = 0; i < CARRIED_ITEM_COUNT; i++) {
            if (o->items[i] != 0 && ItemSlot_GetInfo(o->items[i])->unk15 <= 0 &&
                get_single_inventory_priority_byte(o, o->items[i]) > 0) {
                drop = o->items[i];
                from = TAKE_FROM_ITEMS;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < CARRIED_ITEM_COUNT; i++) {
                if (o->extraItems[i + 1] != 0 && ItemSlot_GetInfo(o->extraItems[i + 1])->unk15 <= 0 &&
                    get_single_inventory_priority_byte(o, o->extraItems[i + 1]) > 0) {
                    drop = o->extraItems[i + 1];
                    from = TAKE_FROM_EXTRA_ITEMS;
                }
            }
        }
        if (from != 0 && remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, drop) == 0) {
            ItemSlot_UseUp(drop);
            how = from;
        }
    } else if (room > 0) {
        how = TAKE_FROM_ITEMS;
    } else if (extra > 0) {
        how = TAKE_FROM_EXTRA_ITEMS;
    }
    switch (how) {
    case TAKE_FROM_ITEMS:
        Char_AddItem(o, kind);
        break;
    case TAKE_FROM_EXTRA_ITEMS:
        Char_AddExtraItem(o, kind);
        break;
    default:
        return 0;
    }
    if (place > 0) {
        ItemPlace_Take(place);
    }
    return 1;
}

/* Which item the partner loads an empty capsule shooter with: the hemostat when the player bleeds, else the recovery
   medicine when the player's health is at or under 60%, else the antidote when the player is poisoned. Returns that
   item's slot in the partner's items, or 0 when it has none or the shooter still has a capsule. item is a slot in the
   table of item slots (gRoomItems).
   File 2 only. */
u8 Partner_ChooseCapsuleMedicine(DrawObjFull *o, u8 item) {
    f32 health;
    s32 status;
    u8 slot = 0;

    if (gRoomItems[item].count > 0) {
        return 0;
    }
    health = (f32)gPlayers[0].hp / (f32)gPlayers[0].maxHp;
    status = gPlayers[0].status;
    if (status & PARTNER_STATUS_HEMOSTAT) {
        slot = Char_FindItemSlot(o, ITEM_HEMOSTAT);
    } else if (health <= D_002492A4) {
        slot = Char_FindItemSlot(o, ITEM_RECOVERY_MEDICINE);
    } else if (status & PARTNER_STATUS_ANTIDOTE) {
        slot = Char_FindItemSlot(o, ITEM_ANTIDOTE);
    }
    return slot;
}
