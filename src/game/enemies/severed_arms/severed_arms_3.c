/* BOTH GAMES | game > enemies > severed arms > severed_arms_3.c */
/* GAME.BIN: a script flag test, the waiting and idle steps of several enemy kinds and how they pick a target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"

/* File 2 has this function at 0x6CBA10 under its address name. */
#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#endif

/* The room's start state of an actor: a nonzero byte selects the first step directly. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;

extern u16 D_003065AC[];
extern EnemySet D_0071A030[];

extern void *D_0023B268;
extern u8 D_0023BFD8[8];
extern u8 D_0023BFDC[8];
void func_006BBBD0(Thing *t);
void func_006BBF30(Thing *t, s32 motion);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);

/* Sets up an enemy when its room is entered: rebuilds its matrix, clears its fields and enters the
   state its record and the room's scenario select. */
void func_006BAF40(Thing *t) {
    StartView *sv = (StartView *)t;
    u8 set;
    s32 start;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk1A8 = 0;
    t->unk1D8 = D_0023B268;
    t->unk551 = 0;
    t->unk552 = 0;
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    set = t->set;
    if (D_003065AC[0] != D_0071A030[set].room) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    }
    if (D_0071A030[set].unk45 & 3) {
        func_006BBF30(t, D_0023BFD8[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0;
        t->visible = 0;
    } else {
        start = sv->startStep;
        if (start != 0) {
            func_006BBF30(t, D_0023BFDC[start & 0xFF]);
            t->act[0] = 5;
            t->act[1] = sv->startStep;
            t->act[2] = 0;
            t->act[3] = 0;
            t->visible = 0;
            return;
        }
        func_006BBF30(t, 0);
        t->unkBA3 = 0;
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006BBBD0(t);
    }
    t->unkC36 = 1;
}
