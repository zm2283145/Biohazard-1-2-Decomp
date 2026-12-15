// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__search_svdata.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

// src: DW4 src/sony/libkernl/sifrpc.c _search_svdata
sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *state)  {
    sceSifQueueData *queue;
    sceSifServeData *serve;

    for (queue = state->active_queue; queue != 0; queue = queue->next) {
        for (serve = queue->link; serve != 0; serve = serve->link) {
            if (serve->command == sid) {
                return serve;
            }
        }
    }
    return 0;
}
