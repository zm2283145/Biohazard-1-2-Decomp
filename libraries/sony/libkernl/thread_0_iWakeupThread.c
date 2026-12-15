// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread_0_iWakeupThread.c */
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

int iWakeupThread(int thread) __asm__("interrupt_wakeup_thread_or_defer_current_thread_candidate");

int _iWakeupThread__as_iWakeupThread(int thread) __asm__("iWakeupThread");

int _iWakeupThread__as_iWakeupThread(int thread);

extern int topId;

extern int topSema;

extern ThreadRequestQueue topArg;

static inline int iGetThreadId(void)  {
    int thread;
    __asm__("li $3,-47\n\tsyscall\n\tmove %0,$2" : "=r"(thread) : : "$2", "$3", "memory");
    return thread;
}

// src: DW4 src/sony/libkernl/thread.c iWakeupThread
int iWakeupThread(int thread)  {
    int self = iGetThreadId();
    int i;
    if (self != thread) return _iWakeupThread__as_iWakeupThread(thread);
    if ((unsigned int)self >= 256 || topId == 0) return -1;
    i = topArg.writeIndex & (TOP_THREAD_REQUESTS - 1);
    topArg.writeIndex = i + 1;
    topArg.entries[i].command = THREAD_REQUEST_WAKEUP;
    topArg.entries[i].arg = self;
    iSignalSema(topSema);
    return self;
}
