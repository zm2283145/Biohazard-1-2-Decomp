// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > rooms > collision > collision.c */
/* GAME.BIN: line-of-sight tests against the room's collision triangles. The second collision grid
   (see collgrid.c) gives the cells a segment crosses; each cell lists triangles (-1 ends). */

#include "common.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"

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

/* A triangle: its kind (low byte), sub-kind and id, three vertices, the plane (normal, d). */
typedef struct {
    u32 info;
    f32 v[3][3];        /* 0x04 */
    f32 n[3];           /* 0x28 */
    f32 d;              /* 0x34 */
} CollTri;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* A sphere moving from from to pos (radius r, len apart). */
typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 from[3];        /* 0x0C */
    f32 r;              /* 0x18 */
    f32 len;            /* 0x1C */
} CollSweep;

typedef struct {
    f32 v[3];
} CollVec;

extern CollGrids gCollGrids;
extern u8 D_004747C0[0x10][0x60];   /* (D_00470090's switch entries, see aots.c) */
extern CollTri D_0070E750[0x1F];
extern CollTri *D_0070F120[];   /* the triangles hit this time */
extern f32 D_006DB1C0[][2];     /* per quarter of a cell: which way the next cells lie */
extern s16 D_0023BECC;
extern s8 D_0023BEC8;
#ifdef VERSION_F2   /* File 2's names for the lock state and lock group tables */
#define D_00470928 D_00475078
#define D_00472FB0 D_477700
#endif
extern u16 gOptionsRoom[];
extern s16 D_00472FB0[][VER(24, 32)]; /* 2-bit lock groups by room and kind; File 2 has wider rows */
extern u16 D_00470928[];

/* The walls the sphere touched this frame (up to 6). */
extern s16 D_0070EE50[];        /* 1: touched at an edge or corner */

extern s16 D_0070EE60[];        /* the side (1: behind the plane) and 2: past it */
extern f32 D_0070EE70[][3];     /* the point on the plane (edge touches) */
extern f32 D_0070EED0[][3];     /* the point touched */
extern f32 D_0070EF30[][3];     /* where the sphere was */
extern CollTri D_0070EF90[];    /* the walls */
extern s8 D_0023BED0[8];         /* the walls that pushed this time */
extern f32 D_00239E70;          /* the longest push, as a share of the move */

s32 Polygon_ContainsPoint();
void Mtx_MakeFacing(const f32 *n, const f32 *a, const f32 *b, f32 *m);
s32 filter_collision_record_by_type_masks(CollTri *t, u32 want, u32 skip, s32 open);
s16 Coll_ResolveHits(CollSweep *s, f32 *push);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(u8 *o, f32 *off, u16 ang, f32 *hit, f32 *normal);

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
#define Vec3_Add func_003404F0
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_ZeroTinyParts(Vec3 *out, Vec3 *v);
s32 classify_segment_plane_crossing(CollSweep *s, const f32 *n, const f32 *p, f32 *out);
void func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
s32 Coll_SphereVsTriangle(CollSweep *s, CollTri *t, f32 *hit, f32 *n);
s8 Coll_PushOutVector(CollSweep *s, f32 *out, s8 k);

f32 D_006DB1C0[24][2] = {
    { -1.0f, -1.0f },
    { 0.0f, -1.0f },
    { -1.0f, 0.0f },
    { 0.0f, 0.0f },
    { 1.836711e-39f, 5.062225e-22f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 35.0f },
    { 2.5e-44f, 0.0f },
    { -10.0f, 0.0f },
    { 50.0f, 7e-45f },
    { 0.0f, 0.0f },
    { 0.0f, -1.0f },
    { 0.0f, 0.0f },
    { 0.0f, 50.0f },
    { 15.0f, 50.0f },
    { 0.0f, 100.0f },
    { 15.0f, 50.0f },
};

/* Coll_IsOverGrid1: collision, is over grid 1.
   Whether p is over grid 1 (in x/z).
   Both games. */
