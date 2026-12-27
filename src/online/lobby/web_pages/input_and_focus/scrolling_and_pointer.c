/* BOTH GAMES | online > lobby > web pages > input and focus > scrolling_and_pointer.c */
/* NETWK.BIN: scrolls the page, by the pad or the pointer on the scroll bars, and keeps both within the page.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z61.c, src/lobby/f/lb_z54.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define Page_PointerScroll Page_PointerScroll
#define Browser_Move move_page_by_pad

#include "capcom/common_9.h"
#include "libc/stddef_3.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "keyboard.h"
#include "capcom/kbd.h"
#include "lobby_web_pages_input_and_focus_decls.h"

#ifndef VERSION_F2
char gPortalTopUrl[48] = "https://www01.kddi-mmbb.jp/00000002/CRS-top.jsp";
#endif

/* Puts the pointer at (150, 100), with no drag and no dialog.
   File 1 JP/US + File 2 only.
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
   drawn pressed, the track before or after the thumb scrolls by a page (359 down, 512 across) and places the thumb
   again.
   File 1 JP/US + File 2 only.
   Both games. */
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
            gBrowserWork->dlgVScrollState = BDLG_SCROLL_FIRST_PRESSED;
            return;
        }
        if (gBrowserSub->cursorY > PAGE_VIEW_H && gBrowserState->marginTop + PAGE_VIEW_H > gBrowserSub->cursorY) {
            Browser_Move(0, 20, BMOVE_DOWN);
            gBrowserWork->dlgVScrollState = BDLG_SCROLL_SECOND_PRESSED;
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
            gBrowserWork->dlgHScrollState = BDLG_SCROLL_FIRST_PRESSED;
            return;
        }
        if (gBrowserSub->cursorX > 588 && gBrowserState->marginRight + PAGE_VIEW_W > gBrowserSub->cursorX) {
            Browser_Move(20, 0, BMOVE_RIGHT);
            gBrowserWork->dlgHScrollState = BDLG_SCROLL_SECOND_PRESSED;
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
   screen's margins.
   File 1 JP/US + File 2 only.
   Both games. */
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FD3B0
void ScrollXY(s32 dx, s32 dy) {
    gBrowserState->x += dx;
    gBrowserState->y += dy;
    gBrowserSub->listCount = 0;
}

/* A move by the pad (BMOVE_*): scrolls the page by (dx, dy), or the open drop-down list by dy lines.
   File 1 JP/US + File 2 only.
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
    gBrowserWork->pressTimer = 2;
    gBrowserSub->moveKind = kind;
}

/* match: optimization level 4 from here on, as Monster Hunter 2's page_input.c */
#pragma optimization_level 4

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])
/* the open drop-down list's place on the screen */
#define LIST_X (PAGE_OBJ(gBrowserSub->activeObj)->x - (f32)gBrowserState->x)
#define LIST_Y (PAGE_OBJ(gBrowserSub->activeObj)->y - (f32)gBrowserState->y)
/* object i again, through the address of its slot built as index, work, offset (see Page_Click's match: note) */
#define PAGE_OBJ_BY_SLOT(i) \
    (*(BrowserObj **)(((i) << 2) + (u32)gBrowserWork + offsetof(NetBrowserWork, pageObj)))

/* A click of the pointer on the page. With a drop-down list open it goes to the list. Otherwise the object under the
 * pointer takes it: a text or password box opens the keyboard, a link or picture map is followed, a submit or reset
 * button acts on its form, a button goes to the portal's top page or quits, a drop-down list opens or closes, a radio
 * button clears the others of its name, a check box flips. File 2 first asks whether the pointer may act, and puts the
 * pointer on the list it opens.
 * File 1 JP/US + File 2 only. */
