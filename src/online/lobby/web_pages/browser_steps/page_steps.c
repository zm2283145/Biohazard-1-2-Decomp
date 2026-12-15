/* BOTH GAMES | online > lobby > web pages > browser steps > page_steps.c */
/* NETWK.BIN: the steps of a page: starting it, receiving it, reading it and showing it.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_frame.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_as.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gBrowserState D_0023C090

#include "capcom/browser.h"
#include "netwk_browser.h"

extern void (*normal_browser_jmp_383[4])();     /* the modes' frames */
void TransReset();
void BsCsMain();
extern void (*gBrowserStartSteps[2])();            /* the start's steps */
extern char *D_0023C098;
extern s32 D_0023C05C;
extern char D_0068C4A0[];
char *strcpy(char *, const char *);
int strcmp(const char *, const char *);
void *memset(void *dst, s32 c, u32 n);
void BsCsInit(void);
void BsSetRenderState(s32 a, u32 b);
void func_0056C790(void);
void show_picture_from_list(s32 n);
char *strncpy(char *, const char *, u32);
extern char gDefaultLoginId[];
extern char gDefaultPassword[];
extern void (*gBrowserLobbySteps[8])(void);
void MoveAndTransSet(void);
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
void func_005783D0(void);

/* A frame of the browser in normal mode: empties the draw list, runs the mode's frame, then the dialogs' step. */
// src: MH1 0x005F27A0
void BsNormalMode(void) {
    TransReset();
    normal_browser_jmp_383[gBrowserState->mode]();
    BsCsMain();
}

/* Runs the start's current step. */
// src: MH1 0x005F2C70
void BsInitMain(void) {
    gBrowserStartSteps[gBrowserState->step]();
}

/* Gives the page's works back, up to the first empty entry of their list. */
void Page_FreeObjs(void) {
    u16 i;

    for (i = 0; i < 500; i++) {
        s32 work = D_0023C08C->unk5FFC0[i];

        if (work == 0) {
            break;
        }
        PageObj_Free((BrowserObj *)work);
        D_0023C08C->unk5FFC0[i] = 0;
    }
}

/* Starts a page: takes its address from D_0068C4A0, notes whether it is one of two addresses in D_0023C098, and empties
   the draw command buffer. */
void Browser_TakeStartUrl(void) {
    D_0023C05C = 0;
    strcpy((char *)D_0023C08C->unk4F7A0, D_0068C4A0);
    if (strcmp((char *)D_0023C08C->unk4F7A0, D_0023C098 + 0x1C) == 0 || strcmp((char *)D_0023C08C->unk4F7A0, D_0023C098 + 0x11D) == 0) {
        D_0023C08C->unk60DC6[1] = 1;
    } else {
        D_0023C08C->unk60DC6[1] = 0;
    }
    D_0023C08C->cmdPtr = D_0023C08C->cmdBuf;
    D_0023C090->step++;
    D_0023C090->sub = 0;
}

/* Resets the browser's login form to the default account and shows picture 7. */
void Browser_StartFirstPage(void) {
    Page_CreateFrame();
    D_0023C08C->unk68E81 = 2;
    D_0023C08C->unk68E80 = 2;
    D_0023C08C->unk68E82 = 1;
    SetNextURL((char *)D_0023C08C->unk4F7A0);
    gBrowserState->pageH = 0;
    gBrowserState->y = 0;
    gBrowserState->prevPageMode = 0;
    gBrowserState->pageMode = 0;
    BsCsInit();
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
    gBrowserState->page = 0;
    D_0023C08C->unk68E84 = 2;
    BsSetRenderState(0x14, 0xFF000000);
    func_0056C790();
    show_picture_from_list(7);
}

/* The lobby's pages' BMODE_RUN: the current step's function (Loading_Request after it is empty). */
// src: MH2 0x00732D60
void Browser_RunLobbyStep(void) {
    gBrowserLobbySteps[gBrowserState->step]();
    Loading_Request();
}

/* Runs the page's receive step: a page Browser_TakeStartUrl marked has the login posted to it (when D_0023BD3C is 1
   or 2), any other is asked for by its address. */
void Page_RequestStep(void) {
    MoveAndTransSet();
    if (D_0023C08C->unk60DC6[1] != 0) {
        switch (D_0023BD3C) {
        case 2:
        case 1:
            Browser_PostLogin();
            To_BodyMain_RcvSrc();
            break;
        }
    } else {
        BrowserReq_Page((char **)D_0023C08C->unk4F97C);
#ifdef VERSION_F2
        f2_D_0024B328 = 1;
#endif
    }
    To_BodyMain_RcvSrc();
}

/* Parses the received page and notes whether its route is one of the fixed ones whose address pairs are kept. */
void Page_ParseStep(void) {
    MoveAndTransSet();
    clear_browser_base_url_scratch_buffer();
    BsParseInitialize();
    BsParseStart(D_0023C08C->unk68DD0);
    if (strcmp(BsRouteCurrent(), gUrlDiscIndex) == 0 || strcmp(BsRouteCurrent(), gUrlLocalIndex) == 0
        || strcmp(BsRouteCurrent(), gUrlLocalIndexHtml) == 0
#ifdef VERSION_F2
        || strcmp(BsRouteCurrent(), gUrlLocalIndexF2) == 0
#endif
        ) {
        D_0023C08C->unk60DC5 = 1;
    } else {
        D_0023C08C->unk60DC5 = 0;
    }
    D_0023C090->styled = 0;
    D_0023C090->page = 3;
    D_0023C090->step++;
}

/* Runs the shown page (8): cancels the request and goes to page 9 when style bit 0x20 and bit 0x8000 of unk4F8A4 are
   set, or calls Page_ReloadOrShow when the image check fails. */
void Page_ShownStep(void) {
    u8 *page = &D_0023C090->page;

    if (*page == 8 && D_0023C090->styleWait == 0) {
        if ((D_0023C090->style & 0x20) >> 5 && (D_0023C08C->unk4F8A4 & 0x8000) && D_0023C090->plain == 0 && D_0023C08C->unk68E85 == 1 && D_0023C08C->unk68E84 == 2) {
            *page = 9;
            To_ReqCancelWait(6);
            return;
        }
        if ((s8)CheckAllImages() == -1) {
            Page_ReloadOrShow();
            D_0023C090->fade = 0;
            return;
        }
    }
    MoveAndTransSet();
    Browser_Timers();
}

/* Sets the state byte of each dialog object and moves to step 1. */
void func_00565CD0(void) {
    D_0023C08C->unk60DC4 = 0;
    D_0023C08C->unk68E7E = 4;
    D_0023C08C->unk68E7F = 5;
    D_0023C08C->unk68E82 = 5;
    D_0023C08C->unk68E81 = 5;
    D_0023C08C->unk68E80 = 5;
    D_0023C08C->unk68E83 = 2;
    D_0023C08C->unk68E84 = 3;
    D_0023C08C->unk68E85 = 0xC;
    D_0023C08C->unk68E86 = 3;
    if (D_0023C090->initMode == 0) {
        func_005783D0();
    }
    D_0023C090->step = 1;
}
