// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_blocked_and_collision_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's room objects on their grid: what is on the grid each frame, how an object blocks the way, and keeping a
   place inside one. */

#include "common.h"
#include "grid_blocked_and_collision_f2.h"

SideVectors D_00726F10 = {
    {{-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 1.0f}},
};

BoxTriangles D_00726F40 = {
    {{0, 1, 2}, {2, 3, 1}, {4, 5, 6}, {6, 5, 7}, {0, 1, 7}, {6, 7, 0}, {2, 3, 4}, {4, 5, 3}},
};

SideVectors D_00726F60 = {
    {{-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}},
};

/* Once a frame: updates who stands on the objects when that is due, and notes which object is at each of eight cells.

extern union {
    u8 _non_gp[16];
    struct { f32 v[1]; } f_D_397210;
} gRoomGrid;
#undef D_397210
#define D_397210 (gRoomGrid.f_D_397210.v)
   Runs when Game_UpdateFrame and RoomObj_LoadGrid call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Grid_BuildBlockedGrid(void) {
    s32 i;
    s8 (*e)[4];

    if (D_0024B19C != 0) {
        RoomObjects_UpdateStanders();
        RoomObjects_ResetUnwatched();
        D_0024B19C = 0;
    }
    if (gRoomObjectsActive != 0) {
        for (i = 0, e = D_397B20; i < 8; i++, e++) {
            if ((*e)[0] != 0) {
                (*e)[3] = Grid_FindOccupant((*e)[1], (*e)[2]);
            }
        }
    }
}

/* Makes the collision of an object: a box as big as the object, wider by 90 units at a side that has a wall next to it
   and by one unit less at each. The box goes on above it up to 300 units when there is room for that.
   Runs when RoomObj_AddAllCollision and func_00688AE0 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Grid_AddCollision(GridBox *s) {
    f32 c[3];
    f32 to[3];
    f32 dir[3];
    f32 box[8][3];
    f32 offs[8][3];
    SideVectors nrm = D_00726F10;
    BoxTriangles tris = D_00726F40;
    SideVectors dirs = D_00726F60;
    SideBits bits = D_00249E18;
    s32 hit;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    s32 i;

    x0 = D_397210[0] + 50.0f * s->x;
    x1 = D_397210[0] + 50.0f * (s->x + s->w);
    y0 = D_397210[1] - 50.0f;
    y1 = D_397210[1] + 50.0f * s->h;
    z0 = D_397210[2] + 50.0f * s->z;
    z1 = D_397210[2] + 50.0f * (s->z + s->d);
    box[0][0] = box[1][0] = box[2][0] = box[3][0] = x0;
    box[4][0] = box[5][0] = box[6][0] = box[7][0] = x1;
    box[1][1] = box[3][1] = box[5][1] = box[7][1] = y0;
    box[0][1] = box[2][1] = box[4][1] = box[6][1] = y1;
    box[0][2] = box[1][2] = box[6][2] = box[7][2] = z0;
    box[4][2] = box[5][2] = box[2][2] = box[3][2] = z1;
    memset(offs, 0, sizeof(offs));
    s->open = 0;
    for (i = 0; i < 8; i += 2) {
        s32 j = (i + 2) & 7;
        s32 k = (i + 3) & 7;

        c[0] = (box[k][0] + (box[j][0] + (box[i][0] + box[i + 1][0]))) / 4.0f;
        c[1] = (box[k][1] + (box[j][1] + (box[i][1] + box[i + 1][1]))) / 4.0f;
        c[2] = (box[k][2] + (box[j][2] + (box[i][2] + box[i + 1][2]))) / 4.0f;
        Vec3_Scale(dir, dirs.v[i / 2], 90.0f);
        func_003404F0(to, c, dir);
        if (Coll_IsBlockedOnGrid0(c, to, 0x5FFFF, 0, &hit)) {
            func_003404F0(offs[i], offs[i], dir);
            func_003404F0(offs[i + 1], offs[i + 1], dir);
            func_003404F0(offs[j], offs[j], dir);
            func_003404F0(offs[k], offs[k], dir);
            s->open |= bits.v[i / 2];
        }
        Vec3_Scale(dir, dirs.v[i / 2], -1.0f);
        func_003404F0(offs[i], offs[i], dir);
        func_003404F0(offs[i + 1], offs[i + 1], dir);
        func_003404F0(offs[j], offs[j], dir);
        func_003404F0(offs[k], offs[k], dir);
    }
    for (i = 0; i < 8; i++) {
        func_003404F0(box[i], box[i], offs[i]);
    }
    for (i = 0; i < 8; i++) {
        Grid_AddRoomTriangle((Vec3 *)box[tris.v[i][0]], (Vec3 *)box[tris.v[i][1]], (Vec3 *)box[tris.v[i][2]],
                             (Vec3 *)nrm.v[i / 2], 0x270000);
    }
    if (300.0f - (y1 - y0) > 50.0f) {
        box[1][1] = box[3][1] = box[5][1] = box[7][1] = y1;
        box[0][1] = box[2][1] = box[4][1] = box[6][1] = 300.0f + y0;
        for (i = 0; i < 8; i++) {
            Grid_AddRoomTriangle((Vec3 *)box[tris.v[i][0]], (Vec3 *)box[tris.v[i][1]], (Vec3 *)box[tris.v[i][2]],
                                 (Vec3 *)nrm.v[i / 2], 0x250000);
        }
    }
}

/* Copies place `from` to `out`, moved so that it is no nearer than 20 units to the edge of the object under `to`; as it
   is when there is no object.
   Runs when Pos_AdjustForFloorBand calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Grid_ClampToOccupant(Vec3 *from, Vec3 *to, Vec3 *out) {
    Vec3 at;
    u8 n;
    f32 maxX;
    f32 minX;
    f32 maxZ;
    f32 minZ;
    RoomObjRec *r;

    if (flvecCalcDistance(from, to) == 0.0f) {
        *out = *from;
    } else if ((s8)Grid_FindOccupantUnder(&n, &to->x) == 0) {
        *out = *from;
    } else {
        at = *from;
        r = &gRoomObjects[n];
        maxX = D_397210[0] + 50.0f * (r->unk16 + r->unk1D) - 20.0f;
        minX = 20.0f + (D_397210[0] + 50.0f * r->unk16);
        maxZ = D_397210[2] + 50.0f * (r->unk17 + r->unk1F) - 20.0f;
        minZ = 20.0f + (D_397210[2] + 50.0f * r->unk17);
        if (at.x < minX) {
            at.x = minX;
        } else if (at.x > maxX) {
            at.x = maxX;
        }
        if (at.z < minZ) {
            at.z = minZ;
        } else if (at.z > maxZ) {
            at.z = maxZ;
        }
        *out = at;
    }
}
