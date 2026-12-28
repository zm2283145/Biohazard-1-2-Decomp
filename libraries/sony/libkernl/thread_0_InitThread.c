// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > thread_0_InitThread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _StartThread StartThread
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define TOP_THREAD_STACK_SIZE 1024
#define TOP_THREAD_REQUESTS 512

typedef struct {
    unsigned char command;
    unsigned char arg;
} ThreadRequest;

typedef struct {
    int readIndex;
    int writeIndex;
    ThreadRequest entries[TOP_THREAD_REQUESTS];
} ThreadRequestQueue;

extern int topId[];

extern char stack[TOP_THREAD_STACK_SIZE];

extern int topSema;

extern ThreadRequestQueue topArg;

void topThread(ThreadRequestQueue *queue);

// src: DW4 src/sony/libkernl/thread.c InitThread
int InitThread(void)  {
    struct ThreadParam thread;
    struct SemaParam sema;
    if (topId[0] > 0) return -1;
    sema.initCount = 0;
    sema.maxCount = 255;
    topSema = CreateSema(&sema);
    if (topSema < 0) return -1;
    thread.entry = (void (*)(void *))topThread;
    thread.stack = stack;
    thread.stackSize = TOP_THREAD_STACK_SIZE;
    thread.gpReg = _gp;
    thread.initPriority = 0;
    topId[0] = CreateThread(&thread);
    if (topId[0] < 0) {
        DeleteSema(topSema);
        return -1;
    }
    topArg.readIndex = 0;
    topArg.writeIndex = 0;
    _StartThread(topId[0], &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId[0];
}

int topId[2] = {
    0, 0,
};
