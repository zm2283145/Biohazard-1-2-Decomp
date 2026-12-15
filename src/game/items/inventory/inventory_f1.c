/* FILE 1 ONLY | game > items > inventory > inventory_f1.c */
/* GAME.BIN (File 1): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"

extern u8 D_0048C026[];
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 is_idle(void);
void replace_depleted_owned_resource(u8 slot, DrawObjFull *o);

/* The use result of an item from its type flags: 1 for the usable kinds, 2 otherwise. */
static inline s32 ClassifyUse(u32 flags) {
    if (flags & 0x01000000) {
        return 1;
    }
    if (flags & 0x700000) {
        return 1;
    }
    return 2;
}

/* Takes the use cost off an item's count (more for some characters) and classifies the result: 3 when it ran out, 1 when its type is used up, else 2. */
s32 update_resource_quantity_cost_and_classify_use_result_candidate(ItemSlot *it, DrawObjFull *user) {
    u32 flags = ItemSlot_TypeInfo(it)->flags;

    if (is_idle() == 1 && (D_0048C026[0] & 1)) {
        return 2;
    }
    if (flags & 0x02000000) {
        switch (user->unkB98) {
        case 1:
            it->unk24 -= 6;
            break;
        case 4:
            it->unk24 -= 2;
            break;
        default:
            it->unk24 -= 4;
            break;
        }
        if (it->unk24 <= 0) {
            it->unk24 = 1;
        }
    }
    if (it->unk24 < 2 && (flags & 0x80000)) {
        it->unk24 = 0;
        replace_depleted_owned_resource(it->index, user);
        return 3;
    }
    return ClassifyUse(flags);
}

void ItemSlot_SetItem(void *slot, s32 item);
void ItemSlot_UseUp(u8 i);
s32 replace_first_content_and_redistribute_pair_quantities_candidate(ItemSlot *a, ItemSlot *b, s32 item);

/* Gives a the item and as much of b's count as a full stack holds; a's old count goes to b as the item matching a's old id (0x17-0x1B), or the overflow stays in b, or b is used up. */
s32 replace_first_content_and_redistribute_pair_quantities_candidate(ItemSlot *a, ItemSlot *b, s32 item) {
    s16 other;
    s16 old;
    s32 id;
    s16 max;
    s32 r;

    if (b->unk24 < 0) {
        return 0;
    }
    switch (a->unk6) {
    case 0x17:
        id = 0x101;
        break;
    case 0x18:
        id = 0x102;
        break;
    case 0x19:
        id = 0x103;
        break;
    case 0x1A:
        id = 0x104;
        break;
    case 0x1B:
        id = 0x105;
        break;
    default:
        id = -1;
        break;
    }
    if ((s16)id < 0) {
        return 0;
    }
    old = a->unk24;
    a->unk24 = 0;
    ItemSlot_SetItem(a, item);
    other = b->unk24;
    max = ItemSlot_TypeInfo(a)->max;
    if (max < other) {
        a->unk24 = max;
        other -= max;
    } else {
        a->unk24 = other;
        other = 0;
    }
    r = 1;
    if (old > 0) {
        ItemSlot_SetItem(b, id);
        b->unk24 = old;
    } else if (other > 0) {
        b->unk24 = other;
    } else {
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
s32 is_locally_controlled_actor(void *o);
void func_34B330(u16 id);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s16 ItemSlot_GetFullCount(u8 slot);
void Char_TidyItems(void *o);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(void *o, s32 id);

/* Uses up one of the item in the slot, or turns the item into the one its type names. */
s32 consume_or_transform_resource_by_template_flags_candidate(void *o, s32 slot);
#ifdef NON_MATCHING   /* the result flag lands in s0 and the slot pointer in s1 (swapped), and the two early returns of 0 are laid out differently (about 41 of 83 words differ) */
s32 consume_or_transform_resource_by_template_flags_candidate(void *o, s32 slot) {
    ItemSlot *item;
    s32 result;

    result = 0;
    if (o == 0) {
        return 0;
    }
    item = &D_003967D0[(u16)slot];
    if (item->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        func_34B330(item->unk6);
    }
    if (ItemSlot_TypeInfo(item)->flags & 0x40000) {
        item->unk24 = item->unk24 - 1;
        result = 1;
        if (item->unk24 <= 0) {
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, (u8)slot);
            Char_TidyItems(o);
            ItemSlot_UseUp((u8)slot);
            result = 1;
        }
        return result;
    } else if (ItemSlot_TypeInfo(item)->flags & 0x80000) {
        ItemSlot_SetItem(item, ItemSlot_TypeInfo(item)->becomes);
        result = 1;
        if (item->unk6 == 0x3717) {
            item->unk24 = ItemSlot_GetFullCount((u8)slot);
            result = 1;
        }
    }
    return result;
}
#endif

s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, void *out);
s8 swap_positive_resource_quantity(ItemSlot *a, ItemSlot *b);
s8 transfer_resource_quantity(ItemSlot *a, ItemSlot *b, s16 n);
s8 transfer_resource_quantity_to_capacity(ItemSlot *a, ItemSlot *b, s16 n);

/* Moves quantity between two owned items according to how they combine; returns what the transfer returned. */
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, s16 n);
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, s16 n) {
    s32 result = 0;
    ItemSlot *a;
    ItemSlot *b;
    s16 out;
    s32 flags;

    if (n <= 0) {
        return 0;
    }
    a = &D_003967D0[item];
    if (a->active == 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        if ((flags & 0xC01) && (flags & 0x100000)) {
            b = &D_003967D0[other];
            if (b->active != 0 && b->owner != 0) {
                s16 k = Item_FindCombine(a, b, &out);

                if (k == 13) {
                    result = transfer_resource_quantity(a, b, n);
                } else if (k == 11) {
                    result = swap_positive_resource_quantity(b, a);
                } else if (k == 12) {
                    result = swap_positive_resource_quantity(a, b);
                } else if (k == 1) {
                    result = transfer_resource_quantity_to_capacity(a, b, n);
                }
            }
        }
    }
    return result;
}
#include "room.h"
#include "job.h"
#include "message.h"
s32 is_locally_controlled_actor(void *o);
