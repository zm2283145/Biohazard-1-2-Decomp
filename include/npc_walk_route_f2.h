#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > npc_walk_route_f2.h */
#ifndef NPC_WALK_ROUTE_F2_H
#define NPC_WALK_ROUTE_F2_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "game_player_types.h"
#include "game_player_commands_f2_decls.h"
#include "commands_f2_decls.h"

extern u16 gOptionsRoom[];



void Npc_WalkRouteToNextRoom(Npc *n);

#endif
#endif
