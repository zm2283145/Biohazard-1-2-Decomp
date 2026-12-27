// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_alloc_f2.c */
/* File 2: taking a free enemy from the pool (Enemy_Alloc; File 1's is in placement.c). */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

typedef struct Task {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[3];
    u8 index;           /* 0x06: in gEnemyPool */
    u8 unk7[0x14 - 7];
    void (*update)(struct Task *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    struct Task *next;  /* 0x1C */
    struct Task *prev;  /* 0x20 */
    u8 unk24[4];
    void *owner;        /* 0x28 */
    u8 unk2C[0xDB0 - 0x2C];
} Task;

typedef Task ObjC0;

extern ObjC0 gEnemyPool[0x20];
extern ObjC0 *D_00386AD0[0x20];
extern s16 D_0023BDEC;
extern Task *D_0023BDF0;
extern Task *gEnemyList;

/* Takes a free enemy from the pool, clears it and links it first in the list (last with back). Returns NULL when
   the pool is empty.
   File 2 only. */
Task *Enemy_Alloc(s32 last) {
    Task *t;

    if (D_0023BDEC == 0) {
        return NULL;
    }
    D_0023BDEC--;
    t = D_00386AD0[D_0023BDEC];
    memset(t, 0, sizeof(Task));
    t->index = (u32)((u8 *)t - (u8 *)gEnemyPool) / sizeof(Task);
    if (gEnemyList == NULL) {
        D_0023BDF0 = t;
        gEnemyList = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = gEnemyList;
        t->prev = NULL;
        gEnemyList->prev = t;
        gEnemyList = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDF0;
        D_0023BDF0->next = t;
        D_0023BDF0 = t;
    }
    return t;
}
