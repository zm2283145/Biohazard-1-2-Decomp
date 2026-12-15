// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > run6_lib_sfxcnv_f2.c */
/* CRI SFX, sfxcnv.c: File 2's table builder. Its component modes are not File 1's (11 and 13 build the Z16 and Z32
   tables separately), so File 2 has its own body; File 1's is in the shared sfxcnv_scan2.c. */

#include "cri/sfx_ob.h" /* Outbreak's layout */

/* The builders' view of an SFX handle (sfx_ob.h declares the name); only the table kind is used here. */
struct SfxCnvTbl {
    char pad0[56];
    unsigned int compo; /* the kind of colour table last asked for */
};

int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);
void sfxcnv_MakeZ16Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeZ32Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlpFull(SfxCnvTbl *tbl, SfxFrame *frm);
void SFXLIB_Error();

/* Builds the colour table of kind `compo` when the handle's table is not already of that kind. */
void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo) {
    if (sfxcnv_IsNeedUpdateTbl(tbl, compo) != 1) {
        return;
    }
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
    case 5: /* File 1's two other alpha tables are not built here */
    case 100:
    default:
        SFXLIB_Error(tbl, frm, "E201311: sfxcnv_MakeTable : compo is not support.");
        return;
    }
}
