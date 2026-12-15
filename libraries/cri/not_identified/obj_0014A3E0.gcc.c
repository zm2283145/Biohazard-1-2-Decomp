// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014A3E0.gcc.c */
/* CRI SFX: the colour adjustment.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A3E0.gcc.c. */
#define func_0014A850 SFX_SetColAdj
#define func_0014A858 SFX_GetColAdj
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets the handle's colour adjustment. */
// src: DMC3 src/lib/sdk/obj_0014A3E0.gcc.c func_0014A850
void func_0014A850(SfxHn *hn, int value) {
    hn->colAdj = value;
}

/* The handle's colour adjustment. */
// src: DMC3 src/lib/sdk/obj_0014A3E0.gcc.c func_0014A858
int func_0014A858(SfxHn *hn) {
    return hn->colAdj;
}
