// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | online > lobby > web pages > browser steps > page_has_arrived.c */
/* NETWK.BIN: what the browser does once a page has been fetched.
   One function, lay_out_arrived_page: it takes the fetch result, gives the page its scroll bars and background, asks
   for the page's pictures and scrolls to the anchor the address named.
   src: MH2-DECOMP (CC0) src/lobby/portal_steps.c Portal_PageReady and Page_ClampScroll, with Outbreak's differences.

   Page step 4 (BrowserState.step while BrowserState.mode is BMODE_RUN): lay_out_arrived_page. Portal_ShowErrorPage and
   request_page_images are called by it. */
#include "common.h"
#include "browser_calls.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "sce.h"
#include "lobby_talking_to_the_server_decls.h"
#include "online_lobby_web_pages_dialogs_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"

/* Keeps a scroll position at most max; one within it is pulled back by back pixels.
   File 1 JP/US + File 2 only.
   Both games. */
static inline void Page_ClampScroll(s32 *pos, s32 max, s32 back) {
    if (max < *pos) {
        *pos = max;
    } else {
        *pos -= back;
    }
}

/* Takes the fetch result, then lays the new page out and scrolls to the anchor its address named.
   File 1 JP/US + File 2 only.
   Both games. */
void lay_out_arrived_page(void) {
    u16 i;
    u8 used;
    u8 *layer;
    BrowserObj *item;

    if (gBrowserState->vThumbLen == 0) {
        gBrowserState->vThumbLen = 1;
    }
    if (gBrowserState->hThumbLen == 0) {
        gBrowserState->hThumbLen = 1;
    }
    gBrowserState->vThumbY = 16;
    gBrowserState->hThumbX = 16;
    if (gBrowserState->pageMode != 0) {
        switch (Portal_HandleData()) {
        case 0:
        case 1:
            return;
        case 2:
            break;
        case -1:
        case -2:
            gBrowserWork->atMmbbUrl = 0;
            switch ((s8)Portal_ShowErrorPage()) {
            case 1:
                gBrowserState->pageMode = CSV_KIND_NONE;
                gBrowserState->plain = 0;
                return;
            default:
                gBrowserState->pageMode = CSV_KIND_NONE;
                gBrowserState->plain = 0;
                break;
            }
            break;
        case -9:
            gBrowserState->pageMode = CSV_KIND_NONE;
            break;
        }
    }
    gBrowserWork->dlgBackImgState = BDLG_BACK_NONE;
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item == NULL || (used = item->active) == 0) {
            break;
        }
        if (item->kind == PAGE_OBJ_IMAGE && used == 1) {
            gBrowserWork->dlgBackImgState = BDLG_BACK_FIND;
        }
    }
    layer = &gBrowserWork->dlgBoxKind;
    switch (*layer) {
    case BDLG_KIND_LOADING:
    case BDLG_KIND_LOADING_SMALL:
        *layer = BDLG_KIND_NONE;
        break;
    }
    request_page_images();
    if (strlen(gBrowserState->urlAnchor) != 0) {
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            item = (BrowserObj *)gBrowserWork->pageObj[i];
            if (item == NULL || item->active == 0) {
                break;
            }
            if (item->kind == PAGE_OBJ_ANCHOR && strcmp(item->s1, gBrowserState->urlAnchor) == 0) {
                gBrowserState->x = ((BrowserObj *)gBrowserWork->pageObj[i])->x;
                gBrowserState->y = ((BrowserObj *)gBrowserWork->pageObj[i])->y;
                if (gBrowserState->x < 0) {
                    gBrowserState->x = 0;
                }
                Page_ClampScroll(&gBrowserState->x, gBrowserState->pageW - 0x248, 20);
                if (gBrowserState->y < 0) {
                    gBrowserState->y = 0;
                }
                Page_ClampScroll(&gBrowserState->y, gBrowserState->pageH - 0x17C, 40);
                break;
            }
        }
    }
    MoveAndTransSet();
    gBrowserState->step++;
    gBrowserWork->firstPage = 0;
    if (gBrowserWork->atMmbbUrl == 0) {
        gBrowserState->fade = 16;
    }
}
