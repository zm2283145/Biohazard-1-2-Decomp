#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > vu0.h */
#ifndef VU0_H
#define VU0_H

#ifndef TYPES_H /* the Capcom library files bring the same type names from capcom/types_6.h */
#include "common.h"
#endif

/*
 * Capcom's maths library (the fl* functions): matrices, vectors, angles and square roots, most of them hand-written
 * VU0 code in the original (the PC port has C versions). This is the one place they are declared.
 *
 * A matrix is 4 rows of 4 floats; a vector goes through it as x * row 0 + y * row 1 + z * row 2 (+ row 3). Capcom's
 * type for it was MTX, a union of f32[16], f32[4][4] and named members; the game's code keeps matrices as f32[16],
 * f32[4][4] or Mat44, so the functions take a matrix as `void *`. A vector (3 or 4 floats; Capcom's VECTOR) is kept as
 * f32[3] or Vec3, and is taken as `void *` for the same reason.
 *
 * Every function that takes a matrix takes it first, as Capcom's debug data shows (the DWARF of the Capcom Fighting
 * Evolution prototype, which has the same library: flmatRotX33(MTX *lpmat, float x), flmatSetXYZ33(MTX *lpmat, float x,
 * float y, float z), flmatMakeScale(MTX *lpmat, float scale_x, ...)). Parameter names are Capcom's where that data
 * gives them. flmatRotXYZ33, flmatSetZYX33, flmatRotZXY33 and flmatScale33 are not in it and follow the same rule.
 */

/* Square root, sine and cosine, absolute value. */
f32 flSqrt(f32 arg);
void flSinCos(f32 *sin_out, f32 *cos_out, f32 angle);
f32 func_0018EDB0(f32 x); /* sine on VU0 */
f32 func_0018EED0(f32 x); /* cosine on VU0 */
f32 flAbs(f32 x);
f32 flAbsSqrt(f32 x);
f32 flArcCos(f32 x);
f32 flArcSin(f32 x);
f32 flArcTan(f32 x);
f32 flFloor(f32 x);
f32 flFCVFcurveInterpolateLinear(f32 t, f32 y0, f32 x0, f32 y1, f32 x1);
f32 flFCVFcurveInterpolateHermite(f32 t, f32 y0, f32 x0, f32 m0, f32 y1, f32 x1, f32 m1);

