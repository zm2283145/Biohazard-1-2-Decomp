/* FILE 2 ONLY | game > items > inventory > inventory_f2.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "vu0.h"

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

extern u16 D_00491190[];            /* the item counted by D_00491188 */
extern u16 D_00491188[];            /* how often each player used it up */
extern Vec3 D_007186A0;             /* the offset from an actor to where it puts an item down */
extern Vec3 D_007186B0;             /* the offset of a set-off item's flash */
extern f32 D_00239CB0;                /* two pi: a heading is 0x10000 to the turn */
extern f32 D_006E76F0[][4][6];      /* by character and condition; the first is a use count */
/* match: read as a struct member, so the value is loaded again after the count is stored. */
typedef struct {
    u8 set;
} OptionByte;
extern u8 gOptionsHalfRate[];               /* File 1's gOptionsHalfRate: shortens the timers when set */
#define OPTION_SET (((OptionByte *)gOptionsHalfRate)->set)
extern u16 gOptionsRoom[];            /* the room we see */
extern DrawObjFull gPlayers[];

s32 is_locally_controlled_actor(DrawObjFull *o);
void trigger_scenario_event(s32 op);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
s16 ItemSlot_GetFullCount(u8 i);
void ItemSlot_RemoveObj(u8 i);
void ItemSlot_Free(u8 i);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s16 *func_005521C0(void *o, f32 *m, f32 *pos, s32 id);
ItemObj *func_00565220(s32 id, s16 frame, s32 x);
void query_floor_height_and_return_class_with_local_scratch_candidate(f32 *pos, u8 *out, s32 want);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 kind);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void f2_func_0058A9A0(u8 slot);
void route_resource_operation_state_message_candidate(u16 slot, u8 who, u8 op);
void func_0058AB30(DrawObjFull *o, u16 slot);

Vec3 D_007186A0 = {
    0.0f,
    45.0f,
    45.0f,
};

Vec3 D_007186B0 = {
    0.0f,
    100.0f,
    0.0f,
};

/* Moves up to a given amount from one item slot to another within the second slot's capacity; returns 0, 1, or 3
   when the source is used up.
   File 2 only. */
