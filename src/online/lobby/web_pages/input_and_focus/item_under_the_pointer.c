// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | online > lobby > web pages > input and focus > item_under_the_pointer.c */
/* NETWK.BIN: finds what the browser's pointer rests on.
   One function, Page_PointAt: it leaves the scroll bars' strips alone, then looks
   for the page item under the pointer and gives it the focus. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

/* match: this compiler build at optimization level 4 (3.0b52 hoists the loop's loads differently) */
#pragma optimization_level 4

/* Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was. Sets
   the status line to show the page's title when the page has a status bar, and when no item is under the pointer.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/page_input.c Page_PointAt (mh2-decomp, CC0)
void Page_PointAt(void) {
    s32 i;
    BrowserObj *item;
    u8 drawKind;
    f32 x;
    f32 y;
    f32 pointerX;
    f32 pointerY;

    if (((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) != 0) {
        gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
    }
    if (((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) != 0) {
        if (gBrowserSub->cursorX > 624 - gBrowserState->marginRight) {
            return;
        }
        if (((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) != 0) {
            if (412 - gBrowserState->marginBottom < gBrowserSub->cursorY && gBrowserSub->cursorY < 428) {
                return;
            }
        } else if (gBrowserSub->cursorY > 432 - gBrowserState->marginBottom &&
                   gBrowserSub->cursorY < 448 - gBrowserState->marginBottom) {
            return;
        }
    }
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        /* match: the object is read through the address of its slot, as in Page_Click */
        item = (*(BrowserObj **)((u32)&gBrowserWork->pageObj[i]));
        if (item == NULL) {
            break;
        }
        if ((drawKind = item->active) == 0) {
            continue;
        }
        x = item->x - (f32)gBrowserState->x;
        pointerX = gBrowserSub->cursorX;
        if (pointerX < x) {
            continue;
        }
        if (!(pointerX <= item->w + x)) {
            continue;
        }
        y = item->y - (f32)gBrowserState->y;
        pointerY = gBrowserSub->cursorY;
        if (pointerY <= y) {
            continue;
        }
        if (!(pointerY < item->h + y)) {
            continue;
        }
        switch (item->kind) {
        case PAGE_OBJ_LINK:
        case PAGE_OBJ_STRUCK:
        case PAGE_OBJ_UNDERLINED:
            if ((u8)*item->s1 != 0) {
                gBrowserWork->focus = i;
                return;
            }
            break;
        case PAGE_OBJ_IMAGE:
            if (drawKind == PAGE_IMG_MAP || drawKind == PAGE_IMG_INPUT) {
                if (item->sub != 0) {
                    gBrowserWork->focus = i;
                    return;
                }
            }
            break;
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            gBrowserWork->focus = i;
            return;
        }
    }
    gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
}
