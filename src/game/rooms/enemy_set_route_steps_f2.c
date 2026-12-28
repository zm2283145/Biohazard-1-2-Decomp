// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > enemy_set_route_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's routes of enemy sets from room to room: the next room on the way, and the route all of a kind walk. */

#include "common.h"
#include "enemy_set_route_steps_f2.h"

#define LINK(room, door1, door2) room, door1, door2

#define DEFAULT_GRAPH ((s8 *)gDefaultRoomGraph)

extern s8 *gDefaultRoomGraph[];
extern s8 D_00249850[];
extern s8 D_00249858[];
extern s8 D_00249860[];
extern s8 D_00249868[];
extern s8 D_00249870[];
extern s8 D_00249878[];
extern s8 D_00249880[];
extern s8 D_00249888[];
extern s8 D_00249890[];
extern s8 D_00249898[];
extern s8 D_002498A0[];
extern s8 D_002498A8[];
extern s8 D_002498B0[];
extern s8 D_002498B8[];
extern s8 D_002498C0[];
extern s8 D_002498C8[];
extern s8 D_002498D0[];
extern s8 D_002498D4[];
extern s8 D_002498D8[];
extern s8 D_002498E0[];
extern s8 D_002498E8[];
extern s8 D_002498F0[];
extern s8 D_002498F8[];
extern s8 D_00249900[];
extern s8 D_00249908[];
extern s8 D_00249910[];
extern s8 D_00249918[];
extern s8 D_00249920[];
extern s8 D_00249928[];
extern s8 D_00249930[];
extern s8 D_00249938[];
extern s8 D_00249940[];
extern s8 D_00249948[];
extern s8 D_00249950[];
extern s8 D_00249958[];
extern s8 D_00249960[];
extern s8 D_00249968[];
extern s8 D_00249970[];
extern s8 D_00249978[];
extern s8 D_00249980[];
extern s8 D_00249988[];
extern s8 D_00249990[];
extern s8 D_00249998[];
extern s8 D_002499A0[];
extern s8 D_002499A8[];
extern s8 D_002499B0[];
extern s8 D_002499B8[];
extern s8 D_002499C0[];
extern s8 D_002499C8[];
extern s8 D_002499D0[];
extern s8 D_002499D8[];
extern s8 D_002499E0[];
extern s8 D_002499E8[];
extern s8 D_002499F0[];
extern s8 D_002499F8[];
extern s8 D_00249A00[];
extern s8 D_00249A08[];
extern s8 D_00249A10[];
extern s8 D_00249A18[];
extern s8 D_00249A20[];
extern s8 D_00249A28[];
extern s8 D_00249A30[];
extern s8 D_00249A38[];
extern s8 D_00249A40[];
extern s8 D_00249A48[];
extern s8 D_00249A50[];
extern s8 D_00249A58[];
extern s8 D_00249A60[];
extern s8 D_00249A68[];
extern s8 D_00249A70[];
extern s8 D_00249A78[];
extern s8 D_00249A80[];
extern s8 D_00249A88[];
extern s8 D_00249A90[];
extern s8 D_00249A98[];

/* Scenario 6 */
s8 D_0071AD00[] = {
    2, LINK( 1,  0,  1), LINK( 3,  1,  1), LINK(12,  3,  0), LINK(13,  4,  0), LINK(14,  5,  1), -1,
};

s8 D_0071AD18[] = {
    3, LINK( 2,  1,  1), LINK( 4,  2,  0), LINK( 5,  4,  1), LINK( 6,  3,  1), -1,
};

s8 D_0071AD28[] = {
    5, LINK( 3,  1,  4), LINK( 6,  0,  2), LINK(14, 16, 16), -1,
};

s8 D_0071AD38[] = {
    6, LINK( 3,  1,  3), LINK( 4,  0,  1), LINK( 5,  2,  0), -1,
};

s8 D_0071AD48[] = {
    12, LINK( 2,  0,  3), LINK(15,  3,  0), LINK(16,  2,  0), LINK(20,  4,  0), -1,
};

s8 D_0071AD58[] = {
    17, LINK(16,  0,  1), LINK(18,  1,  0), LINK(19,  2,  0), -1,
};

s8 D_0071AD68[] = {
    30, LINK(29,  0,  1), LINK(31,  1,  0), LINK(32,  3,  1), LINK(39,  2,  0), -1,
};

