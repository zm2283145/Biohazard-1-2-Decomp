#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > grid_get_pos_f2.h */
#ifndef GRID_GET_POS_F2_H
#define GRID_GET_POS_F2_H

#include "common.h"
#include "roomslot.h"
#include "actor_f2.h"

extern Vec3 gRoomGrid;      /* where the grid starts */
extern RoomExtraSlot gRoomObjects[];

void Grid_SetClimbStart(ActorF2 *o, u8 slot);

#endif
#endif
