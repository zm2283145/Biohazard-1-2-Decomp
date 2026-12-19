// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_unlocks_f2.c */
/* DEMO.BIN, File 2 only: what each Collection entry unlocks: the texts of its list rows and the flags it sets. */
#include "common.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"
#include "collection_f2.h"

extern u8 D_00311D55[];
extern u8 D_00311D53[];
extern u8 D_00311D38[];
extern u32 D_003130BC[];
extern u32 D_00312758[];
extern u8 gSystemSave[];         /* the system save */

/* The files that unlock things (id 999 ends the list). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */
extern UnlockFile D_0035A080[];

/* The unlockable list of the second screen. */
typedef struct {
    u16 unk0;
    u16 n;                  /* 0x2 */
    u16 unk4;
    s16 id;                 /* 0x6 */
} UnlockItem;
UnlockItem D_00565450[14] = {
    { 1, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 2, 2, 2 },
    { 1, 3, 3, 3 },
    { 1, 4, 4, 4 },
    { 1, 5, 5, 5 },
    { 1, 6, 6, 6 },
    { 1, 7, 7, 7 },
    { 1, 8, 8, 8 },
    { 1, 9, 9, 9 },
    { 1, 10, 10, 10 },
    { 1, 11, 11, 11 },
    { 1, 12, 12, 12 },
    { 1, 13, 13, 13 },
};

/* Copies the second list's row i's two texts into the screen's.
   File 2 only. */
void func_0054D140(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < gCollectionWork->unk2264) {
        r = gCollectionWork->unk2260;
        r += i;
        decode_ff_xor_message_string(r->name, (char *)w + 0xB0);
        decode_ff_xor_message_string(r->text, (char *)w + 0x1B0);
    }
}

/* Marks entry i's picture as unlocked in the picture table.
   File 2 only. */
void func_0054D770(u32 i) {
    CollectionEntry *e;

    if (i < gCollectionWork->unk224C) {
        e = gCollectionWork->unk2248;
        e += i;
        D_00311D38[e->items[0]] |= (u8)(1 << (e->items[1] - 1));
    }
}

/* Marks the files that entry i's items unlock in the system save.
   File 2 only. */
void CollectionEntry_MarkUnlockedFiles(u32 i) {
    CollectionEntry *e;
    s32 j;
    UnlockFile *f;
    s32 n;
    s32 k;
    u8 *p;
    u8 id;

    if (i < gCollectionWork->unk224C) {
        e = gCollectionWork->unk2248;
        e += i;
        n = e->n;
        p = e->items;
        for (j = 0; j < n; p += 4, j++) {
            id = p[2];
            for (f = D_0035A080, k = 0; f->id != 999; f++, k++) {
                if (f->id == id) {
                    break;
                }
            }
            if (f->id != 999) {
                ((u32 *)gSystemSave)[(k >> 5) + 4] |= 1 << (k % 32);
            }
        }
    }
}

/* Sets bit n of the second unlock byte.
   File 2 only. */
void func_0054D8C0(s32 n) {
    D_00311D55[0] |= (u8)(1 << n);
}

/* Sets bits in the first unlock byte.
   File 2 only. */
void func_0054D8F0(s32 bits) {
    D_00311D53[0] |= (u8)bits;
}

/* Sets flag n in both of the two unlock flag tables.
   File 2 only. */
#pragma push
#pragma optimization_level 4    /* match: at the file's level the bit and the addresses are set up in another order */
void func_0054D910(s32 n) {
    s32 w = n >> 5;
    u32 bit = 1 << (n % 32);

    D_003130BC[w] |= bit;
    D_00312758[w] |= bit;
}
#pragma pop

/* The same as the row text copy for the second list, for the first list.
   File 2 only. */
void func_0054DC70(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < gCollectionWork->unk225C) {
        r = gCollectionWork->unk2258;
        r += i;
        decode_ff_xor_message_string(r->name, (char *)w + 0xB0);
        decode_ff_xor_message_string(r->text, (char *)w + 0x1B0);
    }
}

/* Lists the unlocked items of the second screen, keeping the picked one in view.
   File 2 only. */
void UnlockList_Build(ShopWork *l) {
    u16 i;
    u16 n;
    UnlockItem *it;

    l->pick = 0;
    for (n = 0, i = 0; i < 14; i++) {
        it = &D_00565450[i];
        if (Collection_IsFlagSet(3, it->n) != 0) {
            l->shown[n].id = it->id;
            l->shown[n].unk2 = 0;
            if (i == l->sel) {
                l->pick = n;
            }
            n++;
        }
    }
    l->nShown = n;
    if (n < 4) {
        l->pickTop = 0;
    } else if (n - l->pick >= 4) {
        l->pickTop = l->pick;
    } else {
        l->pickTop = n - 4;
    }
}
