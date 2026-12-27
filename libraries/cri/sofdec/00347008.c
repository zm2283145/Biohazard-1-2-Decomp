// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > 00347008.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00347008.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004588D8 D_00221550
#define D_00458900 D_00221578
#define func_00347160 mwsfsfx_CnvChromaPosToSfx
#include "cri/mwsfd.h"
#include "cri/globals_2.h"

int mwsfsfx_CnvPictureStructure(MwsfdHn *hn);
int mwsfsfx_CnvSfxChromaFormat(MwsfdHn *hn);
int func_00347160(unsigned int flag);

char D_00221550[40] = "E301272 : picture_structure is invalid.";

char D_00221578[40] = "E301273 : chroma_format is invalid.";

// src: GODHAND src/cod/00347008.c mwsfsfx_SetFrmDetail
void mwsfsfx_SetPicFmtToSfx(MwsfdHn *hn, MwsfsfxFrm *sfx) {
    MwsfsfxFrmInf *out = &sfx->frm;
    MwsfdFrmInf *frm;

    out->fmtA = mwsfsfx_CnvPictureStructure(hn);
    out->fmtB = mwsfsfx_CnvSfxChromaFormat(hn);
    frm = &hn->frm;
    out->w08 = frm->w08;
    out->w0C = frm->w0C;
    out->w10 = frm->w10;
    out->flagA = func_00347160(frm->flagA);
    out->flagB = func_00347160(frm->flagB);
}


// src: GODHAND src/cod/00347008.c func_00347080
int mwsfsfx_CnvPictureStructure(MwsfdHn *hn) {
    int ret = 3;

    switch (hn->frm.fmtA) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    default:
        MWSFSVM_Error(D_004588D8);
        break;
    }
    return ret;
}


// src: GODHAND src/cod/00347008.c func_003470F0
int mwsfsfx_CnvSfxChromaFormat(MwsfdHn *hn) {
    int ret = 1;

    switch (hn->frm.fmtB) {
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    case 1:
        break;
    default:
        MWSFSVM_Error(D_00458900);
        break;
    }
    return ret;
}

__attribute__((section(".text.func_00347160")))
int func_00347160(unsigned int flag);
