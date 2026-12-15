// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdbc > libdbc_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define D_004F85C8 cd_base
#define D_004F8640 sif_buffer
#define sceDbcGetDeviceStatus func_00188FA0
#define sceDbcInitSocket func_00188EC0
#define sceDbcResetSocket func_00188F30
#include "sdk/libdbc/sif_rpc_types.h"
#define DBC_RPC_SIZE     0x280

extern SifRpcClientData D_004F85C8;

extern int D_004F8640[];

extern int sceSifCallRpc(void *cd, unsigned int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);

/* Debug printf, compiled out in the released game. */
void DPRINT(const char *fmt, ...);

extern char D_0022A148[];

/* Asks the IOP driver to initialize a socket; returns the driver's answer, or 0 when the call fails. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInitSocket
int sceDbcInitSocket(int a)  {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001315, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A148 /* "sceDbcInitSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

extern char D_0022A168[];

/* Asks the IOP driver to reset a socket; returns the driver's answer, or 0 when the call fails. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcResetSocket
int sceDbcResetSocket(int a)  {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001316, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A168 /* "sceDbcResetSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}

extern char D_0022A188[];

/* Asks the IOP driver for the state of a socket's device; returns the driver's answer, or 0 when the call fails. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDeviceStatus
int sceDbcGetDeviceStatus(int a)  {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001317, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A188 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}
