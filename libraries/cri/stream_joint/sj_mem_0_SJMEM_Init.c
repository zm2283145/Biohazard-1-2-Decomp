// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_Init.c */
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

#define SJMEM_MAX_OBJ 32


SJMEM_OBJ sjmem_obj[SJMEM_MAX_OBJ] = {0};

Sint32 sjmem_init_cnt = 0;

// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Init
void SJMEM_Init()  {
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }

    sjmem_init_cnt += 1;
}
