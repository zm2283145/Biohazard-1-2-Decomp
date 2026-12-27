/* BOTH GAMES | engine > maths > engine_util.c */
/* Capcom's pl helpers for pictures and vectors: where a BMP file's pixels start, a rotation matrix that faces a
   direction, and plain-C copies of the vector length, normalise and cross product (the VU0 versions are in
   engine_math.c). The names are Capcom's, from Monster Hunter's symbols (its file plvec_nm.c); the one marked as a
   guess in the symbol list is ours. The code was first written for Monster Hunter 2's decomp (mh2-decomp, CC0):
   src/sub_main/engine_util.c. */
#include "capcom/common_9.h"
#include "capcom/motion_2.h"
#include "capcom/image.h"
#include "capcom/heap.h"
#include "capcom/engine_util.h"
#include "capcom/libgcc.h"
#include "capcom/libm.h"

extern char gNotBmpImageMessage[];   /* "This is not BMP image. @plCreateContextFromBMPImage" */

f32 sqrtf(f32 x);   /* not in libm.h */

char gNotBmpImageMessage[64] = "This is not BMP image. @plCreateContextFromBMPImage";

/* The pixels of the BMP file bmp (its header's offBits on from its start), or NULL with a debug message when bmp
   does not start with BMP_SIGNATURE.
   Both games. */
// src: MH2 0x002F8F00
// src: MH1 0x00192DD0
u8 *plBMPGetPixelAddressFromImage(u8 *bmp) {
    BmpFileHeader *header = (BmpFileHeader *)bmp;

    if (header->type != BMP_SIGNATURE) {
        plReport(gNotBmpImageMessage);
        return NULL;
    }
    return bmp + (header->offBits[0] | (header->offBits[1] << 16));
}

/* m = a rotation matrix whose row 0 is dir, row 1 the up direction made square to it, and row 2 the side direction
   (dir x up), all of unit length; the w column is set to (0, 0, 0, 1) and the translation (m[12..14]) is left as
   it was.
   Both games. */
void plmatMakeLookDir(f32 *m, const f32 *dir, const f32 *up) {
    f32 front[4];
    f32 newUp[4];
    f32 side[4];
    f32 dirCopy[4];
    f32 upCopy[4];

    dirCopy[0] = dir[0];
    dirCopy[1] = dir[1];
    dirCopy[2] = dir[2];
    upCopy[0] = up[0];
    upCopy[1] = up[1];
    upCopy[2] = up[2];
    plvecNormalize(dirCopy);
    plvecNormalize(upCopy);
    front[0] = dirCopy[0];
    front[1] = dirCopy[1];
    front[2] = dirCopy[2];
    plvecOuterProduct(side, front, upCopy);
    plvecNormalize(side);
    plvecOuterProduct(newUp, side, front);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
    m[0] = front[0];
    m[1] = front[1];
    m[2] = front[2];
    m[4] = newUp[0];
    m[5] = newUp[1];
    m[6] = newUp[2];
    m[8] = side[0];
    m[9] = side[1];
    m[10] = side[2];
}

/* The length of a 3-vector, in plain C.
   Both games. */
// src: MH2 0x002F9280
// src: MH1 0x00193150
f32 plvecCalcLength(f32 *vec) {
    return sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
}

/* Scales the 3-vector vec to unit length; a zero vector stays zero.
   Both games. */
// src: MH2 0x002F92B0
// src: MH1 0x00193180
void plvecNormalize(f32 *vec) {
    f32 length = plvecCalcLength(vec);

    if (length == 0.0f) {
        vec[2] = 0.0f;
        vec[1] = 0.0f;
        vec[0] = 0.0f;
        return;
    }
    vec[0] /= length;
    vec[1] = vec[1] / length;
    vec[2] = vec[2] / length;
}

/* dst = the cross product lhs x rhs.
   Both games. */
// src: MH2 0x002F9350
// src: MH1 0x00193220
void plvecOuterProduct(f32 *dst, f32 *lhs, f32 *rhs) {
    dst[0] = lhs[1] * rhs[2] - rhs[1] * lhs[2];
    dst[1] = lhs[2] * rhs[0] - rhs[2] * lhs[0];
    dst[2] = lhs[0] * rhs[1] - rhs[0] * lhs[1];
}
