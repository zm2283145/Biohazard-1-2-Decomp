/* BOTH GAMES | online > lobby > web pages > drawing > draw_list.c */
/* NETWK.BIN: the list of what is drawn this frame.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c. */
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "draw_list_decls.h"

extern void (*gDrawCallbacks[])(void);

/* Empties the list of draw callbacks.
   File 1 JP/US + File 2 only.
   Both games. */
void TransReset(void) {
    s32 i;

    gDrawCallbackCount = 0;
    gDrawCallbackSpare = 0;
    for (i = 127; i >= 0; i--) {
        gDrawCallbacks[i] = 0;
    }
}

/* Adds a draw callback to the list (up to 0x80) unless it is there already.
   File 1 JP/US + File 2 only.
   Both games. */
void TransSet(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < gDrawCallbackCount; i++) {
        if (gDrawCallbacks[i] == fn) {
            return;
        }
    }
    if (gDrawCallbackCount != 0x80) {
        gDrawCallbacks[gDrawCallbackCount] = fn;
        gDrawCallbackCount++;
    }
}
