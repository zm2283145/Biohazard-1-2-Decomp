#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > grid_constrain_move_f1.h */
#ifndef GRID_CONSTRAIN_MOVE_F1_H
#define GRID_CONSTRAIN_MOVE_F1_H

#include "common.h"
#include "vu0.h"
#include "roomslot.h"

/* The room objects' grid (cells of 50, from x, z). */
typedef struct {
    f32 x;              /* 0x0 */
    f32 y;              /* 0x4 */
    f32 z;              /* 0x8 */
    s16 w;              /* 0xC: cells along x */
    s16 d;              /* 0xE: along z */
} MoveGrid;


/* A cell of the objects' grid. */
typedef struct {
    s8 x;
    u8 unk1[3];
    s8 z;
    u8 unk5[3];
} MoveGridCell;

/* A direction, read by number or copied as a whole. */
typedef union {
    f32 v[3];
    Vec3 s;
} MoveDir;

typedef struct {
    f32 x, y, z;
} MovePoint;

extern MoveGrid gRoomGrid;
extern RoomExtraSlot gRoomObjects[32];

s8 Grid_ProbeGrid();
s8 Grid_ProbeGridFor();
s32 Grid_GetCell();
s32 Grid_FindUnder();

#endif

#else
/* FILE 1 ONLY | include > grid_constrain_move_f1.h */
#ifndef GRID_CONSTRAIN_MOVE_F1_H
#define GRID_CONSTRAIN_MOVE_F1_H
/* FILE 1 ONLY | include > grid_constrain_move_f1.h */

#include "common.h"
#include "vu0.h"

/* The room objects' grid (cells of 50, from x, z). */
typedef struct {
    f32 x;              /* 0x0 */
    f32 y;              /* 0x4 */
    f32 z;              /* 0x8 */
    s16 w;              /* 0xC: cells along x */
    s16 d;              /* 0xE: along z */
} MoveGrid;

/* An object on the grid. */
typedef struct {
    u8 unk0[0x18];
    s8 x;               /* 0x18: its cell */
    s8 z;               /* 0x19 */
    u8 unk1A[5];
    s8 w;               /* 0x1F: its size in cells */
    s8 floor;           /* 0x20 */
    s8 d;               /* 0x21 */
    u8 unk22[0x3C - 0x22];
} MoveObstacle;

/* A cell of the objects' grid. */
typedef struct {
    s8 x;
    u8 unk1[3];
    s8 z;
    u8 unk5[3];
} MoveGridCell;

/* A direction, read by number or copied as a whole. */
typedef union {
    f32 v[3];
    Vec3 s;
} MoveDir;

typedef struct {
    f32 x, y, z;
} MovePoint;

extern MoveGrid gRoomGrid;
extern MoveObstacle gRoomObjects[];

s8 RoomObj_ProbeGrid();
s8 RoomObj_ProbeGridFor();
s32 RoomObj_GetCell();
s32 RoomObj_FindUnder();


#endif

#endif
