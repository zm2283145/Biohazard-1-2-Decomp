// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013ED80.gcc_1.c */
/* CRI SFX: reading back the Z scale.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c. */
#define get_PS2RNA_configured_sampling_frequency_candidate SFX_GetOutZscale
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* The factor applied to the Z values of the handle's output. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_configured_sampling_frequency_candidate
int get_PS2RNA_configured_sampling_frequency_candidate(SfxHn *hn) {
    return hn->zscale;
}
