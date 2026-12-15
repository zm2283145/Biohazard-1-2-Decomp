// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_sceTtyWrite.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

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

extern TtyInfo tinfo;

extern u_char wbuf[TTY_BUFSZ];

// src: DW4 src/sony/libkernl/tty.c sceTtyWrite
int sceTtyWrite(char *buf, int n)  {
    int written = 0;
    int datalen = 0;
    int intr;
    TtyPacket *packet;
    char *data;

    if (tinfo.writing) {
        return -1;
    }
    intr = DIntr();
    tinfo.writing = 1;
    tinfo.wptr = UNCACHED(wbuf);
    packet = (TtyPacket *)tinfo.wptr;
    data = packet->data;
    while (n--) {
        if (*buf == '\n') {
            *data++ = '\r';
            datalen++;
            if (datalen >= TTY_MAX_DATA) {
                break;
            }
        }
        *data++ = *buf++;
        datalen++;
        written++;
        if (datalen >= TTY_MAX_DATA) {
            break;
        }
    }
    tinfo.wlen = sizeof(sceDeci2Hdr) + sizeof(u_int) + datalen;
    packet->hdr.len = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.s, packet->hdr.destination) < 0) {
        tinfo.writing = 0;
        if (intr) {
            EIntr();
        }
        return -1;
    }
    while (tinfo.writing) {
        sceDeci2Poll(tinfo.s);
    }
    if (intr) {
        EIntr();
    }
    return written;
}
