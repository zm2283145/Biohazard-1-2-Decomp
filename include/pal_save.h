#ifndef PAL_SAVE_H
#define PAL_SAVE_H

/* syssave.h's own view of gSystemSave is the Japanese and US layout, so it is kept out here. Include this file before
   any other that includes syssave.h. */
#define gSystemSave gSystemSaveLong
#include "syssave.h"
#undef gSystemSave

/* The system save of the PAL File 1 disc, as far as the sources read it. It is shorter than the Japanese and US one: the
   PAL disc has no network play, so there is one file of records and one set of bought ones. */
typedef struct {
    u32 value;                  /* 0x0000: the points records are bought with */
    u8 unk4[0x20 - 4];
    s32 unk20[3][10];           /* 0x0020: per D_00306645, a bit per description found */
    u8 unk98[0x4C8 - 0x98];
    s32 itemBits[5][2];         /* 0x04C8: per scenario, a bit per item found */
    u8 unk4F0[0x648 - 0x4F0];
    u8 itemCount[5];            /* 0x0648: per scenario, how many items it has */
    u8 unk64D[0x678 - 0x64D];
    SaveBlock file[1];          /* 0x0678 */
    u32 found[8];               /* 0x235C: a bit per document found */
    u32 seen[8];                /* 0x237C: the records bought, one set for all characters */
    u32 money;                  /* 0x239C: the record page's money */
} PalSave;

extern PalSave gSystemSave;

#endif
