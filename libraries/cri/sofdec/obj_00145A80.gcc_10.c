// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > obj_00145A80.gcc_10.c */
/* CRI Sofdec player (MWSFD): the colour conversion switch, and converting half a frame.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c. */
#define func_00145DA8 SFX_GetCcirFx
#define func_00145E38 MWSFD_GetCcirFx
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void MWSFD_CnvFrmClipARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h);
void MWSFD_CnvFrmClipYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h);

/* SFX's CCIR switch. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
int func_00145E38(void) {
    return func_00145DA8();
}

/* Converts the upper half of a movie frame to 32-bit colour. */
void MWSFD_CnvFrmUpHalfARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipARGB8888(ply, frm, out, 0, 0, frm->width, frm->height / 2);
}

/* Converts the lower half of a movie frame to 32-bit colour. */
void MWSFD_CnvFrmLowHalfARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipARGB8888(ply, frm, out, 0, frm->height / 2, frm->width, frm->height / 2);
}

/* Converts the upper half of a movie frame to YUV 4:2:2. */
void MWSFD_CnvFrmUpHalfYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipYUV422(ply, frm, out, 0, 0, frm->width, frm->height / 2);
}

/* Converts the lower half of a movie frame to YUV 4:2:2. */
void MWSFD_CnvFrmLowHalfYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipYUV422(ply, frm, out, 0, frm->height / 2, frm->width, frm->height / 2);
}