s32 func_00588340(ItemSlot *dst, ItemSlot *src, s16 amount) {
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

/* Uses the item once: some turn into another item, some count down and go when empty. 1 when something changed.
   File 1's consume_or_transform_resource_by_template_flags_candidate.
   File 2 only. */
s32 func_00588F90(DrawObjFull *o, u16 slot) {
    s32 result = 0;
    ItemSlot *item;

    if (o == NULL) {
        return 0;
    }
    item = &gRoomItems[slot];
    if (item->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        trigger_scenario_event(item->itemId);
    }
    if (ItemSlot_TypeInfo(item)->flags & 0x80000) {
        if (item->itemId == 0x2971 && o->room != 0x1F) {
            return 0;
        }
        ItemSlot_SetItem(item, ItemSlot_TypeInfo(item)->becomes);
        result = 1;
    } else if (ItemSlot_TypeInfo(item)->flags & 0x40000) {
        item->count--;
        if (item->count <= 0) {
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
            Char_TidyItems(o);
            ItemSlot_UseUp(slot);
            result = 1;
        } else {
            result = 1;
        }
    }
    return result;
}

/* Takes a carried item away for good, counting it for the player when it is the counted one. File 1's
   remove_compact_and_destroy_actor_resource_candidate.
   File 2 only. */
void func_00589150(DrawObjFull *o, u16 slot) {
    ItemSlot *item;

    if (o != NULL) {
        item = &gRoomItems[slot];
        if (item->active != 0) {
            if (is_locally_controlled_actor(o) == 1) {
                trigger_scenario_event(item->itemId);
            }
            if (item->itemId == D_00491190[0]) {
                D_00491188[o->kind]++;
            }
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
            Char_TidyItems(o);
            ItemSlot_UseUp(slot);
        }
    }
}

/* Returns unk2 of the gItemTypeProps entry for an item id (ids from 10000 on use 500 plus their last two digits); 0
   when
   the id has none.
   File 2 only. */
u16 func_00589890(u16 id) {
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

/* Returns unk4 of the gItemTypeProps entry for an item id (ids from 10000 on use 500 plus their last two digits); 0
   when
   the id has none.
   File 2 only. */
u16 func_00589920(u16 id) {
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

/* The point in front of the actor where an item is put down, on the floor there.
   File 2 only. */
void func_0058A4D0(s32 unused, DrawObjFull *o, f32 *out) {
    Vec3 v = D_007186A0;
    u8 kind;
    f32 h;

    flvecRotY((f32 *)&v, D_00239CB0 * (s32)*(u16 *)&o->unk92 / 65536.0f);
    func_003404F0((f32 *)&v, (f32 *)&v, (f32 *)o->pos);
    h = Coll_GetFloorHeight((f32 *)&v, &kind, 1);
    if (kind == 0xFF) {
        h = Coll_GetFloorHeight((f32 *)&v, &kind, 0xFF);
    }
    if (kind != 0xFF) {
        v.y = h;
    } else {
        v.y = ((f32 *)o->pos)[1];
    }
    *(Vec3 *)out = v;
}

/* Puts a used item 0xA0, 0x2B02 or 0x2CF4 down in the room at a point, turned into its placed form (File 1's
   convert_item_3201_to_3200, with three items).
   File 2 only. */
void func_0058A5D0(DrawObjFull *o, u16 slot, f32 *at) {
    ItemSlot *item = &gRoomItems[slot];
    ItemObj *obj;
    s16 uses;

    if (item->active != 0) {
        uses = D_006E76F0[(u8)o->motionGroup][o->condition][0];
        switch (item->itemId) {
        case 0x2CF4:
            ItemSlot_SetItem(item, 0x2CF7);
            item->count = uses + (OPTION_SET ? 0x708 : 0xE10);
            item->place = 0;
            break;
        case 0x2B02:
            ItemSlot_SetItem(item, 0x2B01);
            item->count = ItemSlot_GetFullCount(slot);
            item->place = 0;
            break;
        case 0xA0:
            ItemSlot_SetItem(item, 0xA1);
            item->count = uses + (OPTION_SET ? 0x5A : 0xB4) + 5;
            *(s16 *)item->unk26 = OPTION_SET ? 0x12C : 0x258;
            item->place = o->kind + 1;
            break;
        default:
            return;
        }
        item->owner = 0;
        item->flags |= 0x200000;
        item->flags &= ~0x800;
        item->room = o->room;
        *(Vec3 *)item->pos = *(Vec3 *)at;
        item->pos[1] += 2.0f;
        item->unk16 = 0;
        item->unk14 = 0;
        if (gOptionsRoom[0] == (u8)item->room) {
            if ((obj = func_00565220(item->itemId, uses, 1)) != NULL) {
                *(Vec3 *)obj->pos = *(Vec3 *)item->pos;
                obj->flags = item->flags;
                obj->index = item->index;
                item->obj = obj;
                query_floor_height_and_return_class_with_local_scratch_candidate(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}

/* Sets off a placed item 0xA1: its sound, flash and light, once.
   File 2 only. */
void f2_func_0058A9A0(u8 slot) {
    ItemSlot *item = &gRoomItems[slot];
    ItemObj *obj;

    if (item->active != 0 && item->itemId == 0xA1) {
        obj = item->obj;
        if (obj != NULL) {
            Vec3 v = D_007186B0;

            request_bank1_sound_no_owner(obj->pos, 0x41);
            func_003404F0((f32 *)&v, (f32 *)&v, obj->pos);
            spawn_scaled_effect_by_table(2.0f, (f32 *)&v, 3);
            construct_dual_pool_white_transient_light_from_point_surface_query_candidate((f32 *)&v);
            item->flags |= 0x10000000;
        }
    }
}

/* Tells the session that a placed item 0xA1 has burnt out, then frees it.
   File 2 only. */
void f2_func_0058AA70(u8 slot) {
    ItemSlot *item = &gRoomItems[slot];
    u8 who;
    DrawObjFull *o;

    if (item->active != 0 && item->itemId == 0xA1) {
        who = 0;
        o = NULL;
        if (item->place > 0 && item->place < 5) {
            o = &gPlayers[item->place - 1];
            if (o != NULL) {
                who = o->kind;
            }
        }
        route_resource_operation_state_message_candidate(slot, who, 7);
        func_0058AB30(o, slot);
    }
}

/* Burns out a placed item 0xA1 and frees it.
   File 2 only. */
void func_0058AB30(DrawObjFull *o, u16 slot) {
    ItemSlot *item = &gRoomItems[slot];
    ItemObj *obj;
    s16 *e;

    if (item->active != 0 && item->itemId == 0xA1) {
        obj = item->obj;
        if (obj != NULL) {
            e = func_005521C0(o, obj->mat, obj->pos, 8);
            if (e != NULL) {
                e[6] = 5;
            }
            e = func_005521C0(o, obj->mat, obj->pos, 9);
            if (e != NULL) {
                e[6] = 5;
            }
            if (!(item->flags & 0x10000000)) {
                f2_func_0058A9A0(slot);
                item->flags |= 0x10000000;
            }
        }
        item->count = -1;
        *(s16 *)item->unk26 = -1;
        ItemSlot_RemoveObj(slot);
        ItemSlot_Free(slot);
    }
}
