// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_scan.c */
/* CRI SFX: a handle's settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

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

extern SfxLib sfx_libwork;

/* Sets the library's CCIR switch, which the colour tables follow. */
// src: DW4 src/cri/sfx.c SFX_SetCcirFx
void SFX_SetCcirFx(int value) {
    sfx_libwork.ccirFx = value;
}

/* The library's CCIR switch. */
// src: DW4 src/cri/sfx.c SFX_GetCcirFx
int SFX_GetCcirFx(void) {
    return sfx_libwork.ccirFx;
}

/* Sets the size of the output buffer. */
// src: DW4 src/cri/sfx.c SFX_SetOutBufSize
void SFX_SetOutBufSize(SfxHn *hn, int width, int height) {
    hn->width = width;
    hn->height = height;
}

/* The size of the output buffer. */
// src: DW4 src/cri/sfx.c SFX_GetOutBufSize
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height) {
    int t = hn->width;
    *width = t;
    *height = hn->height;
    return t;
}

/* One of the handle's four conversion tables. */
// src: DW4 src/cri/sfx.c SFX_GetCnvTable
int SFX_GetCnvTable(SfxHn *hn, int index) {
    return (int)hn->tbl[index];
}

/* Sets the scale of the depth values put out. */
// src: DW4 src/cri/sfx.c SFX_SetOutZscale
void SFX_SetOutZscale(SfxHn *hn, int value) {
    hn->zscale = value;
}

/* Sets the nearest and farthest depth for the handle's depth part. */
// src: DW4 src/cri/sfx.c SFX_SetZclip
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax) {
    SFXZ_SetZclip(hn->zhn, zmin, zmax);
}

/* The nearest and farthest depth of the handle's depth part. */
// src: DW4 src/cri/sfx.c SFX_GetZclip
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax) {
    SFXZ_GetZclip(hn->zhn, zmin, zmax);
}

/* The range of depths of this frame, from the stream's tag block. */
// src: DW4 src/cri/sfx.c SFX_GetZfrmRange
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second) {
    SFXZ_GetZfrmRange(hn->zhn, frm->fno, first, second);
}

/* Sets the user data of the picture to convert. */
// src: DW4 src/cri/sfx.c SFX_SetPicUsrDat
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size) {
    int *sud = hn->sud;
    sud[0] = (int)ud;
    sud[1] = size;
}

/* Whether the picture has user data. */
// src: DW4 src/cri/sfx.c SFX_IsEnablePicUsr
int SFX_IsEnablePicUsr(SfxHn *hn) {
    return hn->sud[0] != 0;
}
