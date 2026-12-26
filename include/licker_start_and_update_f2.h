#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > licker_start_and_update_f2.h */
#ifndef LICKER_START_AND_UPDATE_F2_H
#define LICKER_START_AND_UPDATE_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "options.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0[0xBBB];
    u8 surface;         /* 0xBBB */
    u8 unkBBC[0xD18 - 0xBBC];
    Vec3 normal;        /* 0xD18 */
    Vec3 contact;       /* 0xD24 */
    f32 quat[4];        /* 0xD30 */
    f32 ceiling;        /* 0xD40 */
    f32 floor;          /* 0xD44 */
} LickerBody;

typedef struct {
    u8 unk0[0xF0];
    f32 unkF0;
    u8 partOn[0x190 - 0xF4];/* 0xF4 */
    s32 mask;           /* 0x190 */
    s32 unk194;
    u8 unk198[0x1A8 - 0x198];
    s32 unk1A8;
    Row4 unk1AC;
    Row4 unk1BC;
    u8 unk1CC[0x1D8 - 0x1CC];
    s32 unk1D8;
    u8 unk1DC[0x54D - 0x1DC];
    u8 unk54D;
    u8 unk54E;
    u8 unk54F;
    u8 unk550[0xBC4 - 0x550];
    u8 unkBC4;
    u8 unkBC5[0xBD2 - 0xBC5];
    u16 unkBD2;
    u8 unkBD4[0xBF6 - 0xBD4];
    s16 unkBF6;
    s16 unkBF8;
    u8 unkBFA[0xC48 - 0xBFA];
    u8 unkC48;
    u8 unkC49[0xC56 - 0xC49];
    u8 unkC56;
    u8 unkC57[0xC8C - 0xC57];
    Row4 unkC8C;
    u8 unkC9C;
    u8 unkC9D[0xD00 - 0xC9D];
    u8 unkD00;
    u8 unkD01[0xD14 - 0xD01];
    u8 unkD14;
} LickerStart;

extern f32 D_0047092C[];
extern void (*gLickerActions[])(ActorF2 *o);
extern u8 D_0071D938[];
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_00760650[];
extern s32 D_00249CC4[];
extern s32 D_00249CC8[];
extern Row4 *D_00249CCC[];

f32 Enemy_MeasureTargetDistance();
s16 Licker_GetHeadingToPoint();
void Enemy_DecayKnockDown();
u8 Licker_TakeHitF2();
void Licker_SetStepTimers();
void Enemy_SendChangedMessage();
void Licker_HideInFlaggedRooms();
void Licker_ApplyMotionMovement();
void Licker_PitchToSlopeF2();
void Enemy_AddToHittableList();
void Enemy_RunKnockbacks();
void Licker_TurnOntoSurface();
void Licker_FollowSurfaceEdge();
void Licker_BuildMatrixAndMove();
void *memset(void *, int, u32);
void Mtx_SetAngles();
s16 Licker_ProbeSurfaces();
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void Licker_ClearLookHistory();
f32 Coll_GetFloorHeight();
void Licker_StartFirstMotion();

void Licker_InitF2(ActorF2 *o);
void Licker_UpdateF2(ActorF2 *o);

#endif
#endif
