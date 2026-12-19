/* BOTH GAMES | online > lobby > web pages > browser steps > leaving.c */
/* NETWK.BIN: the browser's last steps: cancelling what runs, closing the page's objects and giving a result.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z52.c, src/lobby/f/lb_au.c, src/lobby/f/lb_z61.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Which step runs these (the end steps, BrowserState.step while BrowserState.mode is BMODE_END; PORTAL_END_*):
     1 move_layers_before_quit   2 free_page_objects_on_quit
     3 release_page_for_quit (File 2 has Browser_LeaveRetry here, in browser_dialog_steps_f2.c)
   Step 0 is reset_page_object_states in page_steps.c. The other functions here are called by those steps and by
   the frame. */
#define gBrowserState D_0023C090

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "netwk_ver.h"

void BsWorkMove(s32 layer);
void TransSet(void (*fn)(void));
void BsBgImgTrans(void);
void BsPageObjTrans(void);
void BsHScrlBarTrans(void);
void BsVScrlBarTrans(void);
void BsTitleBarTrans(void);
void BsToolMenuTrans(void);
void BsSoftKbdTrans(void);
void BsDialogTrans(void);
void BsCursorTrans(void);
extern s32 gBrowserResult;              /* the browser's result: BROWSER_* */
extern u8 D_0023C0BC;
void release_page_textures(void);
void link_browser_free_node_pool(void);
void BsRequestCancelAll();

/* Moves and draws every layer once more, so that its objects can close.
   Both games. */
// src: MH1 0x005F7190
void move_layers_before_quit(void) {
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
   Both games. */
void free_page_objects_on_quit(void) {
    u16 i;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = (BrowserObj *)D_0023C08C->pageObj[i];

        if (obj == NULL) {
            break;
        }
        PageObj_Free(obj);
    }
    gBrowserState->step = PORTAL_END_FINISH;
}

/* Releases the page's textures and all the work objects and ends with result 1. Where page, which holds the reason of
   the end by now (To_QuitMain_Init), is 0 or 5, the end steps start again; for 0, unk6901C is set to 3 too.
   File 1 only. */
void release_page_for_quit(void) {
    release_page_textures();
    if (D_0023C0BC != 0) {
        D_0023C0BC = 3;
    }
    link_browser_free_node_pool();
    switch (gBrowserState->page) {
    case 0:
        D_0023C08C->unk6901C = 3;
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
   Both games. */
// src: MH1 0x005FD2C0
void To_ReqCancelWait(int step, int b, int c) {
    switch ((s8)step) {
    default:
        if (gBrowserState->styleWait != 0) {
            break;
        }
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
   Both games. */
void Browser_LeaveWithResult(s8 result) {
    gBrowserResult = result;
    gBrowserState->mode = BMODE_DONE;
    gBrowserState->step = 0;
    gBrowserState->sub = 0;
}
