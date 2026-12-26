/* BOTH GAMES | include > coll_grid.h */
#ifndef COLL_GRID_H
#define COLL_GRID_H

/* The room's two collision grids. The room's floor plan is cut into squares (cells); each cell lists the collision
   triangles (the flat three-cornered pieces walls and floors are made of) that lie over it, so a test only looks at
   the few triangles near a point. Grid 0 is for walls, grid 1 for floors.
   Used by src/game/rooms/collision/collision.c, src/game/rooms/rooms_route_search.c and
   src/game/not_sorted_yet/collision_and_npc_movement.c; game_types.h includes it for CollTri. */

#include "common.h"

/* A collision triangle.
   info: the low byte is its kind (1: a door), the next byte its sub-kind (0x4000 set: it belongs to a door), the
   high half its flags; a door's number is in bits 24 to 27. n is the way it faces, one unit long; d is the plane's
   number: a point p lies on the triangle's flat when n . p + d is 0. */
typedef struct {
    u32 info;
    f32 v[3][3];        /* 0x04: the three corners */
    f32 n[3];           /* 0x28: the way it faces */
    f32 d;              /* 0x34 */
} CollTri;

/* One grid. */
typedef struct {
    u32 cellWidth;      /* 0x00: a cell's size left-right (x) */
    u32 cellDepth;      /* 0x04: a cell's size front-back (z) */
    u32 ny;             /* 0x08: cells along x */
    u32 nx;             /* 0x0C: cells along z (a cell's number is its x cell times this, plus its z cell) */
    u32 originX;        /* 0x10: the grid's corner, left-right */
    u32 originZ;        /* 0x14: the grid's corner, front-back */
    s32 **cells;        /* 0x18: each cell's triangle list (-1 ends a list) */
    u8 *list;           /* 0x1C: where the room file keeps the triangles */
} CollGrid;

/* Both grids, and a word for each grid. */
typedef struct {
    CollGrid g[2];
    s32 offFlags[2];    /* 0x40: [0]: triangle flags (the high half of CollTri.info) that wall tests skip; 0 when
                           the room loads. [1] is set to 0 with grid 1 and not read yet. */
} CollGrids;

extern CollGrids gCollGrids;

#endif
