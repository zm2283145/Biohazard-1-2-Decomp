// cc: ee-gcc2.9-991111-01 -O2 -G0 -DASM_ROOT="asm/" -DVERSION_RAIDOU1
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_2.c */
/* From Raidou's decomp (raidou-decomp, used with the author's permission): src/shared/sdk/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "libgcc/common_10.h"
#include "sdk/libkernl/newlib_stat.h"
#include "libgcc/sdk_libgcc_2.h"
#include "libgcc/ps2asm_2.h"
#include "sdk/libkernl/sif_rpc_2.h"
#include "libgcc/sdk_libc.h"
#include "libgcc/sdk_libkernl_2.h"

sifRpcServerData_t *sceSifGetNextRequest(sifRpcDataQueue_t *queue);

void sceSifExecRequest(sifRpcServerData_t *server);

extern void sceSifExecRequest(sifRpcServerData_t *request);

sifRpcServerData_t *sceSifGetNextRequest(sifRpcDataQueue_t *queue);

void sceSifExecRequest(sifRpcServerData_t *server);

// src: RAIDOU src/shared/sdk/libkernl/sifrpc.c sceSifRpcLoop
void sceSifRpcLoop(sifRpcDataQueue_t *queue)  {
    sifRpcServerData_t *request;

    for (;;) {
        while ((request = sceSifGetNextRequest(queue)) != NULL) {
            sceSifExecRequest(request);
        }
        SleepThread();
    }
}
