// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_access.c */
/* The memory stream joint's identifier, buffer and size.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/sj_mem.c. */

#include "cri/sj_3.h"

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

/* Returns the stream joint type's id. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetUuid
UUID* SJMEM_GetUuid(SJMEM sjmem)  {
    return sjmem->uuid;
}

/* Returns the memory stream joint's buffer. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetBufPtr
Sint8* SJMEM_GetBufPtr(SJMEM sjmem)  {
    return sjmem->buf_ptr;
}

/* Returns the size of the memory stream joint's buffer. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetBufSize
Sint32 SJMEM_GetBufSize(SJMEM sjmem)  {
    return sjmem->bsize;
}
