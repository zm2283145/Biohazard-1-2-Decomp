// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifRemoveRpc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

// src: DW4 src/sony/libkernl/sifrpc.c sceSifRemoveRpc
sceSifServeData *sceSifRemoveRpc(sceSifServeData *serve, sceSifQueueData *queue)  {
    sceSifServeData *s;

    DIntr();
    s = queue->link;
    if (s == serve) {
        queue->link = s->link;
    } else {
        while (s != 0) {
            if (s->link == serve) {
                s->link = serve->link;
                break;
            }
            s = s->link;
        }
    }
    EIntr();
    return s;
}
