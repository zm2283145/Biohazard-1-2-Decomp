/* FILE 2 ONLY | game > effects > pool > pool_place_part_f2.c */
#include "common.h"
/* The pool of effects: placing a part of an effect. */

#include "effect.h"
#include "vu0.h"

extern f32 gViewMatrix[];

/* The members of an effect's part used to place it: position, angles and scale. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];             /* 0x24 */
    s16 rot[3];             /* 0x30 */
    u8 pad36[2];
    f32 scale[3];           /* 0x38 */
} ChildPlace;

void add_matrix_translation_xyz(f32 *m, f32 x, f32 y, f32 z);
void flmatScaleVector33(f32 *m, f32 *s);
void Mtx_RotAngles();
void Mtx_RotAnglesZYX(s32 x, s32 y, s32 z, f32 *m);

/* Builds the matrix of an effect's part from its scale, angles and position, turned by the matrix the effect follows
   (or, with flag 0x800, to face the camera) and moved to where that matrix is.
   File 2 only. */
void Effect_BuildPartMatrix(Obj250L *e, ChildPlace *part, s32 flags,
                                                                      f32 *out) {
    f32 m[16];
    f32 t[3];

    t[2] = 0.0f;
    t[1] = 0.0f;
    t[0] = 0.0f;
    if (flags & 0x800) {
        flmatInvert(m, gViewMatrix);
        if (e->mtx != NULL) {
            flmatGetTrans(t, (f32 *)e->mtx);
        }
    } else if (e->mtx == NULL) {
        flmatInit(m);
    } else {
        flmatCopy(m, (f32 *)e->mtx);
        flmatGetTrans(t, m);
    }
    flmatInit(out);
    flmatScaleVector33(out, part->scale);
    if (e->kind == 0x12) {
        Mtx_RotAnglesZYX(part->rot[0], part->rot[1], part->rot[2], out);
    } else {
        Mtx_RotAngles(part->rot[0], part->rot[1], part->rot[2], out);
    }
    flmatMul33_2(out, m);
    add_matrix_translation_xyz(out, part->pos[0], part->pos[1], part->pos[2]);
    add_matrix_translation_xyz(out, t[0], t[1], t[2]);
}
