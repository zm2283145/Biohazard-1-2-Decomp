// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > inventory > inventory_3.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "shot.h"
#include "options.h"

/* A carried item's look, by holder kind and the item type's column. */
#ifdef VERSION_F2
extern u8 D_0073039C[][16];
extern u16 gOptionsRoom[];       /* the room shown */
#else
extern s32 D_006EF3AC[][7];
#endif

s32 Item_CanTake(u16 who, u8 item);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_RemoveObj(u8 i);
void *ItemSlot_MakeObj(ItemSlot *e);
s32 update_resource_quantity_cost_and_classify_use_result_candidate(ItemSlot *it, DrawObjFull *user);
s32 is_locally_controlled_actor(DrawObjFull *o);
void trigger_scenario_event(s32 op);
s32 apply_resource_health_status_effects_and_local_followups_candidate(ItemSlot *it, DrawObjFull *user);
s32 deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate(ItemSlot *it, DrawObjFull *user);
s32 resource_effect_mask40_returns_zero(ItemSlot *it, DrawObjFull *user);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
char *get_interaction_prompt_string(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void Char_Recover(DrawObjFull *o, s32 cond);
void record_local_owner_resource_effect_event_candidate(ItemSlot *it, s32 mode, DrawObjFull *p);
extern s16 D_006D62B8[];
void ItemSlot_SetItem(ItemSlot *e, s16 id);

extern ItemInfo D_00717580;     /* (for no type) */
extern u8 *gLastItemObj;
void *memset(void *p, s32 c, u32 n);

s32 transform_resource_to_template_half(DrawObjFull *o, u8 slot);
void route_resource_operation_state_message_candidate(u8 slot, s32 player, s32 value);
void rebind_resource_instance_content_and_indexed_blocks_candidate(void *obj, u16 id);
s16 ItemSlot_GetFullCount(u8 i);
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);

#ifdef VERSION_F2
typedef struct {
    s16 max;
    u8 pad[0x16];
} ItemMaxView;
extern ItemMaxView D_0075D108[];
#endif

/* Puts the carried item `held` where the room item `item` lies and gives `item` to held's owner. Returns 1 when
   swapped, 2 when the owner cannot take it, 0 when there was nothing to swap.
   Both games. */
s32 exchange_world_and_owned_resource_metadata_candidate(u8 item, u8 held) {
    ItemSlot *taken;
    ItemSlot *left;
    s32 result;
#ifndef VERSION_F2
    ItemInfo *info;
#endif

    result = 0;
    taken = &gRoomItems[item];
    left = &gRoomItems[held];
    if (taken->active == 0 || left->active == 0) {
        return 0;
    }
    taken->flags |= 1;
    left->flags |= 1;
    if (taken->owner == 0 && left->owner != 0) {
        if (!Item_CanTake(left->owner - 1, item)) {
            return 2;
        }
        taken->owner = left->owner;
        taken->unk2C = ItemSlot_TypeInfo(taken)->unkC + 2;
        taken->flags |= 0x800;
        /* match: unk1 is read unsigned here (lbu) and unk2D signed (lb); plain copies load them the other way. */
        *(u8 *)&left->room = *(u8 *)&taken->room;
        left->place = taken->place;
        left->owner = 0;
        left->unk2D = *(s8 *)&taken->unk2D;
        left->flags |= taken->flags & 0xC00;
#ifdef VERSION_F2
        left->unk2C = D_0073039C[(s8)left->unk2D][ItemSlot_TypeInfo(left)->unkC];
#else
        info = ItemSlot_TypeInfo(left);
        left->unk2C = D_006EF3AC[(s8)left->unk2D][info->unkC];
#endif
        taken->flags &= ~0x400;
        if (taken->inRoom != 0) {
            *(Vec3 *)left->pos = *(Vec3 *)taken->unk30;
            left->unk14 = 0;
            left->unk16 = taken->unk2E;
            taken->inRoom = 0;
        } else {
            *(Vec3 *)left->pos = *(Vec3 *)taken->pos;
            memcpy(&left->unk14, &taken->unk14, 4);
        }
        ItemSlot_RemoveObj(item);
#ifdef VERSION_F2
        if ((u8)left->room == gOptionsRoom[0])
#endif
        {
            ItemSlot_MakeObj(left);
        }
        result = 1;
    }
    return result;
}

