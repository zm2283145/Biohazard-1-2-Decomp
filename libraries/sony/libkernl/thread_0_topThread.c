// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > thread_0_topThread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define TOP_THREAD_REQUESTS 512

extern enum ThreadRequestCommand {
    THREAD_REQUEST_WAKEUP,
    THREAD_REQUEST_ROTATE_READY_QUEUE,
    THREAD_REQUEST_SUSPEND
};

typedef struct {
    unsigned char command;
    unsigned char arg;
} ThreadRequest;

typedef struct {
    int readIndex;
    int writeIndex;
    ThreadRequest entries[TOP_THREAD_REQUESTS];
} ThreadRequestQueue;

int RotateThreadReadyQueue(int priority);

extern int topSema;

char D_0021A598[40] = "## internel error in libkernl.a!\n";

// src: DW4 src/sony/libkernl/thread.c topThread
void topThread(ThreadRequestQueue *queue)  {
    int i;
    for (;;) {
        WaitSema(topSema);
        i = queue->readIndex & (TOP_THREAD_REQUESTS - 1);
        queue->readIndex = i + 1;
        switch (queue->entries[i].command) {
        case THREAD_REQUEST_WAKEUP:
            WakeupThread(queue->entries[i].arg);
            break;
        case THREAD_REQUEST_ROTATE_READY_QUEUE:
            RotateThreadReadyQueue(queue->entries[i].arg);
            break;
        case THREAD_REQUEST_SUSPEND:
            SuspendThread(queue->entries[i].arg);
            break;
        default:
            kprintf(D_0021A598 /* "## internel error in libkernl.a!\n" */);
            break;
        }
    }
}
