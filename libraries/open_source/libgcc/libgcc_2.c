// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define Libc_Atanf atanf
#define SoftFloat_PackDouble __pack_d
#include "libgcc/types_7.h"

typedef unsigned long fractype;

typedef unsigned int halffractype;

typedef double DFtype;

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union { fractype ll; halffractype l[2]; } fraction;
} fp_number_type;

extern DFtype SoftFloat_PackDouble(fp_number_type* src);

#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_DoubleCompare /* merge_units */

/* merge_units: end func_0011C750 */

/* merge_units: begin func_0011C7A0 */
// src: SYPHON src/lib/libgcc/libgcc_2.c SoftFloat_IntToDouble
DFtype SoftFloat_IntToDouble(int arg_a) __asm__("litodp");

DFtype SoftFloat_IntToDouble(int arg_a)  {
    fp_number_type in;
    in.class = CLASS_NUMBER;
    in.sign = arg_a < 0;
    if (!arg_a) {
        in.class = CLASS_ZERO;
    } else {
        in.normal_exp = 60;
        if (in.sign) {
            if (arg_a == (-0x7fffffff - 1)) {
                return (DFtype)(-0x7fffffff - 1);
            }
            in.fraction.ll = (-arg_a);
        } else
            in.fraction.ll = arg_a;
        while (in.fraction.ll < ((fractype)1 << 60)) {
            in.fraction.ll <<= 1;
            in.normal_exp -= 1;
        }
    }
    return SoftFloat_PackDouble(&in);
}

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

extern float Math_Sqrtf(float x);

// src: SYPHON src/lib/libgcc/libgcc_2.c Math_AcosKernel
/* fdlibm's float arc cosine; the symbol lists call it Math_Atan2Kernel. */
float Math_AcosKernel(float x) __asm__("Math_Atan2Kernel");

float Math_AcosKernel(float x)  {
	const float
	one =  1.0000000000e+00,
	pi =  3.1415925026e+00,
	pio2_hi =  1.5707962513e+00,
	pio2_lo =  7.5497894159e-08,
	pS0 =  1.6666667163e-01,
	pS1 = -3.2556581497e-01,
	pS2 =  2.0121252537e-01,
	pS3 = -4.0055535734e-02,
	pS4 =  7.9153501429e-04,
	pS5 =  3.4793309169e-05,
	qS1 = -2.4033949375e+00,
	qS2 =  2.0209457874e+00,
	qS3 = -6.8828397989e-01,
	qS4 =  7.7038154006e-02;
	float z,p,q,r,w,s,c,df;
	int hx,ix;
	GET_FLOAT_WORD(hx,x);
	ix = hx&0x7fffffff;
	if(ix==0x3f800000) {
	    if(hx>0) return 0.0;
	    else return pi+(float)2.0*pio2_lo;
	} else if(ix>0x3f800000) {
	    return (x-x)/(x-x);
	}
	if(ix<0x3f000000) {
	    if(ix<=0x23000000) return pio2_hi+pio2_lo;
	    z = x*x;
	    p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
	    q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
	    r = p/q;
	    return pio2_hi - (x - (pio2_lo-x*r));
	} else  if (hx<0) {
	    z = (one+x)*(float)0.5;
	    p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
	    q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
	    s = Math_Sqrtf(z);
	    r = p/q;
	    w = r*s-pio2_lo;
	    return pi - (float)2.0*(s+w);
	} else {
	    int idf;
	    z = (one-x)*(float)0.5;
	    s = Math_Sqrtf(z);
	    df = s;
	    GET_FLOAT_WORD(idf,df);
	    SET_FLOAT_WORD(df,idf&0xfffff000);
	    c  = (z-df*df)/(s+df);
	    p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
	    q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
	    r = p/q;
	    w = r*s+c;
	    return (float)2.0*(df+w);
	}
}

float Libc_Fabsf__as_fabsf(float x) __asm__("fabsf");

extern float Libc_Fabsf__as_fabsf(float x);

extern float Libc_Atanf(float x);

// src: SYPHON src/lib/libgcc/libgcc_2.c Math_Atan2Kernel
float Math_Atan2Kernel(float y, float x) __asm__("__ieee754_atan2f");

float Math_Atan2Kernel(float y, float x)  {
	const float
	tiny  = 1.0e-30,
	pi_o_2  = 1.5707963705e+00,
	pi      = 3.1415925026e+00,
	pi_lo   = 1.5099578832e-07;
	float z;
	int k,m,hx,hy,ix,iy;

	GET_FLOAT_WORD(hx,x);
	ix = hx&0x7fffffff;
	GET_FLOAT_WORD(hy,y);
	iy = hy&0x7fffffff;
	if(hx==0x3f800000) return Libc_Atanf(y);
	m = ((hy>>31)&1)|((hx>>30)&2);

	if(iy < 0x00800000L) {
	    switch(m) {
		case 0:
		case 1: return y;
		case 2: return  pi+tiny;
		case 3: return -pi-tiny;
	    }
	}
	if(ix < 0x00800000L) return (hy<0)?  -pi_o_2-tiny: pi_o_2+tiny;

	k = (iy-ix)>>23;
	if(k > 60) z=pi_o_2+(float)0.5*pi_lo;
	else if(hx<0&&k<-60) z=0.0;
	else z=Libc_Atanf(Libc_Fabsf__as_fabsf(y/x));
	switch (m) {
	    case 0: return       z  ;
	    case 1: {
	    	      unsigned int zh;
		      GET_FLOAT_WORD(zh,z);
		      SET_FLOAT_WORD(z,zh ^ 0x80000000);
		    }
		    return       z  ;
	    case 2: return  pi-(z-pi_lo);
	    default:
	    	    return  (z-pi_lo)-pi;
	}
}
