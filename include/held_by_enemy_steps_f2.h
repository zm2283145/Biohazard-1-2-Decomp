/* FILE 2 ONLY | include > held_by_enemy_steps_f2.h */
#ifndef HELD_BY_ENEMY_STEPS_F2_H
#define HELD_BY_ENEMY_STEPS_F2_H

#include "grabbed.h"
#include "enums/actor_type.h"
#include "row_views_f2.h"

extern MotRef D_0071EA00[];
extern Vec3 D_006DD910[];
extern MotRef D_0071E780[];
extern MotRef D_0071E860[];
extern MotRef D_0071E560[];
extern MotRef D_0071E6A0[];
extern MotRef D_0071E750[];
extern MotRef D_0071E810[];
extern MotRef D_0071E830[];

s32 Char_IsInFrontOf();
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s16 Licker_GetFacingAngle();
void Char_PickEndAction();
s16 func_00346C50();
void Char_KnockDownF2();

void Char_HeldByLicker(DrawObjFull *o);
void Char_HeldFacingEnemy(DrawObjFull *o);
void Char_HeldWhereItStands(DrawObjFull *o);
void Char_HeldFaceToFace(DrawObjFull *o);
void Char_HeldInWater(DrawObjFull *o);
void Char_HeldAtBoneThenThrown(DrawObjFull *o);
void Char_HeldAtSpotOfEnemy(DrawObjFull *o);
void Char_HeldThenDroppedInWater(DrawObjFull *o);

#endif
