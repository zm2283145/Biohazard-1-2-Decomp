/* FILE 2 ONLY | online > lobby > web pages > input and focus > pointer_and_keys_f2.c */
/* NETWK.BIN, File 2: closing a page's open select list, moving its cursor, and a check of the keyboard and pad.
   close_open_select_list is the select list's close; Select_Down and Select_Up move its cursor a row;
   check_pointer_move_allowed says whether the pointer may be moved
   by the stick now, or a key or button has already moved the choice. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/browser.h"
#include "keyboard.h"
#include "netwk_browser.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_decls.h"

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])



/* Closes the open select list: puts the pointer 10 below the top of the list's field in view and plays the cancel
   sound.
   File 2 only. */
void close_open_select_list(void) {
    gBrowserSub->cursorY =
        10.0f + (((BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj])->y - (f32)gBrowserState->y);
    gBrowserSub->listCount = 0;
    gBrowserSub->activeObj = 0;
    Lobby_PlayCancelSound();
}

/* Moves the open list's cursor down a row (DROPLIST_ROW_H); at the last row shown, scrolls a list of more than
   DROPLIST_ROWS options (listTop, its first option shown). The list opens below its field, or above it (listUp). The
   cursor sound plays when something moved.
   File 2 only. */
// src: MH2 Select_Down (mh2-decomp, CC0): src/lobby/page_focus.c
void Select_Down(void) {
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

/* Moves the open list's cursor up a row; at the first row shown, scrolls the list back. The cursor sound plays when
   something moved.
   File 2 only. */
// src: MH2 Select_Up (mh2-decomp, CC0): src/lobby/page_focus.c
void Select_Up(void) {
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

/* -1 when a key or button has already moved the choice: the Enter key or an arrow key was down last frame, an arrow
   key is down now, a direction button was held or pressed, or the stick is moving the pointer; else 1.
   File 2 only. */
s32 check_pointer_move_allowed(void) {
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
