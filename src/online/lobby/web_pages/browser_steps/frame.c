/* BOTH GAMES | online > lobby > web pages > browser steps > frame.c */
/* NETWK.BIN: one frame of the browser, and making the objects around the page.
   Start at the function that returns the browser's result: it reads the pad, runs the requests, calls the step of
   the browser's current top mode and draws. The rest set up the objects around the page, count down the wait before
   a page reloads itself and leave the browser.

   No function here is in a step table: Browser_RunFrame is the browser's one call each frame (it calls the top mode's
   function, see page_steps.c), Page_WaitPostThenLeave is page step 15 (see waiting_for_requests_to_end.c). */

#include "capcom/types_4.h"
#include "netwk_ext_decls.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_lobby_screens.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "online_secure_web_decls.h"
#include "frame_decls.h"


extern void (*gBrowserTopModes[])(void);
s32 BsRequestCheck(void *);

void BsUrlSet(u8 *, char *);
extern void (*gBrowserEndSteps[])(void);

#ifndef VERSION_F2
void Browser_CloseAllDialogs();
void BsNormalMode();
void func_005616A0();
void func_005619A0();
void release_page_for_quit();
#endif
void BsQuit01_Push1();
void free_page_objects_on_quit();
#ifdef VERSION_F2
void Browser_LeaveRetry();
void Browser_OpenAccount();
void Browser_SetupDialog();
void Dialog_EmptyStep();
void reset_pointer_and_dialog();
#endif

#ifdef VERSION_F2
void (*gBrowserEndSteps[12])(void) = {
    (void (*)(void))Browser_OpenAccount, (void (*)(void))BsQuit01_Push1, (void (*)(void))free_page_objects_on_quit,
    (void (*)(void))Browser_LeaveRetry, (void (*)(void))Browser_SetupDialog, NULL,
    (void (*)(void))reset_pointer_and_dialog, (void (*)(void))Dialog_RunStep, (void (*)(void))Dialog_EmptyStep, NULL,
    NULL, NULL,
};
#else
void (*gBrowserTopModes[4])(void) = {
    (void (*)(void))BsNormalMode, (void (*)(void))func_005616A0, (void (*)(void))func_005619A0, NULL,
};

void (*gBrowserEndSteps[4])(void) = {
    (void (*)(void))Browser_CloseAllDialogs, (void (*)(void))BsQuit01_Push1,
    (void (*)(void))free_page_objects_on_quit, (void (*)(void))release_page_for_quit,
};
#endif

/* Closes the browser: frees the cached pictures, ends the web download, and loads the font and text list the lobby
   uses.
   File 1 JP/US + File 2 only.
   Both games. */
void close_browser_and_restore_font(void) {
    ImgCache_Clear();
    HttpTaskCleanup();
#ifdef VERSION_F1_US
    D_us_002B8480 = 0;
#else
    gOptionsFontLoaded[0] = 0;
    load_font_and_start_text_list(7);
#endif
}

/* On a request to leave the browser, once: cancels the requests and waits for them in a step picked by how far the page
   has loaded (asked for: 15; images: 12), or else quits straight away.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_StartLeaving(void) {
    switch (gBrowserLeaving) {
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
        gBrowserLeaving = 2;
        break;
    case 2:
    case 3:
        break;
    }
}

/* One frame of the browser: reads the pad, runs the downloads and the leave request, runs the current screen's step and
   draws; returns the browser's result.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
void Page_WaitPostThenLeave(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        To_QuitMain_Init(0);
        gBrowserState->mode = 2;
        gBrowserState->step = 0;
    }
}

/* Counts down the page's style wait, its META refresh delay (while the menu, input and box states allow) and the timer
   of the last move. Returns 1 when the refresh delay has run out and the new address is being loaded, else 0.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Browser_Timers(void) {
    u8 *wait = &gBrowserState->styleWait;
    s32 *refresh;
    s32 *redraw;

    if (*wait != 0) {
        (*wait)--;
    }
    refresh = &gBrowserWork->refreshTimer;
    if (*refresh > 0) {
        if (gBrowserWork->dlgMenuState != 0) {
            return 0;
        }
        if (gBrowserWork->dlgInputState != 2) {
            return 0;
        }
        if (gBrowserWork->dlgBoxKind != 1) {
            return 0;
        }
        if (--*refresh == 0) {
            BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_RELOAD);
                return 1;
            }
            Browser_ResetToModeOne();
            return 1;
        }
    }
    redraw = &gBrowserWork->pressTimer;
    if (*redraw > 0) {
        (*redraw)--;
    } else {
        gBrowserSub->moveKind = 0;
    }
    return 0;
}

/* Loads the browser's pictures and sets up each of its drawing parts.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
void BsQuitMain(void) {
    gBrowserEndSteps[gBrowserState->step]();
    BsSetRenderState(0x14, 0xFF000000);
}
