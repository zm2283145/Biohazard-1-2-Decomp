// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_11FBF8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_11FBF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libgcc/types_7.h"

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

// src: SYPHON src/lib/libgcc/libgcc_11FBF8.c Math_CosKernel
float Math_CosKernel(float x, float y) __asm__("__kernel_cosf");

float Math_CosKernel(float x, float y)  {
	const float
	one =  1.0000000000e+00,
	C1  =  4.1666667908e-02,
	C2  = -1.3888889225e-03,
	C3  =  2.4801587642e-05,
	C4  = -2.7557314297e-07,
	C5  =  2.0875723372e-09,
	C6  = -1.1359647598e-11;
	float a,hz,z,r,qx;
	int ix;
	GET_FLOAT_WORD(ix,x);
	ix &= 0x7fffffff;
	if(ix<0x32000000) {
	    if(((int)x)==0) return one;
	}
	z  = x*x;
	r  = z*(C1+z*(C2+z*(C3+z*(C4+z*(C5+z*C6)))));
	if(ix < 0x3e99999a)
	    return one - ((float)0.5*z - (z*r - x*y));
	else {
	    if(ix > 0x3f480000) {
		qx = (float)0.28125;
	    } else {
	        SET_FLOAT_WORD(qx,ix-0x01000000);
	    }
	    hz = (float)0.5*z-qx;
	    a  = one-qx;
	    return a - (hz - (z*r-x*y));
	}
}

/* merge_units: end func_0011FF80 */

/* merge_units: begin func_001207E8 */
// src: SYPHON src/lib/libgcc/libgcc_11FBF8.c Math_SinKernel
float Math_SinKernel(float x, float y, int iy) __asm__("__kernel_sinf");

float Math_SinKernel(float x, float y, int iy)  {
	const float
half =  5.0000000000e-01,
S1  = -1.6666667163e-01,
S2  =  8.3333337680e-03,
S3  = -1.9841270114e-04,
S4  =  2.7557314297e-06,
S5  = -2.5050759689e-08,
S6  =  1.5896910177e-10;
	float z,r,v;
	int ix;
	GET_FLOAT_WORD(ix,x);
	ix &= 0x7fffffff;
	if(ix<0x32000000)
	   {if((int)x==0) return x;}
	z	=  x*x;
	v	=  z*x;
	r	=  S2+z*(S3+z*(S4+z*(S5+z*S6)));
	if(iy==0) return x+v*(S1+z*r);
	else      return x-((z*(half*y-v*r)-y)-v*S1);
}
