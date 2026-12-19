/* FILE 2 ONLY | game > items > inventory > inventory_2_f2.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "message.h"

void ItemSlot_MakeArea(void *rec);
DrawObjFull *Npc_FindByModel(s32 n);
extern DrawObjFull gPlayers[];

s32 func_0058AC30(u8 room, s32 id);
s32 ItemSlot_ChangeItem(u8 slot, s32 id);

s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void func_00589150(DrawObjFull *o, u16 slot);
s32 ItemSlot_TestFlags(u8 slot, u32 flags);
void f2_func_0058A9A0(u8 slot);

/* Returns 1.
   File 2 only. */
s32 func_005870D0(void) {
    return 1;
}

/* Returns 1.
   File 2 only. */
s32 func_005870E0(void) {
    return 1;
}

/* Whether the character can use an item, for the three that are limited by what lies in its room: 0xA0 while there
   are under ten 0xA1, 0x2B02 under ten 0x2B01 and 0x2CF4 no 0x2CF7; none of them with status 0x1000000. Any other
   item can.
   File 2 only. */
s8 func_005870F0(ItemSlot *item, DrawObjFull *who) {
    switch (item->itemId) {
    case 0x2CF4:
        if ((s8)func_0058AC30((u8)who->room, 0x2CF7) > 0) {
            return 0;
        }
        break;
    case 0x2B02:
        if ((s8)func_0058AC30((u8)who->room, 0x2B01) >= 10) {
            return 0;
        }
        break;
    case 0xA0:
        if ((s8)func_0058AC30((u8)who->room, 0xA1) >= 10) {
            return 0;
        }
        break;
    default:
        return 1;
    }
    return !(who->status & 0x1000000);
}

/* Returns 1.
   File 2 only. */
s32 func_005871D0(void) {
    return 1;
}

/* Changes an item slot into the given item (setting its count to 5 for item 0x72); returns 1 when the item is
   valid.
   File 2 only. */
s32 func_005877E0(ItemSlot *it, s32 unused, s32 id) {
    s16 v = id;
    s32 r = 0;

    if (v >= 0) {
        ItemSlot_ChangeItem(it->index, id);
        if (v == 0x72) {
            it->count = 5;
        }
        r = 1;
    }
    return r;
}

/* Places a room item on its owner (a player, or the one Npc_FindByModel finds), 90 above it, and makes it an area.
   File 2 only. */
void func_00588650(u8 slot) {
    ItemSlot *rec = &gRoomItems[slot];
    DrawObjFull *owner;

    if (rec->active != 0 && rec->owner != 0) {
        if (rec->owner < 5) {
            owner = &gPlayers[rec->owner - 1];
        } else {
            owner = Npc_FindByModel(rec->owner - 5);
        }
        if (owner != NULL) {
            *(Vec3 *)rec->pos = *(Vec3 *)owner->pos;
            rec->pos[1] += 90.0f;
        }
        rec->unk2C = 9;
        ItemSlot_MakeArea(rec);
    }
}

/* Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot.
   File 2 only. */
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 item) {
    u8 slot;

    if (o != NULL) {
        slot = Char_FindItemSlot(o, item);
        if (slot != 0) {
            route_resource_operation_state_message_candidate(slot, o->kind, 2);
            func_00589150(o, slot);
        }
    }
}

/* Returns a byte of an in-use item slot's type, or -1 when the slot is not usable.
   File 2 only. */
s8 get_resource_template_signed_byte(u8 i) {
    ItemSlot *e = &gRoomItems[i];
    s8 r;

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (ItemSlot_TestFlags(i, 0x10) == 0) {
        return -1;
    }
    r = (s8)gItemInfo[e->type].unkA[0];
    if (e->itemId == 0x2D1E) {
        r = 0x12;
    }
    return r;
}

/* When the slot holds item 0xA1, tells the others (operation 6) and runs f2_func_0058A9A0 on it.
   File 2 only. */
void func_0058A920(u32 slot) {
    if (gRoomItems[(u8)slot].active != 0 && gRoomItems[(u8)slot].itemId == 0xA1) {
        route_resource_operation_state_message_candidate((u8)slot, 0, 6);
        f2_func_0058A9A0(slot);
    }
}
