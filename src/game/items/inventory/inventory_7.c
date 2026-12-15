/* BOTH GAMES | game > items > inventory > inventory_7.c */
/* GAME.BIN, shared by both games: what character 4 can make from a special item. */

#include "common.h"
#include "object.h"
#include "item.h"

#ifdef VERSION_F2
#define classify_owner_inventory_199_special_resource_recipe_candidate func_00588960
#endif

extern DrawObjFull D_00476DD0[];
extern s16 D_006D6540[];       /* {item id it accepts, item id it becomes} pairs, per item `a` */

#define RECIPE_KIT 0x199
#define COMBINE_CONVERT 0x11

/* While the owner carries a kit with uses left, items `a` can turn item `b` into another one: returns 0x11 with the new
   id in `result`, or 0. */
s16 classify_owner_inventory_199_special_resource_recipe_candidate(ItemSlot *a, ItemSlot *b, s16 *result) {
    s32 hasKit;
    s32 i;
    s16 kind;
    s16 *pair;
    DrawObjFull *o;
    s32 count;
    s32 first;

    o = &D_00476DD0[(u16)a->owner - 1];
    hasKit = 0;
    kind = 0;
    for (i = 0; i < 32; i++) {
        if (o->unkC88[i] != 0 && D_003967D0[o->unkC88[i]].unk6 == RECIPE_KIT && D_003967D0[o->unkC88[i]].unk24 > 0) {
            hasKit = 1;
            break;
        }
    }
    if (!(s16)hasKit) {
        return 0;
    }
    switch (a->unk6) {
    case 0x1C:
        first = 0;
        count = 1;
        break;
    case 0x66:
        first = 2;
        count = 2;
        break;
    case 0x67:
        first = 6;
        count = 2;
        break;
    case 0x6A:
        first = 10;
        count = 1;
        break;
    case 0x6F:
        first = 12;
        count = 2;
        break;
    case 0x76:
        first = 16;
        count = 1;
        break;
    case 0x1C2:
        first = 18;
        count = 1;
        break;
    case 0x1C7:
        first = 20;
        count = 1;
        break;
    default:
        count = 0;
        break;
    }
    if (count <= 0) {
        return 0;
    }
    for (i = 0, pair = &D_006D6540[first]; i < count; i++, pair += 2) {
        if (b->unk6 == pair[0]) {
            *result = pair[1];
            kind = COMBINE_CONVERT;
            break;
        }
    }
    return kind;
}
