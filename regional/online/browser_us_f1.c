// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* US FILE 1 ONLY | online > browser_us_f1.c */
/* NETWK.BIN of US File 1 (SLUS_207.65): browser select-list navigation, pointer-move guard, and &#039; HTML entity
   added in US File 1 and carried into File 2 (pointer_and_keys_f2.c, character_entities_f2.c).

   Select_Down / Select_Up from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_focus.c.
   HTML entity macro from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
   mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aq.c. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "keyboard.h"
#include "netwk_browser.h"
#include "lobby_talking_to_the_server_decls.h"

#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])

void UsBrowser_CloseSelectList(void) {
    gBrowserSub->cursorY =
        10.0f + (((BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj])->y - (f32)gBrowserState->y);
    gBrowserSub->listCount = 0;
    gBrowserSub->activeObj = 0;
    Lobby_PlayCancelSound();
}

void UsBrowser_SelectDown(void) {
    gBrowserSub->cursorX = 10.0f + (PAGE_OBJ(gBrowserSub->activeObj)->x - gBrowserState->x);
    if (gBrowserSub->listUp != 0) {
        if (gBrowserSub->cursorY <= PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y - DROPLIST_ROW_H) {
            gBrowserSub->cursorY += DROPLIST_ROW_H;
        } else {
            if (gBrowserSub->listCount <= DROPLIST_ROWS) {
                return;
            }
            if (gBrowserSub->listTop > gBrowserSub->listCount - DROPLIST_ROWS) {
                return;
            }
            gBrowserSub->listTop++;
        }
    } else if (gBrowserSub->listCount < DROPLIST_ROWS + 1) {
        if (gBrowserSub->cursorY < 20.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y) +
                                       (gBrowserSub->listCount - 1) * DROPLIST_ROW_H) {
            gBrowserSub->cursorY += DROPLIST_ROW_H;
        } else {
            return;
        }
    } else {
        if (gBrowserSub->cursorY < 162.0f + (20.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y))) {
            gBrowserSub->cursorY += DROPLIST_ROW_H;
        } else {
            if (gBrowserSub->listTop > gBrowserSub->listCount - DROPLIST_ROWS) {
                return;
            }
            gBrowserSub->listTop++;
        }
    }
    play_cursor_sound();
}

void UsBrowser_SelectUp(void) {
    gBrowserSub->cursorX = 10.0f + (PAGE_OBJ(gBrowserSub->activeObj)->x - gBrowserState->x);
    if (gBrowserSub->listUp != 0) {
        if (gBrowserSub->listCount <= DROPLIST_ROWS) {
            if (gBrowserSub->cursorY > PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y -
                                           (gBrowserSub->listCount - 1) * DROPLIST_ROW_H) {
                gBrowserSub->cursorY -= DROPLIST_ROW_H;
            } else {
                return;
            }
        } else if (gBrowserSub->cursorY > PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y - 162.0f) {
            gBrowserSub->cursorY -= DROPLIST_ROW_H;
        } else {
            if (gBrowserSub->listTop == 1) {
                return;
            }
            gBrowserSub->listTop--;
        }
    } else if (gBrowserSub->cursorY >=
               DROPLIST_ROW_H + (20.0f + (PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y))) {
        gBrowserSub->cursorY -= DROPLIST_ROW_H;
    } else {
        if (gBrowserSub->listTop == 1) {
            return;
        }
        gBrowserSub->listTop--;
    }
    play_cursor_sound();
}

s32 UsBrowser_CanMovePointer(void) {
    SoftKeyboard *k = lpSKey;
    NetBrowserWork *b;
    u16 f;
    u32 c;

    c = k->usbPrevKey;
    if (c == USB_KEY_ENTER) {
        return -1;
    }
    if (c == USB_KEY_UP || c == USB_KEY_RIGHT || c == USB_KEY_LEFT || c == USB_KEY_DOWN) {
        return -1;
    }
    c = k->usbKey;
    if (c == USB_KEY_UP || c == USB_KEY_RIGHT || c == USB_KEY_LEFT || c == USB_KEY_DOWN) {
        return -1;
    }
    b = gBrowserWork;
    f = b->padHeld;
    if (f & BROWSER_PAD_LEFT || f & BROWSER_PAD_UP || f & BROWSER_PAD_RIGHT || f & BROWSER_PAD_DOWN) {
        return -1;
    }
    f = b->padPressed;
    if (f & BROWSER_PAD_LEFT || f & BROWSER_PAD_UP || f & BROWSER_PAD_RIGHT || f & BROWSER_PAD_DOWN) {
        return -1;
    }
    return b->stickTilt != 0 ? -1 : 1;
}

s32 UsHtml_AddApostrophe(u8 **cur, u8 *text) {
    if (gHtml->textLen > HTML_TEXT_FULL) {
        tagoutprintf2(gHtml->text);
    }
    text[gHtml->textLen++] = '\'';
    text[gHtml->textLen] = 0;
    return 0;
}
