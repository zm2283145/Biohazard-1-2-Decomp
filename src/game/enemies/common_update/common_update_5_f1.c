/* FILE 1 ONLY | game > enemies > common update > common_update_5_f1.c */
/* GAME.BIN: small position, effect and content-table functions. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
extern f32 D_00239D30;

/* Gives the world position of an offset from the actor, turned by the actor's heading.
   File 1 only. */
void transform_local_offset_by_actor_yaw(DrawObjFull *o, f32 *out, f32 *local) {
    f32 v[3];

    *(Vec3 *)v = *(Vec3 *)local;
    flvecRotY(v, D_00239D30 * (f32)(s32)(u16)o->unk92 / 65536.0f);
    out[0] = o->pos[0] + v[0];
    out[1] = o->pos[1] + v[1];
    out[2] = o->pos[2] + v[2];
}
