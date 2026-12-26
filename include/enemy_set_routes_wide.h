#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_set_routes_wide.h */
#ifndef ENEMY_SET_ROUTES_WIDE_H
#define ENEMY_SET_ROUTES_WIDE_H

/* enemy_set_routes.h with the route target as a full s32: the two scenario_room_tasks files, where the original
   compiled advance_enemy_set_route, call the route lookups with an s32 and no sign extension. Include this before any
   other header that includes enemy_set_routes.h. */

#define ROUTE_TARGET_WIDE
#include "enemy_set_routes.h"

#endif

#else
#ifndef ENEMY_SET_ROUTES_WIDE_H
#define ENEMY_SET_ROUTES_WIDE_H

/* enemy_set_routes.h with the route target as a full s32: the two scenario_room_tasks files, where the original
   compiled advance_enemy_set_route, call the route lookups with an s32 and no sign extension. Include this before any
   other header that includes enemy_set_routes.h. */

#define ROUTE_TARGET_WIDE
#include "enemy_set_routes.h"

#endif

#endif
