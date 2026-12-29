/* BOTH GAMES | online > lobby > web pages > browser steps > page_steps.c */
/* NETWK.BIN: the steps of a page: starting it, receiving it, reading it and showing it.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_frame.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_as.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Which function runs when. Each table is in the game's data; the number is the index.
     top mode (gBrowserTopMode)           0 BsNormalMode (here); 1 and 2 belong to the page poster
                                          (talking_to_the_server/page_poster.c)
     mode (BrowserState.mode)             0 BsInitMain (here)             1 Browser_RunLobbyStep (here)
                                          2 BsQuitMain (assembly)         3 BsRetValOnly (changing_step.c)
     page step (BMODE_RUN)                0 Page_RequestStep (here)       1 Browser_WaitForPage (waiting_for_the_page.c)
                                          2 Page_ParseStep (here)         3 BsBody03_PrsSrc (waiting_for_the_page.c)
                                          4 lay_out_arrived_page (page_has_arrived.c)   5 run_shown_page (here)
                                          6 to 15: waiting_for_requests_to_end.c, in the order of its functions
                                          (File 2's step 9 is Browser_AddressAction, in browser_dialog_steps_f2.c)
     end step (BMODE_END)                 0 Browser_CloseAllDialogs (here, File 1); 1 to 3 in leaving.c
   BsNormalMode picks the mode's function; Browser_RunLobbyStep picks the page step's. */

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "netwk_ext_decls.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "lobby_web_pages_reading_html_decls.h"
#include "open_source_newlib_decls.h"
#include "page_steps_decls.h"

extern void (*normal_browser_jmp_383[4])();     /* the modes' frames */
extern void (*gBrowserStartSteps[2])();            /* the start's steps */
#define gMmbbData ((MmbbData *)gBrowserAccount)
char *strcpy(char *, const char *);
extern void (*gBrowserLobbySteps[])(void);

void To_ReqCancelWait(s32);

#ifndef VERSION_F2
void BsRetValOnly();
#endif
void Browser_RunLobbyStep(void);
void BsInitMain(void);
#ifdef VERSION_F2
void func_00561B20();
#endif

#ifdef VERSION_F2
void (*normal_browser_jmp_383[4])() = {
    BsInitMain, Browser_RunLobbyStep, BsQuitMain, func_00561B20,
};

char gUrlLocalIndex[48] = "file://DATA/ROM/NETWK/DATA/INDEX.HTM";

char gUrlLocalIndexHtml[48] = "file://src/MMBB/browser/INDEX.HTM";

char gUrlLocalIndexF2[48] = "file://src/MMBB/browser/INDEX.HTML";
#else
void (*normal_browser_jmp_383[4])() = {
    BsInitMain, Browser_RunLobbyStep, BsQuitMain, BsRetValOnly,
};

char gUrlLocalIndex[48] = "file://src/MMBB/browser/INDEX.HTM";

char gUrlLocalIndexHtml[48] = "file://src/MMBB/browser/INDEX.HTML";
#endif

#ifdef VERSION_F2
void Browser_Leave();
void BsPoster00_PostData0();
void BsPosterInit();
void BsPosterMain();
void BsPoster_NextStep();
void func_005619D0();
void func_005619F0();
void func_00561A20();
void func_00561A70();
void func_00561B10();
void func_00561B50();
void func_00561BB0();
void func_00561BF0();
void skip_post_step_four();
void skip_post_step_three();
void skip_post_step_two();
void wait_for_last_post_answer();
void wait_for_post_answer();
#endif

#ifdef VERSION_F2
void (*jtbl_005E1940[4])() = {
    BsPosterInit, BsPosterMain, Browser_Leave, func_00561B20,
};

void (*jtbl_005E1950[8])() = {
    BsPoster00_PostData0, skip_post_step_two, BsPoster_NextStep, skip_post_step_three,
    skip_post_step_four, wait_for_post_answer, wait_for_last_post_answer, NULL,
};

void (*jtbl_005E1970[4])() = {
    func_005619D0, func_005619F0, func_00561BF0, func_00561B20,
};

void (*jtbl_005E1980[8])() = {
    func_00561A20, func_00561A70, func_00561B10, func_00561B50,
    func_00561BB0,
    NULL, NULL, NULL,
};
#endif

