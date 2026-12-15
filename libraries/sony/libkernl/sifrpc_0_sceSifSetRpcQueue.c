// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifSetRpcQueue.c */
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

// src: DW4 src/sony/libkernl/sifrpc.c sceSifSetRpcQueue
void sceSifSetRpcQueue(sceSifQueueData *queue, int key)  {
    sceSifQueueData *last;

    DIntr();
    queue->key = key;
    queue->active = 0;
    queue->link = 0;
    queue->start = 0;
    queue->end = 0;
    queue->next = 0;
    if (_data_table.active_queue == 0) {
        _data_table.active_queue = queue;
    } else {
        last = _data_table.active_queue;
        while (last->next != 0) {
            last = last->next;
        }
        last->next = queue;
    }
    EIntr();
}
