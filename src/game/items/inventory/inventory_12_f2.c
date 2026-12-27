// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > items > inventory > inventory_12_f2.c */
/* GAME.BIN (File 2): a second batch of near misses. Those under NON_MATCHING behave like the original but do not match
   yet; each carries the reason, the words still different, and the next idea. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
extern u8 D_0048C026[];
void ItemSlot_SetItem(void *slot, s32 item);
void ItemSlot_UseUp(u8 i);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
u8 Char_FindItemSlot(DrawObjFull *obj, u16 a);
void func_00589360(u8 slot, DrawObjFull *who);

extern u8 gOptionsHalfRate[];
extern u8 D_491366[];

/* A room item of kind 0x19A being tended: sets the item (c) on b, gives b its timer (kind 0x17 clears it; 0xA0 sets 300
   or 600 by the byte at 0x3137AC), arms it when bit 0 of 0x491366 is set, and counts a's own timer down: 1 while it
   runs, 2 when it ends. 0 when not a 0x19A actor or no item.
   File 2 only. */
s32 func_00587DC0(ItemSlot *a, ItemSlot *b, s32 c) {
    s32 r = 0;
    s16 item;

    switch (a->itemId) {
    case 0x19A:
        item = c;
        if (item >= 0) {
            ItemSlot_SetItem(b, c);
            r = 1;
            if (item == 0x17) {
                b->count = 0;
            } else if (item == 0xA0) {
                *(s16 *)b->unk26 = gOptionsHalfRate[0] != 0 ? 0x12C : 0x258;
            }
            if (D_491366[0] & 1) {
                if (b->count <= 0) {
                    b->count = 1;
                }
            }
            a->count--;
            if (a->count <= 0) {
                ItemSlot_UseUp(a->index);
                r = 2;
            }
        }
        break;
    }
    return r;
}

/* How a room item is dealt with this frame: 2 (nothing) while bit 0 of 0x491366 is set; otherwise its count drops by 2
   (4 without item 0x1A3) for types with flag 0x2000000, and at a count under 2 a type with flag 0x80000 is used up
   (3). 1 for types with flag 0x1000000 or 0x100000, else 2.
   File 2 only. */
s32 func_00586CC0(ItemSlot *a, DrawObjFull *who) {
    u32 flags = ItemSlot_TypeInfo(a)->flags;

    if (*(u8 *)D_0048C026 & 1) {
        return 2;
    }
    if (flags & 0x2000000) {
        if (Char_FindItemSlot(who, 0x1A3) != 0) {
            a->count -= 2;
        } else {
            a->count -= 4;
        }
        if (a->count <= 0) {
            a->count = 1;
        }
    }
    if (a->count < 2) {
        if (flags & 0x80000) {
            a->count = 0;
            func_00589360(a->index, who);
            return 3;
        }
    }
    if (flags & 0x1000000) {
        return 1;
    }
    /* match: written as a switch so the two results stay separate branches (a plain if becomes a conditional move) */
    switch (flags & 0x100000) {
    case 0:
        return 2;
    }
    return 1;
}
