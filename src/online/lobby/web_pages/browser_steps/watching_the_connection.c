/* BOTH GAMES | online > lobby > web pages > browser steps > watching_the_connection.c */
/* NETWK.BIN: the browser watching for the network connection going away.

   Browser_CheckConnection is not in a step table: Browser_RunFrame calls it each frame (frame.c). */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_ver.h"
#include "sce.h"
#include "online_connection_decls.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "watching_the_connection_decls.h"


void To_ReqCancelWait(s32);
void To_NetErrorDialog(s32);

/* Unless the login is being saved: starts leaving the browser when that was asked for; else, the first time the
   network fails (CpInetGetStatus gives 1 or 2) and the browser was not opened on the lobby server's own address
   (lbs://): in top mode 0 cancels the request or puts up the error dialog, as the load state asks; in top mode 1
   cancels all requests and goes to step 6 (from step 5), or else ends the browser with result -1. File 2 does all
   this only in the browser's mode 1.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_CheckConnection(void) {
    if (gBrowserSub->dlgMode != 4 && BY_GAME(1, gBrowserState->mode == BMODE_RUN)) {
        if (gBrowserLeaving != 0) {
            Browser_StartLeaving();
            return;
        }
        if (gBrowserWork->netError == 0) {
            switch (CpInetGetStatus()) {
            case 1:
            case 2:
                gBrowserWork->netError = 1;
#if defined(VERSION_F2) && !defined(NETFRONT_REGIONAL)
                f2_D_0024B324 = 0;
#endif
                if (strncmp((char *)gBrowserWork->startUrl, gOwnPagePrefix, strlen(gOwnPagePrefix)) != 0) {
                    gBrowserWork->endReason = 1;
                    gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
#ifdef VERSION_F2
                    gBrowserWork->tries = 2;
#endif
                    switch (gBrowserTopMode) {
                    case 0:
                        if (BY_GAME(1, gBrowserAwaitingAnswer != 0) && gBrowserState->page == PAGE_LOAD_REQUESTED) {
                            To_ReqCancelWait(PAGE_STEP_WAIT_REQ);
                        } else if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                            To_ReqCancelWait(PAGE_STEP_IMAGES);
                        } else {
                            To_NetErrorDialog(0);
                            gBrowserSub->dlgCursor = 1;
                        }
                        break;
                    case 1:
                        if (gBrowserState->step == PAGE_STEP_DIALOG) {
                            BsRequestCancelAll();
                            gBrowserState->mode = BMODE_RUN;
                            gBrowserState->step = PAGE_STEP_RESHOW;
                        } else {
                            gBrowserResult = -1;
                            gBrowserState->mode = BMODE_DONE;
                        }
                        break;
                    }
                }
                break;
            case 0:
            case 3:
                break;
            }
        }
    }
}
