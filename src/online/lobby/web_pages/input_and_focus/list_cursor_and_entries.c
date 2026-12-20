/* BOTH GAMES | online > lobby > web pages > input and focus > list_cursor_and_entries.c */
/* NETWK.BIN: the cursor of a list of choices, and the entries of the list.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z68.c. */
#define lpSKey D_0023C050
#include "capcom/lobby_f.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "keyboard.h"
#include "netwk_browser.h"

#define gBrowserSub ((BrowserSub *)D_0023C094)

void play_cursor_sound(void);

typedef struct ListName {
    char name[0xD];
    char text[0xF7];
} ListName;

typedef struct ListState {
    s32 state;
    u8 _pad04[0x100];
} ListState;

extern ListName D_0068BA70[];
extern ListState D_0068BB70[];
extern u8 gParserCharClass[];

/* Moves the dialog's chosen line (BrowserSub.dlgCursor) up or down from the pad, the stick or the arrow keys, keeps
   it in 1..arg0 and calls play_cursor_sound when it changed.
   Both games. */
void List_MoveCursor(u8 arg0) {
    u32 pad;
    int key;
    u8 *cur;
    u8 flag;
    u8 old;
    NetBrowserWork *base;

    base = D_0023C08C;
    pad = base->padPressed;
    cur = &gBrowserSub->dlgCursor;
    old = *cur;

    if ((pad & BROWSER_PAD_LEFT) || (pad & BROWSER_PAD_UP)
#ifdef VERSION_F2 /* File 2 tests the byte before the direction (0x4F8A8) */
        || ((flag = base->pointerStop) && base->stickDir >= 8 && base->stickDir <= 15)
#else
        || ((flag = base->stickTilt) && base->stickDir >= 8 && base->stickDir <= 15)
#endif
        || (key = lpSKey->usbKey) == USB_KEY_LEFT || key == USB_KEY_UP) {
        (*cur)--;
    } else if ((pad & BROWSER_PAD_RIGHT) || (pad & BROWSER_PAD_DOWN)
               || (flag && base->stickDir > 0 && base->stickDir <= 7) || key == USB_KEY_RIGHT
               || key == USB_KEY_DOWN) {
        (*cur)++;
    }
    cur = &gBrowserSub->dlgCursor;
    if (*cur <= 0) {
        *cur = 1;
    } else if (arg0 < *cur) {
        *cur = arg0;
    }
    if (old != gBrowserSub->dlgCursor) {
        play_cursor_sound();
    }
}

/* Reads a list entry's name and text from a comma-separated record, and sets the entry's state from the digit after
   them.
   Both games. */
void parse_list_entry_fields(u8 n, u8 *src) {
    int i;
    ListName *e;
    ListState *st;
    ListName *out;
    int j;
    u8 c;

    st = (ListState *)((u8 *)D_0068BB70 + n * 0x104);
    st->state = 0;
    i = 0;
    e = (ListName *)((u8 *)D_0068BA70 + n * 0x104);
    while (i < 0xC) {
        c = src[i];
        if (c == ',') {
            break;
        }
        if (c == 0) {
            return;
        }
        e->name[i] = c;
        i++;
    }
    if (src[i] != ',') {
        while (i < 0x100) {
            c = src[i];
            if (c == ',') {
                break;
            }
            if (c == 0) {
                return;
            }
            i++;
        }
    }
    i++;
    j = 0;
    out = e; /* match: the two halves of a pair are stored through different copies of the pointer */
    while (i < 0x100 && j < 0xF4) {
        c = src[i];
        if (gParserCharClass[c] & 1) {
            out->text[j] = c;
            e->text[j + 1] = src[i + 1];
            i += 2;
            j += 2;
        } else if (c == 0) {
            return;
        } else if (c == ',') {
            break;
        } else {
            e->text[j] = c;
            i++;
            j++;
        }
    }
    i++;
    c = src[i];
    if (c == '0') {
        st->state = 3;
    } else if (c == '1') {
        st->state = 1;
    } else if (c == '2') {
        st->state = 2;
    } else {
        st->state = 0;
    }
}
