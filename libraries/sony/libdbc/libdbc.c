// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdbc > libdbc.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004F85C8 cd_base
#define D_004F85F0 cd_send_data2
#define D_004F8618 cd_send_data3
#define D_004F8640 sif_buffer
#define D_004F88C0 sif_buffer2
#define D_004F99C0 sif_buffer3
#define D_004FBAC0 sif_dma_buf
#define D_004FBB40 link_state_table
#define D_004FBB80 sema_id
#ifdef VERSION_F2
#define D_00223600 D_0022A148
#define D_00223620 D_0022A168
#endif
#include "sdk/libdbc/ee_kernel_types.h"
#include "sdk/libdbc/sif_rpc_types.h"
#define DBC_RPC_SIZE     0x280

typedef struct { void *f0; void *f4; void *f8; void *fC; void *f10; } DbcHdr;

typedef struct {
    DbcHdr h;
    char name[16];
    int ret;
    int a;
    int b;
} DbcSock;

typedef struct { int x0, x4, x8, xC; unsigned char sdata[0x200]; unsigned char rdata[0x200]; int x410; } DbcSR;

typedef struct { int x0, x4, x8; unsigned char data[0x200]; int x20C; } DbcSD;

typedef struct { int x0, x4, x8; unsigned char data[0x1084]; } DbcSD2;

typedef struct { int x0, x4, x8; unsigned char data[0x2084]; } DbcSD3;

typedef struct { int x0, x4, x8; unsigned char data[0x200]; int x20C; } DbcRD;

typedef struct { unsigned char b[64]; } Blk64;

int D_002122B8 = 0;

extern SifRpcClientData D_004F85C8;

extern SifRpcClientData D_004F85F0;

extern SifRpcClientData D_004F8618;

extern int D_004F8640[];

extern DbcSD2 D_004F88C0;

extern DbcSD3 D_004F99C0;

extern Blk64 D_004FBAC0;

extern Blk64 D_004FBB40;

extern int D_004FBB80;

extern int DIntr(void);

extern int EIntr(void);

extern void SyncDCache(void *, void *);

extern int sceSifCallRpc(void *cd, unsigned int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);

extern int sceSifCheckStatRpc(void *);

int sceDbcGetModVersion(void);

int sceDbcSetWorkAddr(int addr);

void DPRINT(const char *fmt, ...);

/* Returns the dbcman.irx module version (major << 8 | minor). */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetModVersion
int sceDbcGetModVersion(void)  {
    sceSifCallRpc(&D_004F85C8, 0x80001363, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0);
    return D_004F8640[0];
}

/* Shutdown: if initialised, clears the flag and deletes the semaphore (if valid); returns 1, else 0. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcEnd
int sceDbcEnd(void)  {
    if (D_002122B8 == 0) return 0;
    D_002122B8 = 0;
    if (D_004FBB80 >= 0) DeleteSema(D_004FBB80);
    return 1;
}

const char D_00223580[] = "sceDbcSetWorkAddr: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSetWorkAddr
int sceDbcSetWorkAddr(int addr)  {
    D_004F8640[1] = addr;
    if (sceSifCallRpc(&D_004F85C8, 0x80001304, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223580 /* "sceDbcSetWorkAddr: rpc error\n" */);
        return 0;
    }
    return D_004F8640[0];
}

const char D_002235A0[] = "sceDbcCreateSocket: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcCreateSocket
int sceDbcCreateSocket(DbcSock *s, int a, int b)  {
    int i;
    DbcSock *p;
    if (D_002122B8 == 0) return 0;
    p = (DbcSock *)D_004F8640;
    p->h.f0 = s->h.f0;
    p->a = a;
    p->h.f4 = s->h.f4;
    p->b = b;
    p->h.f8 = s->h.f8;
    p->h.fC = s->h.fC;
    p->h.f10 = s->h.f10;
    for (i = 0; i < 16; i++) p->name[i] = s->name[i];
    if (sceSifCallRpc(&D_004F85C8, 0x80001301, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_002235A0 /* "sceDbcCreateSocket: rpc error\n" */);
        return 0;
    }
    return p->ret;
}

