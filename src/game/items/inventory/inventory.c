/* BOTH GAMES | game > items > inventory > inventory.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "enemy.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"

extern DrawObjFull gPlayers[];
DrawObjFull *Npc_FindByModel(s32 i);
void ItemSlot_RemoveObj(u8 i);
ItemObj *ItemObj_New(s32 id, s32 a);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
s32 is_session_submode_1_or_2(void);
s32 consume_or_transform_resource_by_template_flags_candidate(DrawObjFull *o, s32 slot);
s32 remove_compact_and_destroy_actor_resource_candidate(DrawObjFull *o, s32 slot);
void convert_item_3201_to_3200(DrawObjFull *o, s32 slot, f32 *pos);
void release_and_destroy_resource(s32 slot);
s32 transform_resource_to_template_half(DrawObjFull *o, s32 slot);
extern u8 D_0048C026[];
s32 is_session_offline(void);
void configure_resource_instance_use_vectors(s32 slot, void *a, void *b);
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg);
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b);
s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_UseUp(u8 i);

typedef struct ContentProps {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ContentProps;

extern u8 gItemTypeById[600];
extern ContentProps gItemTypeProps[];
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
extern u8 gItemCombos[0x300];

s32 count_active_type3200_instances(void);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
void route_resource_operation_message_with_xyz_candidate(u16 a, u8 b, u8 c, Vec3 *pos);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);
s32 resource_use_flag4_admission_returns_one(ItemSlot *s);
s32 resource_use_flag1_admission_returns_one(ItemSlot *s);
s32 resource_use_flag40_admission_returns_one(ItemSlot *s);
s32 test_type3201_deployment_count_admission_candidate(ItemSlot *item);
void ItemSlot_Free(u8 i);
void route_resource_operation_state_message_candidate(u8 slot, s32 player, s32 value);
void ItemSlot_MakeArea(ItemSlot *item);

/* Rebuilds the item object of a slot: removes the old one, creates a new one and copies the slot's flags; returns
   it or NULL.
   Both games. */
void *recreate_resource_instance(u8 slot) {
    ItemSlot *it = &gRoomItems[slot];
    ItemObj *obj;

    if (it->active == 0) {
        return NULL;
    }
    ItemSlot_RemoveObj(slot);
    it->flags &= ~0x20000;
    if (it->obj == NULL) {
        it->flags |= 0x20000;
        it->obj = ItemObj_New(it->itemId, 0);
        obj = it->obj;
        if (obj != NULL) {
            obj->flags = it->flags;
            ((ItemObj *)it->obj)->index = it->index;
        }
    }
    return it->obj;
}

/* Deploys a type 0x3201 item when fewer than 11 type 0x3200 items are live; returns 4, or 0 when it did not.
   File 1 only. */
s32 deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate(ItemSlot *item, DrawObjFull *o) {
    if (item->itemId == 0x3201) {
        if ((s8)count_active_type3200_instances() > 0xA) {
            return 0;
        }
        route_resource_operation_message_with_xyz_candidate(item->index, o->kind, 3, (Vec3 *)o->pos);
        convert_item_3201_to_3200(o, item->index, o->pos);
        return 4;
    }
    return 0;
}

/* Whether the held item in a slot may be used, by the test for its type's flag (4, 1, 8, 0x40, the first one set).
   File 1 only. */
s8 test_owned_resource_use_by_template_flag_priority_candidate(u8 slot) {
    s8 r = 0;
    ItemSlot *s = &gRoomItems[slot];
    u32 fl;

    if (s->active == 0 || s->count <= 0) {
        return 0;
    }
    if (s->owner != 0) {
        fl = ItemSlot_TypeInfo(s)->flags;
        if (fl & 4) {
            r = resource_use_flag4_admission_returns_one(s);
        } else if (fl & 1) {
            r = resource_use_flag1_admission_returns_one(s);
        } else if (fl & 8) {
            r = test_type3201_deployment_count_admission_candidate(s);
        } else if (fl & 0x40) {
            r = resource_use_flag40_admission_returns_one(s);
        }
    }
    return r;
}

/* Whether a type 0x3201 item may be deployed: not while 11 or more type 0x3200 items are live. Other items always
   may.
   File 1 only. */