s32 Coll_IsOverGrid1(const f32 *p) {
    s32 r;

    if (p[0] < gCollGrids.g[1].unk10 || p[2] < gCollGrids.g[1].unk14) {
        r = 0;
    } else if (p[0] < gCollGrids.g[1].unk10 + gCollGrids.g[1].unk0 * gCollGrids.g[1].ny &&
               p[2] < gCollGrids.g[1].unk14 + gCollGrids.g[1].unk4 * gCollGrids.g[1].nx) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
s32 Coll_CellQuarter(const f32 *p);

/* Coll_GetGrid0Triangles: collision, get grid 0 triangles.
   The triangle list of grid 0's cell under p.
   Both games. */
CollTri **Coll_GetGrid0Triangles(const f32 *p) {
    s32 cz = (p[2] - gCollGrids.g[0].unk14) / gCollGrids.g[0].unk4;
    s32 cx = (p[0] - gCollGrids.g[0].unk10) / gCollGrids.g[0].unk0;

    return (CollTri **)gCollGrids.g[0].cells[cx * gCollGrids.g[0].nx + cz];
}
s32 Coll_IsOverGrid0(const f32 *p);

/* Coll_GetGrid1Triangles: collision, get grid 1 triangles.
   The triangle list of grid 1's cell under p.
   Both games. */
CollTri **Coll_GetGrid1Triangles(const f32 *p) {
    s32 cz = (p[2] - gCollGrids.g[1].unk14) / gCollGrids.g[1].unk4;
    s32 cx = (p[0] - gCollGrids.g[1].unk10) / gCollGrids.g[1].unk0;

    return (CollTri **)gCollGrids.g[1].cells[cx * gCollGrids.g[1].nx + cz];
}

/* Coll_IsPointInTriangle: collision, is point in triangle.
   Whether p (on the triangle's plane) is inside it: the angles it sees the edges under add up to
   a full turn.
   Both games. */
s32 Coll_IsPointInTriangle(CollTri *t, const f32 *p) {
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d0;
    f32 d1;
    f32 d2;
    u32 sum;

    a[0] = t->v[0][0] - p[0];
    a[1] = t->v[0][1] - p[1];
    a[2] = t->v[0][2] - p[2];
    b[0] = t->v[1][0] - p[0];
    b[1] = t->v[1][1] - p[1];
    b[2] = t->v[1][2] - p[2];
    c[0] = t->v[2][0] - p[0];
    c[1] = t->v[2][1] - p[1];
    c[2] = t->v[2][2] - p[2];
    flvecNormalize(a);
    flvecNormalize(b);
    flvecNormalize(c);
    d0 = flvecInnerProduct(a, b);
    if (d0 > 1.0f) {
        d0 = 1.0f;
    }
    if (d0 < -1.0f) {
        d0 = -1.0f;
    }
    d1 = flvecInnerProduct(b, c);
    if (d1 > 1.0f) {
        d1 = 1.0f;
    }
    if (d1 < -1.0f) {
        d1 = -1.0f;
    }
    d2 = flvecInnerProduct(c, a);
    if (d2 > 1.0f) {
        d2 = 1.0f;
    }
    if (d2 < -1.0f) {
        d2 = -1.0f;
    }
    d0 = flArcCos(d0);
    d1 = flArcCos(d1);
    d2 = flArcCos(d2);
    sum = (u16)flConvertRtoS(d0) + (u16)flConvertRtoS(d1) + (u16)flConvertRtoS(d2);
    if (sum >= 0xFFF0) {
        return 1;
    }
    return 0;
}
/* Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its
   flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off
   (gCollGrids.unk40[0]), and a kind-1 (door) triangle's switch is shut (with open: or opening).
   Both games. */
s32 filter_collision_record_by_type_masks(CollTri *t, u32 want, u32 skip, s32 open) {
    s32 ok;
    s32 i;
    u32 k;
    u32 mask;
    s32 j;

#ifdef VERSION_F2
    if ((u16)want != 0xFFFF) {
        ok = 0;
        for (i = 0; i < 16; i++) {
            if (((u16)want & (1 << i)) && *(u8 *)&t->info == i) {
                ok = 1;
            }
        }
        if (ok == 0) {
            return 0;
        }
    }
#else
    ok = 0;
    if ((u8)want != 0xFFFF) {
        for (i = 0; i < 16; i++) {
            if (((u16)want & (1 << i)) && *(u8 *)&t->info == i) {
                ok = 1;
            }
        }
    }
    if (ok == 0) {
        return 0;
    }
#endif
    if (!((t->info & 0xFFFF0000) & want)) {
        return 0;
    }
    if ((u8)skip != 0xFFFF) {
        for (j = 0, mask = skip & 0xFFFF; j < 16; j++) {
            if ((mask & (1 << j)) && (t->info & 0xFF) == j) {
                return 0;
            }
        }
    }
    if ((t->info & 0xFFFF0000) & skip) {
        return 0;
    }
    if ((t->info & 0xFFFF0000) & gCollGrids.unk40[0]) {
        return 0;
    }
    if ((t->info & 0xFF) == 1) {
        k = (((t->info & 0xFFFF0000) >> 16) & 0xF00) >> 8;
        if (open != 0 && D_004747C0[k][0x14] != 2) {
            return 1;
        }
        if (D_004747C0[k][1] == 2) {
            if (!(((t->info & 0xFFFF0000) >> 16) & 0x40)) {
                return 0;
            }
        }
    }
    return 1;
}

/* A triangle's flags with its kind as a bit (kinds 0-15).
   Both games. */
s32 convert_collision_header_to_type_bit(u32 info) {
    s32 bit = info & 0xF;
    s32 r = info & 0xFFFF0000;

    r = r | (1 << bit);
    return r;
}
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Coll_FindFloor: collision, find floor.
   The floor under p (the highest facing up below p + 100, of kind want or, with 0xFF, any without
   bit 0x80): its height (p's own when none), normal, info, and with doMtx a matrix tilting to it.
   Both games. */
f32 Coll_FindFloor(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id, u8 doMtx) {
    CollTri *hit = NULL;
    s32 i;
    s32 n;
    CollTri **list;
    CollTri *t;
    u32 w;
    f32 best;
    f32 y;

    best = p[1];
    *kind = 0xFF;
    *sub = 0xFF;
    *id = 0;
    normal[2] = 0.0f;
    normal[0] = 0.0f;
    normal[1] = 1.0f;
    if (Coll_IsOverGrid1(p) == 1) {
        n = 0;
        list = Coll_GetGrid1Triangles(p);
        i = 0;
        w = want & 0xFF;
        while ((t = list[i]) != (CollTri *)-1) {
            f32 v[6];
            f32 a[2];

            if (w != 0xFF) {
                if (*(u8 *)&t->info != w) {
                    i++;
                    continue;
                }
            } else if (t->info & 0x80) {
                goto next;
            }
            a[0] = p[0];
            a[1] = p[2];
            v[0] = t->v[0][0];
            v[1] = t->v[0][2];
            v[2] = t->v[1][0];
            v[3] = t->v[1][2];
            v[4] = t->v[2][0];
            v[5] = t->v[2][2];
            if (t->n[1] <= 0.0f) {
                goto next;
            }
            if (Polygon_ContainsPoint(v, a, 3) == 1) {
                y = -(t->d + (t->n[0] * p[0] + t->n[2] * p[2])) / t->n[1];
                if (y < 100.0f + p[1]) {
                    if (n == 0) {
                        best = y;
                        hit = t;
                        *kind = t->info;
                        *sub = (t->info & 0xFF00) >> 8;
                        *id = (t->info & 0xFFFF0000) >> 16;
                    } else if (best < y) {
                        best = y;
                        hit = t;
                        *kind = t->info;
                        *sub = (t->info & 0xFF00) >> 8;
                        *id = (t->info & 0xFFFF0000) >> 16;
                    }
                    n++;
                }
            }
        next:
            i++;
        }
        if (hit != NULL) {
            *(Vec3f *)normal = *(Vec3f *)hit->n;
        }
        if (doMtx) {
            if (hit != NULL) {
                Mtx_MakeFacing(hit->n, hit->v[0], hit->v[1], m);
            } else {
                flmatInit(m);
            }
        }
    }
    return best;
}

/* Coll_GetFloorHeight: collision, get floor height.
   The height of the floor under p (want: a kind, 0xFF any); kind gets the floor's.
   Both games. */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want) {
    f32 m[16];
    f32 normal[3];
    u16 id;
    u8 sub;

    return Coll_FindFloor(p, normal, m, kind, want, &sub, &id, 0);
}

/* The same, wanting the floor's sub-kind.
   Both games. */
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want) {
    f32 m[16];
    f32 normal[3];
    u16 id;
    u8 kind;

    return Coll_FindFloor(p, normal, m, &kind, want, sub, &id, 0);
}

