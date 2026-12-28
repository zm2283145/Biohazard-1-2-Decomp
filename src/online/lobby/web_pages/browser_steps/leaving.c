/* BOTH GAMES | online > lobby > web pages > browser steps > leaving.c */
/* NETWK.BIN: the browser's last steps: cancelling what runs, closing the page's objects and giving a result.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z52.c, src/lobby/f/lb_au.c, src/lobby/f/lb_z61.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Which step runs these (the end steps, BrowserState.step while BrowserState.mode is BMODE_END; PORTAL_END_*):
     1 BsQuit01_Push1   2 free_page_objects_on_quit
     3 release_page_for_quit (File 2 has Browser_LeaveRetry here, in browser_dialog_steps_f2.c)
   Step 0 is Browser_CloseAllDialogs in page_steps.c. The other functions here are called by those steps and by
   the frame. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "netwk_ver.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "online_lobby_decls.h"
#include "leaving_decls.h"

/* BsQuit01_Push1: lobby web browser, quit 01 push 1.
   Moves and draws every layer once more, so that its objects can close.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F7190
void BsQuit01_Push1(void) {
    BsWorkMove(BLAYER_BACK_IMAGE);
    TransSet(BsBgImgTrans);
    BsWorkMove(BLAYER_PAGE);
    TransSet(BsPageObjTrans);
    BsWorkMove(BLAYER_BARS);
    TransSet(BsHScrlBarTrans);
    TransSet(BsVScrlBarTrans);
    TransSet(BsTitleBarTrans);
    BsWorkMove(BLAYER_MENU);
    TransSet(BsToolMenuTrans);
    BsWorkMove(BLAYER_KEYBOARD);
    TransSet(BsSoftKbdTrans);
    BsWorkMove(BLAYER_BOX);
    TransSet(BsDialogTrans);
    BsWorkMove(BLAYER_POINTER);
    TransSet(BsCursorTrans);
    gBrowserState->step = PORTAL_END_FREE;
}

/* Frees the page's objects.
   File 1 JP/US + File 2 only.
   Both games. */
void free_page_objects_on_quit(void) {
    u16 i;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = (BrowserObj *)gBrowserWork->pageObj[i];

        if (obj == NULL) {
            break;
        }
        PageObj_Free(obj);
    }
    gBrowserState->step = PORTAL_END_FINISH;
}

/* Releases the page's textures and all the work objects and ends with result 1. Where page, which holds the reason of
   the end by now (To_QuitMain_Init), is 0 or 5, the end steps start again; for 0, unk6901C is set to 3 too.
   File 1 JP/US only.
   File 1 only. */
void release_page_for_quit(void) {
    release_page_textures();
    if (gBrowserLeaving != 0) {
        gBrowserLeaving = 3;
    }
    BrowserWork_InitFreeList();
    switch (gBrowserState->page) {
    case 0:
        gBrowserWork->unk6901C = 3;
        gBrowserState->mode = BMODE_END;
        gBrowserState->step = PORTAL_END_START;
        break;
    case 5:
        gBrowserState->mode = BMODE_END;
        gBrowserState->step = PORTAL_END_START;
        break;
    }
    gBrowserResult = BROWSER_DONE;
}

/* To_ReqCancelWait: web browser, go to step request cancel wait.
   Cancels all requests and goes to step step, which waits until they are. For the 30 frames after a page set its style
   (styleWait) only steps 0xB to 0xF may do it.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FD2C0
void To_ReqCancelWait(int step, int b, int c) {
    switch ((s8)step) {
    default:
        if (gBrowserState->styleWait != 0) {
            break;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {      /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        /* falls through */
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
        BsRequestCancelAll();
        gBrowserState->step = step;
        break;
    }
}

/* Leaves the browser with a result (BROWSER_*).
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_LeaveWithResult(s8 result) {
    gBrowserResult = result;
    gBrowserState->mode = BMODE_DONE;
    gBrowserState->step = 0;
    gBrowserState->sub = 0;
}
