/* FILE 2 ONLY | include > grid_blocked_and_collision_f2.h */
#ifndef GRID_BLOCKED_AND_COLLISION_F2_H
#define GRID_BLOCKED_AND_COLLISION_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"

/* Four directions, one for each side. */
typedef struct {
    f32 v[4][3];
} SideVectors;

/* A box's sides: eight triangles of three corners. */
typedef struct {
    s8 v[8][3];
} BoxTriangles;

/* Four bits, one for each side. */
typedef struct {
    u8 v[4];
} SideBits;

/* An object of the room, as far as its place on the grid. */
typedef struct {
    u8 unk0[0x16];
    s8 x;               /* 0x16 */
    s8 z;               /* 0x17 */
    u8 unk18[5];
    s8 w;               /* 0x1D */
    s8 h;               /* 0x1E */
    s8 d;               /* 0x1F */
    u8 unk20[0xB];
    u8 open;            /* 0x2B */
} GridBox;

extern f32 D_397210[];
extern SideVectors D_00726F10;
extern BoxTriangles D_00726F40;
extern SideVectors D_00726F60;
extern SideBits D_00249E18;
extern s8 D_0024B19C;
extern s8 gRoomObjectsActive;
extern s8 D_397B20[][4];
extern RoomObjRec gRoomObjects[];

void func_003404F0();
s32 Grid_FindOccupantUnder();
s32 Coll_IsBlockedOnGrid0();
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
s32 Grid_AddRoomTriangle(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal, s32 kind);
void RoomObjects_UpdateStanders();
void RoomObjects_ResetUnwatched();
s8 Grid_FindOccupant();

void Grid_BuildBlockedGrid(void);
void Grid_AddCollision(GridBox *s);
void Grid_ClampToOccupant(Vec3 *from, Vec3 *to, Vec3 *out);

#endif
