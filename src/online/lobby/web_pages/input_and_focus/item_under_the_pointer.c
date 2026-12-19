/* BOTH GAMES | online > lobby > web pages > input and focus > item_under_the_pointer.c */
/* NETWK.BIN: finds what the browser's pointer rests on.
   One function, Page_PointAt (a draft that does not match yet): it leaves the scroll bars' strips alone, then looks
   for the page item under the pointer and gives it the focus. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserSub ((BrowserSub *)D_0023C094)

#ifdef NON_MATCHING /* loop registers and strength reduction differ, 152 of 160 words; try level 2 */
/* Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was. Sets
   the status line to show the page's title when the page has a status bar, and when no item is under the pointer.
   Both games. */
void Page_PointAt(void) {
    s32 i;

    if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
        D_0023C08C->dlgStatusState = BDLG_STATUS_TITLE;
    }
    if ((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
        if (gBrowserSub->cursorX > 0x270 - gBrowserState->marginRight) {
            return;
        }
        if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
            if (gBrowserSub->cursorY > 0x19C - gBrowserState->marginBottom && gBrowserSub->cursorY < 0x1AC) {
                return;
            }
        } else if (gBrowserSub->cursorY > 0x1B0 - gBrowserState->marginBottom
                   && gBrowserSub->cursorY < 0x1C0 - gBrowserState->marginBottom) {
            return;
        }
    }
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *item = (BrowserObj *)D_0023C08C->pageObj[i];
        f32 dx;
        f32 dy;

        if (item == NULL) {
            break;
        }
        if (item->active == 0) {
            continue;
        }
        dx = item->x - gBrowserState->x;
        if (gBrowserSub->cursorX < dx) {
            continue;
        }
        if (!(gBrowserSub->cursorX <= item->w + dx)) {
            continue;
        }
        dy = item->y - gBrowserState->y;
        if (gBrowserSub->cursorY <= dy) {
            continue;
        }
        if (!(gBrowserSub->cursorY < item->h + dy)) {
            continue;
        }
        switch (item->kind) {
        case PAGE_OBJ_LINK:
        case PAGE_OBJ_STRUCK:
        case PAGE_OBJ_UNDERLINED:
            if (*item->s1 != 0) {
                D_0023C08C->focus = i;
                return;
            }
            break;
        case PAGE_OBJ_IMAGE:
            if ((item->active == PAGE_IMG_MAP || item->active == PAGE_IMG_INPUT) && item->sub != 0) {
                D_0023C08C->focus = i;
                return;
            }
            break;
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            D_0023C08C->focus = i;
            return;
        }
    }
    D_0023C08C->dlgStatusState = BDLG_STATUS_TITLE;
}
#endif
