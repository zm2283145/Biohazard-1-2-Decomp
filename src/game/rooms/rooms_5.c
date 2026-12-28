// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > rooms_5.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "vu0.h"

extern s8 *D_006D8EB0[];
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps);

extern s8 D_0070E650[];

typedef struct {
    u32 unk0;           /* cell width */
    u32 unk4;           /* cell depth */
    u32 ny;             /* 0x08: cells along x */
    u32 nx;             /* 0x0C: cells along z */
    u32 unk10;          /* origin x */
    u32 unk14;          /* origin z */
    s32 **cells;        /* 0x18 */
    u8 *list;           /* 0x1C */
} CollGrid;

typedef struct {
    CollGrid g[2];
    s32 unk40[2];
} CollGrids;

extern CollGrids gCollGrids;

#ifndef VERSION_F2
extern u8 D_006D8D18[];
extern u8 D_006D8DE8[];
extern u8 D_006D8E18[];
extern u8 D_006D8E28[];
extern u8 D_006D8E38[];
extern u8 D_006D8E48[];
#endif

#ifndef VERSION_F2
u32 D_006D8CF0[4] = {
    0x00000201U, 0x04000103U, 0x00FF0002U, 0x00000000U,
};

u32 D_006D8D00[12] = {
    0x10100205U, 0x07000006U, 0x02080001U, 0x00040A00U, 0xFF00050BU, 0x00000000U, 0x0500050BU, 0x0D00010CU,
    0x00FF1010U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8D30[16] = {
    (u32)D_006D8CF0, 0x0023A970U, 0x0023A978U, 0x0023A980U, (u32)D_006D8D00, 0x0023A988U, 0x0023A990U,
    0x0023A998U, 0x0023A9A0U, (u32)D_006D8D18, 0x0023A9A8U, 0x0023A9B0U, 0x0023A9B8U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D8D70[4] = {
    0x0023A9C0U, 0x0023A9C8U, 0x0023A9D0U, 0x00000000U,
};

u32 D_006D8D80[4] = {
    0x00001718U, 0x1B010119U, 0x00FF0202U, 0x00000000U,
};

u32 D_006D8D90[4] = {
    0x0202181BU, 0x1E00001CU, 0x00FF0001U, 0x00000000U,
};

u32 D_006D8DA0[24] = {
    0x0023A9D8U, 0x0023A9E0U, 0x0023A9E8U, 0x0023A9F0U, 0x0023A9F8U, 0x0023AA00U, 0x0023AA08U, 0x0023AA10U,
    0x0023AA18U, 0x0023AA20U, 0x0023AA28U, (u32)D_006D8D80, 0x0023AA30U, (u32)D_006D8D90, 0x0023AA38U,
    0x0023AA40U, 0x00000000U, 0x00000000U, 0x00023736U, 0x3A000138U, 0x00FF0003U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_006D8E00[24] = {
    0x00004E50U, 0x53000251U, 0x05550003U, 0x00045903U, 0x000000FFU, 0x00000000U, 0x02005051U, 0x53000152U,
    0x00FF1010U, 0x00000000U, 0x00015453U, 0x51030050U, 0x00FF1010U, 0x00000000U, 0x05035055U, 0x56010154U,
    0x00FF0002U, 0x00000000U, 0x00025B59U, 0x58040050U, 0x00FF0101U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8E60[20] = {
    (u32)D_006D8DE8, 0x0023AA48U, 0x0023AA50U, 0x0023AA58U, 0x0023AA60U, 0x0023AA68U, (u32)D_006D8E00,
    (u32)D_006D8E18, 0x0023AA70U, (u32)D_006D8E28, 0x0023AA78U, (u32)D_006D8E38, 0x0023AA80U, 0x0023AA88U,
    0x0023AA90U, (u32)D_006D8E48, 0x0023AA98U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s8 *D_006D8EB0[44] = {
    (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30,
    (s8 *)D_006D8D70, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30,
    (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30,
    (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30,
    (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30,
    (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8DA0,
    (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8D30, (s8 *)D_006D8E60, NULL,
    NULL,
};
#endif

/* The next room on the way from room `from` to `to` (scenario table D_006D8EB0): a direct link
   (3-byte entries, -1 ends) gives its door in *next; else a search (search_room_route). -1 when
   already there.
   Both games. */
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    s32 steps;
    s8 *tbl = D_006D8EB0[gOptionsScenario[0]];
    s8 *p;
    s8 r;

    steps = 0;
    if (from == to) {
        return -1;
    }
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        goto test;
    loop:
        if (to == p[0]) {
            *next = p[2];
            return to;
        }
        p += 3;
    test:
        if (p[0] != -1) {
            goto loop;
        }
    }
    r = search_room_route(from, to, tbl, 0, &steps);
    *next = steps - 1;
    return r;
}

/* NOT USED BY FILE 2: its own is in game/rooms/enemy_set_routes_f2.c. */
/* Depth-first search of the scenario's route graph from room `from` to `to`: D_0070E650 holds the rooms on the way, so a
   room already on it is not entered again. Gives the neighbour to take next, and in *steps the door to use plus one
   (0 while nothing is found).
   File 1 only. */
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps) {
    s32 i;
    s8 *p;

    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    D_0070E650[depth] = from;
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        for (; p[0] != -1 && *steps == 0; p += 3) {
            if (to == p[0]) {
                *steps = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                search_room_route(p[0], to, tbl, depth + 1, steps);
            }
        }
        if (*steps != 0) {
            *steps = p[-1] + 1;
            return p[-3];
        }
    }
    return -1;
}

/* The byte after the first byte of the first string in list (NULL ends it) that starts with v;
   NULL when none does.
   Both games. */
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 v, s8 *strings) {
    s8 **list = (s8 **)strings;
    s8 *p;

    for (p = *list++; p != NULL; p = *list++) {
        if (*p++ == v) {
            return p;
        }
    }
    return NULL;
}

/* Whether the node list of from (in the scenario's route table) names the neighbour id. The callee above is static
   so that its registers are known here (the original keeps id in a2 across the call).
   Both games. */
s32 test_scene_route_node_edges_for_signed_byte_neighbor_candidate(s8 from, s8 id) {
    s8 *p = find_route_graph_node_list_by_signed_id_candidate(from, D_006D8EB0[gOptionsScenario[0]]);

    if (p != NULL) {
        for (; p[0] != -1; p += 3) {
            if (p[1] == id) {
                return 1;
            }
        }
    }
    return 0;
}

/* Coll_CellQuarter: collision, cell quarter.
   Which quarter of its grid-0 cell p is in: +1 in the far half along x, +2 along z.
   Both games. */
s32 Coll_CellQuarter(const f32 *p) {
    s32 cz;
    f32 dx;
    s32 cx;
    f32 dz;
    s32 r;
    u32 w;
    u32 d;

    s32 grid = 0;     /* a variable in the original: the loads keep its order */

    r = 0;
    dz = p[2] - gCollGrids.g[grid].unk14;
    d = gCollGrids.g[grid].unk4;
    cz = dz / d;
    w = gCollGrids.g[grid].unk0;
    dx = p[0] - gCollGrids.g[grid].unk10;
    cx = dx / w;
    if (!(dx < w / 2 + cx * w)) {
        r = 1;
    }
    if (!(dz < d / 2 + cz * d)) {
        r += 2;
    }
    return r;
}

/* Coll_IsOverGrid0: collision, is over grid 0.
   Whether p is over grid 0.
   Both games. */
s32 Coll_IsOverGrid0(const f32 *p) {
    s32 r;

    if (p[0] < gCollGrids.g[0].unk10 || p[2] < gCollGrids.g[0].unk14) {
        r = 0;
    } else if (p[0] < gCollGrids.g[0].unk10 + gCollGrids.g[0].unk0 * gCollGrids.g[0].ny &&
               p[2] < gCollGrids.g[0].unk14 + gCollGrids.g[0].unk4 * gCollGrids.g[0].nx) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