/* Coll_AddObjectTriangle: collision, add object triangle.
   A new object triangle a, b, c with normal n (kind 0, flags 0x27), listed in D_0070E6D0; 0
   when all 31 are taken.
   File 1 only. */
s32 Coll_AddObjectTriangle(f32 *a, f32 *b, f32 *c, f32 *n) {
    CollTri *t;

    if (D_0023BEC4 >= 0x1F) {
        return 0;
    }
    t = &D_0070E750[D_0023BEC4];
    D_0070E6D0[D_0023BEC4] = (s32)t;
    D_0023BEC4++;
    D_0070E6D0[D_0023BEC4] = -1;
    t->info = 0x270000;
    *(Vec3f *)t->v[0] = *(Vec3f *)a;
    *(Vec3f *)t->v[1] = *(Vec3f *)b;
    *(Vec3f *)t->v[2] = *(Vec3f *)c;
    *(Vec3f *)t->n = *(Vec3f *)n;
    t->d = -(a[0] * n[0] + a[1] * n[1] + a[2] * n[2]);
    return 1;
}

/* Probes from o's position (at off's height) to off turned by ang; on a hit of a door-like
   triangle (0x4000) returns its lock state (D_00470928, 2 bits by the triangle's id).
   Both games. */
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(u8 *o, f32 *off, u16 ang, f32 *hit, f32 *normal) {
    f32 m[16];
    f32 from[3];
    f32 to[3];
    u32 kind;

    flmatInit(m);
    flmatRotY33(m, flConvertStoR(ang));
    flvecApplyMat33(to, off, m);
    *(Vec3 *)from = *(Vec3 *)(o + 0x38);
    from[1] += off[1];
    to[0] += FIELD(o, f32, 0x38);
    to[1] += FIELD(o, f32, 0x3C);
    to[2] += FIELD(o, f32, 0x40);
    if (Grid_ShortenSegment(from, to, hit, normal, -1, 0, (s32 *)&kind)) {
        if (kind & 0x4000) {
            kind = ((kind >> 16) & 0xF00) >> 8;
            if (D_00472FB0[gOptionsRoom[0]][kind] > 0) {
                return (D_00470928[0] >> (kind * 2)) & 3;
            }
        }
    }
    return 0;
}
/* A sphere of radius r moving from from to to against the walls (the triangles of the four
   cells round to, then the objects' own) that filter_collision_record_by_type_masks says count for want, skip and
   open: push gets the way out, n and q what the last one hit gave; the number hit.
   Both games. */
