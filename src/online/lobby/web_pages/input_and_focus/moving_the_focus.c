/* BOTH GAMES | online > lobby > web pages > input and focus > moving_the_focus.c */
/* NETWK.BIN: moves the focus to a page item and scrolls to show it.
   One function, Page_ScrollToItem: it keeps the pointer's place on the screen and
   the page's scroll position together. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

#define ITEM(i) ((BrowserObj *)gBrowserWork->pageObj[i])

/* match: optimization level 4, as the page input code next to it (Page_Click, Page_PointAt) */
#pragma optimization_level 4
/* Moves the focus to a page item, scrolling the page until the item shows, and returns 1. With scrollToIt 0 it
   refuses an item below or right of the unscrolled view (the scroll position is not counted): it clears the focus
   and returns 0.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Page_ScrollToItem(u16 index, s8 scrollToIt) {
    if (scrollToIt == 0) {
        if (!(ITEM(index)->y <= 0x19C - gBrowserState->marginBottom)) {
            gBrowserWork->focus = 0;
            return 0;
        }
        if (!(ITEM(index)->x <= 0x270 - gBrowserState->marginRight)) {
            gBrowserWork->focus = 0;
            return 0;
        }
    }
    gBrowserSub->cursorY = 10.0f + (ITEM(index)->y - gBrowserState->y);
    if (gBrowserSub->cursorY > 0x17C) {
        gBrowserSub->cursorY = 0x17C;
        gBrowserState->y += 10.0f + (ITEM(index)->y - (gBrowserState->y + 0x17C));
    }
    if (gBrowserSub->cursorY < gBrowserState->marginTop) {
        gBrowserSub->cursorY = gBrowserState->marginTop + 10;
        gBrowserState->y -= 10.0f + (gBrowserState->y - ITEM(index)->y);
        if (ITEM(index)->y - gBrowserState->y < gBrowserState->marginTop) {
            gBrowserState->y -= gBrowserState->marginTop - (ITEM(index)->y - gBrowserState->y);
        }
    }
    gBrowserSub->cursorX = 10.0f + (ITEM(index)->x - gBrowserState->x);
    if (gBrowserSub->cursorX > 0x248) {
        gBrowserSub->cursorX = 0x248;
        gBrowserState->x += 10.0f + (ITEM(index)->x - (gBrowserState->x + 0x248));
    }
    if (gBrowserSub->cursorX < gBrowserState->marginTop) {
        gBrowserSub->cursorX = gBrowserState->marginTop + 10;
        gBrowserState->x -= 10.0f + (gBrowserState->x - ITEM(index)->x);
        if (ITEM(index)->x - gBrowserState->x < gBrowserState->marginLeft) {
            gBrowserState->x -= gBrowserState->marginLeft - (ITEM(index)->x - gBrowserState->x);
        }
    }
    gBrowserWork->focus = index;
    return 1;
}
#pragma optimization_level reset
