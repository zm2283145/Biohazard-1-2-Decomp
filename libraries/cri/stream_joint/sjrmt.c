// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sjrmt.c */
/* CRI remote joints (SJRMT): stream joints that live on the IOP, used from the EE by remote calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjrmt.c. */
#include "cri/sj.h"
#include "cri/dtx.h"

enum SjRmtRpc {
    SJRMT_RPC_RBF_CREATE = 32,
    SJRMT_RPC_MEM_CREATE = 33,
    SJRMT_RPC_UNI_CREATE = 34,
    SJRMT_RPC_DESTROY = 35,
    SJRMT_RPC_GET_UUID = 36,
    SJRMT_RPC_RESET = 37,
    SJRMT_RPC_GET_CHUNK = 38,
    SJRMT_RPC_UNGET_CHUNK = 39,
    SJRMT_RPC_PUT_CHUNK = 40,
    SJRMT_RPC_GET_NUM_DATA = 41,
    SJRMT_RPC_IS_GET_CHUNK = 42
};

extern int sjrmt_uuid[4];
extern int sjrmt_sbuf[64];
extern int sjrmt_rbuf[64];
extern char *volatile sjrmt_build[];
extern int sjrmt_init_cnt;

#ifndef VERSION_F2
char D_0021F718[48] = "\nSJRMT Ver 1.01 Build:Jul 28 2003 17:49:51\n";

char D_0021F748[48] = "\nSJX Ver 1.05 Build:Jul 28 2003 17:49:51\n";
#endif

#ifdef VERSION_F2
char D_0021F718[48] = "\nSJRMT Ver 1.01 Build:Jul 28 2003 17:49:51\n";

char D_0021F748[48] = "\nSJX Ver 1.05 Build:Jul 28 2003 17:49:51\n";
#endif

/* Makes a ring buffer joint on the IOP. */
// src: DW4 src/cri/sjrmt.c SJRBF_CreateRmt
void *SJRBF_CreateRmt(int buf, int bsize, int xsize) {
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    sjrmt_sbuf[2] = xsize;
    DTX_CallUrpc(SJRMT_RPC_RBF_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Makes a memory joint on the IOP. */
// src: DW4 src/cri/sjrmt.c SJMEM_CreateRmt
void *SJMEM_CreateRmt(int buf, int bsize) {
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    DTX_CallUrpc(SJRMT_RPC_MEM_CREATE, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Makes an SJUNI joint on the IOP over a work area there. */
// src: DW4 src/cri/sjrmt.c SJUNI_CreateRmt
void *SJUNI_CreateRmt(int mode, int work, int wksize) {
    sjrmt_sbuf[0] = mode;
    sjrmt_sbuf[1] = work;
    sjrmt_sbuf[2] = wksize;
    DTX_CallUrpc(SJRMT_RPC_UNI_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Frees a joint on the IOP. */
// src: DW4 src/cri/sjrmt.c SJRMT_Destroy
void SJRMT_Destroy(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_DESTROY, sjrmt_sbuf, 1, 0, 0);
}

/* The id of the joint's kind, kept in one place for all joints. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetUuid
int *SJRMT_GetUuid(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_GET_UUID, sjrmt_sbuf, 1, sjrmt_rbuf, 4);
    sjrmt_uuid[0] = sjrmt_rbuf[0];
    sjrmt_uuid[1] = sjrmt_rbuf[1];
    sjrmt_uuid[2] = sjrmt_rbuf[2];
    sjrmt_uuid[3] = sjrmt_rbuf[3];
    return sjrmt_uuid;
}

/* Empties a joint on the IOP. */
// src: DW4 src/cri/sjrmt.c SJRMT_Reset
void SJRMT_Reset(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_RESET, sjrmt_sbuf, 1, 0, 0);
}

/* Takes up to nbyte bytes from a line of the joint. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetChunk
void SJRMT_GetChunk(void *sjrmt, int line, int nbyte, SfdSjChunk *ck) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = nbyte;
    DTX_CallUrpc(SJRMT_RPC_GET_CHUNK, sjrmt_sbuf, 3, sjrmt_rbuf, 2);
    ck->data = (char *)sjrmt_rbuf[0];
    ck->len = sjrmt_rbuf[1];
}

/* Gives a chunk back to the line it was taken from. */
// src: DW4 src/cri/sjrmt.c SJRMT_UngetChunk
void SJRMT_UngetChunk(void *sjrmt, int line, SfdSjChunk *ck) {
    char *data = ck->data;

    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = (int)data;
    sjrmt_sbuf[3] = ck->len;
    DTX_CallUrpc(SJRMT_RPC_UNGET_CHUNK, sjrmt_sbuf, 4, 0, 0);
}

/* Puts a chunk into a line of the joint. */
// src: DW4 src/cri/sjrmt.c SJRMT_PutChunk
int SJRMT_PutChunk(void *sjrmt, int line, SfdSjChunk *ck) {
    char *data = ck->data;

    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = (int)data;
    sjrmt_sbuf[3] = ck->len;
    return DTX_CallUrpc(SJRMT_RPC_PUT_CHUNK, sjrmt_sbuf, 4, 0, 0);
}

/* How many bytes a line of the joint holds. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetNumData
int SJRMT_GetNumData(void *sjrmt, int line) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    DTX_CallUrpc(SJRMT_RPC_GET_NUM_DATA, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return sjrmt_rbuf[0];
}

/* The IOP answers in two words, though only one is asked for: the result and the size available. */
// src: DW4 src/cri/sjrmt.c SJRMT_IsGetChunk
int SJRMT_IsGetChunk(void *sjrmt, int line, int nbyte, int *rbyte) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = nbyte;
    DTX_CallUrpc(SJRMT_RPC_IS_GET_CHUNK, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    *rbyte = sjrmt_rbuf[1];
    return sjrmt_rbuf[0];
}

/* Sets up the remote calls at the first use. */
// src: DW4 src/cri/sjrmt.c SJRMT_Init
void SJRMT_Init(void) {
    sjrmt_build[0]; /* match: a read of the volatile pointer to the version text. */
    if (sjrmt_init_cnt == 0) {
        DTX_Init();
    }
    sjrmt_init_cnt++;
}

/* Closes the remote calls after the last use. */
// src: DW4 src/cri/sjrmt.c SJRMT_Finish
void SJRMT_Finish(void) {
    if (--sjrmt_init_cnt == 0) {
        DTX_Finish();
    }
}

char * volatile sjrmt_build[3] = {
    D_0021F718, 0, D_0021F748,
};
