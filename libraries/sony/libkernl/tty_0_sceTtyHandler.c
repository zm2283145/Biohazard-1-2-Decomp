// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > tty_0_sceTtyHandler.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

#define DECI2_READ 1
#define DECI2_READDONE 2
#define DECI2_WRITE 3
#define DECI2_WRITEDONE 4
#define TTY_BUFSZ 320
#define TTY_MAX_DATA 256
#define TTY_QUEUE_SIZE 256

typedef struct {
    unsigned short len;
    unsigned short rsvd;
    unsigned short proto;
    unsigned char source;
    unsigned char destination;
} sceDeci2Hdr;

typedef struct {
    sceDeci2Hdr hdr;
    u_int reserved;
    char data[TTY_MAX_DATA];
} TtyPacket;

typedef struct {
    int size;
    volatile int count;
    char *rp;
    char *wp;
    char buf[TTY_QUEUE_SIZE];
} Queue;

typedef struct {
    volatile int s;
    volatile u_int wlen;
    volatile u_int rlen;
    volatile int writing;
    u_char *wptr;
    u_char *rptr;
    Queue *queue;
} TtyInfo;

void QueuePeekWriteDone(Queue *queue);

void sceTtyHandler(int event, int param, TtyInfo *ti);

void QueuePeekWriteDone(Queue *queue);

char D_0021A5D0[40] = "TTY: packet size larger than expect\n";

char D_0021A5F8[24] = "TTY: receive error";

char D_0021A610[24] = "TTY: send err %d\n";

char D_0021A628[24] = "TTY: err ti->wlen=%08x\n";

// src: DW4 src/sony/libkernl/tty.c sceTtyHandler
void sceTtyHandler(int event, int param, TtyInfo *ti)  {
    int n;
    TtyPacket *packet;

    switch (event) {
    case DECI2_READ:
    case DECI2_READDONE:
        if (param != 0) {
            if (ti->rlen + param > TTY_BUFSZ) {
                kprintf(D_0021A5D0 /* "TTY: packet size larger than expect\n" */);
            }
            if ((param = sceDeci2ExRecv(ti->s, &ti->rptr[ti->rlen], param)) < 0) {
                kprintf(D_0021A5F8 /* "TTY: receive error" */);
            }
            ti->rlen += param;
        } else {
            packet = (TtyPacket *)ti->rptr;
            for (param = sizeof(sceDeci2Hdr) + sizeof(u_int); param < packet->hdr.len; param++) {
                *ti->queue->wp = ti->rptr[param];
                QueuePeekWriteDone(ti->queue);
            }
            ti->rlen = 0;
        }
        break;
    case DECI2_WRITE:
        if ((n = sceDeci2ExSend(ti->s, ti->wptr, ti->wlen)) < 0) {
            kprintf(D_0021A610 /* "TTY: send err %d\n" */, n);
            ti->writing = 0;
        } else {
            ti->wptr += n;
            ti->wlen -= n;
        }
        break;
    case DECI2_WRITEDONE:
        if (ti->wlen != 0) {
            kprintf(D_0021A628 /* "TTY: err ti->wlen=%08x\n" */, ti->wlen);
        }
        ti->writing = 0;
        break;
    }
}
