/* FILE 2 ONLY | include > crow_drop_f2.h */
#ifndef CROW_DROP_F2_H
#define CROW_DROP_F2_H

#include "crow_actions.h"

/* A crow, as far as where its fall ends. */
typedef struct {
    u8 unk0[0xD2C];
    f32 dropY;
} CrowFallView;

extern EnemySet gEnemySets[];

void Crow_LandWhenOnFloor(Thing *t);
void Crow_StartActionF2(Thing *t, s32 act, s32 step);
void Enemy_EnterActionStep(Thing *t, s32 act, s32 step);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void func_006F64C0(Thing *t);
void Vec3_Set(f32 *p, f32 x, f32 y, f32 z);
f32 Coll_GetFloorHeight();

void Crow_DropToFloorF2(Thing *t);
void Crow_DropToFloorCopyF2(Thing *t);

#endif
