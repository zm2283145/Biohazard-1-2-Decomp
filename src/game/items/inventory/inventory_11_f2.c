/* FILE 2 ONLY | game > items > inventory > inventory_11_f2.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "actord.h"
#include "gamedecl.h"

extern ItemSlot gRoomItems[];
void func_0058A830(u8 i, u16 item, ItemSlot *slot);
void route_resource_operation_state_message_candidate(u16 slot, u8 b, u8 op);
void func_0058A890(u16 i);

/* Swaps the counts of two item slots. Returns 1.
   File 2 only. */
s32 func_00587A50(ItemSlot *a, ItemSlot *b) {
    s16 count = b->count;

    b->count = a->count;
    a->count = count;
    return 1;
}

/* Takes one from the count of an item slot that holds item 0x2B01; with none left, hands the slot to
   func_0058A830.
   File 2 only. */
void func_0058A460(u16 i) {
    ItemSlot *slot = &gRoomItems[i];
    u16 item;

    if (slot->active != 0) {
        item = slot->itemId;
        if (item == 0x2B01) {
            slot->count--;
            if (slot->count <= 0) {
                func_0058A830(i, item, slot);
            }
        }
    }
}

/* Asks for operation 4 on an item slot in use and lets func_0058A890 take its item out of the room.
   File 2 only. */
void func_0058A830(u8 i, u16 item, ItemSlot *slot) {
    if (gRoomItems[i].active != 0) {
        route_resource_operation_state_message_candidate(i, 0, 4);
        func_0058A890(i);
    }
}
