// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | online > lobby > rooms and floors > avatar_grid_slide_f1.c */
/* NETWK.BIN, File 1: how a lobby avatar slides along the scene's fifty-unit grid. Its own file because it was
   built with another compiler and options (3.0b38 at -O4,s) than the rest of the avatar scene. */
#include "common.h"
#include "vu0.h"

/* A scene's grid header, as in avatar_scene_f1.c. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 w;
    s16 h;
    u32 blocked[96][3];             /* 0x10 */
} NetGridMap;

s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGridMap *g);
s8 AvatarGrid_CheckPosition(s32 *cell, f32 *pos, NetGridMap *g);

typedef struct { f32 x, y, z; } GridPos;
typedef struct { s32 x, z; } GridCell;
extern s8 D_0023C048;
void func_340410(f32 *out, f32 *a, f32 *b);

/* Where an avatar may stand after moving from b to a on the scene's grid (out). With no grid or no movement, when b
   is not on a clear cell or a is on a clear cell, that is a. Else it walks from b towards a up to four times,
   stopping at the edge of the next cell, and slides along a blocked cell's edge; a cell it reaches that is a's is
   taken to be a.
   File 1 only. */
void Avatar_SlideOnGrid(f32 *a, f32 *b, f32 *out, NetGridMap *g) {
    GridPos dir;
    GridPos cur;
    GridPos tmp;
    GridCell cell;
    GridCell cellA;
    f32 dx;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 xmax;
    f32 zmax;
    s8 i;
    s8 r;

    i = 0;
    D_0023C048 = 0;
    if (g->w == 0 || g->h == 0) {
        *(GridPos *)out = *(GridPos *)a;
        return;
    }
    func_340410(&dir.x, a, b);
    dir.y = 0.0f;
    if (flvecCalcLength(&dir) == 0.0f) {
        *(GridPos *)out = *(GridPos *)a;
        return;
    }
    if (AvatarGrid_CheckPosition(&cell.x, b, g) != 0) {
        *(GridPos *)out = *(GridPos *)a;
        return;
    }
    if (AvatarGrid_CheckPosition(&cellA.x, a, g) == 0) {
        *(GridPos *)out = *(GridPos *)a;
        return;
    }
    flvecNormalize(&dir);
    cur = tmp = *(GridPos *)b;
    xmax = g->x + 50.0f * g->w;
    zmax = g->z + 50.0f * g->h;
    do {
        r = xz_to_grid_coords(&cell.x, &cur.x, g);
        if (r > 0) {
            if (cellA.x == cell.x && cellA.z == cell.z) {
                cur = *(GridPos *)a;
                break;
            }
            dz = 0.0f;
            dx = dz;
            if (dir.x > 0.0f) {
                dx = g->x + 50.0f * (cell.x + 1);
            } else if (dir.x < 0.0f) {
                dx = g->x + 50.0f * cell.x;
            }
            if (dir.z > 0.0f) {
                dz = g->z + 50.0f * (cell.z + 1);
            } else if (dir.z < 0.0f) {
                dz = g->z + 50.0f * cell.z;
            }
        } else if (r == 0) {
            dz = 0.0f;
            dx = dz;
            if (dir.x > 0.0f && cur.x < g->x) {
                dx = g->x;
            } else if (dir.x < 0.0f && cur.x > xmax) {
                dx = xmax;
            }
            if (dir.z > 0.0f && cur.z < g->z) {
                dz = g->z;
            } else if (dir.z < 0.0f && cur.z > zmax) {
                dz = zmax;
            }
        }
        if (dx == 0.0f && dz == 0.0f) {
            break;
        }
        if (dx != 0.0f) {
            dx += dir.x - cur.x;
        }
        if (dz != 0.0f) {
            dz += dir.z - cur.z;
        }
        tz = 1000.0f;
        tx = tz;
        if (dx != 0.0f && dir.x != 0.0f) {
            tx = dx / dir.x;
        }
        if (dz != 0.0f && dir.z != 0.0f) {
            tz = dz / dir.z;
        }
        if (flAbs(tx) < flAbs(tz)) {
            tmp.x = cur.x + dx;
            tmp.z = cur.z + dir.z * tx;
            if (AvatarGrid_CheckPosition(&cell.x, &tmp.x, g) != 0) {
                tmp.x = cur.x + dx - 2.0f * dir.x;
                tmp.z = a[2];
                if (AvatarGrid_CheckPosition(&cell.x, &tmp.x, g) != 0) {
                    cur.x = tmp.x;
                    cur.z = g->z + 50.0f * cell.z - dir.z;
                    if (dir.z < 0.0f) {
                        cur.z += 50.0f;
                    }
                } else {
                    cur.x = tmp.x;
                    cur.z = a[2];
                }
                break;
            }
            cur = tmp;
        } else {
            tmp.x = cur.x + dir.x * tz;
            tmp.z = cur.z + dz;
            if (AvatarGrid_CheckPosition(&cell.x, &tmp.x, g) != 0) {
                tmp.z = cur.z + dz - 2.0f * dir.z;
                tmp.x = a[0];
                if (AvatarGrid_CheckPosition(&cell.x, &tmp.x, g) != 0) {
                    cur.z = tmp.z;
                    cur.x = g->x + 50.0f * cell.x - dir.x;
                    if (dir.x < 0.0f) {
                        cur.x += 50.0f;
                    }
                } else {
                    cur.z = tmp.z;
                    cur.x = a[0];
                }
                break;
            }
            cur = tmp;
        }
        i++;
    } while (i <= 3);
    *(GridPos *)out = cur;
}
