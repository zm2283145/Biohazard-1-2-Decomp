// cc: ee-gcc2.96 -O2 -G0 -fno-schedule-insns
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_convert.c */
/* The SFX converters that turn one decoded frame into pixels: each describes the source planes and the output
   picture in two small structures on the stack and hands them to a CFT colour converter. Written from
   Outbreak's code, with the structure names of the Digimon World 4 SFX files.
   The unfinished drafts score best with -fno-strict-aliasing instead of -fno-schedule-insns. */

#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sfx.h"

int sfxcnv_IsCnvUpHalf();
void sfxcnv_CallYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, int table);
void sfxcnv_CallYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, int table);
void sfxcnv_CallYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, int table);
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable);
void CFT_Argb420ToArgb8(int y, void *dst, int pitch, int height);
void CFT_Ycc420plnToA256V(CftYccPln *src, CftOutPic *out, int table);
void empty_original_second_partition_conversion_hook_candidate(CftYccPln *src, CftOutPic *out);
void empty_original_split_plane_auxiliary_output_hook_candidate(CftYccPln *src, void *dst, void *cbuf, int stride,
                                                              int height);
void CFT_Ycc420mbToArgb8888(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888UserTable(SfxPlane *src, CftOutPic *out, int table);
void CFT_Ycc420mbToArgb8888mb(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888mbUserTable(SfxPlane *src, CftOutPic *out, int table);
void cft_CopyMbAlphaToArgb8888(SfxPlane *src, CftOutPic *out, int table);
void cft_CopyMbAlphaToArgb8888mb(SfxPlane *src, CftOutPic *out, int table);

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420plnToArgb8888: 2 words: the load of the chroma pitch sits one instruction early */
/* Converts a planar YCC frame to ARGB8888. */
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = (char *)luma->addr;
    src.u = (char *)cb->addr;
    src.v = (char *)cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    {
        int table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToArgb8888(hn, frm, &src, &out, table);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvAlpFul2Ycc420plnToArgb8888: 33 words: the original fills the structures through an inlined step we have not rebuilt */
/* Converts the two alpha planes of a mode 241 frame with CFT's ARGB420 converter. */
void sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = (char *)luma->addr;
    src.u = (char *)cb->addr;
    src.v = (char *)cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    out.height = frm->height;
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    CFT_Argb420ToArgb8(luma->addr, dst, luma->pitch, luma->height);
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvAlphFulYcc420plnToArgb8888: 39 words, 4 short: the offset arithmetic differs */
/* Converts a frame whose lower half holds alpha: the colour from the upper half, then the alpha over it. */
void sfxcnv_CnvAlphFulYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma;
    SfxPlane *cb;
    SfxPlane *cr;
    int half;

    sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 0);
    luma = &frm->plane[0];
    cb = &frm->plane[1];
    cr = &frm->plane[2];
    half = luma->pitch * luma->height / 2;
    src.y = (char *)luma->addr + half;
    src.u = (char *)cb->addr + half / 2;
    src.v = (char *)cr->addr + half / 2;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.addr = dst;
    out.width = frm->width;
    out.height = frm->height / 2;
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    if (SFX_GetCcirFx() == 1) {
        CFT_Ycc420plnToA256V(&src, &out, hn->tbl[0]);
    } else {
        empty_original_second_partition_conversion_hook_candidate(&src, &out);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420mbToArgb8888: 2 words: the frame height and the plane address load in the other order */
/* Converts a macroblock YCC frame to linear ARGB8888. */
void sfxcnv_CnvYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    out.addr = dst;
    src.pitch = frm->width;
    src.height = frm->height;
    out.width = frm->width;
    src.addr = luma->addr;
    if (sfxcnv_IsCnvUpHalf() == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    if (useTable == 1) {
        CFT_Ycc420mbToArgb8888UserTable(&src, &out, hn->tbl[0]);
    } else {
        CFT_Ycc420mbToArgb8888(&src, &out);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvAlphFulYcc420mbToArgb8888: 32 words, 5 short: the second half reloads differently */
/* The macroblock frame with alpha in its lower half, to linear ARGB8888. */
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    out.width = frm->width;
    src.addr = luma->addr;
    out.height = frm->height / 2;
    src.pitch = frm->width;
    src.height = frm->height;
    out.addr = dst;
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    CFT_Ycc420mbToArgb8888(&src, &out);
    out.width = frm->width;
    src.addr = luma->addr;
    out.addr = dst;
    out.height = frm->height;
    src.pitch = frm->width;
    src.height = frm->height;
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    cft_CopyMbAlphaToArgb8888(&src, &out, hn->tbl[0]);
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420mbToArgb8888mb: 2 words: the frame height and the plane address load in the other order */
/* The same conversion with a macroblock output. */
void sfxcnv_CnvYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    out.addr = dst;
    src.pitch = frm->width;
    src.height = frm->height;
    out.width = frm->width;
    src.addr = luma->addr;
    if (sfxcnv_IsCnvUpHalf() == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    if (useTable == 1) {
        CFT_Ycc420mbToArgb8888mbUserTable(&src, &out, hn->tbl[0]);
    } else {
        CFT_Ycc420mbToArgb8888mb(&src, &out);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvAlphFulYcc420mbToArgb8888mb: 4 words: store order in the two blocks */
/* The macroblock frame with alpha in its lower half, to macroblock ARGB8888. */
void sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    src.pitch = frm->width;
    src.height = frm->height;
    src.addr = luma->addr;
    out.height = frm->height / 2;
    out.addr = dst;
    out.width = frm->width;
    CFT_Ycc420mbToArgb8888mb(&src, &out);
    src.pitch = frm->width;
    src.height = frm->height;
    out.addr = dst;
    src.addr = luma->addr;
    out.width = frm->width;
    out.height = frm->height;
    cft_CopyMbAlphaToArgb8888mb(&src, &out, hn->tbl[0]);
}
#endif

/* Converts a field-divided frame to YUV422: half the output rows, then the YCC pointers move on by that many. */
void SFX_CnvFrmYUV420FromDivField(SfxHn *hn, SfxFrame *frm, void *dst) {
    int width;
    int rows;
    int fieldRows;
    int height = frm->height;

    SFX_GetOutBufSize(hn, &width, &rows);
    fieldRows = height / 2;
    frm->height = frm->height / 2;
    SFX_SetMaxRowToYccPln(frm, fieldRows);
    sfxcnv_CnvFrmYUV422(hn, frm, dst);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, fieldRows);
}

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420plnToYuv422: 26 words: register use differs */
/* Converts a planar YCC frame to YUV422. */
void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = (char *)luma->addr;
    src.u = (char *)cb->addr;
    src.v = (char *)cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch;
    out.planeHeight = hn->height != 0 ? hn->height : luma->height;
    {
        int table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToYuv422(hn, frm, &src, &out, table);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvOpeqYcc420plnToY84C44: 30 words, 2 short: register use differs */
/* Converts planar YCC to Y84C44: a luma buffer and a chroma buffer. */
void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    CftYccPln src;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];
    int stride;
    int height;

    stride = luma->pitch;
    height = hn->height;
    src.y = (char *)luma->addr;
    src.u = (char *)cb->addr;
    src.v = (char *)cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    if (hn->width != 0) {
        stride = hn->width;
    }
    if (height == 0) {
        height = luma->height;
    }
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        height /= 2;
    }
    empty_original_split_plane_auxiliary_output_hook_candidate(&src, ybuf, cbuf, stride, height);
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420plnToRgb888: 10 words: two saved registers are swapped */
/* Converts a planar YCC frame to RGB888. */
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    src.y = (char *)luma->addr;
    src.u = (char *)cb->addr;
    src.v = (char *)cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    out.addr = dst;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch * 3;
    {
        int table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToRgb888(hn, frm, &src, &out, table);
    }
}
#endif
