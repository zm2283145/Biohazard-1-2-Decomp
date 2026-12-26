/* FILE 2 ONLY | include > npc_run_room_steps_f2.h */
#ifndef NPC_RUN_ROOM_STEPS_F2_H
#define NPC_RUN_ROOM_STEPS_F2_H

#include "common.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "game.h"

extern u32 gEventFlags[];
extern PlayerWord D_47C8E8[];
extern NpcRecord D_003614F0[];

void Npc_StepFollowPlayer();
void func_006F8750();
void func_006F89F0();
void func_006F8AF0();
void func_006F8730();
void Npc_SendActionToOthers();
void func_006F93C0();
void func_006F8C00();
void func_006F8C80();
void func_006F8D40();
void func_006F8DE0();
void Npc_WalkFixedRoute();
void func_006F91F0();
void func_006F92F0();
void EvFlag_PutAsOurs();

void Npc_RunRoomStep(ActorF2 *o);

#endif
