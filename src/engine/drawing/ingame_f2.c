/* FILE 2 ONLY | engine > drawing > ingame_f2.c */
/* SUBMAIN.BIN, File 2: angle and rotation helpers and a render callback, its own copies of File 1 functions in
   src/engine/drawing/ingame.c and src/engine/maths/geom.c. */
#include "common.h"
#include "model.h"
#include "drawcb.h"
#include "vu0.h"

f32 flConvertStoR(u32 angle);
f32 flSin(f32 x);   /* sin */
f32 flCos(f32 x);   /* cos */
void func_00342740(void *arg);
/* the matrix first, as ingame.c declares these (vu0.h has it last; the same registers) */
extern f32 D_00249150;      /* pi / 4: one unit is an eighth of a turn */
extern f32 D_00249134;      /* a turn of 0x10000 in radians */

/* sin of an angle in eighths of a turn (as Angle_SinEighthTurns).
   File 2 only. */
f32 Angle_SinEighthTurns(u8 a) {
    return flSin(D_00249150 * (f32)(u32)a);
}

/* sin of a 16-bit angle.
   File 2 only. */
f32 func_003430C0(u16 a) {
    return flSin(D_00249134 * (u32)a);
}

/* cos of a 16-bit angle (as func_00340100).
   File 2 only. */
f32 func_00343100(u16 a) {
    return flCos(D_00249134 * (u32)a);
}

/* Rotates m by three 16-bit angles (File 2's copy of Mtx_RotAnglesZYX).
   File 2 only. */
void Mtx_RotAnglesZYX(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* A rotation matrix from three 16-bit angles (File 2's copy of func_00340310).
   File 2 only. */
void func_00343310(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}

/* Render callback: runs func_00342740 on the callback's argument.
   File 2 only. */
void func_003466B0(DrawCb *cb) {
    func_00342740(cb->arg);
}
