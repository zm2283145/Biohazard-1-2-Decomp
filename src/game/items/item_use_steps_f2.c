// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item_use_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's use of the item in hand, items that are put down where a character stands, and the zone round an item. */

#include "common.h"
#include "enums/item_id.h"
#include "item_use_steps_f2.h"

/* Uses one of the item in a character's hand and puts away what is used up. Returns what apply_owned_resource_quantity_policy did.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; s32 v[1]; } f_D_0038ADDC;
} D_00389658;
#undef D_0038ADDC
#define D_0038ADDC (D_00389658.f_D_0038ADDC.v)
   Runs when update_held_item calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_UseHandItem(DrawObjFull *o, s32 item) {
    s32 r;
    u8 *hand = &o->handItem;

    if ((u8)item == 0) {
        return 0;
    }
    r = (s8)apply_owned_resource_quantity_policy(item, o);
    if (is_locally_controlled_actor(o) == 1 && r != 0) {
        D_0038AE15[0] = 1;
        if (gWeapons[(u16)o->weaponKind].flags & 0x10) {
            D_0038ADDC[0]++;
        }
    }
    switch ((s8)r) {
    case 0:
        request_actor_sound_or_class1_remap(o, 1);
        break;
    case 1:
        break;
    case 2:
        Char_TakeOutItem(o, *hand);
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 3:
        if (gRoomItemId[*hand].id == 0x1C2) {
            ItemSlot_PutAway(*hand);
            *hand = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            Char_TidyItems(o);
        }
        break;
    }
    return r;
}

/* Puts items 0x2CF4, 0x2B02 and 0xA0 down where a character stands, unless the room has enough of them already. Returns
   4 when it did.
   Runs when apply_owned_resource_effect_by_exact_template_mask_candidate calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Item_PutDownWithinLimit(PutDownItem *it, ActorF2 *o) {
    f32 at[3];

    if (is_locally_controlled_actor(o) == 1) {
        if (o->unkBB8 & 0x1000000) {
            return 0;
        }
        switch (it->id) {
        case 0x2CF4:
            if (RoomItem_CountInRoom(o->room, 0x2CF7) > 0) {
                return 0;
            }
            break;
        case 0x2B02:
            if (RoomItem_CountInRoom(o->room, 0x2B01) >= 10) {
                return 0;
            }
            break;
        case 0xA0:
            if (RoomItem_CountInRoom(o->room, 0xA1) >= 10) {
                return 0;
            }
            if (is_session_offline() == 1 && o->unkBB4 != 0 && Char_FindItemSlot(o, ITEM_LIGHTER) == 0) {
                return 0;
            }
            break;
        default:
            return 0;
        }
    } else {
        if (it->id != 0x2CF4 && it->id != 0x2B02 && it->id != 0xA0) {
            return 0;
        }
    }
    Item_GetDropPoint(it, o, at);
    Item_PutDownPlaced(o, it->slot, at);
    return 4;
}

/* The zone of an item: a character in it is offered the item, with how high it lies; one who may not have it gets the
   zone's line.
   Runs as entry 0 of the table that dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Zone_OfferItem(void *z) {
    ItemSpotZone *spot;
    DrawObjFull *o;
    ItemSlot *it;
    ItemHeight *place;
    f32 y;
    s32 i;

    if (z == NULL) {
        return;
    }
    o = ((ItemSpotZone *)z)->who;
    spot = z;
    if (test_resource_contact_actor_selector_and_expected_boolean_candidate(spot, o) == 0) {
        if (spot->text != 0xFFFF) {
            TimedText_ShowMode0WithPriority(spot->text, 60, 3);
        }
        return;
    }
    it = &gRoomItems[(u8)spot->item];
    if (it->active == 0) {
        return;
    }
    place = it->obj;
    if (place != NULL && (it->inRoom != 0 || place->unk220 == 0)) {
        y = place->y;
    } else {
        y = 0.5f * (spot->y1 + spot->y0);
    }
    if (((ActorF2 *)o)->unkBB8 & 8) {
        if (!(y < 20.0f + ((ModelHead *)o->model)->head->pos.y)) {
            return;
        }
        o->pickUpHeight = 0;
    } else {
        y -= o->pos[1];
        for (i = 0; i < 4; i++) {
            if (y < D_00728E70[i]) {
                break;
            }
        }
        o->pickUpHeight = i;
    }
    o->pickUpAsked = 1;
    o->pickUpItem = spot->item;
    if (Item_CanTake(o->kind, (u8)spot->item) == 0) {
        o->pickUpAsked = 3;
    }
}
