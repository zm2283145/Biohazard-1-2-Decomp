/* BOTH GAMES | online > lobby > web pages > browser steps > waiting_for_requests_to_end.c */
/* NETWK.BIN: the steps that wait until what was cancelled or stopped has ended, then go on.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_at.c, src/lobby/f/lb_dd04.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gBrowserState D_0023C090
#define bs_end_type D_0023C0C4
#define gBrowserSub D_0023C094

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"

void MoveAndTransSet(void);
s32 CheckHTMLSource(void);
s32 CheckAllImages(void);
void BsRequestCancelHtml(void);
void To_BodyMain_ActDsp(void);
void historyBack(void);
void historyForward(void);
void func_0056C790(void);
void To_BodyMain_RcvSrc(void);
void BsUrlSet(void *, void *);
void func_0056DFE0(void *);
void Page_ReloadOrShow(void);
extern s8 bs_end_type;
void To_QuitMain_Init();

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void To_NetErrorDialog(s32);
s32 func_0056ED60(void *);

/* Keeps the browser moving until what was stopped has ended, then shows the page again: the page's request, the reading
   of its HTML (dropped at once) or the images. */
// src: MH1 0x005F3920
void BsBody06_WaitCancel1(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_REQUESTED:
    case PAGE_LOAD_STOPPED:
        switch ((s8)CheckHTMLSource()) {
        case -1:
            To_BodyMain_ActDsp();
            break;
        case 0:
            break;
        case 1:
            To_BodyMain_ActDsp();
            break;
        }
        break;
    case PAGE_LOAD_PARSE_STOPPED:
        BsRequestCancelHtml();
        To_BodyMain_ActDsp();
        break;
    case PAGE_LOAD_IMAGES:
    case PAGE_LOAD_IMAGES_STOPPED:
        if ((s8)CheckAllImages() != 0) {
            To_BodyMain_ActDsp();
        }
        break;
    }
}

/* The steps below wait for the page and its images to be in; each then does what its comment says. */

/* Goes back (histDir 1) or forward (2) in the page history. */
// src: MH1 0x005F3A20
void BsBody07_WaitCancel2(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        switch (gBrowserState->histDir) {
        case 1:
            historyBack();
            break;
        case 2:
            historyForward();
            break;
        }
        break;
    }
}

/* Sends the browser back to the start of its normal mode. */
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls func_0056C790)
void route_browser_dialog_reset_action(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        func_0056C790();
        break;
    }
}

/* Asks for the page at the address kept in gBrowserState->url. */
void route_browser_dialog_url_request_action(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        BsUrlSet(D_0023C08C->unk4F97C, gBrowserState->url);
        func_0056DFE0(D_0023C08C->unk4F97C);
        To_BodyMain_RcvSrc();
        break;
    }
}

/* Loads the page again. */
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls Page_ReloadOrShow)
void route_browser_dialog_confirm_to_5940c0(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        Page_ReloadOrShow();
        break;
    }
}

/* Ends the browser, with end type 1. */
// src: MH1 0x005F3BF0
void BsBody11_WaitCancel6(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        bs_end_type = 1;
        To_QuitMain_Init(0);
        break;
    }
}

/* Ends the browser, with end type 2. */
// src: MH1 0x005F3C60
void BsBody12_WaitCancel7(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        bs_end_type = 2;
        To_QuitMain_Init(0);
        break;
    }
}

/* Once the request has its answer, puts up the network error dialog over the page. */
void func_005630E0(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step = 5;
    }
}

/* Puts up the network error dialog over the page. */
// src: MH1 0x005F3D20
void BsBody14_WaitCancel9(void) {
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step = 5;
        break;
    }
}
