// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > m2vlib.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#ifdef VERSION_F2   /* File 2's name for this one */
#define mpvhook_MbCbFn invoke_installed_M2V_default_noop_hook_or_zero_candidate
#endif
#include "cri/m2v.h"
#include "cri/string_2.h"
#include "cri/mpv.h"


extern char *volatile m2vlib_version_ptr;

extern unsigned char m2vlib_endian_mark[4];

extern M2vLibWork m2vlib_libwork;

extern M2vObj *m2vlib_m2vobj;

#define M2V_CHK_ENDIAN()                      \
    do {                                      \
        if (m2vlib_endian_mark[0] != 4) {     \
            for (;;) {                        \
                ((void (*)(void))-1)();       \
            }                                 \
        }                                     \
    } while (0)

void m2vlib_SetCondAll(int no, M2vCondFn fn);

M2vObj *m2vlib_SearchFreeHn(void);

M2vObj *m2vlib_InitHn(M2vObj *hn);

void m2vlib_InitPicAtr(M2vPicAtr *picatr);

void m2vlib_InitObjTbl(void);

void m2vlib_InitWork(int nobj, char *work, unsigned int size);

#ifdef VERSION_F2
char M2VLIB_version_str[168] = {
    10, 67, 82, 73, 32, 77, 50, 86, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 48, 32, 66, 117,
    105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58, 52, 56, 10, 0, 65,
    112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56, 48, 48, 10, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, -1, -1, -1, 127, 96, -77, 21, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 90, 90, 90, 90, 72, 0, 0, 0, -120,
    6, 0, 0, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
char M2VLIB_version_str[168] = {
    10, 67, 82, 73, 32, 77, 50, 86, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 48, 32, 66, 117,
    105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58, 52, 56, 10, 0, 65,
    112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56, 48, 48, 10, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, -1, -1, -1, 127, -32, -77, 21, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 90, 90, 90, 90, 72, 0, 0, 0, -120,
    6, 0, 0, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

// src: DW4 src/cri/m2vlib.c M2V_GetVersionStr
char *M2V_GetVersionStr(void)  {
    return M2VLIB_version_str;
}

/* matching construct: manual — the byte-order check is a do-while(0) macro; as a bare if its load is hoisted into the prologue */
// src: DW4 src/cri/m2vlib.c M2V_Init
void M2V_Init(int nobj, char *work, unsigned int size)  {
    M2V_CHK_ENDIAN();
    m2vlib_version_ptr = M2VLIB_version_str;
    M2VERR_Init();
    M2VHDEC_Init();
    m2vlib_InitWork(nobj, work, size);
    m2vlib_InitObjTbl();
}

void m2vlib_InitObjTbl(void);

// src: DW4 src/cri/m2vlib.c m2vlib_InitWork
void m2vlib_InitWork(int nobj, char *work, unsigned int size)  {
    while (size < nobj * M2V_OBJ_WORK_SIZE + 64) {
        nobj--;
    }
    work = (char *)(((int)work + 63) & ~63);
    memset(work, 0, nobj * M2V_OBJ_WORK_SIZE);
    m2vlib_libwork.nobj = nobj;
    m2vlib_libwork.obj = (M2vObj *)work;
}

void m2vlib_InitPicAtr(M2vPicAtr *picatr);

// src: DW4 src/cri/m2vlib.c M2V_Finish
void M2V_Finish(void)  {
}

// src: DW4 src/cri/m2vlib.c M2V_Create
M2vObj *M2V_Create(void)  {
    M2vObj *hn = m2vlib_SearchFreeHn();

    if (hn != 0) {
        return m2vlib_InitHn(hn);
    }
    return 0;
}

M2vObj *m2vlib_SearchFreeHn(void);

typedef struct M2vCondTbl { M2vCondFn fn[16]; } M2vCondTbl;

// src: DW4 src/cri/m2vlib.c m2vlib_InitHn
M2vObj *m2vlib_InitHn(M2vObj *hn)  {
    *(M2vCondTbl *)hn->cond = *(M2vCondTbl *)m2vlib_libwork.cond;
    M2VHDEC_InitHn(hn);
    m2vlib_InitPicAtr(&hn->picatr);
    hn->stat = 2;
    return hn;
}

// src: DW4 src/cri/m2vlib.c M2V_Destroy
void M2V_Destroy(M2vObj *hn)  {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = 1;
}

// src: DW4 src/cri/m2vlib.c M2V_MbCbFn
void M2V_MbCbFn(void)  {
}

// src: DW4 src/cri/m2vlib.c M2V_SetCond
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn)  {
    M2vCondFn *cond;

    if (no == 8 && fn == 0) {
        fn = mpvhook_MbCbFn;
    }
    if (hn == 0) {
        m2vlib_SetCondAll(no, fn);
        cond = m2vlib_libwork.cond;
    } else {
        if (M2VLIB_CheckHn(hn) != 0) {
            M2VERR_SetCode(0, 0xFF030202);
            return;
        }
        cond = hn->cond;
    }
    cond[no] = fn;
}

void m2vlib_SetCondAll(int no, M2vCondFn fn);

// src: DW4 src/cri/m2vlib.c M2VLIB_CheckHn
int M2VLIB_CheckHn(M2vObj *hn)  {
    m2vlib_m2vobj = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat == 2 ? 0 : -1;
}

void m2vlib_InitPicAtr(M2vPicAtr *picatr) {
    int *atr = (int *)picatr;

    atr[0] = 0;
    atr[1] = 0;
    atr[2] = 0;
    atr[3] = 0;
    atr[4] = 0;
    atr[5] = 0;
    atr[6] = 0;
    atr[7] = 0;
    atr[8] = 0;
    atr[9] = 0;
    atr[10] = 0;
    atr[11] = 0;
    atr[12] = 0;
    atr[13] = 0;
    atr[14] = 3;
    atr[15] = 1;
    atr[16] = 1;
    atr[17] = 0;
    atr[18] = 0;
    atr[19] = 0;
    atr[20] = 1;
}
