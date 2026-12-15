// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > Libc_Sinf.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_4.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define Math_CosKernel __kernel_cosf
#define Math_RemPio2 __ieee754_rem_pio2f
#define Math_SinKernel __kernel_sinf
#include "libgcc/types_7.h"

extern float Math_SinKernel(float x, float y, int iy);

extern float Math_CosKernel(float x, float y);

extern int Math_RemPio2(float x, float* y);

// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Sinf
float Libc_Sinf(float x) __asm__("sinf");

float Libc_Sinf(float x)  {
    float y[2];
    float z = 0.0f;
    int n, ix;
    do { union { float value; int word; } gf_u; gf_u.value = x; ix = gf_u.word; } while (0); ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) return Math_SinKernel(x, z, 0);
    n = Math_RemPio2(x, y);
    switch (n & 3) {
    case 0: return Math_SinKernel(y[0], y[1], 1);
    case 1: return Math_CosKernel(y[0], y[1]);
    case 2: return -Math_SinKernel(y[0], y[1], 1);
    default: return -Math_CosKernel(y[0], y[1]);
    }
}

extern int Math_AcosKernel(float);

// src: SYPHON src/lib/libgcc/libgcc_4.c Math_Acos
int Math_Acos(float f12) __asm__("log");

int Math_Acos(float f12)  {
    return Math_AcosKernel(f12);
}

extern int Math_AsinfImpl(float);

// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Asinf
int Libc_Asinf(float f12) __asm__("sqrt");

int Libc_Asinf(float f12)  {
    return Math_AsinfImpl(f12);
}

extern int Math_Atan2Kernel(float, float);

// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Atan2f
int Libc_Atan2f(float f12, float f13) __asm__("acosf");

int Libc_Atan2f(float f12, float f13)  {
    return Math_Atan2Kernel(f12, f13);
}
