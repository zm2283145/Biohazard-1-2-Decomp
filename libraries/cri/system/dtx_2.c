// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > system > dtx_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dtx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define dtx_rpc_rcv_buf dtx_rbuf
#define dtx_rpc_snd_buf dtx_sbuf
#include "cri/common_11.h"
#include "cri/dtx_2.h"
#include "cri/structs_2.h"
#include "cri/svm_2.h"
#include "cri/eekernel_7.h"
#include "cri/sif_3.h"
#include "cri/sifrpc.h"
#include "cri/stdio_4.h"
#include "cri/string_5.h"
#define DTX_MAX_OBJ 8


extern intptr_t dtx_rpc_rcv_buf[64];

extern intptr_t dtx_rpc_snd_buf[64];

void DTX_ExecServer();

DTX_OBJ dtx_clnt[DTX_MAX_OBJ] = {0};

/* Nothing in the program uses this block. It has the client table's size and follows it, so it is probably the
   library's server table, which only the IOP side needs. The name is a guess. */
DTX_OBJ dtx_svr[DTX_MAX_OBJ] = {0};



void* dtx_create_rmt(Sint32 id, void* eewk, void* iopwk, Sint32 wklen);

void dtx_def_rcvcbf(void* arg0, void* arg1, Sint32 arg2);

void dtx_def_sndcbf(void* arg0, void* arg1, Sint32 arg2);

const char D_0021E5E8[] = "eewk is not alignment 64 byte\n";

const char D_0021E608[] = "iopwk is not alignment 32 byte\n";

const char D_0021E628[] = "wklen=%d is not 64*N\n";

const char D_0021E640[] = "illeagal ID (%d) \n";

const char D_0021E658[] = "DTX_Create: can't create DTX of server\n";

Sint32 dtx_init_cnt = 0;

sceSifClientData dtx_cd = {
    { 0, 0, 0, 0 },
    0,
    0,
    0,
    0,
    0,
    0,
};

Sint32 dtx_rpc_id = -1879047680;

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_Create
DTX DTX_Create(Sint32 id, void* eewk, void* iopwk, Sint32 wklen)  {
    DTX dtx;

    if ((uintptr_t)eewk & 0x3F) {
        scePrintf(D_0021E5E8 /* "eewk is not alignment 64 byte\n" */);
        return NULL;
    }

    if ((uintptr_t)iopwk & 0x1F) {
        scePrintf(D_0021E608 /* "iopwk is not alignment 32 byte\n" */);
        return NULL;
    }

    if (wklen & 0x3F) {
        scePrintf(D_0021E628 /* "wklen=%d is not 64*N\n" */, wklen);
        return NULL;
    }

    if ((uintptr_t)id >= DTX_MAX_OBJ) {
        scePrintf(D_0021E640 /* "illeagal ID (%d) \n" */, id);
        return NULL;
    }

    dtx = &dtx_clnt[id];

    if (dtx->unk0 != 0) {
        return NULL;
    }

    dtx->unk4 = dtx_create_rmt(id, eewk, iopwk, wklen);

    if (dtx->unk4 == NULL) {
        scePrintf(D_0021E658 /* "DTX_Create: can't create DTX of server\n" */);
        return NULL;
    }

    dtx->unk10 = wklen - 0x40;
    dtx->unk1C = wklen;
    dtx->unk18 = iopwk;
    dtx->unk14 = ((uintptr_t)eewk + dtx->unk10) | 0x20000000;
    dtx->unk8 = 0;
    dtx->unkC = eewk;
    dtx->unk1 = 0;
    memset(eewk, 0, dtx->unk10);
    SyncDCache(dtx->unkC, dtx->unkC + dtx->unk10 + 0x3F);
    InvalidDCache(dtx->unkC, dtx->unkC + dtx->unk10 + 0x3F);
    dtx->rcvcbf = dtx_def_rcvcbf;
    dtx->sndcbf = dtx_def_sndcbf;
    dtx->rcvcbf_obj = NULL;
    dtx->sndcbf_obj = NULL;
    dtx->unk2 = 1;
    dtx->unk0 = 1;

    return dtx;
}

void DTX_Destroy(DTX dtx);

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_SetRcvCbf
void DTX_SetRcvCbf(DTX dtx, RcvCbf func, void* object)  {
    dtx->rcvcbf = func;
    dtx->rcvcbf_obj = object;
}

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_SetSndCbf
void DTX_SetSndCbf(DTX dtx, SndCbf func, void* object)  {
    dtx->sndcbf = func;
    dtx->sndcbf_obj = object;
}

void DTX_ExecHndl(DTX dtx);

const char D_0021E680[] = "E0092101: DTX_Init bind errr\n";

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_Init
void DTX_Init()  {
    Sint32 x;
    Sint32 y;

    if (dtx_init_cnt == 0) {
        while (1) {
            if (sceSifBindRpc(&dtx_cd, dtx_rpc_id, 0) < 0) {
                scePrintf(D_0021E680 /* "E0092101: DTX_Init bind errr\n" */);
                while (1) {}
            }

            if (dtx_cd.serve != NULL) {
                break;
            }

            y = -1;
            x = 0xFFFF;

            while (x != y) {
                x -= 4;
            }
        }
    }

    dtx_init_cnt += 1;
}

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_Finish
void DTX_Finish()  {
    DTX dtx;
    s32 i;

    dtx_init_cnt -= 1;

    if (dtx_init_cnt != 0) {
        return;
    }

    for (i = 0; i < DTX_MAX_OBJ; i++) {
        dtx = &dtx_clnt[i];

        if (dtx->unk0 == 1) {
            DTX_Destroy(dtx);
        }
    }
}

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_CallUrpc
intptr_t DTX_CallUrpc(Uint32 call_id, intptr_t* snd_buf, Sint32 snd_buf_len, intptr_t* rcv_buf, Sint32 rcv_buf_len)  {
    Sint32 i;

    SVM_Lock();

    for (i = 0; i < snd_buf_len; i++) {
        dtx_rpc_snd_buf[i] = snd_buf[i];
    }

    sceSifCallRpc(&dtx_cd,
                  call_id + 0x400,
                  0,
                  dtx_rpc_snd_buf,
                  snd_buf_len * sizeof(intptr_t),
                  dtx_rpc_rcv_buf,
                  rcv_buf_len * sizeof(intptr_t),
                  0,
                  0);

    for (i = 0; i < rcv_buf_len; i++) {
        rcv_buf[i] = dtx_rpc_rcv_buf[i];
    }

    SVM_Unlock();
    return dtx_rpc_rcv_buf[0];
}

// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_ExecServer
void DTX_ExecServer()  {
    DTX dtx;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < DTX_MAX_OBJ; i++) {
        dtx = &dtx_clnt[i];

        if (dtx->unk0 == 1) {
            DTX_ExecHndl(dtx);
        }
    }

    SJCRS_Unlock();
}

extern Sint32 dtx_init_cnt;



extern sceSifClientData dtx_cd;
