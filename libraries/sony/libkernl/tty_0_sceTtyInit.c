// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_sceTtyInit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

#define DECI2_NODE_EE 'E'
#define DECI2_NODE_HOST 'H'
#define PROTO_TTYP 0x210
#define TTY_BUFSZ 320
#define TTY_MAX_DATA 256
#define TTY_QUEUE_SIZE 256
#define UNCACHED(p) ((u_char *)((u_int)(p) | 0x20000000))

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

Queue *QueueInit(int size);

void sceTtyHandler(int event, int param, TtyInfo *ti);

extern TtyInfo tinfo;

extern u_char wbuf[TTY_BUFSZ];

extern u_char rbuf[TTY_BUFSZ];

Queue *QueueInit(int size);

void sceTtyHandler(int event, int param, TtyInfo *ti);

// src: DW4 src/sony/libkernl/tty.c sceTtyInit
int sceTtyInit(void)  {
    TtyPacket *packet;

    FlushCache(0);
    if ((tinfo.s = sceDeci2Open(PROTO_TTYP, &tinfo, (void *)sceTtyHandler)) < 0) {
        return 0;
    }
    tinfo.writing = 0;
    tinfo.wlen = 0;
    tinfo.rlen = 0;
    tinfo.rptr = UNCACHED(rbuf);
    tinfo.wptr = UNCACHED(wbuf);
    packet = (TtyPacket *)tinfo.wptr;
    packet->hdr.proto = PROTO_TTYP;
    packet->hdr.source = DECI2_NODE_EE;
    packet->hdr.destination = DECI2_NODE_HOST;
    packet->hdr.rsvd = 0;
    packet->reserved = 0;
    tinfo.queue = QueueInit(TTY_QUEUE_SIZE);
    return 1;
}
