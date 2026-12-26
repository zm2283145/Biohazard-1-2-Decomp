// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > enemy_set_route_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's routes of enemy sets from room to room: the next room on the way, and the route all of a kind walk. */

#include "common.h"
#include "enemy_set_route_steps_f2.h"

/* The next room on the way from one room to another in the scenario's routes, with the steps left and the door. -1 when
   there is none or it is there.
   Runs when func_006B2B60 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Room_FindRouteStep(s8 from, s8 to, s8 *step, s8 *door) {
    s32 steps;
    s8 *p;
    s8 *tbl;
    s8 r;

    tbl = D_006D8EB0[gOptionsScenario[0]];
    steps = 0;
    if (from == to) {
        return -1;
    }
    p = find_route_graph_node_list_by_signed_id_candidate(from, tbl);
    if (p != NULL) {
        while (*p != -1) {
            if (to == *p) {
                *step = p[2];
                *door = p[1];
                return to;
            }
            p += 3;
        }
    }
    r = search_room_route(from, to, tbl, 0, &steps);
    *step = steps - 1;
    p = find_route_graph_node_list_by_signed_id_candidate(r, D_006D8EB0[gOptionsScenario[0]]);
    if (p != NULL) {
        while (*p != -1) {
            if (*p == from && p[2] == *step) {
                *door = p[1];
                return r;
            }
            p += 3;
        }
    }
    return -1;
}

/* Starts an enemy set on the fixed route D_00753180: finds its room there and picks its first and last point; off the
   route when the room is not on it. Always 0.
   Runs when func_006F2740 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 EnemySet_StartOnFixedRoute(void *set, RouteStepWork *w) {
    s8 tri[3];
    s8 at;
    s8 *list;
    f32 pos[3];
    s8 *p2;
    RouteSetRow *rec;
    s8 *p1;
    rec = set;
    if (((RouteSetRow *)set)->flags45 & 1) {
        return 0;
    }
    w->wait = (!gOptionsHalfRate[0]) ? (300) : (150);
    list = D_00753180;
    at = find_signed_byte(rec->room, list);
    if (at < 0) {
        rec->at = 0xFF;
        write_record40_and_optionally_send_type39_event_candidate((EnemySet *)rec, rec->at);
        return 0;
    }
    build_previous_current_next_route_node((u8 *)rec, list, (s8)rec->at, tri);
    p1 = &tri[1];
    if (((u8)rec->room) == (*p1)) {
        at = (s8)rec->at;
    }
    build_previous_current_next_route_node((u8 *)rec, list, at, tri);
    p2 = &tri[2];
    pos[0] = ((NetRecord *)rec)->posX;
    pos[1] = ((NetRecord *)rec)->posY;
    pos[2] = ((NetRecord *)rec)->posZ;
    w->nearest = Route_FindNearestLinkPoint(pos, *p1, *p2, tri[0]);
    w->end =
        sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, *p1, *p2, tri[0], (s8)w->nearest);
    write_record_position_flags((EnemySet *)rec, pos, 0, at);
    w->unk18 = 0;
    return 0;
}