/* For an item slot in use with an owner: runs the cost update when its type has flag 1, takes one off the count when the
   update says 1, uses the slot up when the count has run out and the type has flag 0x40000. Returns 0, 1 (used), 2 (used
   up) or 3 (the update said 3). */
/* match: K&R parameters, so the u8 item reaches ItemSlot_UseUp unmasked. */
s8 func_00581A00(item, user)
u8 item;
DrawObjFull *user;
{
    u32 flags;
    s8 r;
    s8 res;
    ItemSlot *s;

    s = &gRoomItems[(u8)item];
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    s->flags &= ~0x40;    /* SLES_515.89 and the US discs mark (0x40) an item that could not be used */
#endif
    r = 0;
    res = 0;
    if (s->active == 0 || s->count <= 0) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        s->flags |= 0x40;
#endif
        return 0;
    }
    if (s->owner != 0) {
        flags = ItemSlot_TypeInfo(s)->flags;
        if (flags & 1) {
            r = update_resource_quantity_cost_and_classify_use_result_candidate(s, user);
        }
        if (s->count > 0 && r) {
            if (r == 1) {
#ifdef VERSION_F1_PAL
                if (disabled_feature_query_zero(0x4E) != 0) {    /* SLES_515.89: a setting that keeps the count */
                    s->count++;
                }
#endif
                s->count--;
            }
            res = 1;
            if (s->count <= 0 && (flags & 0x40000)) {
                ItemSlot_UseUp(item);
                res = 2;
            }
        }
        if (r == 3) {
            res = 3;
        }
    }
    return res;
}

/* As func_00581A00 for the item types with an effect (flags 4, 8 or 0x40 give the effect call; the result 4 counts as 2 used up),
   and a local actor hears the item sound (trigger_scenario_event) when anything happened. */
s8 apply_owned_resource_effect_by_exact_template_mask_candidate(item, user)
u8 item;
DrawObjFull *user;
{
    u32 flags;
    s8 r;
    s8 res;
    ItemSlot *s;

    s = &gRoomItems[(u8)item];
    r = 0;
    res = 0;
    if (s->active == 0 || s->count <= 0) {
        return 0;
    }
    if (s->owner != 0) {
        flags = ItemSlot_TypeInfo(s)->flags;
        switch (flags & 0x4C) {
        case 4:
            r = apply_resource_health_status_effects_and_local_followups_candidate(s, user);
            break;
        case 8:
            r = deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate(s, user);
            break;
        case 0x40:
            r = resource_effect_mask40_returns_zero(s, user);
            break;
        }
        if (s->count > 0 && r) {
            if (r == 1) {
#ifdef VERSION_F1_PAL
                if (disabled_feature_query_zero(0x4E) != 0) {    /* SLES_515.89: a setting that keeps the count */
                    s->count++;
                }
#endif
                s->count--;
            }
            res = 1;
            if (is_locally_controlled_actor(user) == 1) {
                trigger_scenario_event(s->itemId);
            }
            if (s->count <= 0 && (flags & 0x40000)) {
                ItemSlot_UseUp(item);
                res = 2;
            }
        }
        if (r == 3) {
            res = 3;
        }
        if (r == 4) {
            res = 2;
        }
    }
    return res;
}

/* Applies the type's effect bits (ItemInfo.unkA[0]) to user: 1 heals (300 under status 8, else D_006D62B8[item id]), 2/4/8
   set a status flag, 0x10 and 0x20 act on its status bits 1 and 2; item 0x138 shows two prompts. Returns whether anything
   happened (0 when there is no user or its status has one of the bits 0x1E0). The mode switch recovers the character; the effect is then recorded.
   match: amount is s16, which is how the original merges the two sources.
   File 1 only. */