#pragma push
#pragma optimization_level 3 /* match: -O3 matches the original prologue and saved registers in both games */
s32 query_swept_sphere_grid_and_collect_contacts_candidate(f32 *from, f32 *to, f32 *n, f32 r, f32 *push, f32 *q, u32 want, u32 skip, s32 open) {
    CollSweep sw;
    CollVec p;
    CollTri *recent[20];
    s32 found;
    s32 nrecent;
    s32 nhit;
    CollTri **list;
    CollTri *t;
    s32 cells;
    s32 quad;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (Coll_IsOverGrid0(to) == 0) {
        return 0;
    }
    nrecent = 0;
    nhit = 0;
    found = 0;
    push[0] = 0.0f;
    push[1] = 0.0f;
    push[2] = 0.0f;
    D_0023BECC = 0;
    D_0023BEC8 = 0;
    *(CollVec *)sw.pos = *(CollVec *)to;
    *(CollVec *)sw.from = *(CollVec *)from;
    sw.r = r;
    sw.len = flvecCalcDistance(sw.pos, sw.from);
    if (gCollGrids.g[0].unk0 <= gCollGrids.g[0].unk4) {
        cells = (s32)(2.0f * r / (f32)gCollGrids.g[0].unk0) + 2;
    } else {
        cells = (s32)(2.0f * r / (f32)gCollGrids.g[0].unk4) + 2;
    }
    if (cells == 2) {
        quad = Coll_CellQuarter(to);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = *(CollVec *)to;
            if (cells == 2) {
                p.v[0] += (f32)gCollGrids.g[0].unk0 * D_006DB1C0[quad][0];
                p.v[2] += (f32)gCollGrids.g[0].unk4 * D_006DB1C0[quad][1];
            } else {
                p.v[0] -= (f32)(cells / 2) * (f32)gCollGrids.g[0].unk0;
                p.v[2] -= (f32)(cells / 2) * (f32)gCollGrids.g[0].unk4;
            }
            p.v[0] += (f32)(gCollGrids.g[0].unk0 * i);
            p.v[2] += (f32)(gCollGrids.g[0].unk4 * j);
            if (Coll_IsOverGrid0(p.v) != 1) {
                continue;
            }
            list = Coll_GetGrid0Triangles(p.v);
            for (k = 0; (t = list[k]) != (CollTri *)-1; k++) {
                if (!filter_collision_record_by_type_masks(t, want, skip, open)) {
                    continue;
                }
                if (nrecent != 0) {
                    found = 0;
                    for (m = 0; m < nrecent; m++) {
                        if (t == recent[m]) {
                            found = 1;
                        }
                    }
                    if (found) {
                        continue;
                    }
                }
                if (nhit != 0) {
                    found = 0;
                    for (m = 0; m < nhit; m++) {
                        if (t == D_0070F120[m]) {
                            found = 1;
                        }
                    }
                }
                if (found) {
                    continue;
                }
                if (Coll_SphereVsTriangle(&sw, t, n, q)) {
                    D_0070F120[nhit++] = t;
                }
                recent[nrecent++] = t;
                if (nrecent >= 20) {
                    nrecent = 0;
                }
            }
        }
    }
    for (k = 0, t = D_0070E750; k < D_0023BEC4; t++, k++) {
        if (!filter_collision_record_by_type_masks(t, want, skip, 0)) {
            continue;
        }
        if (nrecent != 0) {
            found = 0;
            for (m = 0; m < nrecent; m++) {
                if (t == recent[m]) {
                    found = 1;
                }
            }
            if (found) {
                continue;
            }
        }
        if (nhit != 0) {
            found = 0;
            for (m = 0; m < nhit; m++) {
                if (t == D_0070F120[m]) {
                    found = 1;
                }
            }
        }
        if (found) {
            continue;
        }
        if (Coll_SphereVsTriangle(&sw, t, n, q)) {
            D_0070F120[nhit++] = t;
        }
        recent[nrecent++] = t;
        if (nrecent >= 20) {
            nrecent = 0;
        }
    }
    Coll_ResolveHits(&sw, push);
    return nhit;
}
#pragma pop
/* Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and
   ends in front, 2 the other way round; 0 when it doesn't cross (or stays on it).
   Both games. */
s32 classify_segment_plane_crossing(CollSweep *s, const f32 *n, const f32 *p, f32 *out) {
    f32 w[3];
    f32 dir[2][3];
    f32 da;
    f32 db;
    f32 k;
    s32 side;

    PointToPoint(dir[0], s->from, s->pos);
    PointToPoint(dir[1], s->pos, s->from);
    side = 0;
    PointToPoint(w, s->pos, p);
    if (!((da = flvecInnerProduct(w, n)) < 0.0f)) {
        side |= 1;
    }
    PointToPoint(w, s->from, p);
    if (!((db = flvecInnerProduct(w, n)) < 0.0f)) {
        side |= 2;
    }
    switch (side) {
    case 0:
    case 3:
        side = 0;
        break;
    case 1:
        k = flvecInnerProduct(dir[1], n);
        if (k == 0.0f || !(k != 0.0f)) {
            Vec3_Scale(w, n, da);
        } else {
            Vec3_Scale(w, (f32 *)&dir[1], da / k);
        }
        PointToPoint(out, s->pos, w);
        break;
    case 2:
        k = flvecInnerProduct(dir[0], n);
        if (k == 0.0f || !(k != 0.0f)) {
            Vec3_Scale(w, n, db);
        } else {
            Vec3_Scale(w, dir[0], db / k);
            PointToPoint(out, s->from, w);
        }
        break;
    }
    return side;
}

