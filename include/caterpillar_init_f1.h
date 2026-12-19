#ifndef CATERPILLAR_INIT_F1_H
#define CATERPILLAR_INIT_F1_H

#include "caterpillar.h"

extern s16 D_0023BE70;
extern DrawObjFull gPlayers[];
extern Vec4f **D_006F4CA8[];

f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Caterpillar_ChooseMoveStep(Thing *t);

#endif
