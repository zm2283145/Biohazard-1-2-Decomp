/* BOTH GAMES | online > lobby > web pages > browser steps > page_has_arrived.c */
/* NETWK.BIN: what the browser does once a page has been fetched.
   One function, lay_out_arrived_page, a draft that does not match yet: it takes the fetch result, gives the page its
   scroll bars and background, asks for the page's pictures and scrolls to the anchor the address named.

   Page step 4 (BrowserState.step while BrowserState.mode is BMODE_RUN): lay_out_arrived_page. Portal_ShowErrorPage and
   request_page_images are called by it. */
#include "common.h"
#include "browser_calls.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "capcom/html.h"

#define gBrowserState ((BrowserState *)D_0023C090)

s32 func_0056C450(void);
s32 Portal_ShowErrorPage(void);
void request_page_images(u8 *layer);
int strlen(const char *);
int strcmp(const char *, const char *);

#ifdef NON_MATCHING /* 244 of 245 instructions: how the item index is shared differs */
/* Takes the fetch result, then lays the new page out and scrolls to the anchor its address named.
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
        switch ((s8)func_0056C450()) {
        case 0:
        case 1:
            return;
        case 2:
            break;
        case -1:
        case -2:
            D_0023C08C->atMmbbUrl = 0;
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
    D_0023C08C->dlgBackImgState = BDLG_BACK_NONE;
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        item = (BrowserObj *)D_0023C08C->pageObj[i];
        if (item == NULL || (used = item->active) == 0) {
            break;
        }
        if (item->kind == PAGE_OBJ_IMAGE && used == 1) {
            D_0023C08C->dlgBackImgState = BDLG_BACK_FIND;
        }
    }
    layer = &D_0023C08C->dlgBoxKind;
    switch (*layer) {
    case BDLG_KIND_LOADING:
    case BDLG_KIND_LOADING_SMALL:
        *layer = BDLG_KIND_NONE;
        break;
    }
    request_page_images(layer);
    if (strlen(gBrowserState->urlAnchor) != 0) {
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            item = (BrowserObj *)D_0023C08C->pageObj[i];
            if (item == NULL || item->active == 0) {
                break;
            }
            if (item->kind == PAGE_OBJ_ANCHOR && strcmp(item->s1, gBrowserState->urlAnchor) == 0) {
                gBrowserState->x = item->x;
                gBrowserState->y = item->y;
                if (gBrowserState->x < 0) {
                    gBrowserState->x = 0;
                }
                if (gBrowserState->pageW - 0x248 < gBrowserState->x) {
                    gBrowserState->x = gBrowserState->pageW - 0x248;
                } else {
                    gBrowserState->x -= 20;
                }
                if (gBrowserState->y < 0) {
                    gBrowserState->y = 0;
                }
                if (gBrowserState->pageH - 0x17C < gBrowserState->y) {
                    gBrowserState->y = gBrowserState->pageH - 0x17C;
                } else {
                    gBrowserState->y -= 40;
                }
                break;
            }
        }
    }
    MoveAndTransSet();
    gBrowserState->step++;
    D_0023C08C->firstPage = 0;
    if (D_0023C08C->atMmbbUrl == 0) {
        gBrowserState->fade = 16;
    }
}
#endif