const char D_002235C0[] = "sceDbcDeleteSocket: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcDeleteSocket
int sceDbcDeleteSocket(int a)  {
    if (D_002122B8 == 0) return 0;
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001302, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_002235C0 /* "sceDbcDeleteSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

const char D_002235E0[] = "sceDbcGetDepNumber: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDepNumber
int sceDbcGetDepNumber(int sock)  {
    SyncDCache(&D_004FBAC0, (char *)&D_004FBAC0 + 0x80);
    DIntr();
    D_004FBB40 = D_004FBAC0;
    EIntr();
    if (((int *)&D_004FBB40)[sock] != 1) return -12;
    D_004F8640[0] = sock;
    if (sceSifCallRpc(&D_004F85C8, 0x80001303, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_002235E0 /* "sceDbcGetDepNumber: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

/* Socket state: 1 if socket `sock` is connected, else 3. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetConnection
int sceDbcGetConnection(int sock)  {
    SyncDCache(&D_004FBAC0, (char *)&D_004FBAC0 + 0x80);
    DIntr();
    D_004FBB40 = D_004FBAC0;
    EIntr();
    return ((int *)&D_004FBB40)[sock] == 1 ? 1 : 3;
}

const char D_00223600[] = "sceDbcInitSocket: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInitSocket
int sceDbcInitSocket(int a)  {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001315, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223600 /* "sceDbcInitSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

const char D_00223620[] = "sceDbcResetSocket: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcResetSocket
int sceDbcResetSocket(int a)  {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001316, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223620 /* "sceDbcResetSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

/* sceDbcGetDeviceStatus (by its message) */
const char D_00223640[] = "sceDbcGetDeviceStatus: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDeviceStatus
int sceDbcGetDeviceStatus(int a)  {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001317, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223640 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

/* RPC 0x1D; reuses the GetDeviceStatus error message. */

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSearchPortSpecific
int sceDbcSearchPortSpecific(int *p)  {
    D_004F8640[2] = 2;
    D_004F8640[4] = p[2];
    D_004F8640[5] = p[3];
    if (sceSifCallRpc(&D_004F85C8, 0x8000131D, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223640 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return -1;
    }
    return D_004F8640[1];
}

const char D_00223668[] = "sceDbcSRData: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSRData
int sceDbcSRData(int a, int b, int *slen, unsigned char *sdata, int *rlen, unsigned char *rdata)  {
    DbcSR *p = (DbcSR *)D_004F8640;
    int i;
    p->x0 = a;
    p->x4 = b;
    p->x8 = *slen;
    p->xC = *rlen;
    for (i = 0; i < *slen; i++) p->sdata[i] = sdata[i];
    if (sceSifCallRpc(&D_004F85C8, 0x80001318, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223668 /* "sceDbcSRData: rpc error\n" */);
        return 0;
    }
    if (p->x410 >= 0) {
        *slen = p->x8;
        *rlen = p->xC;
        for (i = 0; i < p->xC; i++) rdata[i] = p->rdata[i];
    }
    return p->x410;
}

const char D_00223688[] = "sceDbcSendData: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSendData
int sceDbcSendData(int a, int b, int *len, unsigned char *in)  {
    DbcSD *p;
    int i;
    WaitSema(D_004FBB80);
    p = (DbcSD *)D_004F8640;
    p->x0 = a;
    p->x4 = b;
    p->x8 = *len;
    for (i = 0; i < *len; i++) p->data[i] = in[i];
    if (sceSifCallRpc(&D_004F85C8, 0x80001319, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223688 /* "sceDbcSendData: rpc error\n" */);
        SignalSema(D_004FBB80);
        return 0;
    }
    if (p->x20C >= 0) *len = p->x8;
    SignalSema(D_004FBB80);
    return p->x20C;
}

const char D_002236A8[] = "libdbc: SendData2 data length too long [%d]\n";

const char D_002236D8[] = "dbcman : SendData2 BUSY\n";

const char D_002236F8[] = "sceDbcSendData2: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSendData2
int sceDbcSendData2(int a, int b, int *len, unsigned char *in)  {
    DbcSD2 *p;
    int i;
    if (*len > 0x1080) {
        DPRINT(D_002236A8 /* "libdbc: SendData2 data length too long [%d]\n" */, *len);
        return 0;
    }
    WaitSema(D_004FBB80);
    p = &D_004F88C0;
    p->x0 = a;
    p->x4 = b;
    p->x8 = *len;
    for (i = 0; i < *len; i++) p->data[i] = in[i];
    if (sceSifCheckStatRpc(&D_004F85F0) == 1) {
        DPRINT(D_002236D8 /* "dbcman : SendData2 BUSY\n" */);
        SignalSema(D_004FBB80);
        return 0;
    }
    if (sceSifCallRpc(&D_004F85F0, 0x8000131B, 1, &D_004F88C0, 0x1090, &D_004F88C0, 0x1090, 0, 0) < 0) {
        DPRINT(D_002236F8 /* "sceDbcSendData2: rpc error\n" */);
        SignalSema(D_004FBB80);
        return 0;
    }
    SignalSema(D_004FBB80);
    return 1;
}

const char D_00223718[] = "libdbc: SendData3 data length too long\n";

const char D_00223740[] = "dbcman : SendData3 BUSY\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSendData3
int sceDbcSendData3(int a, int b, int *len, unsigned char *in, void *endf)  {
    DbcSD3 *p;
    int i;
    if (*len > 0x2080) {
        DPRINT(D_00223718 /* "libdbc: SendData3 data length too long\n" */);
        return 0;
    }
    WaitSema(D_004FBB80);
    p = &D_004F99C0;
    p->x0 = a;
    p->x4 = b;
    p->x8 = *len;
    for (i = 0; i < *len; i++) p->data[i] = in[i];
    if (sceSifCheckStatRpc(&D_004F8618) == 1) {
        DPRINT(D_00223740 /* "dbcman : SendData3 BUSY\n" */);
        SignalSema(D_004FBB80);
        return 0;
    }
    if (sceSifCallRpc(&D_004F8618, 0x8000131C, 1, &D_004F99C0, 0x2090, &D_004F99C0, 0x2090, endf, 0) < 0) {
        SignalSema(D_004FBB80);
        return 0;
    }
    SignalSema(D_004FBB80);
    return 1;
}

const char D_00223760[] = "sceDbcReceiveData: rpc error\n";

// src: SYPHON src/lib/libdbc/libdbc.c sceDbcReceiveData
int sceDbcReceiveData(int a, int b, int *len, unsigned char *out)  {
    DbcRD *p = (DbcRD *)D_004F8640;
    int i;
    p->x0 = a;
    p->x4 = b;
    p->x8 = *len;
    if (sceSifCallRpc(&D_004F85C8, 0x8000131A, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223760 /* "sceDbcReceiveData: rpc error\n" */);
        return 0;
    }
    if (p->x20C >= 0) {
        *len = p->x8;
        for (i = 0; i < p->x8; i++) out[i] = p->data[i];
    }
    return p->x20C;
}

/* Debug printf, compiled out in retail. */
// src: SYPHON src/lib/libdbc/libdbc.c DPRINT
void DPRINT(const char *fmt, ...)  {
}
