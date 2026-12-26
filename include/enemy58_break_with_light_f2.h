#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy58_break_with_light_f2.h */
#ifndef ENEMY58_BREAK_WITH_LIGHT_F2_H
#define ENEMY58_BREAK_WITH_LIGHT_F2_H

#include "shot.h"
#include "common.h"
#include "vu0.h"

/* A shot, as far as what made it. */
typedef struct {
    s16 unk0[6];
    s16 kind;
} BurstShot;

/* Enemy type 58, as far as how it breaks. */
typedef struct {
    u8 unk0;
    u8 visible;         /* 0x01 */
    u8 unk2[6];
    u8 act[4];          /* 0x08 */
    s16 unkC;
    s16 wait;           /* 0x0E */
    u8 unk10[0x38-0x10];
    f32 pos[6];         /* 0x38 */
    f32 mtx[16];        /* 0x50 */
    u8 unk90[0x115-0x90];
    u8 contactFlags;    /* 0x115 */
    u8 unk116[0x540-0x116];
    s16 hp;             /* 0x540 */
    u8 unk542[0xBC4-0x542];
    u8 params[10];      /* 0xBC4 */
} BreakingEnemy58;

extern const Vec3 D_006FE4C8;
extern u8 D_006E0751[];
extern u8 D_003137AC[];
extern u32 gEventFlags[];

void Vec3_Add(f32 *, const f32 *, const f32 *);
void spawn_scaled_effect_by_table(f32 *, s32, f32);
void Light_SpawnWhiteAt(f32 *);
void *Enemy_FindAttacker();
struct Shot *Shot_CreateAt();
void Sound_StartFromBank();
void EvFlag_PutAsOurs();

void Enemy58_BreakWithLightB(BreakingEnemy58 *t);

#endif
#endif
