// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread_0_iRotateThreadReadyQueue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define iRotateThreadReadyQueue enqueue_deferred_ready_queue_rotation_for_priority_below_128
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

extern int topId;

extern int topSema;

extern ThreadRequestQueue topArg;

// src: DW4 src/sony/libkernl/thread.c iRotateThreadReadyQueue
int iRotateThreadReadyQueue(int priority)  {
    int i;
    if ((unsigned int)priority >= 128 || topId == 0) return -1;
    i = topArg.writeIndex & (TOP_THREAD_REQUESTS - 1);
    topArg.writeIndex = i + 1;
    topArg.entries[i].command = THREAD_REQUEST_ROTATE_READY_QUEUE;
    topArg.entries[i].arg = priority;
    iSignalSema(topSema);
    return priority;
}