// src: MH2 src/lobby/page_input.c Page_Click (mh2-decomp, CC0), with Outbreak's changes
/* A click of the pointer on the page, below the scroll bars: picks from an open drop-down list, or acts on the object
   under the pointer (a text box opens the keyboard, a check or radio box changes, a link or image map is followed, an
   image button sends its form).
   match: the object under test is read again through the address of its slot (width, height, and the radio buttons'
   name, where the slot's address is built as index, work, offset): the original computes these addresses apart from
   the plain pageObj[i] reads. This is integer address arithmetic (the slot's address taken as a number), the same
   kind as Page_DrawFocus's; a plain `*(BrowserObj **)&work->pageObj[i]` is one instruction short. The second switch has
   its own variable (obj), which gives the original's registers.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_Click(void) {
    const NetBrowserWork *work;
    const BrowserState *state;
    const BrowserSub *subState;
    BrowserObj *item;
    BrowserObj *obj;
    s32 i;
    s32 j;
    s32 k;
    s32 layout;
    u8 drawKind;
    f32 left;
    f32 top;
    f32 right;
    u8 *name;

#ifdef VERSION_F2
    if ((s8)check_pointer_move_allowed() < 0) {
        return;
    }
#endif
    if (gBrowserSub->cursorY > 428 - gBrowserState->marginBottom) {
        return;
    }
    if (gBrowserSub->cursorX < gBrowserState->marginLeft ||
        gBrowserSub->cursorY < gBrowserState->marginTop ||
        gBrowserSub->cursorX > gBrowserState->marginLeft + PAGE_VIEW_W ||
        gBrowserSub->cursorY > gBrowserState->marginTop + PAGE_VIEW_H) {
        gBrowserSub->activeObj = 0;
        gBrowserSub->listCount = 0;
        return;
    }
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        work = gBrowserWork;
        item = (BrowserObj *)work->pageObj[i];
        if (item == NULL) {
            break;
        }
        if ((drawKind = item->active) == 0) {
            continue;
        }
        state = gBrowserState;
        subState = gBrowserSub;
        left = item->x - (f32)state->x;
        if ((f32)subState->cursorX < left ||
            !((f32)subState->cursorX <= (*(BrowserObj **)((u32)&work->pageObj[i]))->w + left)) {
            continue;
        }
        if (subState->activeObj != 0) {
            if (((BrowserObj *)work->pageObj[subState->activeObj])->kind == PAGE_OBJ_SELECT) {
                gBrowserSub->activeObj = Select_ListClick(subState->activeObj);
            }
            return;
        }
        top = item->y - (f32)state->y;
        if ((f32)subState->cursorY <= top ||
            !((f32)subState->cursorY < (*(BrowserObj **)((u32)&work->pageObj[i]))->h + top)) {
            continue;
        }
        if (state->styleWait == 0) {
            switch (item->kind) {
            case PAGE_OBJ_LINK:
            case PAGE_OBJ_STRUCK:
            case PAGE_OBJ_UNDERLINED:
                if (*(u8 *)item->s1 == 0) {
                    break;
                }
                /* a link with a target sounds as a button does */
            case PAGE_OBJ_TEXT_INPUT:
            case PAGE_OBJ_PASSWORD:
            case PAGE_OBJ_SUBMIT:
            case PAGE_OBJ_RESET:
            case PAGE_OBJ_BUTTON:
            case PAGE_OBJ_SELECT:
            case PAGE_OBJ_RADIO:
            case PAGE_OBJ_CHECKBOX:
                play_confirm_sound();
                break;
            case PAGE_OBJ_IMAGE:
                if (drawKind == PAGE_IMG_MAP || drawKind == PAGE_IMG_INPUT) {
                    play_confirm_sound();
                }
                break;
            }
        }
        obj = PAGE_OBJ(i);
        switch (obj->kind) {
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            layout = 1;
            gBrowserWork->dlgInputState = BDLG_INPUT_OPEN;
            gBrowserSub->activeObj = i;
            gBrowserWork->focus = i;
            item = *(BrowserObj **)((u32)gBrowserWork->pageObj + i * 4);
            switch (item->kind) {
            case PAGE_OBJ_TEXT_INPUT:
                /* the keyboard's layouts: 1 for a text field; a
                 * login field 4's name begins with two digits that choose 2, 3
                 * or 4; a password field takes 5 */
                if (item->field != 4) {
                    Browser_OpenKeyboard(item->s2, item->sub, layout);
                } else {
                    name = (u8 *)item->s1;
                    switch ((name[0] - '0') * 10 + (name[1] - '0')) {
                    case 0:
                    case 2:
                    case 3:
                    case 4:
                    case 8:
                        layout = 4;
                        break;
                    case 1:
                    case 5:
                    case 6:
                        layout = 3;
                        break;
                    case 7:
                        layout = 2;
                        break;
                    }
                    Browser_OpenKeyboard(item->s2, item->sub, layout);
                }
                break;
            case PAGE_OBJ_PASSWORD:
                Browser_OpenKeyboard(item->s2, item->sub, 5);
                break;
            }
            gBrowserWork->dlgInputState = BDLG_INPUT_OPEN;
            gBrowserSub->dlgMode = BDLG_MODE_INPUT;
            return;
        case PAGE_OBJ_IMAGE:
            if (obj->active == PAGE_IMG_IMAGE) {
                continue;
            }
            if (PAGE_OBJ(i)->active == PAGE_IMG_MAP) {
                Link_Follow(i);
            }
            if (PAGE_OBJ(i)->active == PAGE_IMG_INPUT) {
                Form_Submit(i);
            }
            return;
        case PAGE_OBJ_LINK:
        case PAGE_OBJ_STRUCK:
        case PAGE_OBJ_UNDERLINED:
            if (*(u8 *)obj->s1 == 0) {
                return;
            }
            Link_Follow(i);
            continue;
        case PAGE_OBJ_SUBMIT:
            Form_Submit(i);
            continue;
        case PAGE_OBJ_RESET:
            PAGE_OBJ(i)->sub = 1;
            gBrowserWork->pressTimer = 2;
            Form_Reset(i);
            return;
        case PAGE_OBJ_BUTTON:
            switch (PAGE_OBJ(i)->field) {
            case 0:
                SetNextURL(gPortalTopUrl);
                gBrowserSub->dlgMode = BDLG_MODE_PAGE;
                gBrowserSub->activeObj = 0;
                PAGE_OBJ(i)->sub = 1;
                gBrowserWork->pressTimer = 2;
                if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                    To_ReqCancelWait(PAGE_STEP_RELOAD);
                    return;
                }
                Browser_ResetToModeOne();
                break;
            case 1:
                To_QuitMain_Init(PAGE_LOAD_NONE);
                break;
            }
            return;
        case PAGE_OBJ_SELECT:
            if (gBrowserSub->activeObj == i) {
                gBrowserSub->activeObj = 0;
                gBrowserSub->dlgCursor = 0;
            } else {
                gBrowserSub->activeObj = i;
                gBrowserSub->dlgCursor = PAGE_OBJ(i)->sub;
                gBrowserSub->listCount = 0;
                for (j = gBrowserSub->activeObj + 1; j < PAGE_OBJ_COUNT; j++) {
                    item = PAGE_OBJ(j);
                    if (item->kind != PAGE_OBJ_SELECT || item->tex == 0) {
                        break;
                    }
                    gBrowserSub->listCount++;
                }
                if (gBrowserSub->listCount < DROPLIST_ROWS) {
                    gBrowserSub->listTop = 1;
                } else if (gBrowserSub->listCount - gBrowserSub->dlgCursor >= DROPLIST_PAGE) {
                    for (gBrowserSub->listTop = 1; gBrowserSub->listTop < PAGE_OBJ_COUNT; gBrowserSub->listTop++) {
                        if (PAGE_OBJ(gBrowserSub->activeObj + gBrowserSub->listTop)->tex == gBrowserSub->dlgCursor) {
                            break;
                        }
                    }
                } else {
                    gBrowserSub->listTop = gBrowserSub->listCount - DROPLIST_PAGE;
                }
#ifdef VERSION_F2
                if (gBrowserSub->listCount < DROPLIST_ROWS) {
                    if (gBrowserSub->listCount == 0) {
                        close_open_select_list();
                        return;
                    }
                    if (180.0f + LIST_Y > PAGE_VIEW_H) {
                        gBrowserSub->listUp = 1;
                        gBrowserSub->cursorY = LIST_Y - 9.0f;
                    } else {
                        gBrowserSub->listUp = 0;
                        gBrowserSub->cursorY = 9.0f + (20.0f + LIST_Y);
                    }
                    gBrowserSub->cursorX = 10.0f + LIST_X;
                } else {
                    if (180.0f + LIST_Y > PAGE_VIEW_H) {
                        gBrowserSub->listUp = 1;
                        gBrowserSub->cursorY = LIST_Y - 9.0f;
                    } else {
                        gBrowserSub->listUp = 0;
                        gBrowserSub->cursorY = 9.0f + (20.0f + LIST_Y);
                    }
                    gBrowserSub->cursorX = 10.0f + LIST_X;
                }
#else
                if (gBrowserSub->listCount < DROPLIST_ROWS) {
                    if (180.0f + (20.0f + LIST_Y) > PAGE_VIEW_H) {
                        gBrowserSub->listUp = 1;
                    } else {
                        gBrowserSub->listUp = 0;
                    }
                } else {
                    if (180.0f + (20.0f + LIST_Y) > PAGE_VIEW_H) {
                        gBrowserSub->listUp = 1;
                    } else {
                        gBrowserSub->listUp = 0;
                    }
                }
#endif
            }
            item = PAGE_OBJ(i);
            right = item->w + (item->x - (f32)gBrowserState->x);
            if ((f32)gBrowserSub->cursorX > right - 16.0f && (f32)gBrowserSub->cursorX < right) {
                item->active = PAGE_SELECT_PRESSED;
                gBrowserWork->pressTimer = 2;
            }
            return;
        case PAGE_OBJ_RADIO:
            for (k = i + 1; k < PAGE_OBJ_COUNT; k++) {
                if (PAGE_OBJ(k) == NULL || PAGE_OBJ(k)->kind == PAGE_OBJ_FORM) {
                    break;
                }
                if (PAGE_OBJ(k)->kind == PAGE_OBJ_RADIO &&
                    strcmp(PAGE_OBJ(k)->s1, PAGE_OBJ_BY_SLOT(i)->s1) == 0) {
                    PAGE_OBJ(k)->sub = 0;
                }
            }
            for (j = i - 1; j > 0; j--) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->kind == PAGE_OBJ_FORM) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_RADIO &&
                    strcmp(PAGE_OBJ(j)->s1, PAGE_OBJ_BY_SLOT(i)->s1) == 0) {
                    PAGE_OBJ(j)->sub = 0;
                }
            }
            PAGE_OBJ(i)->sub = 1;
            return;
        case PAGE_OBJ_CHECKBOX:
            if (PAGE_OBJ(i)->sub == 1) {
                PAGE_OBJ(i)->sub = 0;
            } else {
                PAGE_OBJ(i)->sub = 1;
            }
            return;
        default:
            return;
        }
    }
    if (i == PAGE_OBJ_COUNT) {
        gBrowserSub->activeObj = 0;
    }
}

/* A form's reset button: finds the form the button belongs to and empties every text and password box of it.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/page_input.c Form_Reset (mh2-decomp, CC0)
void Form_Reset(s32 button) {
    s32 i;
    s32 form;
    u8 *text;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
            break;
        }
        switch (PAGE_OBJ(i)->kind) {
        case PAGE_OBJ_FORM:
            form = i;
            break;
        case PAGE_OBJ_RESET:
            if (i == button) {
                goto found;
            }
            break;
        }
    }
found:
    for (i = form + 1; i < PAGE_OBJ_COUNT; i++) {
        if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
            break;
        }
        switch (PAGE_OBJ(i)->kind) {
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            text = (u8 *)PAGE_OBJ(i)->s2;
            if (*text != 0) {
                do {
                    text--;
                } while (*text != 0);
                *++text = 0;
                PAGE_OBJ(i)->s2 = (char *)text;
            }
            break;
        case PAGE_OBJ_FORM:
            goto end;
        }
    }
end:;
}

#pragma optimization_level reset
