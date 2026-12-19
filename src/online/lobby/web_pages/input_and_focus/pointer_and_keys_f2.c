/* FILE 2 ONLY | online > lobby > web pages > input and focus > pointer_and_keys_f2.c */
/* NETWK.BIN, File 2: closing a page's open select list, and a check of the keyboard and pad.
   close_open_select_list is the select list's close; check_pointer_move_allowed says whether the pointer may be moved
   by the stick now, or a key or button has already moved the choice. */
#include "common.h"
#include "capcom/types_4.h"
#define lpSKey D_0023C050
#define gBrowserState D_0023C090
#define gBrowserSub D_0023C094
#include "capcom/browser.h"
#include "keyboard.h"
#include "netwk_browser.h"

void func_0058D450(void);


/* Closes the open select list: puts the pointer 10 below the top of the list's field in view and plays the cancel
   sound.
   File 2 only. */
void close_open_select_list(void) {
    gBrowserSub->cursorY =
        10.0f + (((BrowserObj *)D_0023C08C->pageObj[gBrowserSub->activeObj])->y - (f32)gBrowserState->y);
    gBrowserSub->listCount = 0;
    gBrowserSub->activeObj = 0;
    func_0058D450();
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
    b = D_0023C08C;
    f = b->padHeld;
    if (f & BROWSER_PAD_LEFT || f & BROWSER_PAD_UP || f & BROWSER_PAD_RIGHT || f & BROWSER_PAD_DOWN) {
        return -1;
    }
    f = b->padPressed;
    if (f & BROWSER_PAD_LEFT || f & BROWSER_PAD_UP || f & BROWSER_PAD_RIGHT || f & BROWSER_PAD_DOWN) {
        return -1;
    }
    return b->pointerStop != 0 ? -1 : 1;
}
