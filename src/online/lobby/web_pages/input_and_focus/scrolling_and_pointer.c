/* BOTH GAMES | online > lobby > web pages > input and focus > scrolling_and_pointer.c */
/* NETWK.BIN: scrolls the page, by the pad or the pointer on the scroll bars, and keeps both within the page.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z61.c, src/lobby/f/lb_z54.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gBrowserSub D_0023C094
#define Page_PointerScroll Page_PointerScroll
#define Browser_Move move_page_by_pad
#define gBrowserState D_0023C090

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

/* Puts the pointer at (150, 100), with no drag and no dialog.
   Both games. */
// src: MH1 0x005F73C0
void reset_pointer_and_dialog(void) {
    gBrowserSub->dlgStep = DLG_STEP_RUN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
    gBrowserSub->cursorX = 150;
    gBrowserSub->cursorY = 100;
    gBrowserSub->dragX = 0;
    gBrowserSub->dragY = 0;
}

/* A click of the pointer on the page's scroll bars (no drop-down list open): an arrow scrolls by 20 and is
 * drawn pressed, the track before or after the thumb scrolls by a page (359 down, 512 across) and places the thumb
 * again.
 * Both games. */
void Page_PointerScroll(void) {
    if (gBrowserSub->listCount != 0) {
        return;
    }
    if (gBrowserSub->cursorX > gBrowserState->marginLeft + PAGE_VIEW_W &&
        640 - gBrowserState->marginRight > gBrowserSub->cursorX) {
        if (gBrowserState->pageH == 0) {
            return;
        }
        if (gBrowserSub->cursorY >= gBrowserState->marginTop && gBrowserSub->cursorY < gBrowserState->marginTop + 16) {
            Browser_Move(0, -20, BMOVE_UP);
            D_0023C08C->dlgVScrollState = BDLG_SCROLL_FIRST_PRESSED;
            return;
        }
        if (gBrowserSub->cursorY > PAGE_VIEW_H && gBrowserState->marginTop + PAGE_VIEW_H > gBrowserSub->cursorY) {
            Browser_Move(0, 20, BMOVE_DOWN);
            D_0023C08C->dlgVScrollState = BDLG_SCROLL_SECOND_PRESSED;
            return;
        }
        if (gBrowserSub->cursorY > gBrowserState->marginTop + 16 &&
            gBrowserState->marginTop + PAGE_VIEW_H > gBrowserSub->cursorY) {
            if (gBrowserState->vThumbY > gBrowserSub->cursorY) {
                gBrowserState->y -= 359;
            }
            if (gBrowserSub->cursorY > gBrowserState->vThumbY + gBrowserState->vThumbLen) {
                gBrowserState->y += 359;
            }
            gBrowserState->vThumbY = gBrowserState->y * 348 / gBrowserState->pageH + 16;
        }
    }
    if (gBrowserSub->cursorY > gBrowserState->marginTop + PAGE_VIEW_H &&
        428 - gBrowserState->marginBottom > gBrowserSub->cursorY &&
        gBrowserState->pageW != 0) {
        if (gBrowserSub->cursorX >= gBrowserState->marginRight &&
            gBrowserSub->cursorX < gBrowserState->marginRight + 16) {
            Browser_Move(-20, 0, BMOVE_LEFT);
            D_0023C08C->dlgHScrollState = BDLG_SCROLL_FIRST_PRESSED;
            return;
        }
        if (gBrowserSub->cursorX > 588 && gBrowserState->marginRight + PAGE_VIEW_W > gBrowserSub->cursorX) {
            Browser_Move(20, 0, BMOVE_RIGHT);
            D_0023C08C->dlgHScrollState = BDLG_SCROLL_SECOND_PRESSED;
            return;
        }
        if (gBrowserSub->cursorX > gBrowserState->marginRight + 16 &&
            gBrowserState->marginRight + 588 > gBrowserSub->cursorX) {
            if (gBrowserState->hThumbX > gBrowserSub->cursorX) {
                gBrowserState->x -= 512;
            }
            if (gBrowserSub->cursorX > gBrowserState->hThumbX + gBrowserState->hThumbLen) {
                gBrowserState->x += 512;
            }
            gBrowserState->hThumbX = gBrowserState->x * 552 / gBrowserState->pageW + 16;
        }
    }
}

/* Keeps the scroll position within the page (the view is PAGE_VIEW_W by PAGE_VIEW_H) and the pointer within the
 * screen's margins.
 * Both games. */
// src: MH2 0x0073D4D0
void Page_Clamp(void) {
    s32 lim;

    if (gBrowserState->y < 0) {
        gBrowserState->y = 0;
    }
    lim = gBrowserState->pageH - PAGE_VIEW_H;
    if (gBrowserState->y > lim) {
        gBrowserState->y = lim;
    }
    if (gBrowserState->x < 0) {
        gBrowserState->x = 0;
    }
    lim = gBrowserState->pageW - PAGE_VIEW_W;
    if (gBrowserState->x > lim) {
        gBrowserState->x = lim;
    }
    if (gBrowserSub->cursorY < gBrowserState->marginTop) {
        gBrowserSub->cursorY = gBrowserState->marginTop;
    }
    if (gBrowserSub->cursorY > 438 - gBrowserState->marginBottom) {
        gBrowserSub->cursorY = 438 - gBrowserState->marginBottom;
    }
    if (gBrowserSub->cursorX < gBrowserState->marginLeft) {
        gBrowserSub->cursorX = gBrowserState->marginLeft;
    }
    if (gBrowserSub->cursorX > 630 - gBrowserState->marginRight) {
        gBrowserSub->cursorX = 630 - gBrowserState->marginRight;
    }
}


/* Scrolls the page by (dx, dy), closing an open drop-down list.
   Both games. */
// src: MH1 0x005FD3B0
void ScrollXY(s32 dx, s32 dy) {
    gBrowserState->x += dx;
    gBrowserState->y += dy;
    gBrowserSub->listCount = 0;
}

/* A move by the pad (BMOVE_*): scrolls the page by (dx, dy), or the open drop-down list by dy lines.
   Both games. */
void move_page_by_pad(s32 dx, s32 dy, u8 kind) {
    switch (kind) {
    case BMOVE_UP:
    case BMOVE_DOWN:
    case BMOVE_LEFT:
    case BMOVE_RIGHT:
        gBrowserState->x += dx;
        gBrowserState->y += dy;
        break;
    case BMOVE_LIST_UP:
    case BMOVE_LIST_DOWN:
        gBrowserSub->listTop += (u8)dy;
        break;
    }
    D_0023C08C->pressTimer = 2;
    gBrowserSub->moveKind = kind;
}
