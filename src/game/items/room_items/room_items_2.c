/* BOTH GAMES | game > items > room items > room_items_2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "job.h"
#include "vu0.h"

void ItemSlot_ClearAll(void);
void Item_LoadPlacesOnline(u16 room);
void Item_LoadPlacesOffline(u16 room);
void Item_LoadRoomFile(u16 room);
void Item_GiveNpcItems(void);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
void ItemSlot_Free(u8 i);
void ItemSlot_RemoveObj(u8 i);

/* Ticks a delayed resource instance's counter (the byte at 1 is cleared first); when it reaches exactly 0 and the item slot it names is
   active, a slot of this room (gOptionsRoom) without an owner gets its object made (and, if the pending flag 0x200000
   was set, its area),
   any other slot just loses the flag.
   match: the NULL test and the active test are one `||` condition (the original's branch over a return). */
extern u16 gOptionsRoom[];
void *ItemSlot_MakeObj(ItemSlot *e);
void ItemSlot_MakeArea(ItemSlot *e);

/* Clears and reloads the scenario's item slots (offline or online), gives free items their count and gives the
   NPCs their items.
   File 1 only. */
void initialize_scenario_resource_records_tables_and_actor_grants_candidate(void) {
    u16 room = gOptions.scenario;
    s32 i;
    ItemSlot *e;

    ItemSlot_ClearAll();
    if (is_session_offline() == 1) {
        Item_LoadPlacesOffline(room);
    } else {
        Item_LoadPlacesOnline(room);
    }
    Item_LoadRoomFile(room);
    if (is_session_offline() == 1 && (gGame.unkC6 & 1)) {
        for (i = 0, e = gRoomItems; i < 256; i++, e++) {
            if (e->active != 0 && e->itemId != 0x20 && ItemSlot_TestFlags(i, 1) != 0 &&
                ItemSlot_TestFlags(i, 0x6000) != 0 && e->count <= 0) {
                e->count = 1;
            }
        }
    }
    Item_GiveNpcItems();
}

/* Takes a marked item object (flag 0x40000000) out of its slot and frees the slot when it is empty and may be freed.
   Both games. */
void release_marked_instance(ItemObj *o) {
    u8 slot;

    if (o->flags & 0x40000000) {
        slot = o->index;
        ItemSlot_RemoveObj(slot);
        if (gRoomItems[slot].count <= 0) {
            if (ItemSlot_TestFlags(slot, 0x40000)) {
                ItemSlot_Free(slot);
            }
        }
    }
}

/* Both games. */
void activate_delayed_resource_instance_only_at_exact_zero_counter_candidate(void *o) {
    ItemSlot *s;
    s32 n;

    FIELD(o, u8, 1) = 0;
    n = FIELD(o, s16, 0x10) - 1;
    FIELD(o, s16, 0x10) = n;
    if ((s16)n == 0) {
        s = &gRoomItems[FIELD(o, u8, 0x240)];
        if (s == NULL || s->active == 0) {
            return;
        }
        if (gOptionsRoom[0] == (u8)s->room && s->owner == 0) {
            ItemSlot_MakeObj(s);
            if (s->flags & 0x200000) {
                s->flags &= ~0x200000;
                if (s->owner == 0) {
                    ItemSlot_MakeArea(s);
                }
            }
        } else {
            s->flags &= ~0x200000;
        }
    }
}
