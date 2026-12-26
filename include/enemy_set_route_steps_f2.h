/* FILE 2 ONLY | include > enemy_set_route_steps_f2.h */
#ifndef ENEMY_SET_ROUTE_STEPS_F2_H
#define ENEMY_SET_ROUTE_STEPS_F2_H

#include "common.h"
#include "actor_f2.h"
#include "enemy_set_routes.h"

/* Where a set is on its way. */
typedef struct {
    u8 unk0[0x10];
    s16 nearest;        /* 0x10 */
    u8 unk12[2];
    s16 wait;           /* 0x14 */
    s16 end;            /* 0x16 */
    s8 unk18;
} RouteStepWork;

/* An enemy set, as far as its route. */
typedef struct {
    u8 b0;              /* 0x00 */
    u8 unk1[0x21];
    s8 room;            /* 0x22 */
    u8 unk23[0x1D];
    u8 at;              /* 0x40 */
    u8 unk41[4];
    u8 flags45;         /* 0x45 */
} RouteSetRow;

extern u8 gOptionsHalfRate[];
extern s8 D_00753180[];    /* the rooms of the route */
extern u16 gOptionsScenario[];
extern s8 *D_006D8EB0[];    /* by scenario: the routes */

void write_record_position_flags(EnemySet *rec, f32 *pos, u8 a, u8 b);
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 id, s8 *tbl);
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps);

s8 Room_FindRouteStep(s8 from, s8 to, s8 *step, s8 *door);
s32 EnemySet_StartOnFixedRoute(void *set, RouteStepWork *w);

#endif
