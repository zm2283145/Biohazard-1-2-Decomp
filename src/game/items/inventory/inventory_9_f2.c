// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > inventory > inventory_9_f2.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "actor_f2.h"
#include "gamedecl.h"

extern DrawObjFull gPlayers[];
extern u32 D_24AFCC;                /* the players in the session */

ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_SetItem(void *slot, s32 item);
void ItemSlot_ChangeItem(u8 item, s32 id);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(void *o, s32 id);
void func_1DABC0(DrawObjFull *o);
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, void *out);
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b);
s8 merge_matching_owned_pair_unless_either_at_capacity_candidate(ItemSlot *a, ItemSlot *b);
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s16 arg);
s8 func_005877E0(ItemSlot *a, ItemSlot *b, s16 arg);
s8 func_00587A50(ItemSlot *a, ItemSlot *b);
s8 fill_first_quantity(ItemSlot *a, ItemSlot *b);
s32 func_00587840(ItemSlot *a, ItemSlot *b, s32 item);
s32 func_00587B30(ItemSlot *item, ItemSlot *target, s32 id);
s32 func_00587C20(ItemSlot *a, ItemSlot *b, s32 id);
s8 func_00587DC0(ItemSlot *a, ItemSlot *b, s16 arg);
s8 replace_pair_content_with_reverse_type14_followup_candidate(ItemSlot *a, ItemSlot *b, s16 arg);
s8 func_00587F40(ItemSlot *a, ItemSlot *b);
s8 func_00588340(ItemSlot *a, ItemSlot *b, s16 n);
void func_0058B360(s16 kind, s16 arg, s16 x, DrawObjFull *o);

void configure_resource_instance_use_vectors(s32 slot, void *vecA, void *vecB);

/* Takes step - 1 off the item's count, leaving at least 1. Returns 2, taking nothing, when bit 0 of unkC6 is set, 0
   when the count is used up already, otherwise 1.
   File 2 only. */
s32 func_00586F60(ItemSlot *e, s16 step) {
    if (gGame.unkC6 & 1) {
        return 2;
    }
    if (e->count <= 0) {
        return 0;
    }
    e->count -= (s16)(step - 1);
    if (e->count <= 0) {
        e->count = 1;
    }
    return 1;
}

/* Combines item slots ia and ib (both carried): Item_FindCombine says how, each way its function;
   0 nothing, 2 ia used up, 3 ib used up (as the combining functions say it).
   File 2 only. */