/* Making a matrix. */
void flmatInit(void *lpmat);
void flmatInit33(void *lpmat);
void flmatCopy(void *lpdst, const void *lpsrc);
void flmatCopy33(void *lpdst, const void *lpsrc);
void flmatMakeScale(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z);
void flmatMakeScale33(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z);
void flmatMakeTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z);
void flmatMakeLookAt(void *lpmat, const void *posi, const void *target, const void *up);
void flmatMakeProjection(void *lpmat, f32 farclip, f32 nearclip, f32 viewing_angle, f32 aspect);
void flmatMakeViewport(void *lpmat, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flPS2MakeClipProjection(void *lppro);
void flPS2MakeClipViewport(s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flmatrMakeProjection(s32 mdst, f32 farclip, f32 nearclip, f32 viewing_angle, f32 aspect);
void flmatrMakeViewport(s32 mdst, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);

/* Translation, scale and rotation of a matrix. */
void flmatSetTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z);
void flmatAddTrans2(void *lpmat, const void *trans);
void flmatGetTrans(void *trans, const void *lpmat);
void flmatScale33(void *lpmat, f32 scale);
void Mat_ScaleAll(void *lpmat, f32 scale);
void flmatScaleFactor33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotX33(void *lpmat, f32 x);
void flmatRotY33(void *lpmat, f32 y);
void flmatRotZ33(void *lpmat, f32 z);
void flmatSetXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetZYX33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotXZY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotZXY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetXZY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetYXZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotZYX33(void *lpmat, f32 x, f32 y, f32 z);
void Mat_MakeBasisXAxisXY(void *lpmat, const void *a, const void *b);
void Mat_BuildBasisXZ(void *lpmat, const void *a, const void *b);
void Mat_MakeBasisYAxisYZ(void *lpmat, const void *a, const void *b);
void Mat_MakeBasisZAxisZY(void *lpmat, const void *dir, const void *up);

/* Matrix with matrix. */
void flmatTranspose33(void *lpmat);
void flmatMul(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void flmatMul2(void *lpsrc1andres, const void *lpsrc2);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flmatInvert(void *lpdst, const void *lpsrc);
void flmatBlend(void *lpdst, const void *lpsrc1, const void *lpsrc2, f32 weight1, f32 weight2);
void flQuatCnv(const f32 *quat, void *lpmat);

/* Vectors. */
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
void flvecApplyMat33_2(void *lpvec, const void *lpmat);
void flvecApplyMatTrans(void *vertex_out, const void *vertex_in, const void *lpmat);
void flvecrRotTransPers(void *vout, const void *vin);
void flvecRotX(void *lpvec, f32 x);
void flvecRotY(void *lpvec, f32 y);
f32 flvecCalcLength(const void *lpvec);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void flvecNormalize(void *lpvec);
f32 flvecInnerProduct(const void *lpvec1, const void *lpvec2);
void flvecOuterProduct(void *lpdst, const void *lpvec1, const void *lpvec2);
void flvecCopy(void *lpdst, const void *lpsrc);

/* Angles: radians to the game's 16-bit angle (0x10000 a full turn). */
u32 flConvertRtoS(f32 rad);

/* SUBMAIN.BIN: out = v * s */
void Vec3_Scale(f32 *out, const f32 *v, f32 s);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > vu0.h */
#ifndef VU0_H
#define VU0_H

#ifndef TYPES_H /* the Capcom library files bring the same type names from capcom/types_6.h */
#include "common.h"
#endif

/*
 * Capcom's maths library (the fl* functions): matrices, vectors, angles and square roots, most of them hand-written
 * VU0 code in the original (the PC port has C versions). This is the one place they are declared.
 *
 * A matrix is 4 rows of 4 floats; a vector goes through it as x * row 0 + y * row 1 + z * row 2 (+ row 3). Capcom's
 * type for it was MTX, a union of f32[16], f32[4][4] and named members; the game's code keeps matrices as f32[16],
 * f32[4][4] or Mat44, so the functions take a matrix as `void *`. A vector (3 or 4 floats; Capcom's VECTOR) is kept as
 * f32[3] or Vec3, and is taken as `void *` for the same reason.
 *
 * Every function that takes a matrix takes it first, as Capcom's debug data shows (the DWARF of the Capcom Fighting
 * Evolution prototype, which has the same library: flmatRotX33(MTX *lpmat, float x), flmatSetXYZ33(MTX *lpmat, float x,
 * float y, float z), flmatMakeScale(MTX *lpmat, float scale_x, ...)). Parameter names are Capcom's where that data
 * gives them. flmatRotXYZ33, flmatSetZYX33, flmatRotZXY33 and flmatScale33 are not in it and follow the same rule.
 */

/* Square root, sine and cosine, absolute value. */
f32 flSqrt(f32 arg);
void flSinCos(f32 *sin_out, f32 *cos_out, f32 angle);
f32 func_0018EDB0(f32 x); /* sine on VU0 */
f32 func_0018EED0(f32 x); /* cosine on VU0 */
f32 flAbs(f32 x);
f32 flAbsSqrt(f32 x);
f32 flArcCos(f32 x);
f32 flArcSin(f32 x);
f32 flArcTan(f32 x);
f32 flFloor(f32 x);
f32 flFCVFcurveInterpolateLinear(f32 t, f32 y0, f32 x0, f32 y1, f32 x1);
f32 flFCVFcurveInterpolateHermite(f32 t, f32 y0, f32 x0, f32 m0, f32 y1, f32 x1, f32 m1);

/* Making a matrix. */
void flmatInit(void *lpmat);
void flmatInit33(void *lpmat);
void flmatCopy(void *lpdst, const void *lpsrc);
void flmatCopy33(void *lpdst, const void *lpsrc);
void flmatMakeScale(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z);
void flmatMakeScale33(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z);
void flmatMakeTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z);
void flmatMakeLookAt(void *lpmat, const void *posi, const void *target, const void *up);
void flmatMakeProjection(void *lpmat, f32 farclip, f32 nearclip, f32 viewing_angle, f32 aspect);
void flmatMakeViewport(void *lpmat, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flPS2MakeClipProjection(void *lppro);
void flPS2MakeClipViewport(s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flmatrMakeProjection(s32 mdst, f32 farclip, f32 nearclip, f32 viewing_angle, f32 aspect);
void flmatrMakeViewport(s32 mdst, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);

/* Translation, scale and rotation of a matrix. */
void flmatSetTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z);
void flmatAddTrans2(void *lpmat, const void *trans);
void flmatGetTrans(void *trans, const void *lpmat);
void flmatScale33(void *lpmat, f32 scale);
void Mat_ScaleAll(void *lpmat, f32 scale);
void flmatScaleFactor33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotX33(void *lpmat, f32 x);
void flmatRotY33(void *lpmat, f32 y);
void flmatRotZ33(void *lpmat, f32 z);
void flmatSetXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetZYX33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotXZY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotZXY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetXZY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetYXZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotZYX33(void *lpmat, f32 x, f32 y, f32 z);
void Mat_MakeBasisXAxisXY(void *lpmat, const void *a, const void *b);
void Mat_BuildBasisXZ(void *lpmat, const void *a, const void *b);
void Mat_MakeBasisYAxisYZ(void *lpmat, const void *a, const void *b);
void Mat_MakeBasisZAxisZY(void *lpmat, const void *dir, const void *up);

/* Matrix with matrix. */
void flmatTranspose33(void *lpmat);
void flmatMul(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void flmatMul2(void *lpsrc1andres, const void *lpsrc2);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flmatInvert(void *lpdst, const void *lpsrc);
void flmatBlend(void *lpdst, const void *lpsrc1, const void *lpsrc2, f32 weight1, f32 weight2);
void flQuatCnv(const f32 *quat, void *lpmat);

/* Vectors. */
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
void flvecApplyMat33_2(void *lpvec, const void *lpmat);
void flvecApplyMatTrans(void *vertex_out, const void *vertex_in, const void *lpmat);
void flvecrRotTransPers(void *vout, const void *vin);
void flvecRotX(void *lpvec, f32 x);
void flvecRotY(void *lpvec, f32 y);
f32 flvecCalcLength(const void *lpvec);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void flvecNormalize(void *lpvec);
f32 flvecInnerProduct(const void *lpvec1, const void *lpvec2);
void flvecOuterProduct(void *lpdst, const void *lpvec1, const void *lpvec2);
void flvecCopy(void *lpdst, const void *lpsrc);

/* Angles: radians to the game's 16-bit angle (0x10000 a full turn). */
u32 flConvertRtoS(f32 rad);

/* SUBMAIN.BIN: out = v * s */
void Vec3_Scale(f32 *out, const f32 *v, f32 s);

#endif

#else
#ifndef VU0_H
#define VU0_H

#ifndef TYPES_H /* the Capcom library files bring the same type names from capcom/types_6.h */
#include "common.h"
#endif

/*
 * Capcom's maths library (the fl* functions): matrices, vectors, angles and square roots, most of them hand-written
 * VU0 code in the original (the PC port has C versions in its src/asm.c). This is the one place they are declared.
 *
 * A matrix is 4 rows of 4 floats; a vector goes through it as x * row 0 + y * row 1 + z * row 2 (+ row 3). Capcom's
 * type for it was MTX, a union of f32[16], f32[4][4] and named members; the game's code keeps matrices as f32[16],
 * f32[4][4] or Mat44, so the functions take a matrix as `void *`. A vector (3 or 4 floats; Capcom's VECTOR) is kept as
 * f32[3] or Vec3, and is taken as `void *` for the same reason.
 *
 * Every function that takes a matrix takes it first, as Capcom's debug data shows (the DWARF of the Capcom Fighting
 * Evolution prototype, which has the same library: flmatRotX33(MTX *lpmat, float x), flmatSetXYZ33(MTX *lpmat, float x,
 * float y, float z), flmatMakeScale(MTX *lpmat, float scale_x, ...)). Parameter names are Capcom's where that data
 * gives them. flmatRotXYZ33, flmatSetZYX33, flmatRotZXY33 and flmatScale33 are not in it and follow the same rule.
 */

/* Square root, sine and cosine, absolute value. */
f32 flSqrt(f32 arg);
void flSinCos(f32 *sin_out, f32 *cos_out, f32 angle);
f32 func_0018EDB0(f32 x); /* sine on VU0 */
f32 func_0018EED0(f32 x); /* cosine on VU0 */
f32 flAbs(f32 x);
f32 flAbsSqrt(f32 x);
f32 flArcCos(f32 x);
f32 flArcSin(f32 x);
f32 flArcTan(f32 x);
f32 flFloor(f32 x);
f32 flFCVFcurveInterpolateLinear(f32 t, f32 y0, f32 x0, f32 y1, f32 x1);
f32 flFCVFcurveInterpolateHermite(f32 t, f32 y0, f32 x0, f32 m0, f32 y1, f32 x1, f32 m1);

/* Making a matrix. */
void flmatInit(void *lpmat);
void flmatInit33(void *lpmat);
void flmatCopy(void *lpdst, const void *lpsrc);
void flmatCopy33(void *lpdst, const void *lpsrc);
void flmatMakeScale(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z);
void flmatMakeScale33(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z);
void flmatMakeTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z);
void flmatMakeLookAt(void *lpmat, const void *posi, const void *target, const void *up);
void flmatMakeProjection(void *lpmat, f32 farclip, f32 nearclip, f32 viewing_angle, f32 aspect);
void flmatMakeViewport(void *lpmat, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flPS2MakeClipProjection(void *lppro);
void flPS2MakeClipViewport(s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flmatrMakeProjection(s32 mdst, f32 farclip, f32 nearclip, f32 viewing_angle, f32 aspect);
void flmatrMakeViewport(s32 mdst, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);

/* Translation, scale and rotation of a matrix. */
void flmatSetTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z);
void flmatAddTrans2(void *lpmat, const void *trans);
void flmatGetTrans(void *trans, const void *lpmat);
void flmatScale33(void *lpmat, f32 scale);
void Mat_ScaleAll(void *lpmat, f32 scale);
void flmatScaleFactor33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotX33(void *lpmat, f32 x);
void flmatRotY33(void *lpmat, f32 y);
void flmatRotZ33(void *lpmat, f32 z);
void flmatSetXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetZYX33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotXZY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotZXY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetXZY33(void *lpmat, f32 x, f32 y, f32 z);
void flmatSetYXZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatRotZYX33(void *lpmat, f32 x, f32 y, f32 z);
void Mat_MakeBasisXAxisXY(void *lpmat, const void *a, const void *b);
void Mat_BuildBasisXZ(void *lpmat, const void *a, const void *b);
void Mat_MakeBasisYAxisYZ(void *lpmat, const void *a, const void *b);
void Mat_MakeBasisZAxisZY(void *lpmat, const void *dir, const void *up);

/* Matrix with matrix. */
void flmatTranspose33(void *lpmat);
void flmatMul(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void flmatMul2(void *lpsrc1andres, const void *lpsrc2);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flmatInvert(void *lpdst, const void *lpsrc);
void flmatBlend(void *lpdst, const void *lpsrc1, const void *lpsrc2, f32 weight1, f32 weight2);
void flQuatCnv(const f32 *quat, void *lpmat);

/* Vectors. */
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
void flvecApplyMat33_2(void *lpvec, const void *lpmat);
void flvecApplyMatTrans(void *vertex_out, const void *vertex_in, const void *lpmat);
void flvecrRotTransPers(void *vout, const void *vin);
void flvecRotX(void *lpvec, f32 x);
void flvecRotY(void *lpvec, f32 y);
f32 flvecCalcLength(const void *lpvec);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void flvecNormalize(void *lpvec);
f32 flvecInnerProduct(const void *lpvec1, const void *lpvec2);
void flvecOuterProduct(void *lpdst, const void *lpvec1, const void *lpvec2);
void flvecCopy(void *lpdst, const void *lpsrc);

/* Angles: radians to the game's 16-bit angle (0x10000 a full turn). */
u32 flConvertRtoS(f32 rad);

/* SUBMAIN.BIN: out = v * s */
void Vec3_Scale(f32 *out, const f32 *v, f32 s);

#endif

#endif
