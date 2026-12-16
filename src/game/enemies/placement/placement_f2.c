/* FILE 2 ONLY | game > enemies > placement > placement_f2.c */
/* Placing the room's enemies, and running them every frame. */

/* func_006965E0 is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
   mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"

/* A thing as the pool sees it: 0xDB0 bytes (0xD90 in File 1). */
typedef struct {
    u8 unk0[0xDB0];
} PoolEntry;

#define D_00491192 (*(u8 *)0x491192)

extern s16 D_24AFA4; /* how many things are free */
extern s32 D_24AFA8; /* the list's last */
extern s32 D_24AFAC; /* the list of things */
extern PoolEntry *D_388250[50]; /* the free ones */
extern PoolEntry D_003FFCA0[50];
extern EnemySet D_0071A030[];

void func_00613330(void);
void func_00696610(void);
void *memset(void *p, s32 c, u32 n);

/* Empties the pool of things: all 50 are free. */
void func_00687E90(void) {
    u8 i;

    memset(D_003FFCA0, 0, sizeof(D_003FFCA0));
    D_24AFA8 = 0;
    D_24AFA4 = 50;
    D_24AFAC = 0;
    for (i = 0; i < 50; i++) {
        D_388250[i] = &D_003FFCA0[i];
    }
}

/* Runs func_00696610, then lists the active enemies again. */
// src: MH1 0x00194DF0
void func_006965E0(void) {
    func_00696610();
    func_00613330();
}

/* Sets a bit in the byte at 0x491192 (its number at 0x5E of the set) for each enemy set whose scene flag is up and
   whose enemy has no health left or is down (bit 0 of unk45). */
void func_006975E0(void) {
    u16 i;
    u32 id;
    s32 count = D_0048BF60.unkBE;
    u32 word;
    EnemySet *row;

    for (i = 0; i < count; i++) {
        row = &D_0071A030[i];
        id = row->flag;
        word = ((u32 *)&D_0048AC10)[(id >> 5) + 0x42D];
        if (word & (1 << (id & 0x1F))) {
            if (row->hp <= 0 || (row->unk45 & 1)) {
                D_00491192 |= (1 << row->unk5B[3]) & 0xFF;
            }
        }
    }
}

/* Bit n of a mask: 1 for n = 0. */
u16 func_00697B70(u16 n) {
    if (n == 0) {
        return 1;
    }
    return 1 << n;
}