void Browser_WaitForPage();
void BsBody03_PrsSrc();
void Page_ParseStep(void);
void Page_RequestStep(void);
void lay_out_arrived_page();
void run_shown_page(void);
void wait_for_cancel_then_go_in_history();
void wait_for_cancel_then_show_page();
#ifdef VERSION_F2
void Browser_AddressAction();
void Page_WaitPostThenLeave();
void end_wait_and_reload_page();
void end_wait_and_reset_browser();
void wait_for_answer_then_show_error();
void wait_for_cancel_then_quit_one();
void wait_for_cancel_then_quit_two();
void wait_for_cancel_then_show_error();
#endif

#ifdef VERSION_F2
void (*gBrowserLobbySteps[16])(void) = {
    (void (*)(void))Page_RequestStep, (void (*)(void))Browser_WaitForPage, (void (*)(void))Page_ParseStep,
    (void (*)(void))BsBody03_PrsSrc, (void (*)(void))lay_out_arrived_page, (void (*)(void))run_shown_page,
    (void (*)(void))wait_for_cancel_then_show_page, (void (*)(void))wait_for_cancel_then_go_in_history,
    (void (*)(void))end_wait_and_reset_browser, (void (*)(void))Browser_AddressAction,
    (void (*)(void))end_wait_and_reload_page, (void (*)(void))wait_for_cancel_then_quit_one,
    (void (*)(void))wait_for_cancel_then_quit_two, (void (*)(void))wait_for_answer_then_show_error,
    (void (*)(void))wait_for_cancel_then_show_error, (void (*)(void))Page_WaitPostThenLeave,
};
#else
void (*gBrowserLobbySteps[8])(void) = {
    (void (*)(void))Page_RequestStep, (void (*)(void))Browser_WaitForPage, (void (*)(void))Page_ParseStep,
    (void (*)(void))BsBody03_PrsSrc, (void (*)(void))lay_out_arrived_page, (void (*)(void))run_shown_page,
    (void (*)(void))wait_for_cancel_then_show_page, (void (*)(void))wait_for_cancel_then_go_in_history,
};
#endif

