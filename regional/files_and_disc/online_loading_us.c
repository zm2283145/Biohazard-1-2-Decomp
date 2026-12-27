// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 US ONLY | regional > files_and_disc > online_loading_us.c */
/* While US File 1 loads a file online, the "now loading" picture stays up and the session's socket is still read. */
#include "common.h"

void SessionSocket_LockIfRunning(void);
void SessionSocket_UnlockIfRunning(void);
void SessionSocket_UpdateNow(void);
void flFlip(s32 wait);
void Loading_DrawPicture(void);

extern s32 gLoadingLocked;      /* the session's socket is locked for the load */
extern s32 gLoadingOnline;      /* an online load is under way */
extern s32 gLoadingNoPicture;   /* load without the picture */

/* Starts an online load and keeps the session's thread off the socket. */
void begin_online_loading(void) {
    gLoadingOnline = 1;
    if (gLoadingLocked == 0) {
        gLoadingLocked = 1;
        SessionSocket_LockIfRunning();
    }
}

/* Ends an online load and gives the socket back. */
void end_online_loading(void) {
    gLoadingOnline = 0;
    if (gLoadingLocked != 0) {
        gLoadingLocked = 0;
        SessionSocket_UnlockIfRunning();
    }
}

/* During an online load: shows the next frame with the picture, and reads the session's socket. */
void update_loading_screen(void) {
    if (gLoadingOnline != 0) {
        flFlip(0);
        if (gLoadingNoPicture == 0) {
            Loading_DrawPicture();
        }
        SessionSocket_UpdateNow();
    }
}