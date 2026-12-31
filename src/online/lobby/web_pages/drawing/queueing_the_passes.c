/* BOTH GAMES | online > lobby > web pages > drawing > queueing_the_passes.c */
/* NETWK.BIN: queues the browser's draw layers for one frame.

   The browser draws in layers, back to front: the page's background picture, the page's objects, the scroll bars and
   the title bar, the tool menu, the soft keyboard, then the dialog box and the pointer. MoveAndTransSet (Capcom's name:
   "move the work, set the transfer") is called once a frame by the steps that show the page; it queues the layers that
   apply, each as a transfer task (TransSet) after BsWorkMove has chosen its layer. */

#include "common.h"
#include "capcom/browser.h"
#include "capcom/render_state.h"
#include "netwk_browser.h"
#include "online_lobby_web_pages_drawing_decls.h"


/* The layers, as BsWorkMove takes them (0 behind everything). */
#define LAYER_BACKGROUND 0
#define LAYER_PAGE_OBJECTS 1
#define LAYER_BARS 2            /* the scroll bars and the title bar */
#define LAYER_TOOL_MENU 3
#define LAYER_SOFT_KEYBOARD 4
#define LAYER_DIALOG 6
#define LAYER_POINTER 8

/* Each frame: sets the background colour (the page's own, or black while a dialog or fade has the screen) and
   queues the browser's draw layers in order: background, page objects, scroll bars and title, tool menu, soft keyboard,
   then the dialog box and the pointer. Only the dialog is queued while the browser was started with a mode, the page
   is not yet in and the screen is not fading out; only the dialog and the pointer while an end dialog is up (endReason
   above 0); only the dialog while firstPage is set.
   File 1 JP/US + File 2 only.
   Both games. */
void MoveAndTransSet(void) {
    s32 busy = gBrowserState->initMode;

    if (busy != 0 && gBrowserState->page != PAGE_LOAD_DONE && gBrowserState->fade >= 0) {
        BsSetRenderState(RS_BG_COLOR, 0xFF000000);
        BsWorkMove(LAYER_DIALOG);
        TransSet(&BsDialogTrans);
        return;
    }
    if (busy == 0) {
        BsSetRenderState(RS_BG_COLOR, gBrowserState->bgColor);
    } else if (gBrowserWork->dlgBoxKind == BDLG_KIND_NONE && gBrowserState->fade == 0) {
        BsSetRenderState(RS_BG_COLOR, gBrowserState->bgColor);
    } else {
        BsSetRenderState(RS_BG_COLOR, 0xFF000000);
    }
    if ((s8)gBrowserWork->endReason > 0) {
        BsWorkMove(LAYER_DIALOG);
        TransSet(&BsDialogTrans);
        BsWorkMove(LAYER_POINTER);
        TransSet(&BsCursorTrans);
        return;
    }
    if (gBrowserWork->firstPage != 0) {
        BsWorkMove(LAYER_DIALOG);
        TransSet(&BsDialogTrans);
        return;
    }
    BsWorkMove(LAYER_BACKGROUND);
    TransSet(&BsBgImgTrans);
    BsWorkMove(LAYER_PAGE_OBJECTS);
    TransSet(&BsPageObjTrans);
    BsWorkMove(LAYER_BARS);
    TransSet(&BsHScrlBarTrans);
    TransSet(&BsVScrlBarTrans);
    TransSet(&BsTitleBarTrans);
    BsWorkMove(LAYER_TOOL_MENU);
    TransSet(&BsToolMenuTrans);
    BsWorkMove(LAYER_SOFT_KEYBOARD);
    TransSet(&BsSoftKbdTrans);
    if (gBrowserWork->dlgInputState != 1) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        if (gBrowserState->page != PAGE_LOAD_DONE) {
            BsWorkMove(LAYER_POINTER);
            TransSet(&BsCursorTrans);
            BsWorkMove(LAYER_DIALOG);
            TransSet(&BsDialogTrans);
        } else {
            BsWorkMove(LAYER_DIALOG);
            TransSet(&BsDialogTrans);
            BsWorkMove(LAYER_POINTER);
            TransSet(&BsCursorTrans);
        }
#else
        BsWorkMove(LAYER_DIALOG);
        TransSet(&BsDialogTrans);
        BsWorkMove(LAYER_POINTER);
        TransSet(&BsCursorTrans);
#endif
    }
}