s32 apply_resource_health_status_effects_and_local_followups_candidate(ItemSlot *it, DrawObjFull *user) {
    u16 bits;
    s16 amount;
    s32 ret;
    s32 mode;
    s32 events;

    ret = 0;
    mode = 0;
    events = 0;
    if (user == NULL) {
        return 0;
    }
    if (user->status & 0x1E0) {
        return 0;
    }
    bits = ItemSlot_TypeInfo(it)->unkA[0];
    if (user->maxHp > user->hp) {
        if (bits & 1) {
            if (user->status & 8) {
                amount = 300;
            } else {
                amount = D_006D62B8[it->itemId];
            }
            user->hp += amount;
            ret = 1;
            if (user->maxHp < user->hp) {
                user->hp = user->maxHp;
            }
            events |= 1;
        }
    }
    if (bits & 0xE) {
        if (bits & 2) {
            user->flags |= 0x20;
        } else if (bits & 4) {
            user->flags |= 8;
        } else if (bits & 8) {
            user->flags |= 0x10;
        }
        ret = 1;
        events |= 2;
    }
    if (bits & 0x10) {
        if (user->status & 1) {
            mode |= 2;
            ret = 1;
            events |= 4;
        }
    }
    if (bits & 0x20) {
        if (user->status & 2) {
            mode |= 4;
            ret = 1;
            events |= 8;
        }
    }
    if (it->itemId == 0x138) {
        if (!(user->flags & 0x1000)) {
            user->flags |= 0x1000;
            ret = 1;
            if (is_locally_controlled_actor(user) == 1) {
                clear_gameplay_ui_owner_gate_and_close_candidate();
                request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(user, 6);
                create_text_message_unless_suppressed(0, 0x50, 0x17C, 0x3C, 0x18, get_interaction_prompt_string(0x20));
                create_text_message_unless_suppressed(0, 0x50, 0x198, 0x3C, 0x18, get_interaction_prompt_string(0x21));
            }
        }
    }
    if (ret != 0) {
        switch (mode) {
        case 1:
            Char_Recover(user, 1);
            break;
        case 2:
            Char_Recover(user, 2);
            break;
        case 4:
            Char_Recover(user, 3);
            break;
        case 7:
            Char_Recover(user, 4);
            break;
        case 6:
            Char_Recover(user, 5);
            break;
        case 3:
            Char_Recover(user, 6);
            break;
        case 5:
            Char_Recover(user, 7);
            break;
        case 8:
            Char_Recover(user, 8);
            break;
        case 0xF:
            Char_Recover(user, 9);
            break;
        }
        record_local_owner_resource_effect_event_candidate(it, events, user);
    }
    return ret;
}

/* Changes item 0, 1 or 0xB in an active slot to item 0x1C5, 0x1C8 or 0x1C6; returns 1 when it did, else 0.
   Both games. */
s32 remap_active_resource_content_zero_one_b(u8 id) {
    ItemSlot *e = &gRoomItems[id];
    s16 item;

    if (e->active == 0) {
        return 0;
    }
    if (e->itemId == 0) {
        item = 0x1C5;
    } else if (e->itemId == 1) {
        item = 0x1C8;
    } else if (e->itemId == 0xB) {
        item = 0x1C6;
    } else {
        return 0;
    }
    ItemSlot_SetItem(e, item);
    return 1;
}

/* By item id (ids from 10000 are id % 100 + 500).
   Both games. */
s8 Item_TypeOfId(s16 id) {
    if (id >= 10000) {
        id = id % 100 + 500;
    }
    if (id < 0 || id >= 600) {
        return 0;
    }
    return gItemTypeById[id];
}

/* The type info of the item in slot i.
   Both games. */
ItemInfo *ItemSlot_GetInfo(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0 || e->type == 0xFF) {
        return &D_00717580;
    }
    return &gItemInfo[e->type];
}

/* The flags of item slot i's type that are in mask; 0 for an empty slot.
   Both games. */
s32 ItemSlot_TestFlags(u8 i, s32 mask) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return mask & gItemInfo[e->type].flags;
}

/* Uses one of item slot's count for o; at 0 the item leaves o's inventory and its slot.
   Both games. */
void ItemSlot_UseOne(DrawObjFull *o, s32 slot) {
    ItemSlot *e;

    if (o != NULL) {
        e = &gRoomItems[(u16)slot];
        if (e->active != 0) {
            e->count--;
            if (e->count <= 0) {
                remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
                Char_TidyItems(o);
                ItemSlot_UseUp(slot);
            }
        }
    }
}

