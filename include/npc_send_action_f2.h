/* FILE 2 ONLY | include > npc_send_action_f2.h */
#ifndef NPC_SEND_ACTION_F2_H
#define NPC_SEND_ACTION_F2_H

#include "common.h"
#include "game_setup.h"
#include "player_4_decls.h"
#include "enums/actor_type.h"

void func_001AF000(s32 kind, void *buf, s32 a, s32 size);
s32 is_session_submode_1_or_2();

void Npc_SendActionToOthers(Npc *o, u8 kind);

#endif
