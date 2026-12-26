#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > route_points.h */
#ifndef ROUTE_POINTS_H
#define ROUTE_POINTS_H

#include "common.h"

/* match: the two scenario_room_tasks files, where the original compiled advance_enemy_set_route, call the door lookup
   and the first route point with an s32 target and no sign extension; they include enemy_set_routes_wide.h, which
   defines ROUTE_TARGET_WIDE before this header. */
#ifdef ROUTE_TARGET_WIDE
#define ROUTE_TARGET_TYPE s32
#else
#define ROUTE_TARGET_TYPE s8
#endif
s8 Route_FindNearestPoint(f32 *pos, ROUTE_TARGET_TYPE room, s8 to, s8 from);
s8 Route_PickPointNearby(f32 *pos, ROUTE_TARGET_TYPE room, s8 to, s8 from, s8 k);

#endif
#endif
