/* FILE 1 ONLY | game > items > item actions > item_actions_f1.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

void ItemSlot_PutAway(u8 slot);
s8 remap_active_resource_content_zero_one_b(s8 slot);
extern u8 D_00476890[];
extern u8 D_00476888[];
extern u8 D_00476DD0[];
extern u16 D_003967D6[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
void func_0034B7D0(s32 a, u16 b, s32 c);
s32 is_locally_controlled_actor(DrawObjFull *o);

/* Remaps a special item's content and puts it away if it is the item in hand. Mode 0 acts only for the player's own actor and mode 1 only for others; logs the change in the actor's item-action word. */
s32 remap_item_content(DrawObjFull *o, s32 mode, s8 slot) {
    s32 result;

    if (o->type != 1) {
        switch ((u8)mode) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            break;
        }
    }
    result = remap_active_resource_content_zero_one_b(slot);
    switch (result) {
    case 1:
        if (o->unkC7C == (u8)slot) {
            ItemSlot_PutAway(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        break;
    }
    if ((u8)mode == 1) {
        return result;
    }
    o->unkD92 |= 0x8000;
    o->unkDA2 = slot;
    return result;
}

/* Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the item taken from it and the item given to the actor. */
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item) {
    s32 index;

    if (owner != 0) {
        index = (u8)owner;
        if (!(*(s32 *)(D_00476890 + index * 0x10E0) & 0x5E4)) {
            if (is_locally_controlled_actor(o) == 1) {
                D_00389690[0]++;
                func_0034B7D0(0xB, D_003967D6[(u8)item * 30], D_00476888[index * 0x10E0]);
            }
            if (is_locally_controlled_actor((DrawObjFull *)(D_00476DD0 + (index - 1) * 0x10E0)) == 1) {
                D_0038968E[0]++;
                func_0034B7D0(0xA, D_003967D6[(u8)item * 30], o->unkB98);
            }
        }
    } else if (is_locally_controlled_actor(o) == 1) {
        func_0034B7D0(0x20, D_003967D6[(u8)item * 30], 0);
    }
}
