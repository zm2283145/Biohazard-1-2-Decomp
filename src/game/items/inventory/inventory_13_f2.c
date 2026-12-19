// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > inventory > inventory_13_f2.c */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"

typedef struct {
    s16 with;           /* the other item's id */
    s16 arg;
    s16 kind;           /* how they combine (Item_Combine) */
} ItemCombo;
extern u8 gItemCombos[0x300];
extern DrawObjFull gPlayers[];
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s16 func_00588960(ItemSlot *a, ItemSlot *b, s16 *arg);

/* Finds how items a and b combine: returns the kind, with its argument in arg, or 0. When both belong to character 4,
   func_00588960 is asked first for eight of its items.
   File 2 only. */
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s32 first;
    ItemCombo *c;
    s32 i;
    s32 n;

    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    if ((u16)a->owner < 5 && (u16)b->owner < 5 && gPlayers[(u16)a->owner - 1].character == 4 &&
        gPlayers[(u16)b->owner - 1].character == 4) {
        switch (a->itemId) {
        case 0x1C:
        case 0x66:
        case 0x67:
        case 0x6A:
        case 0x6F:
        case 0x76:
        case 0x1C2:
        case 0x1C7:
            kind = func_00588960(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    first = ItemSlot_TypeInfo(a)->combo;
    n = ItemSlot_TypeInfo(a)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    for (i = 0, c = (ItemCombo *)((s16 *)gItemCombos + first); i < n; i++, c++) {
        if (b->itemId == c->with) {
            *arg = c->arg;
            kind = c->kind;
            break;
        }
    }
    return kind;
}
