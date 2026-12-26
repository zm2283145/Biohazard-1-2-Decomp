/* FILE 2 ONLY | include > npc_follow_player_f2.h */
#ifndef NPC_FOLLOW_PLAYER_F2_H
#define NPC_FOLLOW_PLAYER_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern NpcRecord D_003614F0[];

s32 Npc_LetGoOfPlayerF2();
s32 func_006F9940();
f32 Char_GetDistance();
void Npc_StopFollowing();
s32 Npc_FollowThroughDoor();
void Npc_FindWayToPlayer();

void Npc_StepFollowPlayer(Npc *n);

extern EnemyRowByte gEnemySetsDead[];

void Npc_FindWantedTarget(Npc *n);
void Npc_SendActionToOthers(Npc *o, u8 kind);
void Npc_WaitForCharacterWithin300(Npc *n);

#endif
