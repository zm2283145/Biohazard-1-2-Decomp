// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > items.c */
/* The room's items: placements (item%03d%02d.tbl, by difficulty and a random pick), the item
   types and spots (item%03d.dat) and what the NPCs carry. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"

extern ItemObj D_003C51B0[0x40];
extern ItemObj *D_00386950[0x40];   /* the free ones */
extern ItemObj *D_0023BDB4;         /* the list's first */
extern ItemObj *D_0023BDB8;         /* its last */

void *memset(void *p, s32 c, u32 n);
void ItemSlot_ClearReservations(u8 p);

/* A new (cleared) item thing, put last in the list (first when at != 0); NULL when none is free. */
ItemObj *ItemObj_Alloc(s32 at) {
    ItemObj *o;

    if (D_0023BDB0 == 0) {
        return NULL;
    }
    D_0023BDB0--;
    o = D_00386950[D_0023BDB0];
    memset(o, 0, sizeof(ItemObj));
    o->slot = (u32)((u8 *)o - (u8 *)D_003C51B0) / sizeof(ItemObj);
    if (D_0023BDB8 == NULL) {
        D_0023BDB4 = o;
        D_0023BDB8 = o;
        o->next = NULL;
        o->prev = NULL;
    } else if (at == 0) {
        o->prev = D_0023BDB8;
        o->next = NULL;
        D_0023BDB8->next = o;
        D_0023BDB8 = o;
    } else {
        o->prev = NULL;
        o->next = D_0023BDB4;
        D_0023BDB4->prev = o;
        D_0023BDB4 = o;
    }
    return o;
}

/* Gives an item thing back (0 when the pool is full). */
s32 ItemObj_Free(ItemObj *o) {
    if (D_0023BDB0 == 0x40) {
        return 0;
    }
    D_00386950[D_0023BDB0] = o;
    D_0023BDB0++;
    if (D_0023BDB8 == o) {
        if (o->prev == NULL) {
            D_0023BDB4 = NULL;
            D_0023BDB8 = NULL;
        } else {
            o->prev->next = NULL;
            D_0023BDB8 = o->prev;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    if (D_0023BDB4 == o) {
        if (o->next == NULL) {
            D_0023BDB4 = NULL;
            D_0023BDB8 = NULL;
        } else {
            o->next->prev = NULL;
            D_0023BDB4 = o->next;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    o->next->prev = o->prev;
    o->prev->next = o->next;
    memset(o, 0, sizeof(ItemObj));
    return 1;
}

/* Clears every room item's unk2A. */
void ItemSlot_ClearAllReservations(void) {
    s32 i;
    ItemSlot *e;

    for (i = 0, e = D_003967D0; i < 256; i++, e++) {
        if (e->active != 0) {
            e->unk2A = 0;
        }
    }
}

/* Player who reserves slot i (being picked up). */
void ItemSlot_Reserve(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        e->unk2A = who + 1;
    }
}

/* Player who (0xFF: anyone) lets go of slot i's reservation. */
void ItemSlot_Release(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if (e->unk2A == who + 1) {
            e->unk2A = 0;
        }
        if (who == 0xFF) {
            e->unk2A = 0;
        }
    }
}

/* Whether slot i is reserved by someone other than who. */
s32 ItemSlot_IsReservedByOther(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->unk2A == 0) {
        return 0;
    }
    return e->unk2A != who + 1;
}

/* Clears player p's reservation (unk2A: player + 1) on every item slot in use. */
void ItemSlot_ClearReservations(u8 p) {
    s32 i;
    ItemSlot *e;

    for (e = D_003967D0, i = 0; i < 256; i++, e++) {
        if (e->active != 0 && e->unk2A == p + 1) {
            e->unk2A = 0;
        }
    }
}