/* The first item slot in use with flag 1 that holds item id and has an owner; out gets the
   owner's number. NULL when there is none.
   Both games. */
ItemSlot *ItemSlot_FindOwned(s16 id, s16 *out) {
    ItemSlot *e = gRoomItems;
    s32 i;

    for (i = 0; i < 256; i++, e++) {
        if (e->active != 0 && (e->flags & 1) && e->itemId == id && (u16)e->owner > 0) {
            *out = (u16)e->owner - 1;
            return e;
        }
    }
    return NULL;
}

/* Turns the carried item in slot i into item id (with its count, ItemSlot_GetFullCount); 1 if done.
   Both games. */
s32 ItemSlot_ChangeItem(u8 i, s16 id) {
    ItemSlot *e = &gRoomItems[i];
    s32 r = 0;

    if (e->active == 0) {
        return 0;
    }
    if (e->itemId == id) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        ItemSlot_SetItem(e, id);
        e->count = ItemSlot_GetFullCount(i);
        r = 1;
    }
    return r;
}

/* Slot e now holds item id: its type, and its thing in the room's look.
   Both games. */
void ItemSlot_SetItem(ItemSlot *e, s16 id) {
    e->itemId = id;
    e->type = Item_TypeOfId(id);
    if (e->obj != NULL) {
        rebind_resource_instance_content_and_indexed_blocks_candidate(e->obj, id);
    }
}

/* The weapon kind of item slot i's type; -1 for an empty slot.
   Both games. */
s8 func_00584790(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    return gItemInfo[e->type].weapon;
}

/* Byte 0xF of item slot i's type; 0 for an empty slot.
   Both games. */
s8 func_00584800(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return gItemInfo[e->type].unkF;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_2_f2.c. */
/* The byte at 0xA of item slot i's type when the type has flag 0x10; -1 otherwise.
   File 1 only. */
s8 get_resource_template_signed_byte(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (ItemSlot_TestFlags(i, 0x10) == 0) {
        return -1;
    }
    return (s8)gItemInfo[e->type].unkA[0];
}

/* A full stack of the item in slot i (item 0x3717: 1200, or 600 with option unkC).
   Both games. */
s16 ItemSlot_GetFullCount(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
#ifdef VERSION_F2
    return D_0075D108[e->type].max;
#else
    if (e->itemId == 0x3717) {
        return gOptions.halfRate != 0 ? 0x258 : 0x4B0;
#endif
    }
#ifndef VERSION_F2
    return gItemInfo[e->type].max;
}
#endif

/* The class of item slot i by its type's flags: 1 (flag 4), 2 (flag 1), 3 (flag 2), else 4; 0
   for an empty slot.
   Both games. */
s32 ItemSlot_GetClass(u8 i) {
    ItemSlot *e = &gRoomItems[i];
    u32 flags;
    s32 r;

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    flags = gItemInfo[e->type].flags;
    if (flags & 4) {
        r = 1;
    } else if (flags & 1) {
        r = 2;
    } else if (flags & 2) {
        r = 3;
    } else {
        r = 4;
    }
    return r;
}

/* Sets (on 0) or clears the top flag of item slot i's room object.
   Both games. */
void set_resource_instance_high_flag(u8 i, s8 on) {
    ItemSlot *e = &gRoomItems[i];
    ItemObj *o;

    if (e->active == 0) {
        return;
    }
    o = e->obj;
    if (o == NULL) {
        return;
    }
    if (on == 0) {
        o->flags |= 0x80000000;
    } else {
        o->flags &= 0x7FFFFFFF;
    }
}

/* Online: sends message 9/8 (item slot, player, value) to the others with func_001AF000 5. */

/* The nearest pickup (kind 0x3200, active, its item present) to pos within 100 in height: its
   place into out and its item slot returned; 0 when none.
   Both games. */
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    f32 best = 10000;
    u8 r = 0;
    u8 *p;
    u8 *hit = NULL;
    f32 d;

    p = gLastItemObj;
    goto test;
loop:
#ifdef VERSION_F2
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == 0x2B01 && *(s8 *)&gRoomItems[p[0x240]] != 0 &&
        flAbs(pos[1] - FIELD(p, f32, 0x204)) < 200.0f) {
#else
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == 0x3200 && *(s8 *)&gRoomItems[p[0x240]] != 0 &&
        flAbs(pos[1] - FIELD(p, f32, 0x204)) < 100.0f) {
#endif
        d = flvecCalcDistance(pos, (f32 *)(p + 0x200));
        if (d < best) {
            best = d;
            hit = p;
        }
    }
    p = FIELD(p, u8 *, 0x1C);
