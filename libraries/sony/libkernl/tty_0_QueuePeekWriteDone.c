// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_QueuePeekWriteDone.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"
#define TTY_QUEUE_SIZE 256

typedef struct {
    int size;
    volatile int count;
    char *rp;
    char *wp;
    char buf[TTY_QUEUE_SIZE];
} Queue;

void QueuePeekWriteDone(Queue *queue);

// src: DW4 src/sony/libkernl/tty.c QueuePeekWriteDone
void QueuePeekWriteDone(Queue *queue)  {
    queue->count++;
    if (++queue->wp == queue->buf + queue->size) {
        queue->wp = queue->buf;
    }
}
