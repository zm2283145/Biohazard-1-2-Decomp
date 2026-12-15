// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_1.c */
/* CRI SFX: converting a frame, or a part of one, to ARGB8888 or YUV422. DW4's SFXA_Init and SFXA_Finish have the
   shape of two of these functions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxcnv_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *out);
void sfxcnv_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *out);
void CFT_Ycc420plnToYcc422pix2UserTable(void *src, void *dst, void *tbl);
void empty_original_three_plane_auxiliary_output_hook_candidate(void *src, void *dst);
void CFT_Ycc420plnToY84C44(void *src, void *dst, void *tbl);
void CFT_Ycc420plnToYcc422pix2(void *src, void *dst);

/* Converts a frame to ARGB8888. */
// src: DW4 src/cri/sfxa.c SFXA_Init
void SFX_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *out) {
    sfxcnv_CnvFrmARGB8888(hn, frm, out);
}

/* Closes the depth part of the library: nothing to do. */
// src: DW4 src/cri/sfxa.c SFXA_Finish
void SFXZ_Finish(void) {
}

/* Converts a frame to YUV422. */
void SFX_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *out) {
    sfxcnv_CnvFrmYUV422(hn, frm, out);
}

/* Converts YCC 4:2:0 planes to YUV422, with the caller's table if there is one. Without a table nothing happens: that
   converter is empty in this version. The original has the same choice twice. */
void sfxcnv_CallYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *src, void *dst, void *tbl) {
    if (frm->fmt.chromaPosH == 1) {
        if (tbl != 0) {
            CFT_Ycc420plnToYcc422pix2UserTable(src, dst, tbl);
        } else {
            empty_original_three_plane_auxiliary_output_hook_candidate(src, dst);
        }
    } else {
        if (tbl != 0) {
            CFT_Ycc420plnToYcc422pix2UserTable(src, dst, tbl);
        } else {
            empty_original_three_plane_auxiliary_output_hook_candidate(src, dst);
        }
    }
}

/* Converts YCC 4:2:0 planes to ARGB8888 in the same way. The two converters it calls bear the names of other
   conversions in the symbol lists. */
void sfxcnv_CallYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *src, void *dst, void *tbl) {
    if (frm->fmt.chromaPosH == 1) {
        if (tbl != 0) {
            CFT_Ycc420plnToY84C44(src, dst, tbl);
        } else {
            CFT_Ycc420plnToYcc422pix2(src, dst);
        }
    } else {
        if (tbl != 0) {
            CFT_Ycc420plnToY84C44(src, dst, tbl);
        } else {
            CFT_Ycc420plnToYcc422pix2(src, dst);
        }
    }
}

/* Converts the part of a frame at x, y that is w by h to ARGB8888, with composition mode 0x11 for the time. */
void SFX_CnvFrmClipARGB8888(SfxHn *hn, SfxFrame *frm, void *out, int x, int y, int w, int h) {
    int mode;

    frm->width = w;
    frm->height = h;
    sfx_ClipFrame(frm, x, y);
    mode = SFX_GetCompoMode(hn);
    SFX_SetCompoMode(hn, 0x11);
    sfxcnv_CnvFrmARGB8888(hn, frm, out);
    SFX_SetCompoMode(hn, mode);
}

/* The same to YUV422. */
void SFX_CnvFrmClipYUV422(SfxHn *hn, SfxFrame *frm, void *out, int x, int y, int w, int h) {
    int mode;

    frm->width = w;
    frm->height = h;
    sfx_ClipFrame(frm, x, y);
    mode = SFX_GetCompoMode(hn);
    SFX_SetCompoMode(hn, 0x11);
    sfxcnv_CnvFrmYUV422(hn, frm, out);
    SFX_SetCompoMode(hn, mode);
}
