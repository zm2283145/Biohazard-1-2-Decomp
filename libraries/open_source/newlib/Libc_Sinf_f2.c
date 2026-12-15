// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > Libc_Sinf_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_4.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define Math_CosKernel __kernel_cosf
#define Math_RemPio2 __ieee754_rem_pio2f
#define Math_SinKernel __kernel_sinf

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)

extern float Math_SinKernel(float x, float y, int iy);

extern float Math_CosKernel(float x, float y);

extern int Math_RemPio2(float x, float* y);

/* sinf in Outbreak: the sine of x, in radians. */
// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Sinf
float Libc_Sinf(float x) __asm__("sinf");

float Libc_Sinf(float x)  {
    float y[2];
    float z = 0.0f;
    int n, ix;
    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) return Math_SinKernel(x, z, 0);
    n = Math_RemPio2(x, y);
    switch (n & 3) {
    case 0: return Math_SinKernel(y[0], y[1], 1);
    case 1: return Math_CosKernel(y[0], y[1]);
    case 2: return -Math_SinKernel(y[0], y[1], 1);
    default: return -Math_CosKernel(y[0], y[1]);
    }
}

extern double Math_AcosKernel(double);

/* log in Outbreak: the natural logarithm of x. */
// src: SYPHON src/lib/libgcc/libgcc_4.c Math_Acos
double Math_Acos(double x) __asm__("log");

double Math_Acos(double x)  {
    return Math_AcosKernel(x);
}

extern double Math_AsinfImpl(double);

/* sqrt in Outbreak: the square root of x. */
// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Asinf
double Libc_Asinf(double x) __asm__("sqrt");

double Libc_Asinf(double x)  {
    return Math_AsinfImpl(x);
}
