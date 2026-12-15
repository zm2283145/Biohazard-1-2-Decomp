// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_7_f2.c */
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
    u8 index;           /* 0x06: in D_003FFCA0 */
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

extern ObjC0 D_003FFCA0[0x20];
extern ObjC0 *D_388250[0x20];
extern s16 D_24AFA4;
extern Task *D_24AFA8;
extern Task *D_24AFAC;

/* Takes a task record from the free list, clears it and links it at the front or back of the list. */
Task *func_006958A0(s32 last) {
    Task *t;

    if (D_24AFA4 == 0) {
        return NULL;
    }
    D_24AFA4--;
    t = D_388250[D_24AFA4];
    memset(t, 0, sizeof(Task));
    t->index = (u32)((u8 *)t - (u8 *)D_003FFCA0) / sizeof(Task);
    if (D_24AFAC == NULL) {
        D_24AFA8 = t;
        D_24AFAC = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_24AFAC;
        t->prev = NULL;
        D_24AFAC->prev = t;
        D_24AFAC = t;
    } else {
        t->next = NULL;
        t->prev = D_24AFA8;
        D_24AFA8->next = t;
        D_24AFA8 = t;
    }
    return t;
}
