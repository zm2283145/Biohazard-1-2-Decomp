// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > items > item actions > item_actions_2.c */
/* GAME.BIN: the characters' item slots (unkC88). Character 6 has 4 more slots (1-4); character 7
   a pouch of 9 for each of the items 0x12C-0x12E (slots 1, 10, 19). */

#include "common.h"
#include "object.h"
#include "item.h"

void Char_TidyItems(DrawObjFull *p);
s32 ItemSlot_TestFlags(u8 slot, s32 mask);
void flMemcpy(void *dst, const void *src, s32 n);
void *memset(void *p, s32 c, u32 n);

/* Puts item slot in the first free of o's four (then Char_TidyItems).
   Both games. */
void Char_AddItem(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->items[i] == 0) {
            o->items[i] = gRoomItems[slot].index;
            break;
        }
    }
    Char_TidyItems(o);
}

/* Item slot is added to p's extra slots.
   Both games. */
void Char_AddExtraItem(DrawObjFull *p, u8 slot) {
    u32 i;
    u16 id;

    if (p->character == 6) {
        for (i = 0; i < 4; i++) {
            if (p->extraItems[1 + i] == 0) {
                p->extraItems[1 + i] = gRoomItems[slot].index;
                break;
            }
        }
    }
    if (p->character == 7) {
        id = gRoomItems[slot].itemId;
        if (id >= 0x12C && id < 0x12F) {
            switch (id) {
            case 0x12C:
                for (i = 0; i < 9; i++) {
                    if (p->extraItems[1 + i] == 0) {
                        break;
                    }
                }
                p->extraItems[1 + i] = gRoomItems[slot].index;
                break;
            case 0x12D:
                for (i = 0; i < 9; i++) {
                    if (p->extraItems[10 + i] == 0) {
                        break;
                    }
                }
                p->extraItems[10 + i] = gRoomItems[slot].index;
                break;
            case 0x12E:
                for (i = 0; i < 9; i++) {
                    if (p->extraItems[19 + i] == 0) {
                        break;
                    }
                }
                p->extraItems[19 + i] = gRoomItems[slot].index;
                break;
            }
        }
    }
    Char_TidyItems(p);
}

/* Tidies p's slots: unkC84 (4: those with flag 0x20000 first, no repeats, packed) and unkC88
   (from 1: flag 0x20000 first, packed; character 7: sorted into her pouches).
   Both games. */
void Char_TidyItems(DrawObjFull *p) {
    u8 a[5];
    u8 b[0x21];
    u8 c[0x1D];
    u8 i;
    u8 n;
    u8 j;
    u8 k;
    u8 n1;
    u8 n2;
    u8 n3;

    for (i = 0; i < 5; i++) {
        a[i] = 0;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (p->items[i] != 0 && ItemSlot_TestFlags(p->items[i], 0x20000) != 0) {
            a[n++] = p->items[i];
        }
    }
    for (i = 0; i < 4; i++) {
        if (p->items[i] != 0 && ItemSlot_TestFlags(p->items[i], 0x20000) == 0 && n < 4) {
            a[n++] = p->items[i];
        }
    }
    if (n >= 2) {
        for (j = 0; j < n; j++) {
            if (a[j] != 0) {
                for (k = j + 1; k < n; k++) {
                    if (j != k && a[j] == a[k]) {
                        a[k] = 0;
                    }
                }
            }
        }
    }
    k = 0;
    for (j = 0; j < n; j++) {
        if (a[j] == 0) {
            a[k] = a[j + 1];
            a[j + 1] = 0;
            if (a[k] != 0) {
                k++;
            }
        } else {
            k++;
        }
    }
    n = k;
    for (i = 0; i < 4; i++) {
        if (i >= n) {
            p->items[i] = 0;
        } else {
            p->items[i] = a[i];
        }
    }

    for (i = 0; i < 33; i++) {
        b[i] = 0;
    }
    n = 1;
    switch (p->character) {
    case 7:
        memset(c, 0, 0x1D);
        c[0] = p->extraItems[0];
        n1 = n2 = n3 = 0;
        for (i = 1; i < 29; i++) {
            k = p->extraItems[i];
            if (k != 0) {
                switch (gRoomItems[k].itemId) {
                case 0x12C:
                    c[1 + n1++] = k;
                    break;
                case 0x12D:
                    c[10 + n2++] = k;
                    break;
                case 0x12E:
                    c[19 + n3++] = k;
                    break;
                default:
                    c[0x1C] = k;
                    break;
                }
            }
        }
        flMemcpy(p->extraItems, c, 0x1D);
        return;
    default:
        break;
    }
    for (i = 1; i < 32; i++) {
        if (p->extraItems[i] != 0 && ItemSlot_TestFlags(p->extraItems[i], 0x20000) != 0) {
            b[n++] = p->extraItems[i];
        }
    }
    for (i = 1; i < 32; i++) {
        if (p->extraItems[i] != 0 && ItemSlot_TestFlags(p->extraItems[i], 0x20000) == 0 && n < 0x20) {
            b[n++] = p->extraItems[i];
        }
    }
    for (i = 1; i < 32; i++) {
        if (i >= n) {
            p->extraItems[i] = 0;
        } else {
            p->extraItems[i] = b[i];
        }
    }
}

/* Whether item slot's type lacks flag 1.
   Both games. */
s32 test_selected_resource_template_flag_one_is_absent_candidate(DrawObjFull *o, u8 slot) {
    return ItemSlot_TestFlags(slot, 1) == 0;
}
