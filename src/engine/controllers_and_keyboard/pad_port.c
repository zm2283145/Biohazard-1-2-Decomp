/* BOTH GAMES | engine > controllers and keyboard > pad_port.c */
/* Closing the controller socket and ending Sony's libpad2 and libdbc.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/pad_port.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gPadPort ps2slot
#define Pad_EndLibs PADDeviceDestroy

#include "capcom/common_9.h"
#include "capcom/image.h"
#include "capcom/padio.h"
#include "capcom/pad_2.h"
#include "capcom/texture.h"
#include "capcom/libm.h"
/* match: -O4 is the donor's setting for this file; not re-tried at another level in the review. */
#pragma optimization_level 4

extern PadPort gPadPort[];

/* Closes the socket, then libpad2 and libdbc.
   Both games. */
// src: MH2 0x0018B7B0
void Pad_EndLibs(void) {
    PadPort *padPort = (PadPort *)gPadPort;

    if (padPort->state != 0) {
        scePad2DeleteSocket(padPort->socket);
    }
    scePad2End();
    sceDbcEnd();
}
