// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | engine > memory cards > card_sockets_f2.c */
/* Opening the memory cards at start-up (MemcardInit): File 2's form of File 1's card_sockets_f1.c. */
#include "common.h"
#include "ver.h"
#include "sce.h"
#include "mcjob.h"

extern u8 gCardSocketBufsF2[][0x100]; /* each socket's buffer */
extern u8 gCardOpenClock[8];       /* the clock when the cards were opened */
s32 func_00180848(s32 mode);    /* File 2's own copy of sceMc2Init (libraries/sony/libmc2/run6_lib_mc2_f2.c), so it
                                   keeps the library's address name */

/* Clears the memory card work and opens a card socket for each port.
   File 2 only. */
void MemcardInit(void) {
    sceMc2SocketParam p;
    s32 i;
    McJob *mc = &MemcardWork;

    memset(mc, 0, sizeof(McJob));
    gCardSockets[0] = 0;
    MemcardWork.ports = 1;
    while (func_00180848(0) < 0) {
    }
    for (i = 0; i < mc->ports; i++) {
        p.type = 2;
        p.port = i + 2;
        p.slot = 0;
        gCardSockets[i] = sceMc2CreateSocket(&p, gCardSocketBufsF2[i]);
    }
    sceCdReadClock(gCardOpenClock);
}