/* BsNormalMode: lobby web browser, normal mode.
   A frame of the browser in normal mode: empties the draw list, runs the mode's frame, then the dialogs' step.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F27A0
void BsNormalMode(void) {
    TransReset();
    normal_browser_jmp_383[gBrowserState->mode]();
    BsCsMain();
}

/* BsInitMain: lobby web browser, set up main.
   Runs the start's current step.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F2C70
void BsInitMain(void) {
    gBrowserStartSteps[gBrowserState->step]();
}

/* Gives the page's works back, up to the first empty entry of their list.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_FreeObjs(void) {
    u16 i;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        s32 work = gBrowserWork->pageObj[i];

        if (work == 0) {
            break;
        }
        PageObj_Free((BrowserObj *)work);
        gBrowserWork->pageObj[i] = 0;
    }
}

/* Starts a page: takes its address from gBrowserStartUrl, notes whether it is the session or the next address of the
   account texts, and empties the draw command buffer.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_TakeStartUrl(void) {
    gBrowserResult = 0;
    strcpy(gBrowserWork->startUrl, gBrowserStartUrl);
    if (strcmp(gBrowserWork->startUrl, gMmbbData->sessionUrl) == 0
        || strcmp(gBrowserWork->startUrl, gMmbbData->nextUrl) == 0) {
        gBrowserWork->atMmbbUrl = 1;
    } else {
        gBrowserWork->atMmbbUrl = 0;
    }
    gBrowserWork->cmdPtr = gBrowserWork->cmdBuf;
    gBrowserState->step++;
    gBrowserState->sub = 0;
}

/* Resets the browser's login form to the default account and shows picture 7.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_StartFirstPage(void) {
    Page_CreateFrame();
    gBrowserWork->dlgHScrollState = BDLG_SCROLL_SHOWN;
    gBrowserWork->dlgVScrollState = BDLG_SCROLL_SHOWN;
    gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
    SetNextURL(gBrowserWork->startUrl);
    gBrowserState->pageH = 0;
    gBrowserState->y = 0;
    gBrowserState->prevPageMode = 0;
    gBrowserState->pageMode = 0;
    reset_pointer_and_dialog();
    memset(gBrowserState->loginId, 0, 0x11);
    memset(gBrowserState->password, 0, 0x11);
    memset(gBrowserState->formLoginId, 0, 0x11);
    memset(gBrowserState->field2, 0, 0x11);
    memset(gBrowserState->loginIdSave, 0, 0x11);
    memset(gBrowserState->field3, 0, 0x11);
    gBrowserState->unk32 = 0;
    gBrowserState->menuReached = 0;
#if (defined(NETFRONT_REGIONAL) && defined(VERSION_F2)) || defined(VERSION_F1_US)
    strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0x10);
#else
    strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0xA);
    strncpy((char *)gBrowserState->password, gDefaultPassword, 8);
#endif
    gBrowserState->page = PAGE_LOAD_NONE;
    gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
    BsSetRenderState(0x14, 0xFF000000);
    Browser_ResetToModeOne();
    load_font_file(7);
}

/* The lobby's pages' BMODE_RUN: the current step's function (Loading_Request after it is empty).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00732D60
void Browser_RunLobbyStep(void) {
    gBrowserLobbySteps[gBrowserState->step]();
    Loading_Request();
}

/* Runs the page's receive step: a page Browser_TakeStartUrl marked has the login posted to it (when
   gBrowserKeepAccount is 1 or 2), any other is asked for by its address.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_RequestStep(void) {
    MoveAndTransSet();
    if (gBrowserWork->atMmbbUrl != 0) {
        switch (gBrowserKeepAccount) {
        case 2:
        case 1:
            Browser_PostLogin();
            To_BodyMain_RcvSrc();
            break;
        }
    } else {
        BrowserReq_Page((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 1;
#endif
    }
    To_BodyMain_RcvSrc();
}

/* Parses the received page and notes whether its route is one of the fixed ones whose address pairs are kept.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_ParseStep(void) {
    MoveAndTransSet();
    Url_ClearBase();
    BsParseInitialize();
    BsParseStart(gBrowserWork->pageData);
    if (strcmp(BsRouteCurrent(), gUrlDiscIndex) == 0 || strcmp(BsRouteCurrent(), gUrlLocalIndex) == 0
        || strcmp(BsRouteCurrent(), gUrlLocalIndexHtml) == 0
#ifdef VERSION_F2
        || strcmp(BsRouteCurrent(), gUrlLocalIndexF2) == 0
#endif
        ) {
        gBrowserWork->fixedRoute = 1;
    } else {
        gBrowserWork->fixedRoute = 0;
    }
    gBrowserState->styled = 0;
    gBrowserState->page = PAGE_LOAD_PARSING;
    gBrowserState->step++;
}

/* Runs a page whose pictures are still loading: when the page's style has CANCEL and the Start button was pressed,
   stops the load and cancels the requests; when the picture check fails, reloads or shows the page.
   File 1 JP/US + File 2 only.
   Both games. */
void run_shown_page(void) {
    u8 *page = &gBrowserState->page;

    if (*page == PAGE_LOAD_IMAGES && gBrowserState->styleWait == 0) {
        if ((gBrowserState->style & PAGE_STYLE_CANCEL) >> 5 && (gBrowserWork->padPressed & BROWSER_PAD_START)
            && gBrowserState->plain == 0 && gBrowserWork->dlgBoxKind == BDLG_KIND_NONE
            && gBrowserWork->dlgInputState == BDLG_INPUT_IDLE) {
            *page = PAGE_LOAD_IMAGES_STOPPED;
            To_ReqCancelWait(PAGE_STEP_RESHOW);
            return;
        }
        if ((s8)CheckAllImages() == -1) {
            Page_ReloadOrShow();
            gBrowserState->fade = 0;
            return;
        }
    }
    MoveAndTransSet();
    Browser_Timers();
}

/* Sets the state byte of each dialog object and moves to step 1.
   File 1 JP/US only.
   File 1 only. */
void Browser_CloseAllDialogs(void) {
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
    if (gBrowserState->initMode == 0) {
        draw_page_frame_and_fade();
    }
    gBrowserState->step = 1;
}
