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
     end step (BMODE_END)                 0 reset_page_object_states (here, File 1); 1 to 3 in leaving.c
   BsNormalMode picks the mode's function; Browser_RunLobbyStep picks the page step's. */
#define gBrowserState D_0023C090

#include "capcom/browser.h"
#include "netwk_browser.h"

extern void (*normal_browser_jmp_383[4])();     /* the modes' frames */
void TransReset();
void run_dialog_step();
extern void (*gBrowserStartSteps[2])();            /* the start's steps */
extern char *D_0023C098;
#define gMmbbData ((MmbbData *)D_0023C098)
extern s32 gBrowserResult;
extern char D_0068C4A0[];
char *strcpy(char *, const char *);
int strcmp(const char *, const char *);
void *memset(void *dst, s32 c, u32 n);
void reset_pointer_and_dialog(void);
void Browser_ResetToModeOne(void);
void load_font_file(s32 n);
void *strncpy(void *dst, const void *src, u32 n);
extern char gDefaultLoginId[];
extern char gDefaultPassword[];
extern void (*gBrowserLobbySteps[8])(void);
s32 Browser_PostLogin(void);
extern u8 D_0023BD3C;

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void clear_browser_base_url_scratch_buffer(void);
void BsParseInitialize(void);
void BsParseStart(char *);
char *BsRouteCurrent(void);
extern char gUrlDiscIndex[], gUrlLocalIndex[], gUrlLocalIndexHtml[];

#ifdef VERSION_F2
extern char gUrlLocalIndexF2[];      /* a route only File 2 asks about */
#endif

void To_ReqCancelWait(s32);
s32 CheckAllImages(void);
void Page_ReloadOrShow(void);
void draw_page_frame_and_fade(void);

/* BsNormalMode: lobby web browser, normal mode.
   A frame of the browser in normal mode: empties the draw list, runs the mode's frame, then the dialogs' step.
   Both games. */
// src: MH1 0x005F27A0
void BsNormalMode(void) {
    TransReset();
    normal_browser_jmp_383[gBrowserState->mode]();
    run_dialog_step();
}

/* BsInitMain: lobby web browser, set up main.
   Runs the start's current step.
   Both games. */
// src: MH1 0x005F2C70
void BsInitMain(void) {
    gBrowserStartSteps[gBrowserState->step]();
}

/* Gives the page's works back, up to the first empty entry of their list.
   Both games. */
void Page_FreeObjs(void) {
    u16 i;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        s32 work = D_0023C08C->pageObj[i];

        if (work == 0) {
            break;
        }
        PageObj_Free((BrowserObj *)work);
        D_0023C08C->pageObj[i] = 0;
    }
}

/* Starts a page: takes its address from D_0068C4A0, notes whether it is the session or the next address of the
   account texts, and empties the draw command buffer.
   Both games. */
void Browser_TakeStartUrl(void) {
    gBrowserResult = 0;
    strcpy(D_0023C08C->startUrl, D_0068C4A0);
    if (strcmp(D_0023C08C->startUrl, gMmbbData->sessionUrl) == 0
        || strcmp(D_0023C08C->startUrl, gMmbbData->nextUrl) == 0) {
        D_0023C08C->atMmbbUrl = 1;
    } else {
        D_0023C08C->atMmbbUrl = 0;
    }
    D_0023C08C->cmdPtr = D_0023C08C->cmdBuf;
    gBrowserState->step++;
    gBrowserState->sub = 0;
}

/* Resets the browser's login form to the default account and shows picture 7.
   Both games. */
void Browser_StartFirstPage(void) {
    Page_CreateFrame();
    D_0023C08C->dlgHScrollState = BDLG_SCROLL_SHOWN;
    D_0023C08C->dlgVScrollState = BDLG_SCROLL_SHOWN;
    D_0023C08C->dlgStatusState = BDLG_STATUS_TITLE;
    SetNextURL(D_0023C08C->startUrl);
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
    strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0xA);
    strncpy((char *)gBrowserState->password, gDefaultPassword, 8);
    gBrowserState->page = PAGE_LOAD_NONE;
    D_0023C08C->dlgInputState = BDLG_INPUT_IDLE;
    BsSetRenderState(0x14, 0xFF000000);
    Browser_ResetToModeOne();
    load_font_file(7);
}

/* The lobby's pages' BMODE_RUN: the current step's function (Loading_Request after it is empty).
   Both games. */
// src: MH2 0x00732D60
void Browser_RunLobbyStep(void) {
    gBrowserLobbySteps[gBrowserState->step]();
    Loading_Request();
}

/* Runs the page's receive step: a page Browser_TakeStartUrl marked has the login posted to it (when D_0023BD3C is 1
   or 2), any other is asked for by its address.
   Both games. */
void Page_RequestStep(void) {
    MoveAndTransSet();
    if (D_0023C08C->atMmbbUrl != 0) {
        switch (D_0023BD3C) {
        case 2:
        case 1:
            Browser_PostLogin();
            To_BodyMain_RcvSrc();
            break;
        }
    } else {
        BrowserReq_Page((char **)D_0023C08C->urlWork);
#ifdef VERSION_F2
        f2_D_0024B328 = 1;
#endif
    }
    To_BodyMain_RcvSrc();
}

/* Parses the received page and notes whether its route is one of the fixed ones whose address pairs are kept.
   Both games. */
void Page_ParseStep(void) {
    MoveAndTransSet();
    clear_browser_base_url_scratch_buffer();
    BsParseInitialize();
    BsParseStart(D_0023C08C->pageData);
    if (strcmp(BsRouteCurrent(), gUrlDiscIndex) == 0 || strcmp(BsRouteCurrent(), gUrlLocalIndex) == 0
        || strcmp(BsRouteCurrent(), gUrlLocalIndexHtml) == 0
#ifdef VERSION_F2
        || strcmp(BsRouteCurrent(), gUrlLocalIndexF2) == 0
#endif
        ) {
        D_0023C08C->fixedRoute = 1;
    } else {
        D_0023C08C->fixedRoute = 0;
    }
    gBrowserState->styled = 0;
    gBrowserState->page = PAGE_LOAD_PARSING;
    gBrowserState->step++;
}

/* Runs a page whose pictures are still loading: when the page's style has CANCEL and the Start button was pressed,
   stops the load and cancels the requests; when the picture check fails, reloads or shows the page.
   Both games. */
void run_shown_page(void) {
    u8 *page = &gBrowserState->page;

    if (*page == PAGE_LOAD_IMAGES && gBrowserState->styleWait == 0) {
        if ((gBrowserState->style & PAGE_STYLE_CANCEL) >> 5 && (D_0023C08C->padPressed & BROWSER_PAD_START)
            && gBrowserState->plain == 0 && D_0023C08C->dlgBoxKind == BDLG_KIND_NONE
            && D_0023C08C->dlgInputState == BDLG_INPUT_IDLE) {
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
   File 1 only. */
void reset_page_object_states(void) {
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
    if (gBrowserState->initMode == 0) {
        draw_page_frame_and_fade();
    }
    gBrowserState->step = 1;
}
