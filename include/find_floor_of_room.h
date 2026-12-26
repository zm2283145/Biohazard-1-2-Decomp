#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > find_floor_of_room.h */
#ifndef FIND_FLOOR_OF_ROOM_H
#define FIND_FLOOR_OF_ROOM_H

#include "map_floor_draw.h"

/* What find_floor_of_room.c uses. */
extern u8 gGamePlayerNo[];

s32 find_floor_of_room(u8 room, s16 y);

#endif
#endif
