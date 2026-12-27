/* The PAL games' change between 50 and 60 Hz: the display set up again while the game runs. */
#include "common.h"
#include "system.h"

void flPS2DmaTerminate(void);
s32 flFlip(s32 wait);
void flPS2DeleteAllVramList(void);
void Gs_SetupDisplay(s32 mode, s32 depth, s32 field, s32 videoMode, s32 blend);
void Gs_ShowFrame(s32 a, s32 b);

/* Forgets every texture and block of the video memory, for the display to be set up again. */
void clear_vram_blocks(void) {
    s32 i;

    flPS2DeleteAllVramList();
    for (i = 0; i < 6; i++) {
        flMemset(&gVramBlocks[i], 0, sizeof(VramBlock));
    }
    gVramBlockCount = 0;
    flPs2State.vramNext = 0;
}

#ifdef VERSION_F2_PAL
void flPS2VramFullClear(void);
extern s32 gDisplayRestartDone;
extern s32 gRestartFrames;

void set_display_restart_done(s32 value) {
    gDisplayRestartDone = value;
}
#endif

/* Stops drawing, sets the display up in the given mode, and lets 20 frames pass before and after. */
void restart_display(s32 mode, s32 depth, s32 field, s32 videoMode, s32 blend) {
    s32 i;

    flPS2DmaTerminate();
#ifdef VERSION_F2_PAL
    flPS2VramFullClear();
    for (i = 0; i < 20; i++) {
        flFlip(0);
    }
    gRestartFrames = 2;
    flPS2DeleteAllVramList();
    clear_vram_blocks();
    Gs_SetupDisplay(mode, depth, field, videoMode, blend);
    Gs_ShowFrame(0, 1);
    flPS2VramFullClear();
    for (i = 0; i < 20; i++) {
        flFlip(0);
    }
#else
    for (i = 0; i < 20; i++) {
        flFlip(1);
    }
    flPS2DeleteAllVramList();
    clear_vram_blocks();
    Gs_SetupDisplay(mode, depth, field, videoMode, blend);
    Gs_ShowFrame(0, 1);
    for (i = 0; i < 20; i++) {
        flFlip(1);
    }
#endif
}
