// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfx.c */
/* CRI SFX (conversion of decoded frames for display): the library's work, a handle's start values and its tag block.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sud.h"
#include "cri/string_2.h"

typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;

typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[8];
    int pad984[4];
} SfxLib;

void SFXSET_SetTblPtn(SfxHn *hn, int value);

SfxLib sfx_libwork = {
    0,
    0,
    { 0, 0, 0 },
    0,
    {
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
        {
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0 },
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            { 0, 0, 0, 0 },
            { 0, 0 },
            0,
            0,
            { 0, 0 },
            0,
            0,
            0,
            0,
            0,
            "",
        },
    },
    { 0, 0, 0, 0 },
};

/* Clears the library's work, with room for 8 handles, and sets up the colour conversion. */
// src: DW4 src/cri/sfx.c sfx_InitLibWork
void sfx_InitLibWork(void) {
    memset(&sfx_libwork, 0, sizeof(SfxLib));
    sfx_libwork.maxhn = 8;
    SFX_SetCcirFx(1);
    CFT_Init();
    CFT_Ycc420rgbToArgb8888();
}

/* The first free handle, or 0. */
/* match: the in-use word is read through a volatile pointer; the game leaves the delay slot of the loop branch
   empty. */
// src: DW4 src/cri/sfx.c sfx_SearchFreeHn
SfxHn *sfx_SearchFreeHn(void) {
    int maxhn = sfx_libwork.maxhn;
    SfxHn *tbl = sfx_libwork.hn;
    volatile SfxHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxHn *)hn;
        }
    }
    return 0;
}

/* Clears a handle and takes its four conversion tables, 1 KB each, from its work memory. */
void sfx_InitHn(SfxHn *hn, int work, int wksize) {
    int base;

    memset(hn, 0, 0x90);
    base = (work + 31) & ~31;
    hn->width = 0;
    hn->height = 0;
    hn->zscale = 1;
    hn->used = 1;
    hn->zoffset = 0;
    hn->tblPtn = 0;
    hn->tbl[0] = (void *)base;
    hn->tbl[1] = (void *)(base + 0x400);
    hn->tbl[2] = (void *)(base + 0x800);
    hn->tbl[3] = (void *)(base + 0xC00);
    hn->work = work;
    hn->wksize = wksize;
    hn->f100 = -1;
    hn->compo = 0;
}

/* Gives a handle a conversion table of the caller's; kind 100 says so. */
// src: DW4 src/cri/sfx.c SFX_SetCnvTable
void SFX_SetCnvTable(SfxHn *hn, int index, int value) {
    SFXSET_SetTblPtn(hn, 100);
    hn->tbl[index] = (void *)value;
}

// src: DW4 src/cri/sfx.c SFX_SetTagInf
/* SFX_SetTagInf stands in godhand/cod/0035fc88.c. */

/* The tag block set by SFX_SetTagInf; none and size 0 if there is no valid one. */
// src: DW4 src/cri/sfx.c SFX_GetTagInf
void SFX_GetTagInf(SfxHn *hn, char **data, int *size) {
    SfxChunk *zinf = &hn->zinf;

    if (zinf->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = zinf->data;
    *size = zinf->size;
}

/* Whether the picture's user data says that its fields are stored apart. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag
int SFX_GetTypeDivField(SfxHn *hn) {
    int *sud = hn->sud; /* match: both words are read through a pointer to the pair. */

    return SUD_AnalyTypeDivField((char *)sud[0], sud[1]);
}
