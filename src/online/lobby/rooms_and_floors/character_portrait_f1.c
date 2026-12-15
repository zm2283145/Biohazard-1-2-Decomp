/* FILE 1 ONLY | online > lobby > rooms and floors > character_portrait_f1.c */
/* NETWK.BIN, File 1: the character screen's portrait staging. */
#include "common.h"
#include "capcom/types_4.h"

/* One character in the table D_005ECDD0 (0x14 bytes); the table's first byte is 0xFF for none. */
typedef struct {
    u8 id;                          /* 0x0 */
    u8 unk1[0xB];
    s16 u;                          /* 0xC */
    s16 v;                          /* 0xE */
    u8 unk10[4];
} NetPortrait;

/* One of the carousel's pictures: its texture place (u, v) is set from the character shown in it. */
typedef struct {
    u8 unk0[0x28];
    s16 u;                          /* 0x28 */
    s16 v;                          /* 0x2A */
    u8 unk2C[0x48 - 0x2C];
} NetPortraitPic;                   /* 0x48 */

/* The carousel's work: which slot is first, the eight pictures (0x48 bytes each from 0x344) and each one's slot. */
typedef struct {
    u8 unk0[4];
    s32 first;                      /* 0x4 */
    u8 unk8[0x344 - 8];
    NetPortraitPic pic[8];          /* 0x344 */
    u8 unk584[0x5FC - 0x584];
    s32 unk5FC;                     /* 0x5FC */
    u8 unk600[0x22A4 - 0x600];
    s32 order[8];                   /* 0x22A4 */
} NetPortraitWork;

extern NetPortrait D_005ECDD0[];
extern u8 D_005ECF38[];

/* Takes each of the eight pictures' texture place (u, v) from the characters in rotated order (starting two before the
   first slot), up to the first empty one, and gives picture i the slot i. */
void CharSelect_SetPortraits(NetPortraitWork *w) {
    NetPortraitPic *p;
    NetPortrait *c;
    s32 i;
    s32 k;
    s32 n;

    p = w->pic;
    k = (w->first - 2) & 7;
    for (i = 9; i < 17; i++) {
        c = &D_005ECDD0[k + 9];
        if (c->id == 0xFF) {
            break;
        }
        k = (k + 1) & 7;
        p->u = c->u;
        p->v = c->v;
        n = i - 9;
        /* match: the slot number is computed twice, once as the index and once as the value */
        w->order[n] = i - 9;
        p++;
    }
    w->unk5FC = D_005ECF38[0];
}

/* The character screen's controller state (pointed to by D_003065FC). */
typedef struct {
    u8 unk0[0x14];
    s8 state;                       /* 0x14 */
    u8 unk15[3];
    s16 held;                       /* 0x18 */
    u16 pressed;                    /* 0x1A */
    s16 nav;                        /* 0x1C */
    u8 unk1E[2];
    s32 timer;                      /* 0x20 */
    u8 unk24[0x10];
    s32 result;                     /* 0x34 */
} NetSelectWork;

extern NetSelectWork *D_003065FC[];
extern s32 D_003063E8[];
extern s32 D_003063E0[];
extern u16 D_003063F8[];

s32 disabled_feature_query_zero(s32 flag);
void func_34A3D0(void);
s32 func_34A290(void);
void func_005D40A0(void *w);
void func_1BA7A0(s32 a);
void request_stream_or_prior_transition(s32 a, s32 b, s32 c);

/* Reads the pad, then runs the screen's steps: wait for the movie (or its timeout), then the input controller. */
s32 CharSelect_Step(void) {
    NetSelectWork *w;

    w = D_003065FC[0];
    w->held = D_003063E8[0];
    w->pressed = D_003063E0[0];
    w->nav = D_003063F8[0] | w->pressed;
    switch (w->state) {
    case 0:
        w->state++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->timer = 1;
        } else {
            w->timer = 0x96;
            func_34A3D0();
        }
        break;
    case 1:
        w->timer--;
        if (func_34A290() == 2 || w->timer <= 0) {
            w->timer = 0;
            w->state++;
            request_stream_or_prior_transition(0, 0x45, 0);
        }
        func_1BA7A0(8);
        break;
    case 2:
        func_005D40A0(w);
        break;
    case 3:
        if (w->result == 1) {
            return -1;
        }
        return 1;
    }
    return 0;
}