/* Whether p (on its plane) is inside triangle v (normal n).
   Both games. */
// src: MH1 0x00117BA0
s32 NormalClipFace(const f32 *p, const f32 *v, const f32 *n) {
    f32 c[4];

#ifdef VERSION_F2
    func_343630(v, v + 3, p, c);
#else
    func_00340630(v, v + 3, p, c);
#endif
    if (flvecInnerProduct(c, n) < 0.0f) {
        return 0;
    }
#ifdef VERSION_F2
    func_343630(v + 3, v + 6, p, c);
#else
    func_00340630(v + 3, v + 6, p, c);
#endif
    if (flvecInnerProduct(c, n) < 0.0f) {
        return 0;
    }
#ifdef VERSION_F2
    func_343630(v + 6, v, p, c);
#else
    func_00340630(v + 6, v, p, c);
#endif
    return (flvecInnerProduct(c, n) < 0.0f) ^ 1;
}
/* Whether the caller is told of a face's touch this far off: File 1 tells only of those beyond 10000 (the wrong way
   round, next to what it does for edges), File 2 only of those nearer. */
#ifdef VERSION_F2
#define IS_FACE_HIT_TOLD(distance) (!(10000.0f <= (distance)))
#else
#define IS_FACE_HIT_TOLD(distance) (10000.0f < (distance))
#endif

/* Whether sweep s touches triangle t (from its front): noted in D_0070EE50 on (the plane at the
   sphere, or where the move crosses it; then the nearest point of an edge when that isn't in
   the triangle). hit and n get the point and the wall's normal: a face's by IS_FACE_HIT_TOLD, an edge's
   within 10000.
   Both games. */
s32 Coll_SphereVsTriangle(CollSweep *s, CollTri *t, f32 *hit, f32 *n) {
    Vec3f c;
    f32 w[3];
    f32 v[3];
    Vec3f best;
    s32 side;
    Vec3f near;
    f32 e[4][3];
    f32 *a;
    f32 most;
    f32 d;
    s8 behind;
    s8 how;
    s32 k;
    s32 i;
    Vec3f pc;

    PointToPoint(w, s->from, t->v[0]);
    behind = (flvecInnerProduct(w, t->n) > 0.0f) ^ 1;
    PointToPoint(w, s->pos, t->v[0]);
    d = flvecInnerProduct(w, t->n);
    how = 1;
    if (!(d <= 0.0f)) {
        how = 0;
    }
    *(Vec3f *)v = *(Vec3f *)s->pos;
    if (flAbs(d) < s->r) {
        Vec3_Scale(&c.x, t->n, d);
        PointToPoint(&c.x, s->pos, &c.x);
    } else {
        if (!classify_segment_plane_crossing(s, t->n, t->v[0], &c.x)) {
            return 0;
        }
        how |= 2;
    }
    if (behind & 1) {
        return 0;
    }
    if (NormalClipFace(&c.x, t->v[0], t->n)) {
        if (D_0023BECC >= 6) {
            return 0;
        }
        D_0070EF90[D_0023BECC] = *t;
        Vec3_ZeroTinyParts((Vec3 *)D_0070EF90[D_0023BECC].n, (Vec3 *)D_0070EF90[D_0023BECC].n);
        k = D_0023BECC;
        *(Vec3f *)D_0070EF30[k] = *(Vec3f *)v;
        D_0070EE60[k] = how;
        *(Vec3f *)D_0070EED0[k] = c;
        D_0070EE50[k] = 0;
        if (IS_FACE_HIT_TOLD(flvecCalcDistance(s->pos, &c.x))) {
            *(Vec3f *)hit = c;
            *(Vec3f *)n = *(Vec3f *)t->n;
        }
        D_0023BECC++;
        return 1;
    }
    most = 8000.0f;
    D_0070EE50[D_0023BECC] = 1;
    *(Vec3f *)e[0] = *(Vec3f *)t->v[0];
    *(Vec3f *)e[1] = *(Vec3f *)t->v[1];
    *(Vec3f *)e[2] = *(Vec3f *)t->v[2];
    *(Vec3f *)e[3] = *(Vec3f *)t->v[0];
    pc.x = c.x;
    pc.y = c.y;
    pc.z = c.z;
    if (!(how & 2)) {
        for (i = 0, a = e[0]; i < 3; i++, a += 3) {
            side = 0;
            PointToPoint(w, s->pos, a);
            PointToPoint(v, a + 3, a);
            flvecNormalize(v);
            if (flvecInnerProduct(w, v) < 0.0f) {
                side |= 1;
            }
            PointToPoint(w, s->pos, a + 3);
            d = flvecInnerProduct(w, v);
            if (!(d <= 0.0f)) {
                side |= 2;
            }
            switch (side) {
            case 0:
                Vec3_Scale(&c.x, v, d);
                func_003404F0(&c.x, &c.x, a + 3);
                break;
            case 1:
                c = *(Vec3f *)a;
                break;
            case 2:
                c = *(Vec3f *)&a[3];
                break;
            case 3:
                return 0;
            }
            d = flvecCalcDistance(s->pos, &c.x);
            if (d < most) {
                most = d;
                best = c;
            }
        }
    } else {
        for (i = 0, a = e[0]; i < 3; i++, a += 3) {
            side = 0;
            PointToPoint(w, &pc.x, a);
            PointToPoint(v, a + 3, a);
            flvecNormalize(v);
            if (flvecInnerProduct(w, v) < 0.0f) {
                side |= 1;
            }
            PointToPoint(w, &pc.x, a + 3);
            d = flvecInnerProduct(w, v);
            if (!(d <= 0.0f)) {
                side |= 2;
            }
            switch (side) {
            case 0:
                Vec3_Scale(&c.x, v, d);
                func_003404F0(&c.x, &c.x, a + 3);
                break;
            case 1:
                c = *(Vec3f *)a;
                break;
            case 2:
                c = *(Vec3f *)&a[3];
                break;
            case 3:
                return 0;
            }
            d = flvecCalcDistance(&pc.x, &c.x);
            if (d < most) {
                most = d;
                best = c;
            }
        }
    }
    if (most < s->r) {
        if (D_0023BECC >= 6) {
            return 0;
        }
        D_0070EF90[D_0023BECC] = *t;
        Vec3_ZeroTinyParts((Vec3 *)D_0070EF90[D_0023BECC].n, (Vec3 *)D_0070EF90[D_0023BECC].n);
        k = D_0023BECC;
        *(Vec3f *)D_0070EF30[k] = *(Vec3f *)s->pos;
        D_0070EE60[k] = how;
        *(Vec3f *)D_0070EED0[k] = best;
        near = pc;
        *(Vec3f *)D_0070EE70[k] = near;
        if (!(10000.0f <= most)) {
            *(Vec3f *)hit = near;
            *(Vec3f *)n = *(Vec3f *)t->n;
        }
        D_0023BECC++;
        return 1;
    }
    return 0;
}

