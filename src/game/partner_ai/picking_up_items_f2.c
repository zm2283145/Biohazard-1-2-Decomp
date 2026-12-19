/* FILE 2 ONLY | game > partner ai > picking_up_items_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: which of several items it would miss the least. */
#include "partner_ai_file2.h"

/* Of list's items 0x1A2-0x1A4, the one with the least get_single_inventory_priority_byte; -1 without.
   File 2 only. */
s8 pick_lowest_priority_item(DrawObjFull *o, u8 *list, s32 n) {
    s32 i;
    s8 best = -1;
    u8 low = 0xFF;
    u8 it;
    u16 kind;
    u8 v;

    for (i = 0; i < n; i++) {
        it = list[i];
        if (it != 0) {
            kind = gRoomItems[it].itemId;
            if ((u32)(kind - 0x1A2) <= 1 || kind == 0x1A4) {
                v = get_single_inventory_priority_byte(o, it);
                if (v < low) {
                    low = v;
                    best = i;
                }
            }
        }
    }
    return best;
}

/* Which of list's n room items with ids 0xF to 0x12 get_single_inventory_priority_byte rates lowest for obj (-1: none).
   File 2 only. */
s8 pick_lowest_priority_room_item(DrawObjFull *obj, u8 *list, s32 n) {
    s32 i;
    s8 best;
    u8 low;
    u8 rate;

    best = -1;
    low = 0xFF;
    for (i = 0; i < n; i++) {
        if (list[i] != 0 && gRoomItems[list[i]].itemId >= 0xF && gRoomItems[list[i]].itemId < 0x13) {
            rate = get_single_inventory_priority_byte(obj, list[i]);
            if (rate < low) {
                best = i;
                low = rate;
            }
        }
    }
    return best;
}
