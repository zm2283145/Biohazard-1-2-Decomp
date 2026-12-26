/* FILE 2 ONLY | include > enemy_shots_from_above_f2.h */
#ifndef ENEMY_SHOTS_FROM_ABOVE_F2_H
#define ENEMY_SHOTS_FROM_ABOVE_F2_H

#include "common.h"
#include "game.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* A nav point (0x40 bytes). */
typedef struct {
    Vec3 at;
    u8 unkC[0x34];
} RoomSquare;

/* A model, as far as its chest. */
typedef struct {
    u8 unk0[0x820];
    BonePlace *parts[1];/* 0x820 */
    u8 unk824[0x14];
    BonePlace *chest;   /* 0x838 */
} PartsOfModel;

typedef struct {
    u8 unk0[0x820];
    BonePlace *parts[1];
} ModelPartsHere;

extern DrawObjFull gPlayers[];
extern u16 gOptionsScenario[];
extern f32 D_0024928C;
extern s32 gNavNodeCount;
extern u32 D_0023BE14;
extern Vec3 D_00715CC0;    /* where the last part is, from the chest */
extern RoomSquare D_00394F24[];
extern PlayerPlace D_47AC68[];

u16 random_number(s32 n);
s32 get_first_room_owner();
f32 Coll_GetFloorHeight();
s32 Task_Free();
void Shot_Create();

void Enemy_PickShotSpots(ActorF2 *o);
void Enemy_FireAtShotSpots(ActorF2 *o);
void Task_HoldPartsAtChest(ActorF2 *t);

#endif
