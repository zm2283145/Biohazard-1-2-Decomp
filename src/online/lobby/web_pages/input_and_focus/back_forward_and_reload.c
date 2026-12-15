/* BOTH GAMES | online > lobby > web pages > input and focus > back_forward_and_reload.c */
/* NETWK.BIN: the player's way back, forward and reload.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z57.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gBrowserState D_0023C090
#define Browser_GoBack historyBack
#define gBrowserSub D_0023C094

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

s32 BsRouteForwardCheck(void);
char *BsRouteForward(void);
void SetNextURL(char *url);
void To_BodyMain_ActDsp(void);
void To_BodyMain_RcvSrc(void);
s32 BsRouteReloadCheck(void);
char *BrowserReq_Reload(void);

/* Opens the next page of the history, or shows this one again when there is none. */
// src: MH1 0x005F9440
void historyForward(void) {
    char *url;

    if (BsRouteForwardCheck() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    url = BsRouteForward();
    if (url == NULL) {
        To_BodyMain_ActDsp();
        return;
    }
    gBrowserState->fromTop = 0;
    SetNextURL(url);
    To_BodyMain_RcvSrc();
}

#pragma push
#pragma optimization_level 4
/* Goes back in the history: shows the page again when there is nowhere to go, else opens the page before. */
// src: MH2 0x0073C2A0
// src: MH1 0x005F94B0
void Browser_GoBack(void) {
    char *url;

    if (BrowserHist_CanBack() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    url = BrowserHist_Back();
    if (url == NULL) {
        To_BodyMain_ActDsp();
        return;
    }
    SetNextURL(url);
    To_BodyMain_RcvSrc();
}

/* Asks for the page again when the browser may reload it and no style wait is running; with nothing to ask for, shows
 * the page as it is. */
void Page_ReloadOrShow(void) {
    char *url;

    if (BsRouteReloadCheck() != 0) {
        /* match: a switch on the one value; an if compiles to three instructions fewer. */
        switch (gBrowserState->styleWait) {
        default:
            return;
        case 0:
            url = BrowserReq_Reload();
            if (url == NULL) {
                To_BodyMain_ActDsp();
            } else {
                D_0023C08C->unk68E83 = 0;
                gBrowserSub->dlgMode = 0;
                gBrowserSub->listCount = 0;
                SetNextURL(url);
                To_BodyMain_RcvSrc();
            }
            return;
        }
    }
}

#pragma pop
