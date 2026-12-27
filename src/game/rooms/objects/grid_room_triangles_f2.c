// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_room_triangles_f2.c */
#define UPSTREAM_F2_PORT 1
/* The triangles of the room's things in File 2's collision grid. */

#include "common.h"
#include "grid_room_triangles_f2.h"

/* Adds a triangle to the list of the room's things, its corners in the order of its normal. Returns 0 when 47 are in

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0xC0]; GridTri v[1]; } f_D_0070E750;
} D_0070E6D0;
#undef D_0070E750
#define D_0070E750 (D_0070E6D0.f_D_0070E750.v)
   it.
   Runs when Grid_AddCollision calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Grid_AddRoomTriangle(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal, s32 kind) {
    GridTri *t;
    Vec3 n;

    if (D_0023BEC4 >= 0x2F) {
        return 0;
    }
    t = &D_0070E750[D_0023BEC4];
    D_0070E6D0[D_0023BEC4] = t;
    D_0023BEC4++;
    D_0070E6D0[D_0023BEC4] = (GridTri *)-1;
    t->kind = kind;
    func_343630(a, b, c, &n);
    if (flvecInnerProduct(&n, normal) > 0.0f) {
        t->p[0] = *a;
        t->p[1] = *b;
        t->p[2] = *c;
    } else {
        t->p[0] = *a;
        t->p[1] = *c;
        t->p[2] = *b;
    }
    t->normal = *normal;
    t->d = -(t->p[0].x * normal->x + t->p[0].y * normal->y + t->p[0].z * normal->z);
    return 1;
}
