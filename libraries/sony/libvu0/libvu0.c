// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libvu0 > libvu0.c */
/* From Kingdom Hearts' decomp (ethteck/kh1, used with the owner's permission): src/lib/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "cri/common_8.h"
#include "sdk/libvu0.h"
#include "sdk/eeregs_3.h"

u32 S5432[4] = {
    0x362E9C14U, 0xB94FB21FU, 0x3C08873EU, 0xBE2AAAA4U,
};

// src: KH1ETHTECK src/lib/libvu0.c _sceVu0ecossin
void _sceVu0ecossin(f32 t)  {
    __asm__ __volatile__("          \n\
	la          $8,S5432       		\n\
	lqc2        vf05,0x0($8)        \n\
	vmr32.w     vf06,vf06           \n\
	vaddx.x     vf04,vf00,vf06      \n\
	vmul.x      vf06,vf06,vf06      \n\
	vmulx.yzw   vf04,vf04,vf00      \n\
	vmulw.xyzw  vf08,vf05,vf06      \n\
	vsub.xyzw   vf05,vf00,vf00      \n\
	vmulx.xyzw  vf08,vf08,vf06      \n\
	vmulx.xyz   vf08,vf08,vf06      \n\
	vaddw.x     vf04,vf04,vf08      \n\
	vmulx.xy    vf08,vf08,vf06      \n\
	vaddz.x     vf04,vf04,vf08      \n\
	vmulx.x     vf08,vf08,vf06      \n\
	vaddy.x     vf04,vf04,vf08      \n\
	vaddx.x     vf04,vf04,vf08      \n\
	vaddx.xy    vf04,vf05,vf04      \n\
	vmul.x      vf07,vf04,vf04      \n\
	vsubx.w     vf07,vf00,vf07      \n\
	vsqrt       Q,vf07w             \n\
	vwaitq                          \n\
	vaddq.x     vf07,vf00,Q         \n\
	bne	        $7,$0,.L_ecossin_01   \n\
	vaddx.x     vf04,vf05,vf07      \n\
	b	        .L_ecossin_02         \n\
.L_ecossin_01:                        \n\
	vsubx.x     vf04,vf05,vf07      \n\
.L_ecossin_02:                        \n\
	": : :"$7","$8");
}
