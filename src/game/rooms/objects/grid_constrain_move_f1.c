// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > rooms > objects > grid_constrain_move_f1.c */
/* A move held against the objects of the room (doors, crates) on their grid. */

#include "common.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"
/* BOTH GAMES | include > engine_maths_decls.h */

#include "common.h"

s16 Angle_GetTurnStep(u16 from, u16 to, s16 n);
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step);
s32 Camera_IsPointOnScreen(const f32 *pos);
void EffectMovie_Request(s32 id);
void EffectMovie_StartRequested(void);
s16 Effect_FindModelIndex(s16 id);
f32 Math_EaseBetween(f32 a, f32 b, f32 t, f32 k);
void Mtx_MakeFacing(const f32 *up, const f32 *from, const f32 *to, f32 *m);
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
s32 Polygon_ContainsPoint(const f32 (*poly)[2], const f32 *p, s32 n);
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n);
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n);
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void func_00341AF0(void);
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out);
f32 flFraction(f32 x);
f32 flSin(f32 x);
void flmatScaleVector33(f32 *m, const f32 *scale);
void func_003419E0(void);
s16 func_00342450(s16 id);
u16 func_003413D0(const f32 *m);
u16 func_00340190(const f32 *a, const f32 *b);
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *out);
u8 * plBMPGetPixelAddressFromImage(u8 *bmp);
void pull_point_into_positive_xz(const f32 *a, f32 *b);
f32 truncate_float(f32 x);

#include "grid_constrain_move_f1.h"

/* Asks what stands at q, on the floor walked: 2 and up is in the way. PROBE_AGAIN moves q first, and only when nothing
   was in the way yet.
   File 1 only. */
#define PROBE() hit = RoomObj_ProbeGridFor(&cell, q, floor)
#define PROBE_AGAIN(move) \
    if (hit < 2) {        \
        move;             \
        PROBE();          \
    }

/* Holds a character's move from one place to another against the objects of the room, and gives where it ends. When
   there is no floor above 50 to stand on, the move stops at the nearest side of the object it runs into, 49.5 away.
   On such a floor it goes from one side of the grid's cells to the next (4 at most), 20 around it, and slides along
   what is in the way.
   File 1 only. */
void constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate(f32 *to, f32 *from, f32 *out) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    s8 i;
    MoveGridCell cell;
    MoveDir dir;
    f32 p[3];
    f32 q[3];
    f32 e[3];
    MoveDir d0;
    f32 lim[4];
    s8 tries;
    s8 lift;
    s8 side;
    s8 floor;
    s8 k;
    MoveObstacle *o;
    f32 dd;
    f32 bx;
    f32 bz;
    f32 r;
    f32 sz;
    f32 sx;
    f32 best;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 x1;
    f32 x0;
    f32 z1;
    f32 z0;
    f32 right;
    f32 back;
    s32 n;
    s8 zfirst;
    s8 hit;
#else
    s8 floor;
    MoveGridCell cell;
    MoveDir dir;
    f32 p[3];
    f32 q[3];
    f32 e[3];
    MoveDir d0;
    f32 lim[4];
    s8 tries;
    s8 lift;
    s8 side;
    s8 i;
    s8 k;
    MoveObstacle *o;
    f32 dd;
    f32 bx;
    f32 bz;
    f32 r;
    f32 sz;
    f32 sx;
    f32 best;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 x1;
    f32 x0;
    f32 z1;
    f32 z0;
    f32 right;
    f32 back;
    s32 n;
    s8 zfirst;
    s8 hit;
