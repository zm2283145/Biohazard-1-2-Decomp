// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Init.c */
/* CRI joint exchange between the EE and the IOP (SJX): setting it up.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#define SJX_EEWK_SIZE 2256
#define SJX_DTX_WKLEN 2176
#define SJX_DTX_ID 0
#define SJX_ALIGN 64
#include "cri/sj.h"
#include "cri/string_2.h"
#include "cri/dtx.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"

enum SjxRpc {
    SJX_RPC_CREATE = 0,
    SJX_RPC_DESTROY = 1,
    SJX_RPC_START = 3
};

extern int sjx_init_cnt;
int sjx_iopheap = 0;
extern DtxObj *sjx_dtx;
extern int sjx_wklen;
char sjx_eewkbuf[SJX_EEWK_SIZE] = {0};
void sjx_rcvcbf(void *obj, void *buf, int size);
void sjx_sndcbf(void *obj, void *buf, int size);

unsigned int sjx_eewk = 0;

unsigned int sjx_iopwk = 0;

char D_0021F778[48] = "E0100301: SJX_Init can't allocate IOP Heap\n";

char D_0021F7A8[40] = "E0100302: SJX_Init can't create DTX\n";

/* Sets up the exchange at the first use: its buffers on both sides, the transfer between them and the IOP's part. It
   hangs when the IOP has no memory or the transfer cannot be made. */
// src: DW4 src/cri/sjx.c SJX_Init
void SJX_Init(void) {
    if (sjx_init_cnt == 0) {
        memset(sjx_eewkbuf, 0, sizeof(sjx_eewkbuf));
        DTX_Init();
        sjx_wklen = SJX_DTX_WKLEN;
        sjx_eewk = ((unsigned int)sjx_eewkbuf + SJX_ALIGN) & -SJX_ALIGN;
        if (sjx_iopheap == 0) {
            sjx_iopheap = sceSifAllocIopHeap(SJX_EEWK_SIZE);
            if (sjx_iopheap == 0) {
                scePrintf(D_0021F778 /* "E0100301: SJX_Init can't allocate IOP Heap\n" */);
                for (;;) {
                }
            }
        }
        sjx_iopwk = (sjx_iopheap + SJX_ALIGN) & -SJX_ALIGN;
        sjx_dtx = DTX_Create(SJX_DTX_ID, (char *)sjx_eewk, sjx_iopwk, sjx_wklen);
        if (sjx_dtx == 0) {
            scePrintf(D_0021F7A8 /* "E0100302: SJX_Init can't create DTX\n" */);
            for (;;) {
            }
        }
        DTX_SetRcvCbf(sjx_dtx, sjx_rcvcbf, 0);
        DTX_SetSndCbf(sjx_dtx, sjx_sndcbf, 0);
        DTX_CallUrpc(SJX_RPC_START, 0, 0, 0, 0);
    }
    sjx_init_cnt++;
}
