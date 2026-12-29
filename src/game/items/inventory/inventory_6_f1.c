/* FILE 1 ONLY | game > items > inventory > inventory_6_f1.c */
/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
s32 disabled_feature_query_zero(s32 id);
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
void ItemSlot_SetItem(ItemSlot *e, s16 id);
void ItemSlot_UseUp(u8 slot);

/* Uses up one of a type 0x19A item, turning the target slot into the item given; returns 0, 1, or 2 when it was
   used up.
   File 1 only. */
s32 consume_type19a_quantity(ItemSlot *it, ItemSlot *target, s16 id) {
    s32 r = 0;

    if (it->itemId != 0x19A) {
        return 0;
    }
    if (id >= 0) {
        ItemSlot_SetItem(target, id);
#ifdef VERSION_F1_PAL
        r = 1;
        if (disabled_feature_query_zero(0x4E) != 0) {
            it->count++;
        }
        it->count--;
#else
        it->count--;
        r = 1;
#endif
        if (it->count <= 0) {
            ItemSlot_UseUp(it->index);
            r = 2;
        }
    }
    return r;
}

#include "talkcond.h"
