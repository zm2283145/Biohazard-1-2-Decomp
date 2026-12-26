#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_spawn_burst_around_f2.h */
#ifndef EFFECT_SPAWN_BURST_AROUND_F2_H
#define EFFECT_SPAWN_BURST_AROUND_F2_H

#include "common.h"
#include "vu0.h"
#include "object.h"
#include "object.h"
#include "effect.h"

typedef struct {
    u8 effect;          /* 0x00 */
    u8 count;           /* 0x01 */
    u8 more;            /* 0x02 */
    u8 looks[8];        /* 0x03 */
} AroundBurst;

typedef struct {
    u8 active;          /* 0x00 */
    u8 visible;         /* 0x01 */
    u8 p2;              /* 0x02 */
    u8 kind;            /* 0x03 */
    u8 look;            /* 0x04 */
    u8 unk5;
    u8 unk6[0x14 - 6];
    void *update;       /* 0x14 */
    void *draw;         /* 0x18 */
    u8 unk1C[0x30 - 0x1C];
    u8 unk30;
    u8 p31;             /* 0x31 */
    u8 noHit;           /* 0x32 */
    u8 unk33[5];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0xC0 - 0x44];
    f32 vx;             /* 0xC0 */
    u8 unkC4[4];
    f32 vz;             /* 0xC8 */
    u8 unkCC[0xD8 - 0xCC];
    Vec3 home;          /* 0xD8 */
    u8 unkE4[0x1F0 - 0xE4];
    s32 unk1F0;
    void *unk1F4;
    u8 unk1F8[8];
    s32 flags;
    u8 unk204[0x30];
    s32 dir;            /* 0x234 */
} AroundPiece;

extern AroundBurst D_00719CF0[];
extern u8 D_00363950[];

u16 random_number(s32 n);
Obj250L *Effect_AllocForId();
void Effect_SelectVariant();
void func_0055F560();
void Actor_DrawByKind();

void Effect_SpawnBurstAround(Vec3 *at, s32 dir, s32 how);

#endif
#endif
