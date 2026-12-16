// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_rbf.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_rbf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/sj_err.h"
#include "cri/sj_rbf.h"
#include "cri/cri_xpts.h"
#include "cri/string_5.h"

typedef struct {
    SJ_OBJ sj;                                 // 0x00
    Sint32 used;                               // 0x04
    UUID* uuid;                                // 0x08
    Sint32 unkC;                               // 0x0C
    Sint32 unk10;                              // 0x10
    Sint32 unk14;                              // 0x14
    Sint32 unk18;                              // 0x18
    Sint8* buf;                                // 0x1C
    Sint32 bsize;                              // 0x20
    Sint32 xsize;                              // 0x24
    Sint32 unk28;                              // 0x28
    Sint32 unk2C;                              // 0x2C
    Sint32 unk30;                              // 0x30
    Sint32 unk34;                              // 0x34
    void (*err_func)(void* obj, Sint32 ecode); // 0x38
    void* err_obj;                             // 0x3C
} SJRBF_OBJ;

typedef SJRBF_OBJ* SJRBF;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SJRBF_MAX_OBJ 256

void SJRBF_Reset(SJRBF sjrbf);

void SJRBF_Destroy(SJRBF sjrbf);

UUID* SJRBF_GetUuid(SJRBF sjrbf);

void SJRBF_Reset(SJRBF sjrbf);

void SJRBF_GetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, SJCK* ck);

void SJRBF_UngetChunk(SJRBF sjrbf, Sint32 id, SJCK* ck);

void SJRBF_PutChunk(SJRBF sjrbf, Sint32 id, SJCK* ck);

Sint32 SJRBF_GetNumData(SJRBF sjrbf, Sint32 id);

Sint32 SJRBF_IsGetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, Sint32* rbyte);

void SJRBF_EntryErrFunc(SJRBF sjrbf, void (*func)(void* obj, Sint32 ecode), void* obj);

#ifdef VERSION_F2
#define SJRBF_BUILD_STR D_002262A8
UUID* func_0013F698(SJRBF sjrbf);
void func_0013F6A0(SJRBF sjrbf, void (*func)(void* obj, Sint32 ecode), void* obj);
#define SJRBF_VTBL_GET_UUID func_0013F698
#define SJRBF_VTBL_ERR_FUNC func_0013F6A0
#else
#define SJRBF_BUILD_STR D_0021F6A8
#define SJRBF_VTBL_GET_UUID SJRBF_GetUuid
#define SJRBF_VTBL_ERR_FUNC SJRBF_EntryErrFunc
#endif
extern Char8 SJRBF_BUILD_STR[];

Char8* volatile sj_build = SJRBF_BUILD_STR;

SJ_IF sjrbf_vtbl = {
    NULL,
    NULL,
    NULL,
    (void *)SJRBF_Destroy,
    (void *)SJRBF_VTBL_GET_UUID,
    (void *)SJRBF_Reset,
    (void *)SJRBF_GetChunk,
    (void *)SJRBF_UngetChunk,
    (void *)SJRBF_PutChunk,
    (void *)SJRBF_GetNumData,
    (void *)SJRBF_IsGetChunk,
    (void *)SJRBF_VTBL_ERR_FUNC
};

Sint32 sjrbf_init_cnt = 0;

SJRBF_OBJ sjrbf_obj[SJRBF_MAX_OBJ] = {0};

const UUID sjrbf_uuid = {
    0x3B9A9E81, 0x0DBB, 0x11D2, { 0xA6, 0xBF, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 }
};

