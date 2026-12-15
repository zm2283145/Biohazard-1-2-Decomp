/* FILE 2 ONLY | engine > drawing > ingame_f2.c */
/* SUBMAIN.BIN, File 2: angle and rotation helpers and a render callback, its own copies of File 1 functions in
   src/engine/drawing/ingame.c and src/engine/maths/geom.c. */
#include "common.h"
#include "model.h"
#include "drawcb.h"
#include "vu0.h"

f32 flConvertStoR(u16 a);
f32 func_00191B60(f32 x);   /* sin */
f32 flCos(f32 x);   /* cos */
void func_00342740(void *arg);
/* the matrix first, as ingame.c declares these (vu0.h has it last; the same registers) */
extern f32 D_00249150;      /* a turn of 0x100 in radians */
extern f32 D_00249134;      /* a turn of 0x10000 in radians */

/* sin of a 0x100-a-turn angle (as sin_byte_angle). */
f32 func_00343080(u8 a) {
    return func_00191B60(D_00249150 * (f32)(u32)a);
}

/* sin of a 16-bit angle. */
f32 func_003430C0(u16 a) {
    return func_00191B60(D_00249134 * (u32)a);
}

/* cos of a 16-bit angle (as func_00340100). */
f32 func_00343100(u16 a) {
    return flCos(D_00249134 * (u32)a);
}

/* Rotates m by three 16-bit angles (File 2's copy of func_00340290). */
void func_00343290(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* A rotation matrix from three 16-bit angles (File 2's copy of func_00340310). */
void func_00343310(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}

/* Render callback: runs func_00342740 on the callback's argument. */
void func_003466B0(DrawCb *cb) {
    func_00342740(cb->arg);
}
