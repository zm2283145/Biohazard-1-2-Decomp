// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > mpv.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define mpv_ReportError MPVERR_SetCode
#ifdef VERSION_F2   /* File 2's names for these */
#define mpv_cur_hn mpvlib_mpvobj
#endif
#include "cri/mpv.h"
#include "cri/mps.h"
#include "cri/uty.h"
#include "libgcc/softfloat.h"



extern unsigned char mpv_endian_mark[4];

extern MpvLib mpv_lib;

extern MpvHn *mpv_cur_hn;

extern char mpv_lower_work[];

unsigned char mpv_clamp_table[1024] = {0};

extern unsigned char *mpv_clamp;

void mpv_BuildClampTable(void);

void MPV_MbCbFn(void);

int UTY_MulDiv(int a, int b, int c);

void mpv_InitLower(void);

int MPVLIB_ConvOix(int flags);

void mpvlib_ChkCacheMode(void);

void mpv_InitClampTable(unsigned char *copy);

void mpv_InitHw(MpvPool *pool);

int mpvlib_ChkFatal(void);

char cri_mpv_version[80] = {
    10, 67, 82, 73, 32, 77, 80, 86, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 50, 32,
    66, 117, 105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58,
    52, 53, 10, 0, 65, 112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56,
    48, 48, 10, 0, 0, 0,
};

MpvBuildInf mpv_build_inf = {
    0x5A5A5A5A, 92, 964, 3240,
};

#ifdef VERSION_F2
unsigned int D_00226EE0[2] = {
    0x00000AE0U, 0x01020304U,
};
#else
unsigned int D_002202E0[2] = {
    0x00000AE0U, 0x01020304U,
};
#endif

// src: DW4 src/cri/mpv.c MPV_GetVersionStr
char *MPV_GetVersionStr(void)  {
    return cri_mpv_version;
}

// src: DW4 src/cri/mpv.c mpvlib_ChkFatal
int mpvlib_ChkFatal(void)  {
    if (mpv_build_inf.magic != 0x5a5a5a5a) {
        return mpv_ReportError(0, 0xff03ff02);
    }
    if (mpv_endian_mark[0] != 4) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    return 0;
}

// src: DW4 src/cri/mpv.c mpvlib_ChkCacheMode
void mpvlib_ChkCacheMode(void)  {
}

// src: DW4 src/cri/mpv.c MPVLIB_ConvIix
int MPVLIB_ConvIix(int flags)  {
    if (mpv_lib.optionFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}

// src: DW4 src/cri/mpv.c MPVLIB_ConvOix
int MPVLIB_ConvOix(int flags)  {
    if (mpv_lib.initFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}

/* builds the saturation table, then keeps a copy at `copy` and points mpv_clamp at the copy's centre */
// src: DW4 src/cri/mpv.c mpv_InitClampTable
void mpv_InitClampTable(unsigned char *copy)  {
    mpv_BuildClampTable();
    if (copy != 0) {
        UTY_MemcpyDword(copy, mpv_clamp_table, 256);
        mpv_clamp = copy + 384;
    }
}

/* 384 zeros, the ramp 0..255 and 384 x 0xFF: mpv_clamp[v] saturates v in -384..639 to 0..255 */
// src: DW4 src/cri/mpv.c mpv_BuildClampTable
void mpv_BuildClampTable(void)  {
    unsigned char *p = mpv_clamp_table;
    int i;

    for (i = 0; i < 384; i++) {
        *p++ = 0;
    }
    for (i = 0; i < 256; i++) {
        *p++ = i;
    }
    for (i = 0; i < 384; i++) {
        *p++ = 0xFF;
    }
    mpv_clamp = &mpv_clamp_table[384];
}

// src: DW4 src/cri/mpv.c mpv_InitHw
void mpv_InitHw(MpvPool *pool)  {
}

// src: DW4 src/cri/mpv.c MPV_MbCbFn
void MPV_MbCbFn(void)  {
}

// src: DW4 src/cri/mpv.c MPVLIB_CheckHn
int MPVLIB_CheckHn(MpvHn *hn)  {
    mpv_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    if (hn->stat != MPV_HN_USED) {
        return -1;
    }
    return 0;
}

// src: DW4 src/cri/mpv.c mpv_InitLower
void mpv_InitLower(void)  {
    mpv_InstallHooks();
    mpvhook_Init(8, mpv_lower_work, 0x3840);
}

// src: DW4 src/cri/mpv.c mpv_MulDiv
int mpv_MulDiv(int a, int b, int c)  {
    return UTY_MulDiv(a, b, c);
}

int UTY_MulDiv(int a, int b, int c);
