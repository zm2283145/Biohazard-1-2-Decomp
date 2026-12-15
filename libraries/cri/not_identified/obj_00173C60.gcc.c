// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00173C60.gcc.c */
/* CRI Sofdec player (MWSFD): its work area.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00173C60.gcc.c. */
#define D_0053D7D0 mwsfd_libwork
#define func_00173FF8 MWSFLIB_GetLibWorkPtr
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern MwsfdWork D_0053D7D0;

/* The library's work area: its settings and the 8 players. */
// src: DMC3 src/lib/cri/sofdec/obj_00173C60.gcc.c func_00173FF8
MwsfdWork *func_00173FF8(void) {
    return &D_0053D7D0;
}
