/* BOTH GAMES | online > lobby > web pages > browser steps > waiting_for_the_page.c */
/* NETWK.BIN: two of the browser's per-frame steps while a page loads: waiting for the page to arrive, then reading it.

   The browser runs one step a frame (gBrowserState->step). While the page is requested, Browser_WaitForPage asks
   CheckHTMLSource what has arrived. When the page's source is in, the next step is BsBody03_PrsSrc, which runs the HTML
   parser a step each frame until it reports the page read. Both call MoveAndTransSet each frame to draw the browser.

   Page steps 1 and 3 (BrowserState.step while BrowserState.mode is BMODE_RUN): 1 Browser_WaitForPage,
   3 BsBody03_PrsSrc.
   Browser_WaitForPage calls retry_page_load (loading_and_cache/asking_for_a_page.c). */

#include "common.h"
#include "menu_ver.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "waiting_for_the_page_decls.h"

/* The page's <GAME-STYLE> has CANCEL: the page allows the player to cancel its load. */
#define PAGE_ALLOWS_CANCEL ((gBrowserState->style & PAGE_STYLE_CANCEL) >> 5)

/* The pad bits of NetBrowserWork.padPressed that these steps test. */
#define LOAD_PAD_CANCEL 0x8000      /* seen: cancels a load (a button pressed) */
#define LOAD_PAD_STOP PAD_BACK

u16 *run_html_parser_slice(s32);
int memcmp(const void *, const void *, u32);

/* One frame of waiting for the requested page: asks CheckHTMLSource what has arrived and acts on its answer.
   -2: the request failed: shows the network error dialog and moves to the next step. -1: tries the page's route
   again (or, on the game's own pages, quits the browser), unless the page is a data page (sign-in, account) that
   takes another way. 0: still waiting: when the page allows it, a button press stops the load. 1: the source is
   in: moves to the next step with the page marked as being parsed. 2: nothing yet.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_WaitForPage(void) {
    u16 flags;
    BrowserState *state;

    if ((s8)gBrowserState->initMode != 0 && (s8)gBrowserState->fade < 0) {
        MoveAndTransSet();
        return;
    }
    gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
    MoveAndTransSet();
    switch ((s8)CheckHTMLSource()) {
    case -2:
        gBrowserWork->endReason = 2;
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step++;
        break;
    case -1:
        if (gBrowserWork->firstPage != 0
            && memcmp(gBrowserState->url, gOwnPagePrefix, strlen(gOwnPagePrefix)) == 0) {
            To_QuitMain_Init(0);
            break;
        }
        switch (gBrowserState->pageMode) {
        case CSV_KIND_MENU:
        case CSV_KIND_PORTAL:
            break;
        case CSV_KIND_SESSION:
        case CSV_KIND_ACCOUNT:
            retry_page_load();
            return;
        }
        SetNextURL(BsRouteCurrent());
        To_BodyMain_ActDsp();
        break;
    case 0:
        state = gBrowserState;
        if ((state->style & PAGE_STYLE_CANCEL) >> 5) {
            flags = gBrowserWork->padPressed;
            if (((flags & LOAD_PAD_CANCEL) || (flags & LOAD_PAD_STOP)) && gBrowserWork->firstPage == 0
                && state->plain == 0) {
                state->page = PAGE_LOAD_STOPPED;
                To_ReqCancelWait(6);
            }
        }
        break;
    case 1:
        gBrowserState->step++;
        gBrowserState->page = PAGE_LOAD_PARSING;
        break;
    case 2:
        break;
    default:    /* match: a return, not a break: the original's compare chain keeps its delay slots empty */
        return;
    }
}

/* One frame of reading the page: runs a step of the HTML parser (run_html_parser_slice) and moves on by what it
   reports. 0: the page is being parsed (the player may stop it when the page allows cancel: the parse is cancelled and
   the browser goes back to step 6 of mode 1). 1: the parse goes on (the small loading mark shows). 2: the parse ended:
   data pages of the sign-in kinds are read again by retry_page_load; any other goes on to the next step. 3: the parse
   failed; goes on.
   File 1 JP/US + File 2 only.
   Both games. */
void BsBody03_PrsSrc(void) {
    u16 *reply;
    s32 kind;

    MoveAndTransSet();
    reply = run_html_parser_slice(0);
    if (reply == NULL) {
        return;
    }
    switch (*reply) {
    case 0:
        gBrowserState->page = PAGE_LOAD_PARSING;
        gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
        if (gBrowserState->styled != 0 && PAGE_ALLOWS_CANCEL
            && (gBrowserWork->padPressed & LOAD_PAD_CANCEL) && gBrowserWork->firstPage == 0
            && gBrowserState->plain == 0) {
            gBrowserState->page = PAGE_LOAD_PARSE_STOPPED;
            BsParseCancel();
            gBrowserState->mode = 1;
            gBrowserState->step = 6;
        }
        break;
    case 1:
        gBrowserState->page = PAGE_LOAD_PARSING_ON;
        gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING_SMALL;
        break;
    case 2:
        gBrowserState->page = PAGE_LOAD_PARSED;
        switch (gBrowserWork->dlgBoxKind) {
        case 0:
        case BDLG_KIND_NONE:
        case BDLG_KIND_LOADING:
        case BDLG_KIND_LOADING_SMALL:
        case BDLG_KIND_CLOSE:
            gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
            break;
        }
        kind = gBrowserState->prevPageMode;
        if ((kind == CSV_KIND_SESSION && gBrowserState->pageMode == CSV_KIND_SESSION)
            || (kind == CSV_KIND_ACCOUNT && gBrowserState->pageMode == CSV_KIND_ACCOUNT)) {
            retry_page_load();
            return;
        }
        gBrowserWork->tries = 0;
        gBrowserState->step++;
        break;
    case 3:
        gBrowserState->page = PAGE_LOAD_PARSED;
        gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING;
        gBrowserState->step++;
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gOwnPagePrefix[] = "lbs://";
