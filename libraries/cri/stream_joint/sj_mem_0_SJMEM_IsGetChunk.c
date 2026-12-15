// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_IsGetChunk.c */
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

#define MIN(a, b) ((a) < (b) ? (a) : (b))

Sint32 SJMEM_IsGetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, Sint32* rbyte);

// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_IsGetChunk
Sint32 SJMEM_IsGetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, Sint32* rbyte)  {
    Sint32 unk;

    SJCRS_Lock();

    if (id == 0) {
        unk = 0;
    } else if (id == 1) {
        unk = MIN(sjmem->unkC, nbyte);
    } else {
        unk = 0;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    }

    *rbyte = unk;
    SJCRS_Unlock();
    return unk == nbyte;
}
