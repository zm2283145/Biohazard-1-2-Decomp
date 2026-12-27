/* BOTH GAMES | engine > starting up > main.c */
/* The game's main(), called by crt0 (_start) after kernel setup. */
#include "sce.h"

extern char cng_netAQ[];   /* boot path: argv[0] */
#ifdef VERSION_F2_PAL
extern char gBootArguments[3][0x40];   /* the program's first three arguments */
#endif
extern u16 gFrameCounter;     /* frame counter */
extern s32 *CurDevice;
extern s8 MyEtherInitMode;

void init_boot_graphics_and_image(void);   /* system init: graphics, IOP modules, ... */
void run_system_frame_step(void);   /* per-frame work */
s32 CpInetTcpConnected(void);
s32 CpInetInterfaceProblem(s32 a, s32 b);

/* Sets the system up, then runs one frame step after another; while online it checks the connection every 32 frames.
   Both games. */
// src: MH1-SYM 0x0022FDD0
s32 main(s32 argc, char **argv) {
#ifdef VERSION_F2_PAL
    s32 i;

    if (argc > 0) {
        for (i = 0; i < argc; i++) {
            if (i >= 3) {
                break;
            }
            strcpy(gBootArguments[i], argv[i]);
        }
    }
#else
    if (argc > 0) {
        strcpy(cng_netAQ, argv[0]);
    }
#endif
#ifndef VERSION_F2_PAL   /* its first frame step does this */
    init_boot_graphics_and_image();
#endif
    while (1) {
        run_system_frame_step();
#ifndef VERSION_F1_PAL   /* PAL File 1 has no online game */
        if (!CpInetTcpConnected()) {
            continue;
        }
        if (gFrameCounter & 0x1F) {
            continue;
        }
        CpInetInterfaceProblem(*CurDevice, MyEtherInitMode == 1);
#endif
    }
}