void SJRBF_Error(void* obj, Sint32 ecode);

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Init
void SJRBF_Init()  {
    sj_build;

    SJCRS_Lock();

    if (sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }

    sjrbf_init_cnt += 1;
    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Finish
void SJRBF_Finish()  {
    SJCRS_Lock();

    if (--sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }

    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Create
SJ SJRBF_Create(Sint8* buf, Sint32 bsize, Sint32 xsize)  {
    SJRBF sjrbf;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < SJRBF_MAX_OBJ; i++) {
        if (sjrbf_obj[i].used == 0) {
            break;
        }
    }

    sjrbf = NULL;

    if (i != SJRBF_MAX_OBJ) {
        sjrbf = &sjrbf_obj[i];
        sjrbf->used = 1;
        sjrbf->sj.vtbl = &sjrbf_vtbl;
        sjrbf->buf = buf;
        sjrbf->bsize = bsize;
        sjrbf->xsize = xsize;
        sjrbf->uuid = &sjrbf_uuid;
        sjrbf->err_func = SJRBF_Error;
        sjrbf->err_obj = sjrbf;
        SJRBF_Reset(sjrbf);
    }

    SJCRS_Unlock();
    return sjrbf;
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Destroy
void SJRBF_Destroy(SJRBF sjrbf)  {
    SJCRS_Lock();

    if (sjrbf != NULL) {
        memset(sjrbf, 0, sizeof(SJRBF_OBJ));
        sjrbf->used = 0;
    }

    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetUuid
UUID* SJRBF_GetUuid(SJRBF sjrbf)  {
    return sjrbf->uuid;
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_EntryErrFunc
void SJRBF_EntryErrFunc(SJRBF sjrbf, void (*func)(void* obj, Sint32 ecode), void* obj)  {
    sjrbf->err_func = func;
    sjrbf->err_obj = obj;
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Reset
void SJRBF_Reset(SJRBF sjrbf)  {
    SJCRS_Lock();
    sjrbf->unk34 = 0;
    sjrbf->unkC = 0;
    sjrbf->unk14 = 0;
    sjrbf->unk18 = 0;
    sjrbf->unk28 = 0;
    sjrbf->unk2C = 0;
    sjrbf->unk30 = 0;
    sjrbf->unk10 = sjrbf->bsize;
    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetNumData
Sint32 SJRBF_GetNumData(SJRBF sjrbf, Sint32 id)  {
    if (id == 1) {
        return sjrbf->unkC;
    } else if (id == 0) {
        return sjrbf->unk10;
    } else {
        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }

        return 0;
    }
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetChunk
void SJRBF_GetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, SJCK* ck)  {
    SJCRS_Lock();

    if (id == 0) {
        ck->len = MIN(MIN(sjrbf->unk10, sjrbf->bsize - sjrbf->unk14 + sjrbf->xsize), nbyte);
        ck->data = sjrbf->buf + sjrbf->unk14;
        sjrbf->unk14 = (sjrbf->unk14 + ck->len) % sjrbf->bsize;
        sjrbf->unk10 -= ck->len;
        sjrbf->unk28 += ck->len;
    } else if (id == 1) {
        ck->len = MIN(MIN(sjrbf->unkC, sjrbf->bsize - sjrbf->unk18 + sjrbf->xsize), nbyte);
        ck->data = sjrbf->buf + sjrbf->unk18;
        sjrbf->unk18 = (sjrbf->unk18 + ck->len) % sjrbf->bsize;
        sjrbf->unkC -= ck->len;
        sjrbf->unk30 += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_PutChunk
void SJRBF_PutChunk(SJRBF sjrbf, Sint32 id, SJCK* ck)  {
    ptrdiff_t temp_a2_4;
    ptrdiff_t temp_a3;

    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock();

    if (id == 1) {
        temp_a3 = ck->data - sjrbf->buf;
        sjrbf->unkC += ck->len;

        if (temp_a3 < sjrbf->xsize) {
            memcpy(sjrbf->buf + (sjrbf->bsize + temp_a3), ck->data, MIN(ck->len, sjrbf->xsize - temp_a3));
        }

        temp_a3 = (ck->data - sjrbf->buf) + ck->len;

        if (sjrbf->bsize < temp_a3) {
            temp_a2_4 = MIN(ck->len, temp_a3 - (ptrdiff_t)sjrbf->bsize);
            memcpy(sjrbf->buf, sjrbf->buf + (temp_a3 - temp_a2_4), temp_a2_4);
        }

        sjrbf->unk34 += ck->len;
    } else if (id == 0) {
        sjrbf->unk10 += ck->len;
        sjrbf->unk2C += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_UngetChunk
void SJRBF_UngetChunk(SJRBF sjrbf, Sint32 id, SJCK* ck)  {
    Sint32 a;
    Sint32 b;

    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock();

    if (id == 0) {
        a = (sjrbf->unk14 + sjrbf->bsize - ck->len) % sjrbf->bsize;
        b = (Sint32)(ck->data - sjrbf->buf) % sjrbf->bsize;

        if (a == b) {
            sjrbf->unk14 = a;
            sjrbf->unk10 += ck->len;
        } else {
            if (sjrbf->err_func != NULL) {
                sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
            }
        }

        sjrbf->unk28 -= ck->len;
    } else if (id == 1) {
        a = (sjrbf->unk18 + sjrbf->bsize - ck->len) % sjrbf->bsize;
        b = (Sint32)(ck->data - sjrbf->buf) % sjrbf->bsize;

        if (a == b) {
            sjrbf->unk18 = a;
            sjrbf->unkC += ck->len;
        } else {
            if (sjrbf->err_func != NULL) {
                sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
            }
        }

        sjrbf->unk30 -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_IsGetChunk
Sint32 SJRBF_IsGetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, Sint32* rbyte)  {
    Sint32 unk;

    SJCRS_Lock();

    if (id == 0) {
        unk = MIN(sjrbf->unk10, sjrbf->bsize - sjrbf->unk14 + sjrbf->xsize);
        unk = MIN(unk, nbyte);
    } else if (id == 1) {
        unk = MIN(sjrbf->unkC, sjrbf->bsize - sjrbf->unk18 + sjrbf->xsize);
        unk = MIN(unk, nbyte);
    } else {
        unk = 0;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    *rbyte = unk;
    SJCRS_Unlock();
    return unk == nbyte;
}

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetBufPtr
void* SJRBF_GetBufPtr(SJ sj)  {
    SJRBF sjrbf = (SJRBF)sj;
    return sjrbf->buf;
}

extern ;

// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetBufSize
Sint32 SJRBF_GetBufSize(SJ sj)  {
    SJRBF sjrbf = (SJRBF)sj;
    return sjrbf->bsize;
}

extern ;
