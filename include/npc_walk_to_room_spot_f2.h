#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > npc_walk_to_room_spot_f2.h */
#ifndef NPC_WALK_TO_ROOM_SPOT_F2_H
#define NPC_WALK_TO_ROOM_SPOT_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "crow_actions.h"
#include "gamedecl.h"

extern u8 D_0074ED30[];
extern u8 D_0074ED34[];
extern u8 D_0074ED38[];

void Npc_WalkTo(Npc *a, f32 *to);

void Npc_WalkToRoomSpot(ActorF2 *a);

#endif
#endif
