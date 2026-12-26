/* BOTH GAMES | online > lobby > web pages > browser steps > waiting_for_requests_to_end.c */
/* NETWK.BIN: the steps that wait until what was cancelled or stopped has ended, then go on.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_at.c, src/lobby/f/lb_dd04.c.
   The names are those projects'.

   Page steps 6 to 15 (BrowserState.step while BrowserState.mode is BMODE_RUN; PAGE_STEP_*): each waits for the request
   or the image that is out to end, then does what the pad asked for.
     6 wait_for_cancel_then_show_page         7 wait_for_cancel_then_go_in_history   8 end_wait_and_reset_browser
     9 end_wait_and_request_url (File 2: Browser_AddressAction)                      10 end_wait_and_reload_page
     11 wait_for_cancel_then_quit_one          12 wait_for_cancel_then_quit_two
        (File 2 has its own copies of these two, in waiting_for_requests_to_end_f2.c)
     13 wait_for_answer_then_show_error        14 wait_for_cancel_then_show_error
     15 Page_WaitPostThenLeave (frame.c) */

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "waiting_for_requests_to_end_decls.h"

void BsUrlSet(void *, void *);

void To_NetErrorDialog(s32);
s32 BsRequestCheck(void *);

/* Keeps the browser moving until what was stopped has ended, then shows the page again: the page's request, the reading
   of its HTML (dropped at once) or the images.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3920
void wait_for_cancel_then_show_page(void) {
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

/* Goes back (histDir 1) or forward (2) in the page history.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3A20
void wait_for_cancel_then_go_in_history(void) {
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

/* Sends the browser back to the start of its normal mode.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls Browser_ResetToModeOne)
void end_wait_and_reset_browser(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        Browser_ResetToModeOne();
        break;
    }
}

/* Asks for the page at the address kept in gBrowserState->url.
   File 1 JP/US only.
   File 1 only. */
void end_wait_and_request_url(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
        BrowserReq_Post((char **)gBrowserWork->urlWork);
        To_BodyMain_RcvSrc();
        break;
    }
}

/* Loads the page again.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls Page_ReloadOrShow)
void end_wait_and_reload_page(void) {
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

/* Ends the browser, with end type 1.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3BF0
void wait_for_cancel_then_quit_one(void) {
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

/* Ends the browser, with end type 2.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3C60
void wait_for_cancel_then_quit_two(void) {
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

/* Once the request has its answer, puts up the network error dialog over the page.
   File 1 JP/US + File 2 only.
   Both games. */
void wait_for_answer_then_show_error(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step = 5;
    }
}

/* Puts up the network error dialog over the page.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F3D20
void wait_for_cancel_then_show_error(void) {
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
