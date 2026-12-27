// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_scan2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The functions below compile to the same bytes as Outbreak's. */

#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sfx.h"

extern struct SfxCnvTbl {
    char pad0[40];
    SfxZHn *zhn;
    char pad44[4];
    SfxaHn *ahn;
    char pad52[4];
    unsigned int compo;
    void *table;
};

void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo);
void sfxcnv_MakeZ16Tbl(void *sfx, void *frm);
void sfxcnv_MakeZ32Tbl(void *sfx, void *frm);
void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlpFull(SfxCnvTbl *tbl, SfxFrame *frm);
int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);

char D_00222B20[48] = "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.";

// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeTable
void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo) {
    if (sfxcnv_IsNeedUpdateTbl(tbl, compo) != 1)
        return;
    tbl->compo = compo;
    switch (compo) {
    case 11:
        sfxcnv_MakeZ16Tbl(tbl, frm);
        return;
    case 13:
        sfxcnv_MakeZ32Tbl(tbl, frm);
        return;
    case 2:
        sfxcnv_MakeAlpLumiTbl(tbl, frm);
        return;
    case 3:
        sfxcnv_MakeAlp3Tbl(tbl, frm);
        return;
    case 21:
        sfxcnv_MakeColAdjTbl(tbl, frm);
        return;
    case 22:
        sfxcnv_MakeYuv422ColAdjTbl(tbl, frm);
        return;
    case 1:
        sfxcnv_MakeAlpFull(tbl, frm);
        return;
    case 0:
    case 4:
    case 5:
    case 100:
    default:
        SFXLIB_Error(tbl, frm, "E201311: sfxcnv_MakeTable : compo is not support.");
        return;
    }
}

/* Whether the colour table has to be built again for kind `compo`: always for a new kind, never for a table the
   application set (100). For the same kind as last time, kinds 1, 3, 21 and 22 keep it and 2 (the luminance key)
   asks the alpha handle. */
int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo) {
    int need = 1;

    if (tbl->compo == 100) {
        return 0;
    }
    if (tbl->compo == compo) {
        switch (compo) {
        case 0:
        case 11:
        case 12:
        case 13:
            break;
        case 1:
            need = 0;
            break;
        case 2:
            if (SFXA_IsNeedUpdateLumiTbl(tbl->ahn) != 1) {
                need = 0;
            }
            break;
        case 3:
        case 21:
        case 22:
            need = 0;
            break;
        case 100:
            break;
        }
    }
    return need;
}

void SFXZ_MakeCnvZ16Tbl(int a, int b, int c);
void SFXZ_MakeCnvZ32Tbl(int a, int b, int c);

void sfxcnv_MakeZ16Tbl(void *sfx, void *frm) {
    SFXZ_MakeCnvZ16Tbl(*(int *)((char *)sfx + 0x24), *(int *)((char *)frm + 0x4C), *(int *)((char *)sfx + 0x3C));
}

void sfxcnv_MakeZ32Tbl(void *sfx, void *frm) {
    SFXZ_MakeCnvZ32Tbl(*(int *)((char *)sfx + 0x24), *(int *)((char *)frm + 0x4C), *(int *)((char *)sfx + 0x3C));
}

extern char D_00222B20[]; /* the invalid-component-mode message */

/* Whether the component mode's conversion doubles the picture's height (modes 33 and 257). */
// src: DW4 src/cri/sfxcnv.c sfxcnv_IsCnvUpHalf
int sfxcnv_IsCnvUpHalf(SfxHn *hn) {
    switch (hn->compo) {
    case 4097:
        return 0;
    case 33:
    case 257:
        return 1;
    case 17:
    case 49:
    case 65:
    case 241:
        break;
    default:
        SFXLIB_Error(0, 0, D_00222B20);
        break;
    }
    return 0;
}
