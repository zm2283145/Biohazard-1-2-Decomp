// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_9.c */
/* CRI Sofdec player (MWSFD): the colour conversion switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c. */
#define func_00145DA8 SFX_SetCcirFx
#define func_00145E38 MWSFD_SetCcirFx
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets SFX's CCIR switch. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
void func_00145E38(int value) {
    func_00145DA8(value);
}
