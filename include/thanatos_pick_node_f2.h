/* FILE 2 ONLY | include > thanatos_pick_node_f2.h */
#ifndef THANATOS_PICK_NODE_F2_H
#define THANATOS_PICK_NODE_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

extern u8 gFrameStep;
extern s16 D_0074C9BC[];    /* by node: how long it stays */
extern s16 D_24A310[2];    /* by node: how long it stays */
extern Thing *D_0023BFF4;

s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos();
s32 Enemy_IsRunHere();
s8 Thanatos_GetRoomFloorBand();

s32 Thanatos_PickRoomNode(ActorF2 *o);

#endif
