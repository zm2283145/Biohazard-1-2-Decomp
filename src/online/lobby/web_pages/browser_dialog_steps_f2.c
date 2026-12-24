/* FILE 2 ONLY | online > lobby > web pages > browser_dialog_steps_f2.c */
/* NETWK.BIN, File 2: the web browser's own steps in File 2: posting, the address dialog, the account page, and
   leaving a page.

   Each function here sits in one of the browser's step tables (read from File 2's linked NETWK.BIN) in the place
   File 1 has another function. The step is the index into its table:
     poster steps (BrowserState.step, poster mode)   2 BsPoster_NextStep (File 1: skip_post_step_two)
     page steps (BMODE_RUN)                          9 Browser_AddressAction (File 1: end_wait_and_request_url)
     end steps (BMODE_END)                           0 Browser_OpenAccount (File 1: Browser_CloseAllDialogs)
                                                     3 Browser_LeaveRetry (File 1: release_page_for_quit)
                                                     4 Browser_SetupDialog (File 1 has no fifth end step)
     poster mode's end (BMODE_END)                   Browser_Leave (File 1: BsPosterQuit)
     dialog run steps (BrowserSub.dlgStep) and dialog modes (BrowserSub.dlgMode): File 2 uses
                                                     the shared Dialog_EmptyStep (run step 2), Dialog_SaveLogin (mode 4)
                                                     and Dialog_NoStep (mode 8), from dialogs/dialog_steps.c and
                                                     browser_steps/changing_step.c
   Browser_IsDialogIdle and Browser_ClearMode are called from other code, not from a table. */
#include "capcom/lbnet_proto.h"
#include "browser_calls.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "online_lobby_web_pages_f2_decls.h"
#include "browser_dialog_steps_f2_decls.h"

#define gMmbbData ((MmbbData *)gBrowserAccount)

void BsUrlSet();
s32 BsRequestCheck();


/* BsPoster_NextStep: lobby web browser, poster next step.
   skip_post_step_four (browser_steps/posting_to_the_server.c): the browser's next step.
   File 2 only. */
void BsPoster_NextStep(void) {
    gBrowserState->step++;
}

/* The action of the browser's address dialog: checks the images, or loads the page whose address was typed
   (end_wait_and_request_url of browser_steps/waiting_for_requests_to_end.c, also setting gBrowserAwaitingAnswer
   before the page loads).
   File 2 only. */
void Browser_AddressAction(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
        BrowserReq_Post((char **)gBrowserWork->urlWork);
        gBrowserAwaitingAnswer = 1;
        To_BodyMain_RcvSrc();
        break;
    }
}

/* Opens the account page in the browser when there is an address for it; else shows the account entry window.
   File 2 only. */
void Browser_OpenAccount(void) {
    char *url;
    char *id;

    if (D_0024B324 != 0) {
        D_0024AEF8 = 0;
        url = gMmbbData->nextUrl;
        if (*(u8 *)url != 0) {
            SetNextURL(url);
            id = gBrowserState->formLoginId;
            if (*(u8 *)id != 0 && strcmp(id, gMmbbData->userId) != 0) {
                BrowserForm_Add(gUserIdField, gBrowserState->formLoginId);
            } else {
                BrowserForm_Add(gUserIdField, gMmbbData->userId);
            }
            BrowserForm_Add(gConnectionIdField, gMmbbData->connectionId);
            BsUrlSet(gBrowserWork->urlWork, gMmbbData->nextUrl);
            BrowserReq_Post((char **)gBrowserWork->urlWork);
            gBrowserAwaitingAnswer = 1;
            gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING_SMALL;
            gBrowserState->step = PAGE_STEP_READY;
            return;
        }
    }
    gBrowserWork->freedObjs = 0;
    gBrowserWork->dlgBackImgState = BDLG_BACK_CLOSE;
    gBrowserWork->dlgPageState = BDLG_PAGE_CLOSE;
    gBrowserWork->dlgStatusState = BDLG_STATUS_CLOSE;
    gBrowserWork->dlgHScrollState = BDLG_SCROLL_CLOSE;
    gBrowserWork->dlgVScrollState = BDLG_SCROLL_CLOSE;
    gBrowserWork->dlgMenuState = BDLG_MENU_CLOSE;
    gBrowserWork->dlgInputState = BDLG_INPUT_CLOSE;
    gBrowserWork->dlgBoxKind = BDLG_KIND_CLOSE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_CLOSE;
    if ((s8)gBrowserState->initMode == 0) {
        draw_page_frame_and_fade();
    }
    gBrowserState->step = PAGE_STEP_LOAD;
}

/* Leaves the page as the browser always does, then sets File 2's retry flag and resets the browser.
   File 2 only. */
void Browser_LeaveRetry(void) {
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
    gBrowserResult = 1;
    if (D_0024B324 != 0) {
        gBrowserResult = -0x64;
    }
    if (gBrowserWork->loginPosted != 0) {
        Browser_LeaveWithResult(-0x64);
    }
}

/* Once the page's address is ready, sets up the browser's dialog.
   File 2 only. */
void Browser_SetupDialog(void) {
    BsWorkMove(6);
    TransSet(BsDialogTrans);
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
        gBrowserAwaitingAnswer = 0;
        gMmbbData->nextUrl[0] = 0;
        gBrowserWork->freedObjs = 0;
        gBrowserWork->dlgBackImgState = BDLG_BACK_CLOSE;
        gBrowserWork->dlgPageState = BDLG_PAGE_CLOSE;
        gBrowserWork->dlgStatusState = BDLG_STATUS_CLOSE;
        gBrowserWork->dlgHScrollState = BDLG_SCROLL_CLOSE;
        gBrowserWork->dlgVScrollState = BDLG_SCROLL_CLOSE;
        gBrowserWork->dlgMenuState = BDLG_MENU_CLOSE;
        gBrowserWork->dlgInputState = BDLG_INPUT_CLOSE;
        gBrowserWork->dlgBoxKind = BDLG_KIND_CLOSE;
        gBrowserWork->dlgPointerState = BDLG_POINTER_CLOSE;
        if ((s8)gBrowserState->initMode == 0) {
            draw_page_frame_and_fade();
        }
        gBrowserState->step = PAGE_STEP_LOAD;
    }
}

/* Returns 1 while the browser's dialog has nothing to do.
   File 2 only. */
s8 Browser_IsDialogIdle(void) {
    return !gBrowserState->page;
}

/* Leaves the web browser with result 1.
   File 2 only. */
void Browser_Leave(void) {
    Browser_LeaveWithResult(1);
    if (D_0024AEF8 == 3) {
        gBrowserResult = -0x64;
    }
}

/* Clears the browser's mode.
   File 2 only. */
void Browser_ClearMode(void) {
    D_0024AEF8 = 0;
}
