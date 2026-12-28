/* BOTH GAMES | online > lobby > web pages > loading and cache > asking_for_a_page.c */
/* NETWK.BIN: asks for a page, signs in to the portal, and tries a failed page again.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z61.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "collection_f2.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "sce.h"
#include "asking_for_a_page_decls.h"

void BsUrlSet(void *work, char *url);
void To_NetErrorDialog(s32);

char gConnectionIdField[16] = "connection-id";

/* Posts the user ID (the one typed in the page's form when it differs from the account's) and the connection ID to the
 * page's address. -1 when the form has no room for them.
 * File 1 JP/US + File 2 only.
 * Both games. */
s32 Browser_PostLogin(void) {
    s32 r;
    char *id = gBrowserState->formLoginId;

    if (*(u8 *)id != 0 && strcmp(id, gBrowserAccount) != 0) {
        r = BrowserForm_Add(gUserIdField, gBrowserState->formLoginId);
    } else {
        r = BrowserForm_Add(gUserIdField, gBrowserAccount);
    }
    if (r < 0) {
        return -1;
    }
    if (BrowserForm_Add(gConnectionIdField, gBrowserAccount + 0x11) < 0) {
        return -1;
    }
    BrowserReq_Post((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
    gBrowserState->plain = gBrowserAwaitingAnswer = 1;
#else
    gBrowserState->plain = 1;
#endif
    return 1;
}


/* Makes url the page asked for.
   File 1 JP/US + File 2 only.
   Both games. */
void SetNextURL(char *url) {
    memset(gBrowserState->url, 0, sizeof(gBrowserState->url));
    strcpy(gBrowserState->url, url);
    BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
}

/* After the first page failed, goes back to the start address: sends the ids again when it is the session's, else loads
   it again, and returns 2. Returns 0 on any other page and after the third try (File 2: the second).
   File 1 JP/US + File 2 only.
   Both games. */
s32 return_to_start_address(void) {
    if (gBrowserWork->firstPage != 1) {
        return 0;
    }
    SetNextURL((char *)gBrowserWork->startUrl);
    if (++gBrowserWork->tries != BY_GAME(3, 2)) {
        if (strcmp((char *)gBrowserWork->startUrl, D_008B5BCC) == 0) {
            Browser_PostLogin();
            To_BodyMain_RcvSrc();
        } else {
            Browser_ResetToModeOne();
        }
        return 2;
    }
    return 0;
}

/* Reads the page's data again and returns 1 when that worked. Otherwise, and after the third try (File 2: the second),
   puts up the network error dialog and returns 2.
   File 1 JP/US + File 2 only.
   Both games. */
s32 retry_page_load(void) {
    if (++gBrowserWork->tries != BY_GAME(3, 2)) {
        if (Portal_HandleData() == 1) {
            return 1;
        }
    }
    gBrowserState->pageMode = CSV_KIND_NONE;
    gBrowserWork->endReason = 3;
    To_NetErrorDialog(0);
    gBrowserSub->dlgCursor = 1;
    return 2;
}
