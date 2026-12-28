// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_cling_to_wall_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 18: how it hangs on a wall. */

#include "common.h"
#include "enemy_type_18_cling_to_wall_f2.h"

Vec3 D_00720298 = {
    0.0f, -100.0f, 1000.0f,
};

/* Its value as it is: the original adds two of the three sums in the other order.
   File 2 only. */
static inline f32 Identity_F32(f32 x) {
    return x;
}

/* Looks for a wall ahead of it and hangs on it: turned to the wall, leaning as the wall does, moved by what pushes it.
   Returns 1 when there is one.
   Runs when Enemy_Revive calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy18_ClingToWall(WallClinger *w) {
    ActorF2 *o = (ActorF2 *)w;
    Vec3 ahead = D_00720298;
    Vec3 at = *(Vec3 *)o->pos;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 move;
    Vec3 zero;
    Mat44 lean;
    Mat44 *m;

    at.y += ahead.y;
    flvecRotY(&ahead, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    func_003404F0(&ahead, &ahead, o->pos);
    if (Grid_ShortenSegment(&ahead.x, &at.x, &hit.x, &normal.x, -1, 0, &kind) != 0) {
        ClearBytes(&zero, 12);
        w->normal = normal;
        w->hit = hit;
        m = (Mat44 *)o->mtx;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(w->lean, &normal.x, 1);
        o->rot[1] = func_00346C50(&zero.x, &normal.x);
        o->pos[0] = w->hit.x + w->normal.x;
        o->pos[2] = w->hit.z + w->normal.z;
        flmatInit(m);
        func_00340310(o->rot[0], o->rot[1], o->rot[2], m);
        flQuatCnv(w->lean, &lean);
        flmatMul33_2(m, &lean);
        flvecApplyMat33(&move, &w->pushLocal, m);
        o->pos[0] += move.x + Identity_F32(w->pushWorld.x);
        o->pos[1] += move.y + Identity_F32(w->pushWorld.y);
        o->pos[2] += move.z + Identity_F32(w->pushWorld.z);
        w->pushLocal.x = w->pushLocal.y = w->pushLocal.z = 0.0f;
        w->pushWorld.x = w->pushWorld.y = w->pushWorld.z = 0.0f;
        m->m[3][0] = o->pos[0];
        m->m[3][1] = o->pos[1];
        m->m[3][2] = o->pos[2];
        return 1;
    }
    return 0;
}