/* Coll_PushOutVector: collision, push out vector.
   The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out
   along its normal from the touch, an edge's away from the edge point; either as far as the
   sphere's centre then was from where it ends up.
   Both games. */
s8 Coll_PushOutVector(CollSweep *s, f32 *out, s8 k) {
    f32 n[3];
    f32 b[3];
    f32 a[3];
    f32 c[3];
    f32 l;
    f32 *p;
    s32 i = k;

    switch (D_0070EE50[i]) {
    default:
        n[0] = D_0070EF90[i].n[0];
        n[1] = D_0070EF90[i].n[1];
        n[2] = D_0070EF90[i].n[2];
        Vec3_Scale(b, n, s->r);
        func_003404F0(a, D_0070EED0[i], b);
        PointToPoint(b, a, D_0070EF30[i]);
        l = flvecCalcLength(b);
        flvecNormalize(b);
        Vec3_Scale(a, b, l);
        break;
    case 1:
        switch (D_0070EE60[i]) {
        case 0:
            p = D_0070EED0[i];
            PointToPoint(a, D_0070EF30[i], p);
            break;
        case 1:
        default:
            p = D_0070EED0[i];
            PointToPoint(a, D_0070EE70[i], p);
            break;
        }
        flvecNormalize(a);
        Vec3_Scale(b, a, s->r);
        func_003404F0(a, p, b);
        c[0] = D_0070EF30[i][0];
        c[1] = D_0070EF30[i][1];
        c[2] = D_0070EF30[i][2];
        PointToPoint(b, a, c);
        l = flvecCalcLength(b);
        if (l == 0.0f) {
            return 0;
        }
        flvecNormalize(b);
        Vec3_Scale(a, b, l);
        break;
    }
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
    return 1;
}

/* Grows the push box acc (the most each way: [0..2] up, [3..5] down) to take in v.
   Both games. */
void Coll_GrowPushBox(const f32 *v, f32 *acc) {
    if (v[0] >= 0.0f) {
        if (acc[0] < v[0]) {
            acc[0] = v[0];
        }
    } else if (!(acc[3] <= v[0])) {
        acc[3] = v[0];
    }
    if (v[1] >= 0.0f) {
        if (acc[1] < v[1]) {
            acc[1] = v[1];
        }
    } else if (!(acc[4] <= v[1])) {
        acc[4] = v[1];
    }
    if (v[2] >= 0.0f) {
        if (acc[2] < v[2]) {
            acc[2] = v[2];
        }
    } else if (!(acc[5] <= v[2])) {
        acc[5] = v[2];
    }
}
/* Whether two walls lie in the same plane, and whether a wall is level.
   Both games. */
#define SAME_PLANE(a, b)                                                                                    \
    (D_0070EF90[a].n[0] == D_0070EF90[b].n[0] && D_0070EF90[a].n[1] == D_0070EF90[b].n[1] &&    \
     D_0070EF90[a].n[2] == D_0070EF90[b].n[2])
#define IS_LEVEL(a) (1.0f == D_0070EF90[a].n[1] || -1.0f == D_0070EF90[a].n[1])

