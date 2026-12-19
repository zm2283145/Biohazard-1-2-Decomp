/* BOTH GAMES | online > lobby > web pages > loading and cache > asking_for_a_page.c */
/* NETWK.BIN: asks for a page, signs in to the portal, and tries a failed page again.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z61.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gBrowserState D_0023C090
#define gBrowserSub D_0023C094

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

extern char *D_0023C098;        /* the account: its user ID, and at 0x11 its connection ID */
extern char D_005F2F68[];       /* "user-id" */
extern char D_005F2F70[];       /* "connection-id" */

#ifdef VERSION_F2
extern u8 f2_D_0024B328;        /* cleared when a browser request answers, set while idle */
#endif

s32 strcmp(const char *a, const char *b);
s32 func_0056E070(char *name, char *value);
void func_0056DFE0(void *url);
void *memset(void *dst, s32 c, u32 n);
char *strcpy(char *dst, const char *src);
void BsUrlSet(void *work, char *url);
extern char D_008B5BCC[];           /* MmbbData.sessionUrl */
void Browser_ResetToModeOne(void);
void To_BodyMain_RcvSrc(void);
s32 func_0056C450(void);
void To_NetErrorDialog(s32);

/* Posts the user ID (the one typed in the page's form when it differs from the account's) and the connection ID to the
 * page's address. -1 when the form has no room for them.
 * Both games. */
s32 Browser_PostLogin(void) {
    s32 r;
    char *id = gBrowserState->formLoginId;

    if (*(u8 *)id != 0 && strcmp(id, D_0023C098) != 0) {
        r = func_0056E070(D_005F2F68, gBrowserState->formLoginId);
    } else {
        r = func_0056E070(D_005F2F68, D_0023C098);
    }
    if (r < 0) {
        return -1;
    }
    if (func_0056E070(D_005F2F70, D_0023C098 + 0x11) < 0) {
        return -1;
    }
    func_0056DFE0(D_0023C08C->urlWork);
#ifdef VERSION_F2
    gBrowserState->plain = f2_D_0024B328 = 1;
#else
    gBrowserState->plain = 1;
#endif
    return 1;
}


/* Makes url the page asked for.
   Both games. */
void SetNextURL(char *url) {
    memset(gBrowserState->url, 0, sizeof(gBrowserState->url));
    strcpy(gBrowserState->url, url);
    BsUrlSet(D_0023C08C->urlWork, gBrowserState->url);
}

/* After the first page failed, goes back to the start address: sends the ids again when it is the session's, else loads
   it again, and returns 2. Returns 0 on any other page and after the third try (File 2: the second).
   Both games. */
s32 return_to_start_address(void) {
    if (D_0023C08C->firstPage != 1) {
        return 0;
    }
    SetNextURL((char *)D_0023C08C->startUrl);
    if (++D_0023C08C->tries != BY_GAME(3, 2)) {
        if (strcmp((char *)D_0023C08C->startUrl, D_008B5BCC) == 0) {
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
   Both games. */
s32 retry_page_load(void) {
    if (++D_0023C08C->tries != BY_GAME(3, 2)) {
        if ((s8)func_0056C450() == 1) {
            return 1;
        }
    }
    gBrowserState->pageMode = CSV_KIND_NONE;
    D_0023C08C->endReason = 3;
    To_NetErrorDialog(0);
    gBrowserSub->dlgCursor = 1;
    return 2;
}
