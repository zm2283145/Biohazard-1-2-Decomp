// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_Create.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/sj_err.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

typedef struct {
    SJ_OBJ sj;
    Sint32 used;
    UUID* uuid;
    Sint32 unkC;
    Sint32 unk10;
    Sint8* buf_ptr;
    Sint32 bsize;
    void (*err_func)(void* obj, Sint32 ecode);
    void* err_obj;
} SJMEM_OBJ;

typedef SJMEM_OBJ* SJMEM;

#define SJMEM_MAX_OBJ 32

void SJMEM_Reset(SJMEM sjmem);

void SJMEM_Reset(SJMEM sjmem);


extern SJMEM_OBJ sjmem_obj[SJMEM_MAX_OBJ];


void SJMEM_Error(void* obj, Sint32 ecode);

extern unsigned char SJMEM_Destroy[];
extern unsigned char SJMEM_EntryErrFunc[];
extern unsigned char SJMEM_GetChunk[];
extern unsigned char SJMEM_GetNumData[];
extern unsigned char SJMEM_GetUuid[];
extern unsigned char SJMEM_IsGetChunk[];
extern unsigned char SJMEM_PutChunk[];
extern unsigned char SJMEM_UngetChunk[];

SJ_IF sjmem_vtbl = {
    0, 0, 0, (void (*)(SJ sj))SJMEM_Destroy, (UUID *(*)(SJ sj))SJMEM_GetUuid, (void (*)(SJ sj))SJMEM_Reset,
    (void (*)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck))SJMEM_GetChunk,
    (void (*)(SJ sj, Sint32 id, SJCK *ck))SJMEM_UngetChunk, (void (*)(SJ sj, Sint32 id, SJCK *ck))SJMEM_PutChunk,
    (Sint32 (*)(SJ sj, Sint32 id))SJMEM_GetNumData,
    (Sint32 (*)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte))SJMEM_IsGetChunk,
    (void (*)(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj))SJMEM_EntryErrFunc,
};

const UUID sjmem_uuid = {
    0xDD9EEE41,
    0x1679,
    0x11D2,
    { 0x93, 0x6C, 0, 0x60, 8, 0x94, 0x48, 0xBC },
};

// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Create
SJ SJMEM_Create(Sint8* data, Sint32 bsize)  {
    SJMEM sjmem;
    Sint32 i;

    for (i = 0; i < SJMEM_MAX_OBJ; i++) {
        if (sjmem_obj[i].used == 0) {
            break;
        }
    }

    if (i == SJMEM_MAX_OBJ) {
        return NULL;
    }

    sjmem = &sjmem_obj[i];
    sjmem->used = 1;
    sjmem->sj.vtbl = &sjmem_vtbl;
    sjmem->buf_ptr = data;
    sjmem->bsize = bsize;
    sjmem->uuid = &sjmem_uuid;
    sjmem->err_func = SJMEM_Error;
    sjmem->err_obj = sjmem;
    SJMEM_Reset(sjmem);
    return sjmem;
}

void SJMEM_Reset(SJMEM sjmem);
