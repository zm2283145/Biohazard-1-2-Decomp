/* FILE 2 ONLY | include > npc_way_to_player_f2.h */
#ifndef NPC_WAY_TO_PLAYER_F2_H
#define NPC_WAY_TO_PLAYER_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "effect.h"

void Nav_GetNodePos();
f32 Char_GetDistance();
s32 init_bone_tree_mode1(const f32 *pos, s32 group, s32 ang);
s32 init_bone_tree_mode2(const f32 *pos, s32 group);
s16 get_yaw_between_points();

void Npc_FindWayToPlayer(DrawObjFull *o, DrawObjFull *p);

#endif