test:
    if (p != NULL) {
        goto loop;
    }
    if (hit != NULL) {
        *(Vec3 *)out = *(Vec3 *)(hit + 0x200);
        r = hit[0x240];
    }
    return r;
}

/* (Room 0x29) the timed items (id 0x3717) o has on it count down (0xC84; 0xC88 too for
   character 6); one at 0 that transform_resource_to_template_half takes goes through route_resource_operation_state_message_candidate. 1 when one did.
   Both games. */
#ifdef VERSION_F2
s32 tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(void) {
#else
s32 tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(DrawObjFull *o) {
    s32 i;
    s32 r = 0;
    ItemSlot *it;
    u8 *p;
    u8 s;

    if (o == NULL) {
#endif
        return 0;
    }
#ifndef VERSION_F2
    if (gOptions.scenario != 0x29) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        p = &o->items[i];
        if (*p != 0) {
            it = &gRoomItems[*p];
            if (it->itemId == 0x3717) {
                if (it->count >= 0) {
                    it->count--;
                }
                if (it->count == 0) {
                    s = *p;
                    if ((s8)transform_resource_to_template_half(o, s)) {
                        route_resource_operation_state_message_candidate(s, o->kind, 5);
                        r = 1;
                    }
                }
            }
        }
    }
    if (o->character == 6) {
        for (i = 0; i < 32; i++) {
            p = &o->extraItems[i];
            if (*p != 0) {
                it = &gRoomItems[*p];
                if (it->itemId == 0x3717) {
                    if (it->count >= 0) {
                        it->count--;
                    }
                    if (it->count == 0) {
                        s = *p;
                        if ((s8)transform_resource_to_template_half(o, s)) {
                            route_resource_operation_state_message_candidate(s, o->kind, 5);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}
#endif
#ifdef VERSION_F1
/* After combining (kind, giving item arg), the file notes it unlocks for o's character
   (Log_EventRecordWithValues): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19.
   File 1 only. */
void record_local_actor_resource_recipe(s32 kind, s16 arg, s16 x, DrawObjFull *o) {
    u8 c;

    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    c = o->character;
    if (c == 3 && (kind == 15 || kind == 16)) {
        switch (arg) {
        case 0x136:
            Log_EventRecordWithValues(0x13, (u16)x, 0);
            break;
        case 0x13A:
            Log_EventRecordWithValues(0x14, (u16)x, 0);
            break;
        case 0x137:
            Log_EventRecordWithValues(0x15, (u16)x, 0);
            break;
        case 0x13B:
            Log_EventRecordWithValues(0x16, (u16)x, 0);
            break;
        case 0x13C:
            Log_EventRecordWithValues(0x17, (u16)x, 0);
            break;
        case 0x13D:
            Log_EventRecordWithValues(0x18, (u16)x, 0);
            break;
        }
    } else if (c == 4 && (kind == 0x11 || kind == 0x12 || kind == 0x13)) {
        switch (arg) {
        case 0x71:
            Log_EventRecordWithValues(0x1A, 0, 0);
            break;
        case 0x1D:
            Log_EventRecordWithValues(0x1B, 0, 0);
            break;
        case 0x73:
            Log_EventRecordWithValues(0x1C, 0, 0);
            break;
        case 0:
        case 1:
            Log_EventRecordWithValues(0x1D, 0, 0);
            break;
        case 0xB:
            Log_EventRecordWithValues(0x1E, 0, 0);
            break;
        }
    } else if (kind == 9 || kind == 10) {
        switch (arg) {
        case 0x72:
            Log_EventRecordWithValues(0x19, 0, 0);
            break;
        }
    }
}
#endif
