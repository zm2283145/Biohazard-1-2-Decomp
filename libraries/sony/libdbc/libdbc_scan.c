// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libdbc > libdbc_scan.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_0048B238 D_002122B8
#define D_004F85C8 cd_base
#define D_004F85F0 cd_send_data2
#define D_004F8618 cd_send_data3
#define D_004FBAC0 sif_dma_buf
#define D_004FBB40 link_state_table
#define D_004FBB80 sema_id
#include "sdk/libdbc/ee_kernel_types.h"
#include "sdk/libdbc/sif_rpc_types.h"
#define DBC_SERVER       0x80001300
#define DBC_SERVER_SEND2 0x8000131B
#define DBC_SERVER_SEND3 0x8000131C

typedef struct { unsigned char b[64]; } Blk64;

extern int D_0048B238;

extern SifRpcClientData D_004F85C8;

extern SifRpcClientData D_004F85F0;

extern SifRpcClientData D_004F8618;

extern Blk64 D_004FBAC0;

extern Blk64 D_004FBB40;

extern int D_004FBB80;

extern void sceSifInitRpc(int);

extern int sceSifBindRpc(SifRpcClientData *, unsigned int, int);

extern int scePrintf(const char *, ...);

int sceDbcGetModVersion(void);

int sceDbcSetWorkAddr(int addr);

void DPRINT(const char *fmt, ...);

int sceDbcGetModVersion(void);

const char D_002234F8[] = "libdbc: bind failed\n";

const char D_00223510[] = "libdbc: Module version mismatch ";

const char D_00223538[] = "[libdbc.a = %d.%d, dbcman.irx = %d.%d]\n";

const char D_00223560[] = "libdbc: SifDmaAddr %08x\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInit
int sceDbcInit(void)  {
    SemaParam sp;
    int i;
    int ver;

    if (D_0048B238 == 1) return 1;
    D_004FBB80 = 0;
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&D_004F85C8, DBC_SERVER, 0) < 0) {
            DPRINT(D_002234F8 /* "libdbc: bind failed\n" */);
            return 0;
        }
        if (D_004F85C8.server) break;
        i = 0x10000;
        while (i--) {}
    }
    for (;;) {
        if (sceSifBindRpc(&D_004F85F0, DBC_SERVER_SEND2, 0) < 0) {
            DPRINT(D_002234F8 /* "libdbc: bind failed\n" */);
            return 0;
        }
        if (D_004F85F0.server) break;
        i = 0x10000;
        while (i--) {}
    }
    for (;;) {
        if (sceSifBindRpc(&D_004F8618, DBC_SERVER_SEND3, 0) < 0) {
            DPRINT(D_002234F8 /* "libdbc: bind failed\n" */);
            return 0;
        }
        if (D_004F8618.server) break;
        i = 0x10000;
        while (i--) {}
    }
    ver = sceDbcGetModVersion();
    if ((ver >> 8) != 3) {
        scePrintf(D_00223510 /* "libdbc: Module version mismatch " */);
        scePrintf(D_00223538 /* "[libdbc.a = %d.%d, dbcman.irx = %d.%d]\n" */, 3, 0, ver >> 8, ver & 0xFF);
        return 0;
    }
    sp.initCount = 1;
    sp.maxCount = 0x7F;
    D_004FBB80 = CreateSema(&sp);
    if (D_004FBB80 < 0) return 0;
    for (i = 15; i >= 0; i--) ((int *)&D_004FBB40)[i] = 0;
    DPRINT(D_00223560 /* "libdbc: SifDmaAddr %08x\n" */, &D_004FBAC0);
    sceDbcSetWorkAddr((int)&D_004FBAC0);
    D_0048B238 = 1;
    return 1;
}

int sceDbcSetWorkAddr(int addr);

void DPRINT(const char *fmt, ...);
