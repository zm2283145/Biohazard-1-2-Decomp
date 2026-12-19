// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | engine > memory cards > card_sockets_f1.c */
/* Opening the memory cards at start-up (MemcardInit): a libmc2 socket for each port, then reads the clock. */
#include "sce.h"
#include "mcjob.h"

extern u8 gCardSocketBufs[][0x100];  /* each socket's buffer */
extern u8 gCardOpenClock[8];        /* the clock when the cards were opened */

/* Clears the memory card work and opens a card socket for each port.
   File 1 only. */
void MemcardInit(void) {
    sceMc2SocketParam p;
    s32 i;
    McJob *mc = &MemcardWork;

    memset(mc, 0, sizeof(McJob));
    MemcardWork.ports = 1;
    while (sceMc2Init(0) < 0) {
    }
    for (i = 0; i < mc->ports; i++) {
        p.type = 2;
        p.port = i + 2;
        p.slot = 0;
        gCardSockets[i] = sceMc2CreateSocket(&p, gCardSocketBufs[i]);
    }
    sceCdReadClock(gCardOpenClock);
}
