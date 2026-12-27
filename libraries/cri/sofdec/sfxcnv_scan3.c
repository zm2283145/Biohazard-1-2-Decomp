// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_scan3.c */
/* CRI SFX: the conversion entries. Each picks the conversion for the stream's composition mode (0x11 opaque; 0x21,
   0x31, 0x41 and 0xF1 with alpha; 0x101 and 0x1001) or frame format and calls it. Written from Outbreak's code, with
   the structure names of the Digimon World 4 SFX files. In its own object so File 2 can use these while it holds back
   sfxcnv_MakeTable (its code differs there). */
#ifdef VERSION_F2   /* File 2's names for these messages */
#define D_00222BD0 f2_D_002297D0
#define D_00222C08 D_00229808
#define D_00222FA8 D_00229BA8
#define D_00222B88 D_00229788
#endif
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo);

extern char D_00222BD0[];
void cft_MergeArgb8888mbAlpha(CftArgb8888mb *src, CftArgb8888mb *dst);
void sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst);

extern char D_00222AB8[];
extern char D_00222C08[];
extern char D_00222FA8[];
extern char D_00222B88[];
void sfxcnv_CnvFrmYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvFrmYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvFrmYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvFrmYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf);
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst);
void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height);
void SFX_ShiftYccPtrByLine(SfxFrame *frm, int lines);
void CFT_Ycc420plnToA256V(CftYccPln *src, CftOutPic *out, void *table);
void empty_original_second_partition_conversion_hook_candidate(CftYccPln *src, CftOutPic *out);
int sfxcnv_IsCnvUpHalf();
void sfxcnv_CallYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, void *table);
void sfxcnv_CallYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, void *table);
void sfxcnv_CallYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, void *table);
void CFT_Argb420ToArgb8(char *y, void *dst, int pitch, int height);
void CFT_Ycc420mbToArgb8888(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888UserTable(SfxPlane *src, CftOutPic *out, void *table);
void cft_CopyMbAlphaToArgb8888(SfxPlane *src, CftOutPic *out, void *table);
void cft_CopyMbAlphaToArgb8888mb(SfxPlane *src, CftOutPic *out, void *table);
void CFT_Ycc420mbToArgb8888mb(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888mbUserTable(SfxPlane *src, CftOutPic *out, void *table);
void empty_original_split_plane_auxiliary_output_hook_candidate(CftYccPln *src, void *dst, void *cbuf, int stride,
                                                              int height);

char D_00222AF0[48] = "E201182: CnvToArgb8888 : compo is not support.";

char D_00222B50[56] = "E212172: SFX_CnvFrmMbARGB8888 : frmfmt is not support.";

#ifndef VERSION_F2
char D_00222B88[72] = "E212173: sfxcnv_CnvFrmYcc420mbToArgb8888mb() : compo is not support.";

char D_00222BD0[56] = "E212182: CnvToArgb8888mb : compo is not support.";

char D_00222C08[56] = "E201183: SFX_CnvFrmYUV422 : frmfmt is not support.";
#endif

char D_00222C40[48] = "E201182: CnvToYuv422 : compo is not support.";

char D_00222C70[56] = "E201193: SFX_CnvFrmY84C44 : frmfmt is not support.";

char D_00222CA8[48] = "E201192: CnvToY84C44 : compo is not support.";

#ifndef VERSION_F2
char D_00222FA8[56] = "E301281: SFX_CnvFrmRgb888 : frmfmt is not support.";
#endif

char D_00222FE0[48] = "E301282: CnvToRgb888 : compo is not support.";

#ifdef VERSION_F2
char D_00229788[72] = "E212173: sfxcnv_CnvFrmYcc420mbToArgb8888mb() : compo is not support.";

char f2_D_002297D0[56] = "E212182: CnvToArgb8888mb : compo is not support.";

char D_00229808[56] = "E201183: SFX_CnvFrmYUV422 : frmfmt is not support.";

char D_00229BA8[56] = "E301281: SFX_CnvFrmRgb888 : frmfmt is not support.";
#endif

char D_00222AB0[64] =
    "COMPO\0\0\0"
    "E201181: SFX_CnvFrmArgb8888 : frmfmt is not support.";

/* Converts a frame of ARGB8888 macroblocks to ARGB8888: nothing to do for mode 0x11, the alpha merge for 0x21. */
void sfxcnv_CnvFrmArgb8888mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        break;
    case 0x21:
        sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(hn, frm, dst);
        break;
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x101:
    case 0x1001:
    default:
        SFXLIB_Error(hn, frm, D_00222AF0 /* "E201182: CnvToArgb8888 : compo is not support." */);
        break;
    }
}

/* Merges the alpha into the frame's ARGB8888 macroblocks. */
/* match: the order of the stores. */
void sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftArgb8888mb src;
    CftArgb8888mb out;

    src.pitch = frm->width;
    out.pitch = frm->width;
    out.addr = (int)dst;
    src.addr = frm->plane[0].addr;
    src.height = frm->height;
    out.height = frm->height;
    cft_MergeArgb8888mbAlpha(&src, &out);
}