/* Notes that the wall touched at edge k gives no push, and why: 1 the same plane as a face, 2 a corner that a face
   covers, 3 the same point as another edge.
   Both games. */
#define DROP_EDGE(why)      \
    kind[nres] = why;       \
    res[nres] = edge[k];    \
    nres++

/* Takes the coordinates of the corner of the wall touched at edge k that it doesn't share.
   Both games. */
#define TAKE_CORNER(at, c)                              \
    ((f32 *)&at)[0] = D_0070EF90[edge[k]].v[c][0];   \
    ((f32 *)&at)[1] = D_0070EF90[edge[k]].v[c][1];   \
    ((f32 *)&at)[2] = D_0070EF90[edge[k]].v[c][2]

/* When wall a and the wall touched at edge k share an edge and neither is level, drops the second if its own corner
   lies on or behind face i.
   Both games. */
#define DROP_AT_CORNER(a)                                                           \
    {                                                                               \
        u8 shared[2];                                                               \
        f32 w[3];                                                                   \
        Vec3 p;                                                                     \
        f32 *va;                                                                    \
        s8 x;                                                                       \
        s8 y;                                                                       \
        s8 n;                                                                       \
        f32 *vb;                                                                    \
        u8 mask;                                                                    \
        u8 other;                                                                   \
                                                                                    \
        if (IS_LEVEL(a) || IS_LEVEL(edge[k])) {                                     \
            continue;                                                               \
        }                                                                           \
        va = D_0070EF90[a].v[0];                                                 \
        for (x = 0, n = 0; x < 3; x++, va += 3) {                                   \
            for (y = 0, vb = D_0070EF90[edge[k]].v[0]; y < 3; y++, vb += 3) {    \
                if (va[0] == vb[0] && va[1] == vb[1] && va[2] == vb[2]) {           \
                    shared[n++] = y;                                                \
                    break;                                                          \
                }                                                                   \
            }                                                                       \
        }                                                                           \
        if (n < 2) {                                                                \
            continue;                                                               \
        }                                                                           \
        other = 0xFF;                                                               \
        mask = (1 << shared[0]) | (1 << shared[1]);                                 \
        for (x = 0; x < 3; x++) {                                                   \
            if (!(mask & (1 << x))) {                                               \
                other = x;                                                          \
                break;                                                              \
            }                                                                       \
        }                                                                           \
        if (other == 0xFF) {                                                        \
            continue;                                                               \
        }                                                                           \
        switch (other) {                                                            \
        case 0:                                                                     \
            TAKE_CORNER(p, 0);                                                      \
            break;                                                                  \
        case 1:                                                                     \
            TAKE_CORNER(p, 1);                                                      \
            break;                                                                  \
        case 2:                                                                     \
            TAKE_CORNER(p, 2);                                                      \
            break;                                                                  \
        }                                                                           \
        PointToPoint(w, &p.x, D_0070EF90[face[i]].v[0]);                         \
        if ((u8)((flvecInnerProduct(w, D_0070EF90[face[i]].n) > 0.0f) ^ 1)) {    \
            DROP_EDGE(2);                                                           \
        }                                                                           \
    }

/* Joins the longest pushes both ways along an axis: File 1 takes the middle of the two, File 2 the longer.
   Both games. */
#ifdef VERSION_F2
#define JOIN_PUSHES(k)                  \
    if (acc[k] == 0.0f) {               \
        out[k] = acc[k + 3];            \
    } else if (acc[k + 3] == 0.0f) {    \
        out[k] = acc[k];                \
    } else if (acc[k] == -acc[k + 3]) { \
        out[k] = 0.0f;                  \
    } else if (acc[k] > -acc[k + 3]) {  \
        out[k] = acc[k];                \
    } else {                            \
        out[k] = acc[k + 3];            \
    }
#else
#define JOIN_PUSHES(k)                          \
    if (acc[k] != 0.0f && acc[k + 3] != 0.0f) { \
        out[k] = (acc[k] + acc[k + 3]) / 2.0f;  \
    } else if (acc[k + 3] == 0.0f) {            \
        out[k] = acc[k];                        \
    } else {                                    \
        out[k] = acc[k + 3];                    \
    }
#endif

/* The most walls touched in one move. */
#define MOST_HITS VER(8, 64)

/* Turns this frame's wall touches (D_0070EE50 on) into one push for sweep s, added to push
   (no longer than D_00239E70 of the move): faces each push; edges only when no face already
   covers them (the same plane, a convex corner, or the same point). Returns how many touched.
   Both games. */
s16 Coll_ResolveHits(CollSweep *s, f32 *push) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    f32 out[3];
    f32 v[3];
    s32 k;
    s8 face[MOST_HITS];
    s8 edge[MOST_HITS];
    s8 kind[MOST_HITS];
    s8 res[MOST_HITS];
    s8 nface;
    s8 nedge;
    s8 nres;
    s32 i;
    f32 acc[6];
    s32 a;
    s32 b;
    s8 dup = 0;     /* match: set here though both loops set it first */
    s32 found;
    f32 len;
    f32 most;
    s8 no;
