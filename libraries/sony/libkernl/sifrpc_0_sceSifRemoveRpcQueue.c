// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifRemoveRpcQueue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _data_table D_0023EEC0
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifRpcState _data_table;

// src: DW4 src/sony/libkernl/sifrpc.c sceSifRemoveRpcQueue
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *queue)  {
    sceSifQueueData *q;

    DIntr();
    if ((q = _data_table.active_queue) == queue) {
        _data_table.active_queue = q->next;
    } else {
        while (q != 0) {
            if (q->next == queue) {
                q->next = queue->next;
                break;
            }
            q = q->next;
        }
    }
    EIntr();
    return q;
}
