#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > thanatos_door_floor_f2.h */
#ifndef THANATOS_DOOR_FLOOR_F2_H
#define THANATOS_DOOR_FLOOR_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"



s32 Enemy_IsRunHere();
s8 Thanatos_GetRoomFloorBand(u16, f32 *);

s32 Thanatos_CompareDoorFloor(ActorF2 *o);

#endif
#endif