/* The same for output in macroblocks. */
void sfxcnv_CnvFrmArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        break;
    case 0x21:
        sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(hn, frm, dst);
        break;
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x101:
    case 0x1001:
    default:
        SFXLIB_Error(hn, frm, D_00222BD0 /* "E212182: CnvToArgb8888mb : compo is not support." */);
        break;
    }
}

/* Converts a frame to ARGB8888 by its format: macroblock ARGB, planar YCC or macroblock YCC. */
void sfxcnv_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToArgb8888(hn, frm, dst);
        return;
    case 1:
        sfxcnv_CnvFrmYcc420mbToArgb8888(hn, frm, dst);
        return;
    case 2:
        sfxcnv_CnvFrmArgb8888mbToArgb8888(hn, frm, dst);
        return;
    default:
        SFXLIB_Error(hn, frm, D_00222AB8 /* "E201181: SFX_CnvFrmArgb8888 : frmfmt is not support." */);
        return;
    }
}

/* Converts a frame to YUV422: only the planar YCC format has a conversion. */
void sfxcnv_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToYuv422(hn, frm, dst);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222C08 /* "E201183: SFX_CnvFrmYUV422 : frmfmt is not support." */);
        return;
    }
}

/* Converts a frame to RGB888: only the planar YCC format has a conversion. */
void sfxcnv_CnvFrmRGB888(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToRgb888(hn, frm, dst);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222FA8 /* "E301281: SFX_CnvFrmRgb888 : frmfmt is not support." */);
        return;
    }
}

/* Converts planar YCC to Y84C44: only modes 0x11 and 0x101 have a conversion. */
void sfxcnv_CnvFrmYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    switch (hn->compo) {
    case 0x11:
    case 0x101:
        sfxcnv_CnvOpeqYcc420plnToY84C44(hn, frm, ybuf, cbuf);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
    default:
        SFXLIB_Error(hn, frm, D_00222CA8 /* "E201192: CnvToY84C44 : compo is not support." */);
        break;
    }
}

/* Converts planar YCC to RGB888 by the composition mode, making the colour table first where the mode needs one. */
void sfxcnv_CnvFrmYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420plnToRgb888(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420plnToRgb888(hn, frm, dst, 1);
        }
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420plnToRgb888(hn, frm, dst, 1);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x101:
    default:
        SFXLIB_Error(hn, frm, D_00222FE0 /* "E301282: CnvToRgb888 : compo is not support." */);
        break;
    }
}

/* Converts a planar YCC frame to RGB888. */
/* match: the output buffer stored first, and typed char * in CftOutPic (cft.h), as the planes are. */
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    if (hn->width != 0) {
        out.stride = hn->width;
    } else {
        out.stride = luma->pitch * 3;
    }
    {
        void *table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToRgb888(hn, frm, &src, &out, table);
    }
}

/* The same for YUV422. */
void sfxcnv_CnvFrmYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x16);
            sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 1);
        }
        break;
    case 0x101:
        sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 0);
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 1);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    default:
        SFXLIB_Error(hn, frm, D_00222C40 /* "E201182: CnvToYuv422 : compo is not support." */);
        break;
    }
}

/* Converts a planar YCC frame to YUV422. */
/* match: the output buffer stored first, and typed char * in CftOutPic (cft.h), as the planes are. */
void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    if (hn->width != 0) {
        out.stride = hn->width;
    } else {
        out.stride = luma->pitch;
    }
    if (hn->height != 0) {
        out.planeHeight = hn->height;
    } else {
        out.planeHeight = luma->height;
    }
    {
        void *table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToYuv422(hn, frm, &src, &out, table);
    }
}

/* The same for ARGB8888, also with alpha. */
void sfxcnv_CnvFrmYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        }
        break;
    case 0x101:
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 0);
        break;
    case 0xF1:
        sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(hn, frm, dst);
        break;
    case 0x21:
        sfxcnv_MakeTable(hn, frm, 1);
        sfxcnv_CnvAlphFulYcc420plnToArgb8888(hn, frm, dst);
        break;
    case 0x31:
        sfxcnv_MakeTable(hn, frm, 2);
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        break;
    case 0x41:
        sfxcnv_MakeTable(hn, frm, 3);
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        break;
    default:
        SFXLIB_Error(hn, frm, D_00222AF0 /* "E201182: CnvToArgb8888 : compo is not support." */);
        break;
    }
}

/* Converts a planar YCC frame to ARGB8888. */
/* match: the output buffer stored first, and typed char * in CftOutPic (cft.h), as the planes are. */
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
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
        void *table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToArgb8888(hn, frm, &src, &out, table);
    }
}

/* Converts the two alpha planes of a mode 241 frame with CFT's ARGB420 converter. */
void sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.addr = dst;
    out.width = frm->width;
    out.height = frm->height;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Argb420ToArgb8(luma->addr, dst, luma->pitch, luma->height);
}

