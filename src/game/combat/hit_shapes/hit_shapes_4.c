// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > hit shapes > hit_shapes_4.c */
/* Hit shapes: pushing a point out of a sphere along a given direction. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"

void func_00340560(f32 *out, const f32 *a, const f32 *b);

/* How far p lies inside a sphere of radius r about c along the direction dir: when it is (or
   is behind it), out is the push along dir (dot + r) and 1. */
s32 Coll_PushOutOfSphereAlong(f32 *p, f32 *c, f32 *dir, f32 *out, f32 r) {
    f32 t[3];
    f32 n[3];
    f32 dot;

    func_00340560(t, c, p);
    flvecCopy(n, dir);
    flvecNormalize(n);
    dot = flvecInnerProduct(n, t);
    if (dot <= 0.0f && !(-dot <= r)) {
        return 0;
    }
    dot += r;
    func_003405D0(out, n, dot);
    return 1;
}