#else
    f32 out[3];
    f32 v[3];
    f32 acc[6];
    s8 face[MOST_HITS];
    s8 edge[MOST_HITS];
    s8 kind[MOST_HITS];
    s8 res[MOST_HITS];
    s8 nface;
    s8 nedge;
    s8 nres;
    s32 i;
    s32 k;
    s32 a;
    s32 b;
    s8 dup = 0;     /* match: set here though both loops set it first */
    s32 found;
    f32 len;
    f32 most;
    s8 no;
#endif

    switch (D_0023BECC) {
    case 0:
        break;
    case 1:
        if (Coll_PushOutVector(s, out, 0) != 0) {
            v[0] = out[0];
            v[1] = out[1];
            v[2] = out[2];
            len = flvecCalcLength(v);
            if (s->len) {
                most = D_00239E70 * s->len;
                if (!(len <= most)) {
                    len = most;
                }
            }
            flvecNormalize(v);
            Vec3_Scale(out, v, len);
            push[0] += out[0];
            push[1] += out[1];
            push[2] += out[2];
            D_0023BED0[D_0023BEC8] = 0;
            D_0023BEC8++;
        }
        break;
    default:
        nres = 0;
        for (i = 0, nface = 0, nedge = 0; i < D_0023BECC; i++) {
            if (D_0070EE50[i] == 0) {
                face[nface++] = i;
            } else {
                edge[nedge++] = i;
            }
        }
        if (nface && nedge) {
            for (i = 0; i < nface; i++) {
                for (k = 0; k < nedge; k++) {
                    /* @bug: an edge that is dropped already is looked for, but not skipped. */
                    for (a = 0; a < nres; a++) {
                        if (edge[k] == res[a]) {
                            break;
                        }
                    }
                    if (SAME_PLANE(face[i], edge[k])) {
                        DROP_EDGE(1);
                        continue;
                    }
                    DROP_AT_CORNER(face[i]);
                }
            }
        }
        if (nedge >= 2) {
            for (i = 0; i < nedge - 1; i++) {
                dup = 0;
                for (a = 0; a < nres; a++) {
                    if (edge[i] == res[a]) {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1) {
                    continue;
                }
                for (k = 1; k < nedge; k++) {
                    dup = 0;
                    for (a = 0; a < nres; a++) {
                        if (edge[k] == res[a]) {
                            dup = 1;
                            break;
                        }
                    }
                    if (dup == 1 || edge[i] == edge[k]) {
                        continue;
                    }
                    if (D_0070EED0[edge[i]][0] == D_0070EED0[edge[k]][0] &&
                        D_0070EED0[edge[i]][1] == D_0070EED0[edge[k]][1] &&
                        D_0070EED0[edge[i]][2] == D_0070EED0[edge[k]][2]) {
                        DROP_EDGE(3);
                    }
                }
            }
        }
        if (nres > 0 && nres < nedge) {
            for (i = 0; i < nres; i++) {
                if (kind[i] != 1) {
                    continue;
                }
                for (k = 0; k < nedge; k++) {
                    if (edge[k] == res[i]) {
                        continue;
                    }
                    /* @bug: tries the corner against face[i], though i counts res here. */
                    DROP_AT_CORNER(res[i]);
                }
            }
        }
        acc[0] = acc[3] = 0.0f;
        acc[1] = acc[4] = 0.0f;
        acc[2] = acc[5] = 0.0f;
        for (i = 0; i < nface; i++) {
            no = face[i];
            if (Coll_PushOutVector(s, out, no) != 0) {
                Coll_GrowPushBox(out, acc);
                D_0023BED0[D_0023BEC8] = no;
                D_0023BEC8++;
            }
        }
        for (i = 0; i < nedge; i++) {
            found = 0;
            no = edge[i];
            for (b = 0; b < nres; b++) {
                if (res[b] == no) {
                    found = 1;
                    break;
                }
            }
            if (found == 0 && Coll_PushOutVector(s, out, no) != 0) {
                Coll_GrowPushBox(out, acc);
                D_0023BED0[D_0023BEC8] = no;
                D_0023BEC8++;
            }
        }
        JOIN_PUSHES(0);
        JOIN_PUSHES(1);
        JOIN_PUSHES(2);
        ((Vec3 *)acc)->x = out[0];
        ((Vec3 *)acc)->y = out[1];
        ((Vec3 *)acc)->z = out[2];
        len = flvecCalcLength(acc);
        if (s->len) {
            most = D_00239E70 * s->len;
            if (!(len <= most)) {
                len = most;
            }
        }
        flvecNormalize(acc);
        Vec3_Scale(out, acc, len);
        push[0] += out[0];
        push[1] += out[1];
        push[2] += out[2];
        break;
    }
    return D_0023BECC;
}

/* Coll_PutOnFloor: collision, put on floor.
   Puts out's position (0x30) on the floor under p: p's x and z, the floor's height; out's start
   becomes the matrix tilting to the floor.
   Both games. */
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want) {
    f32 normal[3];
    u16 id;
    u8 sub;
    u8 kind;

    out[13] = Coll_FindFloor(p, normal, out, &kind, want, &sub, &id, 1);
    out[12] = p[0];
    out[14] = p[2];
}
