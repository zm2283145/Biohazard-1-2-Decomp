// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_scan2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFXLIB_Error func_0017CF08
#define sfxcnv_MakeAlp3110Tbl func_0017C610
#define sfxcnv_MakeAlp3Tbl func_0017C630
#define sfxcnv_MakeAlpLumiTbl func_0017C520
#define sfxcnv_MakeCcirTbl func_0017C540
#define sfxcnv_MakeColAdjTbl func_0017C650
#define sfxcnv_MakeYuv422ColAdjTbl func_0017C668
#define sfxcnv_MakeZTbl func_0017C500
#ifdef VERSION_F2   /* File 2's names for these */
#define func_0017CF08 SFXLIB_Error
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_0017C650 sfxcnv_MakeColAdjTbl
#endif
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

void sfxcnv_MakeZTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeCcirTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3110Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);

// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeTable
void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo)  {
    if (sfxcnv_IsNeedUpdateTbl(tbl, compo) != 1)
        return;
    tbl->compo = compo;
    switch (compo) {
    case 11:
    case 13:
        sfxcnv_MakeZTbl(tbl, frm);
        return;
    case 2:
        sfxcnv_MakeAlpLumiTbl(tbl, frm);
        return;
    case 4:
        sfxcnv_MakeAlp3110Tbl(tbl, frm);
        return;
    case 5:
        sfxcnv_MakeAlp3Tbl(tbl, frm);
        return;
    case 21:
        sfxcnv_MakeColAdjTbl(tbl, frm);
        return;
    case 22:
        sfxcnv_MakeYuv422ColAdjTbl(tbl, frm);
        return;
    case 1:
        sfxcnv_MakeCcirTbl(tbl, frm);
        return;
    case 0:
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

void sfxcnv_MakeZTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeCcirTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3110Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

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