#endif

    tries = 0;
    lift = 0;
    floor = -1;
    r = 49.5f;
    if (gRoomObjectsPlaced == 0) {
        *(MovePoint *)out = *(MovePoint *)to;
        return;
    }
    if (D_0023BF48 != 0 && from[1] - gRoomGrid.y > 50.0f && (s8)RoomObj_GetCell(&cell, from) == 1) {
        lift = 1;
        r = 20.0f;
    }
    PointToPoint(dir.v, to, from);
    dir.v[1] = 0.0f;
    if (flvecCalcLength(dir.v) == 0.0f) {
        *(MovePoint *)out = *(MovePoint *)to;
        return;
    }
    flvecNormalize(dir.v);
    e[0] = from[0] + dir.v[0] * r;
    e[1] = from[1];
    e[2] = from[2] + dir.v[2] * r;
    if (RoomObj_ProbeGrid(&cell, e) >= 2) {
        best = 10000;
        side = -1;
        *(MovePoint *)out = *(MovePoint *)to;
        k = RoomObj_AtCell(cell.x, cell.z);
        if (k < 0) {
            return;
        }
        o = &gRoomObjects[k];
        lim[0] = gRoomGrid.z + 50.0f * o->z - (1.0f + r);
        lim[1] = (1.0f + r) + (gRoomGrid.z + 50.0f * (o->z + o->d));
        lim[2] = gRoomGrid.x + 50.0f * o->x - (1.0f + r);
        lim[3] = (1.0f + r) + (gRoomGrid.x + 50.0f * (o->x + o->w));
        for (i = 0; i < 4; i++) {
            if (i < 2) {
                dd = flAbs(lim[i] - from[2]);
            } else {
                dd = flAbs(lim[i] - from[0]);
            }
            if (best > dd) {
                best = dd;
                side = i;
            }
        }
        if (side < 2) {
            out[2] = lim[side];
        } else if (side < 4) {
            out[0] = lim[side];
        }
        return;
    }
    if (lift == 0) {
        *(MovePoint *)out = *(MovePoint *)to;
        return;
    }
    right = gRoomGrid.x + 50.0f * gRoomGrid.w;
    back = gRoomGrid.z + 50.0f * gRoomGrid.d;
    if (to[0] + r < gRoomGrid.x || to[0] - r >= right || to[2] + r < gRoomGrid.z || to[2] - r >= back) {
        if (lift && RoomObj_ProbeGrid(&cell, to) == 3) {
            *(MovePoint *)out = *(MovePoint *)from;
        } else {
            *(MovePoint *)out = *(MovePoint *)to;
        }
        return;
    }
    *(MovePoint *)p = *(MovePoint *)from;
    d0.s = dir.s;
    sx = sz = 0.0f;
    if (dir.v[0] > 0.0f) {
        sx = r;
    }
    if (dir.v[0] < 0.0f) {
        sx = -r;
    }
    if (dir.v[2] > 0.0f) {
        sz = r;
    }
    if (dir.v[2] < 0.0f) {
        sz = -r;
    }
    e[0] = e[2] = q[0] = q[2] = 0.0f;
    q[1] = e[1] = from[1];
    RoomObj_FindUnder(&floor, from);
    dz = d0.v[2];   /* match: read once here and once from d0, for the sides along z */
    do {
        bx = bz = 0.0f;
        tx = tz = 1000.0f;
        x1 = p[0] + r;
        x0 = p[0] - r;
        z1 = p[2] + r;
        z0 = p[2] - r;
        if (dir.v[0] > 0.0f) {
            n = (s32)((x1 - gRoomGrid.x) / 50.0f) + 1;
            if (x1 < gRoomGrid.x) {
                n--;
            }
            bx = gRoomGrid.x + 50.0f * n;
            tx = (bx - x1) / dir.v[0];
        } else if (dir.v[0] < 0.0f) {
            n = (s32)((x0 - gRoomGrid.x) / 50.0f);
            if (x0 < gRoomGrid.x) {
                n--;
            }
            bx = gRoomGrid.x + 50.0f * n;
            tx = (bx - x0) / dir.v[0];
        }
        if (dir.v[2] > 0.0f) {
            n = (s32)((z1 - gRoomGrid.z) / 50.0f) + 1;
            if (z1 < gRoomGrid.z) {
                n--;
            }
            bz = gRoomGrid.z + 50.0f * n;
            tz = (bz - z1) / dir.v[2];
        } else if (dir.v[2] < 0.0f) {
            n = (s32)((z0 - gRoomGrid.z) / 50.0f);
            if (z0 < gRoomGrid.z) {
                n--;
            }
            bz = gRoomGrid.z + 50.0f * n;
            tz = (bz - z0) / dir.v[2];
        }
        if (tx >= 0.0f && tz >= 0.0f) {
            if (tx < tz) {
                zfirst = 0;
            } else {
                zfirst = 1;
            }
        } else if (tx < 0.0f) {
            tx = 1000.0f;
            zfirst = 1;
        } else if (tz < 0.0f) {
            zfirst = 0;
            tz = 1000.0f;
        }
        if (tx == 1000.0f && tz == 1000.0f) {
            break;
        }
        if (!(zfirst & 1)) {
            /* the side along x comes first */
            e[0] = bx - sx;
            e[2] = p[2] + dir.v[2] * ((e[0] - p[0]) / dir.v[0]);
            if ((dir.v[0] > 0.0f && e[0] >= to[0]) || (dir.v[0] < 0.0f && e[0] <= to[0])) {
                *(MovePoint *)out = *(MovePoint *)to;
                return;
            }
            q[0] = bx + d0.v[0];
            q[2] = sz + (e[2] + dz);
            PROBE();
            PROBE_AGAIN(q[2] = e[2] + dz);
            PROBE_AGAIN(q[2] = e[2] + dz - sz);
            PROBE_AGAIN((q[2] = sz + (e[2] + dz), q[0] -= sx));
            PROBE_AGAIN(q[0] -= sx);
            if (hit >= 2) {
                p[0] = e[0] - d0.v[0];
                q[0] = bx - d0.v[0];
                q[2] = to[2] + sz;
                PROBE();
                PROBE_AGAIN(q[0] -= sx);
                PROBE_AGAIN(q[0] -= sx);
                if (hit >= 2) {
                    if ((dir.v[2] > 0.0f && bz < to[2]) || (dir.v[2] < 0.0f && bz > to[2])) {
                        p[2] = bz;
                    } else {
                        p[2] = e[2];
                    }
                } else {
                    p[2] = to[2];
                }
                break;
            }
            *(MovePoint *)p = *(MovePoint *)to;
        } else {
            /* the side along z comes first */
            e[2] = bz - sz;
            e[0] = p[0] + dir.v[0] * ((e[2] - p[2]) / dir.v[2]);
            if ((dir.v[2] > 0.0f && e[2] >= to[2]) || (dir.v[2] < 0.0f && e[2] <= to[2])) {
                *(MovePoint *)out = *(MovePoint *)to;
                return;
            }
            q[2] = bz + d0.v[2];
            q[0] = sx + (e[0] + d0.v[0]);
            PROBE();
            PROBE_AGAIN(q[0] = e[0] + d0.v[0]);
            PROBE_AGAIN(q[0] = e[0] + d0.v[0] - sx);
            PROBE_AGAIN((q[0] = sx + (e[0] + d0.v[0]), q[2] -= sz));
            PROBE_AGAIN(q[2] -= sz);
            if (hit >= 2) {
                p[2] = e[2] - d0.v[2];
                q[2] = bz - d0.v[2];
                q[0] = to[0] + sx;
                PROBE();
                PROBE_AGAIN(q[2] -= sz);
                PROBE_AGAIN(q[2] -= sz);
                if (hit >= 2) {
                    if ((dir.v[0] > 0.0f && bx < to[0]) || (dir.v[0] < 0.0f && bx > to[0])) {
                        p[0] = bx;
                    } else {
                        p[0] = e[0];
                    }
                } else {
                    p[0] = to[0];
                }
                break;
            }
            *(MovePoint *)p = *(MovePoint *)to;
        }
        if ((dir.v[0] > 0.0f && p[0] <= from[0]) || (dir.v[0] < 0.0f && p[0] >= from[0])) {
            *(MovePoint *)p = *(MovePoint *)from;
            break;
        }
        if ((dir.v[2] > 0.0f && p[2] <= from[2]) || (dir.v[2] < 0.0f && p[2] >= from[2])) {
            *(MovePoint *)p = *(MovePoint *)from;
            break;
        }
        tries++;
    } while (tries <= 3);
    *(MovePoint *)out = *(MovePoint *)p;
}
