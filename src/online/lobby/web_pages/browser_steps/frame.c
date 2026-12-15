/* BOTH GAMES | online > lobby > web pages > browser steps > frame.c */
/* NETWK.BIN: one frame of the browser, and making the objects around the page.
   Start at the function that returns the browser's result: it reads the pad, runs the requests, calls the step of
   the browser's current top mode and draws. The rest set up the objects around the page, count down the wait before
   a page reloads itself and leave the browser. */

#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserSub ((BrowserSub *)D_0023C094)

extern s8 D_003065BB[];
int ImgCache_Clear();
int load_font_and_start_text_list();
int HttpTaskCleanup();
void To_QuitMain_Init(s32);
extern u8 D_0023C0BC;
void To_ReqCancelWait();
void Browser_ReadPad(void);
void BrowserReq_UpdateAll(void);
void Browser_CheckConnection(void);
void run_browser_draw_callbacks(void);
extern u8 D_0023C0C8;
extern void (*gBrowserTopModes[])(void);
extern s32 D_0023C05C;
s32 func_0056ED60(void *);

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void BsUrlSet(u8 *, char *);
void func_0056C790(void);
int load_browser_static_graphics();
extern void (*gBrowserEndSteps[])(void);
int BsSetRenderState(s32, u32);

/* Closes the browser: frees the cached pictures, ends the web download, and loads the font and text list the lobby
   uses. */
void func_00561350(void) {
    ImgCache_Clear();
    HttpTaskCleanup();
    D_003065BB[0] = 0;
    load_font_and_start_text_list(7);
}

/* On a request to leave the browser, once: cancels the requests and waits for them in a step picked by how far the page
   has loaded (asked for: 15; images: 12), or else quits straight away. */
void Browser_StartLeaving(void) {
    switch (D_0023C0BC) {
    case 0:
        break;
    case 1:
        switch (gBrowserState->page) {
        case PAGE_LOAD_REQUESTED:
            To_ReqCancelWait(15);
            break;
        case PAGE_LOAD_IMAGES:
            To_ReqCancelWait(12);
            break;
        default:
            To_QuitMain_Init(0);
            break;
        }
        D_0023C0BC = 2;
        break;
    case 2:
    case 3:
        break;
    }
}

/* One frame of the browser: reads the pad, runs the downloads and the leave request, runs the current screen's step and
   draws; returns the browser's result. */
s32 func_005615F0(void) {
    Browser_ReadPad();
    BrowserReq_UpdateAll();
    Browser_CheckConnection();
    gBrowserTopModes[D_0023C0C8]();
    run_browser_draw_callbacks();
    return D_0023C05C;
}

/* Waits for the browser's answer, then quits the browser and moves it to its last stage. */
void Page_WaitPostThenLeave(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        To_QuitMain_Init(0);
        gBrowserState->mode = 2;
        gBrowserState->step = 0;
    }
}

/* Counts down the page's style wait, its META refresh delay (while the menu, input and box states allow) and the timer
   of the last move. Returns 1 when the refresh delay has run out and the new address is being loaded, else 0. */
s32 Browser_Timers(void) {
    u8 *wait = &gBrowserState->styleWait;
    s32 *refresh;
    s32 *redraw;

    if (*wait != 0) {
        (*wait)--;
    }
    refresh = (s32 *)((u8 *)D_0023C08C + 0x69014);
    if (*refresh > 0) {
        if (*((u8 *)D_0023C08C + 0x68E83) != 0) {
            return 0;
        }
        if (*((u8 *)D_0023C08C + 0x68E84) != 2) {
            return 0;
        }
        if (*((u8 *)D_0023C08C + 0x68E85) != 1) {
            return 0;
        }
        if (--*refresh == 0) {
            BsUrlSet((u8 *)D_0023C08C + 0x4F97C, gBrowserState->url);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(8);
                return 1;
            }
            func_0056C790();
            return 1;
        }
    }
    redraw = (s32 *)((u8 *)D_0023C08C + 0x69018);
    if (*redraw > 0) {
        (*redraw)--;
    } else {
        gBrowserSub->moveKind = 0;
    }
    return 0;
}

/* Loads the browser's pictures and sets up each of its drawing parts. */
void Page_CreateFrame(void) {
    load_browser_static_graphics(3);
    load_browser_static_graphics(4);
#ifndef VERSION_F2
    load_browser_static_graphics(3);
#endif
    DlgBackImg_Create(1);
    DlgPage_Create(1);
    DlgVScroll_Create(1);
    DlgHScroll_Create(1);
    DlgStatus_Create(1);
    DlgMenu_Create(1);
    DlgInput_Create(1);
    DlgPointer_Create(1);
    DlgBox_Create(1);
}

/* The browser's end mode: runs the current step of closing the browser, then sets the render state. */
void Browser_RunEnd(void) {
    gBrowserEndSteps[gBrowserState->step]();
    BsSetRenderState(0x14, 0xFF000000);
}
