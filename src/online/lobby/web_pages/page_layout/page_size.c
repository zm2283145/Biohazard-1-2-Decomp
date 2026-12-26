/* BOTH GAMES | online > lobby > web pages > page layout > page_size.c */
/* NETWK.BIN: the page's size and margins.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */

#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"

void grow_page_size(s32 x, s32 y);

/* Grows the page to reach x, y.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E2A20
void grow_page_size_to_u16(s32 x, s32 y) {
    grow_page_size(x & 0xFFFF, y & 0xFFFF);
}

/* Grows the page to reach x, y, and works out the scroll bars' scale; a page larger than the view gets the bar of that
   direction.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E2C00
void grow_page_size(s32 x, s32 y) {
    if (gBrowserState->pageH < y) {
        gBrowserState->pageH = y;
        gBrowserState->vThumbLen = 0x20490 / gBrowserState->pageH;
        if (gBrowserState->pageH > PAGE_VIEW_H) {
            gBrowserState->vScroll = 1;
        }
    }
    if (x >= gBrowserState->pageW) {
        gBrowserState->pageW = x;
        gBrowserState->hThumbLen = 0x4EB40 / gBrowserState->pageW;
        if (gBrowserState->pageW > PAGE_VIEW_W) {
            gBrowserState->hScroll = 1;
        }
    }
}

/* True for a page whose <CSV> block holds the lobby's data, which draws no form fields.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Page_IsDataPage(void) {
    switch (gBrowserState->pageMode) {
    case CSV_KIND_SESSION:
    case CSV_KIND_ACCOUNT:
    case CSV_KIND_SERVERS:
    case CSV_KIND_RESULT:
        return 1;
    }
    return 0;
}

/* Sets the page's margins: wide ones at the top and bottom for a page with a front label, else by its style flags. A
   page with a label, a vertical scroll bar and scroll 1 (both from <GAME-STYLE>) also sets dlgHScrollState.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_SetMargins(u8 frontLabel, u8 scroll) {
    gBrowserState->marginTop = 0x10;
    gBrowserState->marginBottom = 0x10;
    gBrowserState->marginLeft = 0x14;
    gBrowserState->marginRight = 0x14;
    if (frontLabel > 0) {
        gBrowserState->marginTop = 0x30;
        gBrowserState->marginBottom = 0x30;
        gBrowserState->marginLeft = 0x14;
        gBrowserState->marginRight = 0x14;
        if ((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1 && scroll == 1) {
            gBrowserWork->dlgHScrollState = 1;
        }
    } else if (gBrowserState->style & PAGE_STYLE_POINTER) {
        if ((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
            if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                gBrowserState->marginTop = 0x10;
                gBrowserState->marginBottom = 0x10;
            }
            gBrowserState->marginLeft = 0x14;
            gBrowserState->marginRight = 0x14;
        }
    } else {
        gBrowserState->marginBottom = 0x22;
        gBrowserState->marginTop = 0x22;
        gBrowserState->marginRight = 0x1C;
        gBrowserState->marginLeft = 0x1C;
    }
}