s8 Item_Combine(u8 ia, u8 ib) {
    s8 r = 0;
    s16 kind;
    s16 x = 0;
    s16 arg;
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];

    if (*(s8 *)a == 0 || *(s8 *)b == 0) {
        return 0;
    }
    if (a->owner != 0 && b->owner != 0) {
        kind = Item_FindCombine(a, b, &arg);
        switch ((u8)kind) {
        case 1:
            r = Combine_TopUp(a, b);
            break;
        case 2:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 3:
            r = merge_matching_owned_pair_unless_either_at_capacity_candidate(a, b);
            break;
        case 4:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 5:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 6:
            r = Combine_ChangeUseUp(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 7:
            r = func_00587840(a, b, arg);
            break;
        case 8:
            r = func_00587840(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 9:
            r = func_005877E0(a, b, arg);
            break;
        case 10:
            r = func_005877E0(b, a, arg);
            break;
        case 11:
            r = func_00587A50(a, b);
            break;
        case 12:
            r = func_00587A50(b, a);
            break;
        case 13:
            r = fill_first_quantity(a, b);
            break;
        case 14:
            r = fill_first_quantity(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 15:
            x = b->itemId;
            r = func_00587B30(a, b, arg);
            break;
        case 16:
            x = a->itemId;
            r = func_00587B30(b, a, arg);
            break;
        case 17:
            r = func_00587C20(a, b, arg);
            break;
        case 18:
            r = func_00587DC0(a, b, arg);
            break;
        case 19:
            r = func_00587DC0(b, a, arg);
            if (r == 2) {
                r = 3;
            }
            break;
        case 20:
            r = replace_pair_content_with_reverse_type14_followup_candidate(a, b, arg);
            break;
        case 22:
            r = Combine_TopUp(a, b);
            break;
        case 23:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 24:
            r = func_00587F40(a, b);
            break;
        case 25:
            r = func_00587F40(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        }
        if (r != 0) {
            DrawObjFull *o;

            if (*(s8 *)a != 0) {
                o = &gPlayers[a->owner - 1];
            } else {
                o = &gPlayers[b->owner - 1];
            }
            func_0058B360(kind, arg, x, o);
        }
    }
    return r;
}

/* Gives a the item made from its own and as much of b's count as a stack holds; a's old count goes to b as the item
   matching a's old id, else the overflow stays in b, or b is used up. 3 when b ran out, 1 otherwise. File 2's
   replace_first_content_and_redistribute_pair_quantities_candidate, with more items and a session refresh.
   File 2 only. */
s32 func_00587840(ItemSlot *a, ItemSlot *b, s32 item) {
    s16 max;
    s32 r;
    s16 other;
    s16 old;
    s32 id;

    if (b->count < 0) {
        return 0;
    }
    switch (a->itemId) {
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
    case 0xF:
        id = 0x136;
        break;
    case 0x10:
        id = 0x137;
        break;
    case 0x11:
        id = 0x13A;
        break;
    case 0x12:
        id = 0x13C;
        break;
    default:
        return 0;
    }
    old = a->count;
    a->count = 0;
    ItemSlot_SetItem(a, item);
    other = b->count;
    if (a->itemId >= 0x17 && a->itemId < 0x1C && a->owner <= D_24AFCC) {
        func_1DABC0(&gPlayers[a->owner - 1]);
    }
    max = ItemSlot_TypeInfo(a)->max;
    if (max < other) {
        a->count = max;
        other -= max;
    } else {
        a->count = other;
        other = 0;
    }
    r = 1;
    max = ItemSlot_TypeInfo(b)->max;
    if (old > 0) {
        ItemSlot_SetItem(b, id);
        if (max < old) {
            b->count = max;
        } else {
            b->count = old;
        }
    } else if (other > 0) {
        if (max < other) {
            b->count = max;
        } else {
            b->count = other;
        }
    } else {
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Turns the target's item into the one made with item 0x195 and sets its count; 1 when it did. File 2's
   replace_target_content.
   File 2 only. */
s32 func_00587B30(ItemSlot *item, ItemSlot *target, s32 id) {
    s32 r = 0;

    if (item->itemId != 0x195) {
        return r;
    }
    if ((s16)id == 0x13B) {
        target->count = 3;
        id = 0x136;
    } else if ((s16)id == 0x13D) {
        target->count = 3;
        id = 0x13C;
    } else if (target->itemId == 0x133) {
        target->count = 2;
    } else if (target->itemId == 0x12F) {
        target->count = 2;
        id = 0x13A;
    } else if (target->itemId == 0x130) {
        target->count = 3;
        id = 0x13A;
    } else if (target->itemId == 0x131) {
        target->count = 3;
        id = 0x13A;
    }
    if ((s16)id >= 0) {
        ItemSlot_SetItem(target, id);
        r = 1;
    }
    return r;
}

/* A recipe that also takes one of the item 0x199 the owner carries: turns a into the result and uses up b; 3 when
   done.
   File 2 only. */
s32 func_00587C20(ItemSlot *a, ItemSlot *b, s32 id) {
    s32 r = 0;
    s16 count = 1;
    s32 i;
    DrawObjFull *o;
    s16 k;

    if (a->owner > 4) {
        return r;
    }
    if (a->count <= 0 || b->count <= 0) {
        return 0;
    }
    k = id;
    if (k >= 0) {
        o = &gPlayers[a->owner - 1];
        for (i = 0; i < 32; i++) {
            u8 n = o->extraItems[i];

            if (n != 0) {
                ItemSlot *s = &gRoomItems[n];

                if (s->active != 0 && s->itemId == 0x199 && s->count > 0) {
                    s->count--;
                    if (s->count <= 0) {
                        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, o->extraItems[i]);
                        ItemSlot_UseUp(o->extraItems[i]);
                    }
                    break;
                }
            }
        }
        if (k == 0x1D) {
            if (a->itemId == 0x1C) {
                count = a->count;
            } else {
                count = b->count;
            }
        }
        ItemSlot_ChangeItem(a->index, id);
        if (k == 0x1D) {
            a->count = count;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Moves quantity between two owned items according to how they combine (File 1's
   apply_owned_resource_quantity_pair_operation_candidate); returns what the transfer returned.
   File 2 only. */
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, s16 n) {
    s32 result = 0;
    ItemSlot *a;
    ItemSlot *b;
    s16 out;
    s32 flags;

    if (n <= 0) {
        return 0;
    }
    a = &gRoomItems[item];
    if (a->active == 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        if ((flags & 0xC01) && (flags & 0x100000)) {
            b = &gRoomItems[other];
            if (b->active != 0 && b->owner != 0) {
                s16 k = Item_FindCombine(a, b, &out);

                if (k == 13) {
                    result = fill_first_quantity(a, b);
                } else if (k == 11) {
                    result = func_00587A50(a, b);
                } else if (k == 12) {
                    result = func_00587A50(b, a);
                } else if (k == 1) {
                    result = func_00588340(a, b, n);
                }
            }
        }
    }
    return result;
}

/* Uses up one charge of the item in a slot: 0 when the slot is empty, 2 while charges are left (or the start byte
   has bit 0, which keeps them), 1 when the last one is gone. Passes the two vectors on to the use setup.
   File 2 only. */
s32 use_up_item_charge(s32 i, void *vecA, void *vecB) {
    ItemSlot *e = &gRoomItems[i & 0xFF];

    if (e->active == 0) {
        return 0;
    }
    if (gGame.unkC6 & 1) {
        configure_resource_instance_use_vectors(i, vecA, vecB);
        return 2;
    }
    e->count--;
    configure_resource_instance_use_vectors(i, vecA, vecB);
    return e->count <= 0 ? 1 : 2;
}