/* The same for YCC macroblocks to ARGB8888. */
void sfxcnv_CnvFrmYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        }
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        break;
    case 0x31:
        sfxcnv_MakeTable(hn, frm, 2);
        sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        break;
    case 0x41:
        sfxcnv_MakeTable(hn, frm, 3);
        sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        break;
    case 0x21:
        sfxcnv_MakeTable(hn, frm, 1);
        sfxcnv_CnvAlphFulYcc420mbToArgb8888(hn, frm, dst);
        break;
    case 0xF1:
    case 0x101:
    default:
        SFXLIB_Error(hn, frm, D_00222AF0 /* "E201182: CnvToArgb8888 : compo is not support." */);
        break;
    }
}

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

/* The macroblock frame with alpha in its lower half, to linear ARGB8888. */
/* match: both halves set the planes in one order; CftOutPic.addr is a char pointer (cft.h). */
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    src.addr = luma->addr;
    src.pitch = frm->width;
    out.width = frm->width;
    src.height = frm->height;
    out.addr = dst;
    out.height = frm->height / 2;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Ycc420mbToArgb8888(&src, &out);
    src.addr = luma->addr;
    src.pitch = frm->width;
    out.width = frm->width;
    src.height = frm->height;
    out.addr = dst;
    out.height = frm->height;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    cft_CopyMbAlphaToArgb8888(&src, &out, hn->tbl[0]);
}

/* The same for YCC macroblocks to ARGB8888 macroblocks. */
void sfxcnv_CnvFrmYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        }
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        break;
    case 0x31:
        sfxcnv_MakeTable(hn, frm, 2);
        sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        break;
    case 0x41:
        sfxcnv_MakeTable(hn, frm, 3);
        sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        break;
    case 0x21:
        sfxcnv_MakeTable(hn, frm, 1);
        sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(hn, frm, dst);
        break;
    case 0xF1:
    case 0x101:
    default:
        /* "E212173: sfxcnv_CnvFrmYcc420mbToArgb8888mb() : compo is not support." */
        SFXLIB_Error(hn, frm, D_00222B88);
        break;
    }
}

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

/* The macroblock frame with alpha in its lower half, to macroblock ARGB8888. */
/* match: the table read as a pointer (SfxHn.tbl, sfx_ob.h) and the output buffer as a char pointer. */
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

/* Converts a frame whose two fields are stored apart: each field is converted on its own into every second line. */
void SFX_CnvFrmARGB8888FromDivField(SfxHn *hn, SfxFrame *frm, char *buf) {
    int size[2];
    int height = frm->height;
    int half;

    SFX_GetOutBufSize(hn, &size[0], &size[1]);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    half = height / 2;
    frm->height /= 2;
    SFX_SetMaxRowToYccPln(frm, half);
    sfxcnv_CnvFrmARGB8888(hn, frm, buf);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, half);
    sfxcnv_CnvFrmARGB8888(hn, frm, buf + size[0]);
}

/* The same for RGB888. */
void SFX_CnvFrmRGB888FromDivField(SfxHn *hn, SfxFrame *frm, char *buf) {
    int size[2];
    int height = frm->height;
    int half;

    SFX_GetOutBufSize(hn, &size[0], &size[1]);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    half = height / 2;
    frm->height /= 2;
    SFX_SetMaxRowToYccPln(frm, half);
    sfxcnv_CnvFrmRGB888(hn, frm, buf);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, half);
    sfxcnv_CnvFrmRGB888(hn, frm, buf + size[0]);
}

/* Converts a frame to ARGB8888 macroblocks by its format. */
void SFX_CnvFrmARGB8888Mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 1:
        sfxcnv_CnvFrmYcc420mbToArgb8888mb(hn, frm, dst);
        return;
    case 2:
        sfxcnv_CnvFrmArgb8888mbToArgb8888mb(hn, frm, dst);
        return;
    case 3:
    default:
        SFXLIB_Error(hn, frm, D_00222B50 /* "E212172: SFX_CnvFrmMbARGB8888 : frmfmt is not support." */);
        return;
    }
}

/* Converts a frame to Y84C44: only the planar YCC format has a conversion. */
void SFX_CnvFrmY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToY84C44(hn, frm, ybuf, cbuf);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222C70 /* "E201193: SFX_CnvFrmY84C44 : frmfmt is not support." */);
        return;
    }
}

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
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    if (SFX_GetCcirFx() == 1) {
        CFT_Ycc420plnToA256V(&src, &out, hn->tbl[0]);
    } else {
        empty_original_second_partition_conversion_hook_candidate(&src, &out);
    }
}

/* Converts planar YCC to Y84C44: a luma buffer and a chroma buffer. The stride is the handle's width, or the luma
   pitch when that is 0; the height the handle's, or the luma plane's when that is 0, halved for an upper-half
   conversion. */
void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    CftYccPln src;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];
    int stride;
    int height;

    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    if (hn->width == 0) {
        stride = luma->pitch;
    } else {
        stride = hn->width;
    }
    if (hn->height == 0) {
        height = luma->height;
    } else {
        height = hn->height;
    }
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        height /= 2;
    }
    empty_original_split_plane_auxiliary_output_hook_candidate(&src, ybuf, cbuf, stride, height);
}
