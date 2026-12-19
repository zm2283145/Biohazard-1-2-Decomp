/* FILE 2 ONLY | online > lobby > web pages > browser_dialog_steps_f2.c */
/* NETWK.BIN, File 2: the web browser's own steps in File 2: posting, the address dialog, the account page, and
   leaving a page.

   Each function here sits in one of the browser's step tables (read from File 2's linked NETWK.BIN) in the place
   File 1 has another function. The step is the index into its table:
     poster steps (BrowserState.step, poster mode)   2 BsPoster_NextStep (File 1: skip_post_step_two)
     page steps (BMODE_RUN)                          9 Browser_AddressAction (File 1: end_wait_and_request_url)
     end steps (BMODE_END)                           0 Browser_OpenAccount (File 1: reset_page_object_states)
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

#define gBrowserState ((BrowserState *)D_0023C090)
#define gMmbbData ((MmbbData *)D_0023C098)

extern u8 f2_D_0024B328;
void CheckAllImages(void);
void BsUrlSet();
void func_0056DFE0();
void To_BodyMain_RcvSrc(void);
extern char *D_0023C098;
extern s8 D_0024B324;
extern char D_005F2F68[], D_005F2F70[];
s32 strcmp(const char *, const char *);
s32 func_0056E070(char *, char *);
void SetNextURL(char *);
void draw_page_frame_and_fade(void);
extern u8 D_0023C0BC, D_0024AEF8;
extern s32 gBrowserResult;
void release_page_textures(void);
void link_browser_free_node_pool(void);
void Browser_LeaveWithResult(s8 result);
void BsWorkMove(s32);
void TransSet();
void BsDialogTrans();
s32 func_0056ED60();

extern s32 gBrowserResult;

/* BsPoster_NextStep: lobby web browser, poster next step.
   skip_post_step_four (browser_steps/posting_to_the_server.c): the browser's next step.
   File 2 only. */
void BsPoster_NextStep(void) {
    gBrowserState->step++;
}

/* The action of the browser's address dialog: checks the images, or loads the page whose address was typed
   (end_wait_and_request_url of browser_steps/waiting_for_requests_to_end.c, also setting f2_D_0024B328
   before the page loads).
   File 2 only. */
void Browser_AddressAction(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        BsUrlSet(D_0023C08C->urlWork, gBrowserState->url);
        func_0056DFE0(D_0023C08C->urlWork);
        f2_D_0024B328 = 1;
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
                func_0056E070(D_005F2F68, gBrowserState->formLoginId);
            } else {
                func_0056E070(D_005F2F68, gMmbbData->userId);
            }
            func_0056E070(D_005F2F70, gMmbbData->connectionId);
            BsUrlSet(D_0023C08C->urlWork, gMmbbData->nextUrl);
            func_0056DFE0(D_0023C08C->urlWork);
            f2_D_0024B328 = 1;
            D_0023C08C->dlgBoxKind = BDLG_KIND_LOADING_SMALL;
            gBrowserState->step = PAGE_STEP_READY;
            return;
        }
    }
    D_0023C08C->freedObjs = 0;
    D_0023C08C->dlgBackImgState = BDLG_BACK_CLOSE;
    D_0023C08C->dlgPageState = BDLG_PAGE_CLOSE;
    D_0023C08C->dlgStatusState = BDLG_STATUS_CLOSE;
    D_0023C08C->dlgHScrollState = BDLG_SCROLL_CLOSE;
    D_0023C08C->dlgVScrollState = BDLG_SCROLL_CLOSE;
    D_0023C08C->dlgMenuState = BDLG_MENU_CLOSE;
    D_0023C08C->dlgInputState = BDLG_INPUT_CLOSE;
    D_0023C08C->dlgBoxKind = BDLG_KIND_CLOSE;
    D_0023C08C->dlgPointerState = BDLG_POINTER_CLOSE;
    if ((s8)gBrowserState->initMode == 0) {
        draw_page_frame_and_fade();
    }
    gBrowserState->step = PAGE_STEP_LOAD;
}

/* Leaves the page as the browser always does, then sets File 2's retry flag and resets the browser.
   File 2 only. */
void Browser_LeaveRetry(void) {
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
    gBrowserResult = 1;
    if (D_0024B324 != 0) {
        gBrowserResult = -0x64;
    }
    if (D_0023C08C->unk60DC8 != 0) {
        Browser_LeaveWithResult(-0x64);
    }
}

/* Once the page's address is ready, sets up the browser's dialog.
   File 2 only. */
void Browser_SetupDialog(void) {
    BsWorkMove(6);
    TransSet(BsDialogTrans);
    if (func_0056ED60(D_0023C08C->urlWork) != 0) {
        f2_D_0024B328 = 0;
        gMmbbData->nextUrl[0] = 0;
        D_0023C08C->freedObjs = 0;
        D_0023C08C->dlgBackImgState = BDLG_BACK_CLOSE;
        D_0023C08C->dlgPageState = BDLG_PAGE_CLOSE;
        D_0023C08C->dlgStatusState = BDLG_STATUS_CLOSE;
        D_0023C08C->dlgHScrollState = BDLG_SCROLL_CLOSE;
        D_0023C08C->dlgVScrollState = BDLG_SCROLL_CLOSE;
        D_0023C08C->dlgMenuState = BDLG_MENU_CLOSE;
        D_0023C08C->dlgInputState = BDLG_INPUT_CLOSE;
        D_0023C08C->dlgBoxKind = BDLG_KIND_CLOSE;
        D_0023C08C->dlgPointerState = BDLG_POINTER_CLOSE;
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