s8 D_0071AD78[] = {
    56, LINK(55, 17, 16), LINK(57, 16, 16), LINK(65, 18, 16), -1,
};

s8 D_0071AD88[] = {
    61, LINK(59,  1,  0), LINK(60,  0,  1), LINK(62, 16, 16), -1,
};

s8 *D_0071ADA0[] = {
    D_00249850, D_0071AD00, D_0071AD18, D_00249858, D_0071AD28, D_0071AD38,
    D_0071AD48, D_00249860, D_00249868, D_00249870, D_00249878, D_0071AD58,
    D_00249880, D_00249888, D_00249890, D_00249898, D_002498A0, D_0071AD68,
    D_002498A8, D_002498B0, D_002498B8, D_002498C0, D_002498C8, D_002498D0,
    D_002498D4, D_002498D8, D_002498E0, D_002498E8, D_0071AD78, D_002498F0,
    D_002498F8, D_00249900, D_00249908, D_0071AD88, D_00249910, D_00249918,
    D_00249920, D_00249928, NULL,
};

/* Scenario 10 */
s8 D_0071AE40[] = {
    7, LINK( 9,  1,  0), LINK(10,  4,  0), LINK(11,  6,  0), LINK(12,  8,  0), LINK(13,  9,  0), -1,
};

s8 *D_0071AE60[] = {
    D_00249930, D_0071AE40, D_00249938, D_00249940, D_00249948, D_00249950,
    D_00249958, D_00249960, D_00249968, D_00249970, D_00249978, NULL,
};

/* Scenario 15 */
s8 D_0071AE90[] = {
    11, LINK(12,  0,  0), LINK(13,  1,  0), LINK(16,  2,  0), -1,
};

s8 D_0071AEA0[] = {
    13, LINK(11,  1,  0), LINK(14,  1,  0), LINK(23, 16, 16), -1,
};

s8 *D_0071AEB0[] = {
    D_00249980, D_00249988, D_00249990, D_00249998, D_002499A0, D_002499A8,
    D_0071AE90, D_002499B0, D_0071AEA0, D_002499B8, D_002499C0, D_002499C8,
    D_002499D0, D_002499D8, NULL,
};

/* Scenario 26 */
s8 D_0071AEF0[] = {
    3, LINK( 1, 16, 16), LINK( 4, 17, 16), LINK(29, 18, 16), LINK(30, 19, 16), -1,
};

s8 D_0071AF00[] = {
    6, LINK( 7,  1,  0), LINK( 9,  2,  0), LINK(17, 16, 16), -1,
};

s8 D_0071AF10[] = {
    9, LINK( 6,  0,  2), LINK(10,  2,  0), LINK(11,  1,  0), LINK(12,  3,  0), LINK(15, 16, 16), -1,
};

s8 D_0071AF28[] = {
    15, LINK(14,  0,  0), LINK(16,  1,  0), LINK( 9, 16, 16), -1,
};

s8 D_0071AF40[] = {
    17, LINK( 6, 16, 16), LINK(18,  0,  0), LINK(19,  2,  0), LINK(20,  3,  0), LINK(21,  1,  0), -1,
};

s8 D_0071AF58[] = {
    22, LINK(11, 16, 16), LINK(12, 19, 16), LINK(24, 17, 16), -1,
};

s8 *D_0071AF70[] = {
    D_002499E0, D_002499E8, D_0071AEF0, D_002499F0, D_002499F8, D_0071AF00,
    D_00249A00, D_00249A08, D_0071AF10, D_00249A10, D_00249A18, D_00249A20,
    D_00249A28, D_0071AF28, D_00249A30, D_0071AF40, D_00249A38, D_00249A40,
    D_00249A48, D_00249A50, D_0071AF58, D_00249A58, D_00249A60, D_00249A68,
    D_00249A70, D_00249A78, D_00249A80, D_00249A88, NULL,
};

/* In scenario 40, rooms 1 and 3 each have one door to the other. */
s8 *D_0071AFE8[] = { D_00249A90, D_00249A98, NULL };

s8 *D_006D8EB0[42] = {
    /*  0 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /*  4 */ DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071ADA0, DEFAULT_GRAPH,
    /*  8 */ DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071AE60, DEFAULT_GRAPH,
    /* 12 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071AEB0,
    /* 16 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 20 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 24 */ DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071AF70, DEFAULT_GRAPH,
    /* 28 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 32 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 36 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 40 */ (s8 *)D_0071AFE8, DEFAULT_GRAPH,
};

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
