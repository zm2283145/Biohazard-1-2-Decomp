/* BOTH GAMES | online > lobby > web pages > browser steps > frame.c */
/* NETWK.BIN: one frame of the browser, and making the objects around the page.
   Start at the function that returns the browser's result: it reads the pad, runs the requests, calls the step of
   the browser's current top mode and draws. The rest set up the objects around the page, count down the wait before
   a page reloads itself and leave the browser.

   No function here is in a step table: Browser_RunFrame is the browser's one call each frame (it calls the top mode's
   function, see page_steps.c), Page_WaitPostThenLeave is page step 15 (see waiting_for_requests_to_end.c). */

#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserSub ((BrowserSub *)D_0023C094)

extern s8 D_003065BB[];
void ImgCache_Clear(void);
int load_font_and_start_text_list();
int HttpTaskCleanup();
extern u8 D_0023C0BC;
void To_ReqCancelWait();
void Browser_ReadPad(void);
void BrowserReq_UpdateAll(void);
void Browser_CheckConnection(void);
void run_browser_draw_callbacks(void);
extern u8 gBrowserTopMode;
extern void (*gBrowserTopModes[])(void);
extern s32 gBrowserResult;
s32 func_0056ED60(void *);

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void BsUrlSet(u8 *, char *);
void Browser_ResetToModeOne(void);
int load_browser_static_graphics();
extern void (*gBrowserEndSteps[])(void);

/* Closes the browser: frees the cached pictures, ends the web download, and loads the font and text list the lobby
   uses.
   Both games. */
void close_browser_and_restore_font(void) {
    ImgCache_Clear();
    HttpTaskCleanup();
    D_003065BB[0] = 0;
    load_font_and_start_text_list(7);
}

/* On a request to leave the browser, once: cancels the requests and waits for them in a step picked by how far the page
   has loaded (asked for: 15; images: 12), or else quits straight away.
   Both games. */
void Browser_StartLeaving(void) {
    switch (D_0023C0BC) {
    case 0:
        break;
    case 1:
        switch (gBrowserState->page) {
        case PAGE_LOAD_REQUESTED:
            To_ReqCancelWait(PAGE_STEP_FAIL);
            break;
        case PAGE_LOAD_IMAGES:
            To_ReqCancelWait(PAGE_STEP_CANCEL);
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
   draws; returns the browser's result.
   Both games. */
s32 Browser_RunFrame(void) {
    Browser_ReadPad();
    BrowserReq_UpdateAll();
    Browser_CheckConnection();
    gBrowserTopModes[gBrowserTopMode]();
    run_browser_draw_callbacks();
    return gBrowserResult;
}

/* Waits for the browser's answer, then quits the browser and moves it to its last stage.
   Both games. */
void Page_WaitPostThenLeave(void) {
    if (func_0056ED60(D_0023C08C->urlWork) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        To_QuitMain_Init(0);
        gBrowserState->mode = 2;
        gBrowserState->step = 0;
    }
}

/* Counts down the page's style wait, its META refresh delay (while the menu, input and box states allow) and the timer
   of the last move. Returns 1 when the refresh delay has run out and the new address is being loaded, else 0.
   Both games. */
s32 Browser_Timers(void) {
    u8 *wait = &gBrowserState->styleWait;
    s32 *refresh;
    s32 *redraw;

    if (*wait != 0) {
        (*wait)--;
    }
    refresh = &D_0023C08C->refreshTimer;
    if (*refresh > 0) {
        if (D_0023C08C->dlgMenuState != 0) {
            return 0;
        }
        if (D_0023C08C->dlgInputState != 2) {
            return 0;
        }
        if (D_0023C08C->dlgBoxKind != 1) {
            return 0;
        }
        if (--*refresh == 0) {
            BsUrlSet(D_0023C08C->urlWork, gBrowserState->url);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_RELOAD);
                return 1;
            }
            Browser_ResetToModeOne();
            return 1;
        }
    }
    redraw = &D_0023C08C->pressTimer;
    if (*redraw > 0) {
        (*redraw)--;
    } else {
        gBrowserSub->moveKind = 0;
    }
    return 0;
}

/* Loads the browser's pictures and sets up each of its drawing parts.
   Both games. */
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

/* BsQuitMain: lobby web browser, quit main.
   The browser's end mode: runs the current step of closing the browser, then sets the render state.
   Both games. */
void BsQuitMain(void) {
    gBrowserEndSteps[gBrowserState->step]();
    BsSetRenderState(0x14, 0xFF000000);
}

/* The pad's state as the browser reads it (the main program's port 0). */
typedef struct BrowserPadPort {
    u8 _pad0[8];
    u32 held;           /* 0x08 */
    u8 _pad0C[4];
    u32 pressed;        /* 0x10 */
    u32 x14;            /* 0x14 */
    u8 _pad18[8];
    s16 lTilt;          /* 0x20: the left stick's tilt */
    u8 _pad22[2];
    f32 lAngle;         /* 0x24: and its angle in radians */
    u8 _pad28[4];
    s16 rTilt;          /* 0x2C: the right stick's */
    u8 _pad2E[2];
    f32 rAngle;         /* 0x30 */
} BrowserPadPort;

extern BrowserPadPort *gPadInputPorts;
extern f32 kTwoPi;

/* Copies this frame's pad into the browser's work: the buttons (keeping last frame's), then for each stick how far it
   is tilted (3 when barely, down to 0 at full tilt) and its direction in 16 steps.
   Both games. */
void Browser_ReadPad(void) {
    s16 t;

    D_0023C08C->padPrevHeld = D_0023C08C->padHeld;
    D_0023C08C->padHeld = gPadInputPorts->held;
    D_0023C08C->padPressed = gPadInputPorts->pressed;
    *(u16 *)D_0023C08C->unk4F8A6 = gPadInputPorts->x14;
    D_0023C08C->pointerStop = 3;
    D_0023C08C->stickTilt = 3;

    t = gPadInputPorts->lTilt;
    if (t < 0) {
        t = -t;
    }
    if (t < 0x7E) {
        D_0023C08C->pointerStop = 2;
        if (t < 0x5A) {
            D_0023C08C->pointerStop = 1;
            if (t < 0x28) {
                D_0023C08C->pointerStop = 0;
            }
        }
    }
    D_0023C08C->stickDir = (u8)(4 - ((u32)(u16)(s16)(s32)(65536.0f * gPadInputPorts->lAngle / kTwoPi + 0.5f) >> 12)) & 0xF;

    t = gPadInputPorts->rTilt;
    if (t < 0) {
        t = -t;
    }
    if (t < 0x7E) {
        D_0023C08C->stickTilt = 2;
        if (t < 0x5A) {
            D_0023C08C->stickTilt = 1;
            if (t < 0x28) {
                D_0023C08C->stickTilt = 0;
            }
        }
    }
    D_0023C08C->unk4F8AB[0] = (u8)(4 - ((u32)(u16)(s16)(s32)(65536.0f * gPadInputPorts->rAngle / kTwoPi + 0.5f) >> 12)) & 0xF;
}