/* match: `> 0xA` instead of `>= 0xB` puts the compare in $at, as the original does */
s32 test_type3201_deployment_count_admission_candidate(ItemSlot *item) {
    s32 r;

    if (item->itemId == 0x3201) {
        if ((s8)count_active_type3200_instances() > 0xA) {
            r = 0;
        } else {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* Puts b's count onto a when both hold the same item and neither is full. Returns 0 when not, 1, or 3 when b was
   used up.
   Both games. */
s32 merge_matching_owned_pair_unless_either_at_capacity_candidate(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 cap;
    s16 sum;

    if (a->itemId == b->itemId) {
        cap = ItemSlot_TypeInfo(a)->max;
        if (a->count == cap || b->count == cap) {
            return 0;
        }
        sum = a->count + b->count;
        if (cap < sum) {
            a->count = cap;
            b->count = sum - cap;
        } else {
            a->count = sum;
            b->count = 0;
        }
        r = 1;
        if (b->count <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}

/* Swaps the counts of two item slots when b is not full and a is not empty; always 1.
   File 1 only. */
s32 swap_pair_quantities(ItemSlot *a, ItemSlot *b) {
    s16 mine = b->count;

    if (mine < ItemSlot_TypeInfo(b)->max) {
        if (a->count > 0) {
            b->count = a->count;
            a->count = mine;
        }
    }
    return 1;
}

/* Moves as much of the second slot's quantity as fits into the first; returns 0 if nothing moved, 1 if some moved
   and 3 if the second slot was used up.
   Both games. */
s32 fill_first_quantity(ItemSlot *dst, ItemSlot *src) {
    s32 r = 0;
    s16 max = ItemSlot_TypeInfo(dst)->max;
    s16 space;

    if (src->count <= 0) {
        return 0;
    }
    if (dst->count < max) {
        space = max - dst->count;
        if (space < src->count) {
            dst->count = max;
            src->count -= space;
        } else {
            dst->count += src->count;
            src->count = 0;
        }
        r = 1;
        if (src->count <= 0) {
            ItemSlot_UseUp(src->index);
            r = 3;
        }
    }
    return r;
}

/* Turns the target slot's item into item id (none when negative) when the item used is type 0x195; returns 1 when it
   did.
   File 1 only. */
/* match: the result variable is returned from the early exit as well (the original keeps 0 in v0 across the type
   test) */
s32 replace_target_content(ItemSlot *item, ItemSlot *target, s16 id) {
    s32 r = 0;

    if (item->itemId != 0x195) {
        return r;
    }
    if (id >= 0) {
        ItemSlot_SetItem(target, id);
        r = 1;
    }
    return r;
}

/* Turns item a into id; when b combined with it then gives result 0x14, b turns into what that names. Returns 1 when
   a changed.
   Both games. */
s32 replace_pair_content_with_reverse_type14_followup_candidate(ItemSlot *a, ItemSlot *b, s16 id) {
    s16 other;
    s32 changed = 0;

    if (id >= 0) {
        ItemSlot_SetItem(a, id);
        changed = 1;
        if (Item_FindCombine(b, a, &other) == 0x14) {
            if (other >= 0) {
                ItemSlot_SetItem(b, other);
            }
        }
    }
    return changed;
}

/* Tries to combine two active item slots by their recipe: merges the stacks or changes and removes one; returns
   the result.
   Both games. */
s32 apply_active_resource_pair_recipe_types_three_four_candidate(u8 first, u8 second) {
    s32 r = 0;
    ItemSlot *x = &gRoomItems[first];
    ItemSlot *y = &gRoomItems[second];
    s16 arg;
    s16 kind;

    if (x->active == 0 || y->active == 0) {
        return 0;
    }
    x->flags |= 1;
    y->flags |= 1;
    kind = Item_FindCombine(x, y, &arg);
    switch ((u8)kind) {
    case 3:
        r = Combine_MergeStacks(x, y);
        break;
    case 4:
        r = Combine_ChangeRemove(x, y, arg);
        break;
    }
    return r;
}

/* Moves up to amount of src's count to dst, as far as dst has room; returns 0 when nothing moved, 1 when some did and 3
   when that used src up.
   File 1 only. */
s32 transfer_resource_quantity(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->count;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->count > 0) {
            if (amt <= src->count) {
                dst->count += amt;
                src->count -= amt;
            } else {
                dst->count += src->count;
                src->count = 0;
            }
            r = 1;
            if (src->count <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

/* Swaps the counts of two item slots when a is not full and b is not empty; returns 1 when it did.
   File 1 only. */
s32 swap_positive_resource_quantity(ItemSlot *a, ItemSlot *b) {
    s32 swapped = 0;
    s16 mine = a->count;

    if (mine < ItemSlot_TypeInfo(a)->max) {
        if (b->count > 0) {
            a->count = b->count;
            swapped = 1;
            b->count = mine;
        }
    }
    return swapped;
}

/* The same as transfer_resource_quantity.
   File 1 only. */
s32 transfer_resource_quantity_to_capacity(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->count;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->count > 0) {
            if (amt <= src->count) {
                dst->count += amt;
                src->count -= amt;
            } else {
                dst->count += src->count;
                src->count = 0;
            }
            r = 1;
            if (src->count <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

#ifdef VERSION_F1_PAL
s32 disabled_feature_query_zero(s32 id);
#endif

/* Uses up one of an item slot's quantity (unless free use is on) and sets up its use vectors; returns 0, 1 when
   used up, or 2.
   File 1 only. */
s32 use_resource_instance(s32 slot, void *a, void *b) {
    ItemSlot *it = &gRoomItems[(u8)slot];

    if (it->active == 0) {
        return 0;
    }
    if (is_session_offline() == 1 && (D_0048C026[0] & 1) != 0) {
        configure_resource_instance_use_vectors(slot, a, b);
        return 2;
    }
#ifdef VERSION_F1_PAL
    if (disabled_feature_query_zero(0x4E) != 0) {    /* SLES_515.89: feature 0x4E keeps the count as it is */
        it->count++;
    }
#endif
    it->count--;
    configure_resource_instance_use_vectors(slot, a, b);
    return it->count <= 0 ? 1 : 2;
}

/* Sets the flags and two vectors of an item object that is being used.
   Both games. */
void configure_resource_instance_use_vectors(s32 slot, void *vecA, void *vecB) {
    ItemSlot *it = &gRoomItems[(u8)slot];
    ItemObj *o;

    if (it->active == 0) {
        return;
    }
    it->flags &= ~0x20000;
    o = it->obj;
    if (o == NULL) {
        return;
    }
    o->flags &= ~0x20800;
    o->flags |= 0x180000;
    FIELD(o, s16, 0xC) = 0;
    if (vecA != NULL) {
        memcpy(o->unk20C, vecA, 0xC);
    } else {
        memset(o->unk20C, 0, 0xC);
    }
    if (vecB != NULL) {
        memcpy((u8 *)o + 0x224, vecB, 8);
    } else {
        memset((u8 *)o + 0x224, 0, 8);
    }
}

/* Puts a room item where its holder stands, 90 units up, sets its byte 0x2C to 9 and makes its area.
   File 1 only. */
void start_item_action_nine(s32 index) {
    ItemSlot *item = &gRoomItems[(u8)index];
    DrawObjFull *owner;

    if (item->active != 0) {
        if (item->owner != 0) {
            if (item->owner < 5) {
                owner = &gPlayers[item->owner - 1];
            } else {
                owner = Npc_FindByModel(item->owner - 5);
            }
            if (owner != NULL) {
                *(Vec3 *)item->pos = *(Vec3 *)owner->pos;
                item->pos[1] += 90.0f;
            }
            item->unk2C = 9;
            ItemSlot_MakeArea(item);
        }
    }
}

/* Looks up a combination for the item and the given partner id; returns its result type and writes its extra
   value.
   Both games. */
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(ItemSlot *it, s16 id, s16 *out) {
    s32 r = 0;
    s32 first;
    s32 i;
    s32 n;
    s16 *p;

    if (it == NULL) {
        return 0;
    }
    first = ItemSlot_TypeInfo(it)->combo;
    n = ItemSlot_TypeInfo(it)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    p = (s16 *)gItemCombos + first;
    for (i = 0; i < n; i++, p += 3) {
        if (id == p[2]) {
            r = p[0];
            *out = p[1];
            break;
        }
    }
    return r;
}

/* The same for the unsigned property at 0, over 100; 0.5 for ids out of range.
   Both games. */
f32 get_content_property_zero_scaled(u16 id) {
    f32 r = 0.5f;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = (f32)gItemTypeProps[type].unk0 / 100.0f;
    }
    return r;
}

/* Returns the halfword at 2 of the property record of an item type, found from the item id (ids of 10000 and up
   map to 500 plus the last two digits).
   File 1 only. */
u16 get_content_property_unsigned_half_two(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = gItemTypeProps[type].unk2;
    }
    return r;
}

/* Returns the halfword at 4 of the property record of an item type, found from the item id (ids of 10000 and up
   map to 500 plus the last two digits).
   File 1 only. */
u16 get_content_property_unsigned_half_four(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = gItemTypeProps[type].unk4;
    }
    return r;
}

/* Returns a content's signed property at 6 in gItemTypeProps, over 100 (ids from 10000 up map to 500 + id % 100); 0 for
   ids out of range.
   Both games. */
f32 get_content_property_signed_half_six(u16 id) {
    f32 r = 0.0f;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = (s16)gItemTypeProps[type].unk6 / 100.0f;
    }
    return r;
}

/* In an online session, sends a type 9 message with an item slot, two operation bytes and a position.
   File 1 only. */
void route_resource_operation_message_with_xyz_candidate(u16 a, u8 b, u8 c, Vec3 *pos) {
    u8 m[0x30];         /* match: the original reserves 0x30 bytes of locals (the message is the first 0x14) */

    if (is_session_submode_1_or_2()) {
        m[0] = 9;
        m[1] = 0x14;
        *(u16 *)(m + 4) = a;
        m[6] = b;
        m[7] = c;
        *(Vec3 *)(m + 8) = *pos;
        func_001AF000(5, m, 0, 4);
    }
}

/* In an online session, runs the item operation (use, transform, remove, convert) for the player the message
   names.
   File 1 only. */
void dispatch_routed_resource_operation(s32 slot, u8 who, u8 op, f32 *pos) {
    DrawObjFull *o;

    if (is_session_submode_1_or_2()) {
        if (who < 4) {
            o = &gPlayers[who];
        } else {
            o = Npc_FindByModel(who - 4);
        }
        switch (op) {
        case 0:
            ItemSlot_UseOne(o, slot);
            break;
        case 1:
            consume_or_transform_resource_by_template_flags_candidate(o, slot);
            break;
        case 2:
            remove_compact_and_destroy_actor_resource_candidate(o, slot);
            break;
        case 3:
            convert_item_3201_to_3200(o, slot, pos);
            break;
        case 4:
            release_and_destroy_resource(slot);
            break;
        case 5:
            transform_resource_to_template_half(o, slot);
            break;
        }
    }
}

/* Frees an item slot if it holds a type 0x3200 item and passes operation 4 on for it.
   File 1 only. */
void remove_type3200_and_route_operation_four_candidate(s32 slot) {
    u8 id = slot;

    release_and_destroy_resource(id);
    route_resource_operation_state_message_candidate(id, 0, 4);
}

/* Takes the object of an item slot out and frees the slot when it holds a type 0x3200 item.
   File 1 only. */
void release_and_destroy_resource(s32 slot) {
    if (gRoomItems[(u16)slot].itemId == 0x3200) {
        ItemSlot_RemoveObj(slot);
        ItemSlot_Free(slot);
    }
}

/* Returns the first active, unowned, flagged item slot of the given group and content, or 0 when there is none.
   File 1 only. */
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, u16 content) {
    s32 i;
    u8 r = 0;
    ItemSlot *it = gRoomItems;

    for (i = 0; i < 256; i++, it++) {
        if (it->active != 0 && it->owner == 0 && (it->flags & 1) != 0 && (u8)it->room == group &&
            it->itemId == content && it->owner == 0) {
            r = i;
            break;
        }
    }
    return r;
}
