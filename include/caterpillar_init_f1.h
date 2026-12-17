#ifndef CATERPILLAR_INIT_F1_H
#define CATERPILLAR_INIT_F1_H

#include "caterpillar.h"

extern s16 D_0023BE70;
extern DrawObjFull D_00476DD0[];
extern Vec4f **D_006F4CA8[];

f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
u8 find_first_active_player_index_from_actor_bb6_slot_list_candidate(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_005A32B0(Thing *t);

#endif
