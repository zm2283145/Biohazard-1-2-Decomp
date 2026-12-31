/* BOTH GAMES | online > lobby > web pages > input and focus > back_forward_and_reload.c */
/* NETWK.BIN: the player's way round the page (the focus moved by the pad, the stick and the arrow keys), back,
   forward and reload.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_focus.c and src/lobby/page_input.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z57.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define Browser_GoBack historyBack
#define Browser_ScrollBy ScrollXY

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "keyboard.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "capcom/kbd.h"
#include "capcom/libm.h"
#include "lobby_web_pages_input_and_focus_decls.h"

/* match: optimization level 4, as MH2's page_input.c (Page_DragScroll matches only so; the rest at 3 and 4) */
#pragma optimization_level 4

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])

#if defined(NETFRONT_REGIONAL)
extern const f32 kBrowserPi;
#endif

StickSpeeds D_005E1A50 = {
    {0.0f, 2.0f, 8.0f, 12.0f},
};

StickSteps D_005E1A60 = {
    {0, 1, 2, 3, 4, 3, 2, 1, 0, -1, -2, -3, -4, -3, -2, -1},
};

StickSteps D_005E1A70 = {
    {-4, -3, -2, -1, 0, 1, 2, 3, 4, 3, 2, 1, 0, -1, -2, -3},
};

/* The page's pad, stick and keys, each frame. On a page with the pointer (PAGE_STYLE_POINTER), or with the stick at
   rest, the left stick moves the pointer (in File 2 kept inside an open list). Otherwise the stick, the pad's
   directions and the USB keyboard's arrows move the focus to the next or the previous object that can be chosen
   (PageObj_Activate), wrapping round on a page without the pointer; held, they repeat every 8 frames (stickRepeat).
   File 2 also moves an open list's cursor (Select_Down, Select_Up), and has Tab for the next object, Esc or cancel to
   close the list, and Page Up and Page Down to scroll it; File 1 has none of these, and a move there lets go of the
   page object in use (activeObj).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Page_Navigate (mh2-decomp, CC0): src/lobby/page_focus.c
void Page_Navigate(void) {
    StickSpeeds speed;
    f32 angle;
#ifdef VERSION_F2
    f32 x;
    f32 y;
    s32 rows;
#endif
    s32 i;
    s32 pressed;
    s32 held;
#ifdef VERSION_F2
    BrowserObj *listObj;
#endif

    speed = D_005E1A50;
    if (gBrowserState->page == PAGE_LOAD_REQUESTED && (gBrowserState->style & PAGE_STYLE_NO_MSG_ICON) >> 9 == 0) {
        return;
    }
    if ((gBrowserState->style & PAGE_STYLE_POINTER) || gBrowserWork->stickTilt == 0) {
#if defined(NETFRONT_REGIONAL)
        angle = kBrowserPi * (u32)gBrowserWork->stickDir / 8.0f;
#else
        angle = 3.1415927f * (u32)gBrowserWork->stickDir / 8.0f;
#endif
        gBrowserSub->cursorX += (s16)(speed.v[gBrowserWork->stickTilt] * sinf(angle));
        gBrowserSub->cursorY -= (s16)(speed.v[gBrowserWork->stickTilt] * cosf(angle));
#ifdef VERSION_F2
        if (gBrowserSub->listCount > 0) {
            /* match: the open list's object is read as the array's address plus the byte offset: indexed as
               pageObj[activeObj], the compiler adds the array's offset at another point than the game's code does */
            listObj = *(BrowserObj **)((u32)gBrowserWork->pageObj + gBrowserSub->activeObj * 4);
            x = listObj->x - gBrowserState->x;
            if (gBrowserSub->cursorX < 10.0f + x) {
                gBrowserSub->cursorX = 10.0f + x;
            } else if (gBrowserSub->cursorX > listObj->w + x - 10.0f) {
                gBrowserSub->cursorX = listObj->w + x - 10.0f;
            }
            rows = gBrowserSub->listCount > DROPLIST_ROWS ? DROPLIST_ROWS : gBrowserSub->listCount;
            if (gBrowserSub->listUp != 0) {
                y = PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y;
                if (gBrowserSub->cursorY < y - (rows * DROPLIST_ROW_H - 9)) {
                    gBrowserSub->cursorY = y - (rows * DROPLIST_ROW_H - 9);
                } else if (gBrowserSub->cursorY > y - 9.0f) {
                    gBrowserSub->cursorY = y - 9.0f;
                }
            } else {
                y = PAGE_OBJ(gBrowserSub->activeObj)->y - gBrowserState->y;
                if (gBrowserSub->cursorY < 9.0f + (20.0f + y)) {
                    gBrowserSub->cursorY = 9.0f + (20.0f + y);
                } else if (gBrowserSub->cursorY > 20.0f + y + (rows * DROPLIST_ROW_H - 9)) {
                    gBrowserSub->cursorY = 20.0f + y + (rows * DROPLIST_ROW_H - 9);
                }
            }
        }
#endif
    }
    if (!(gBrowserState->style & PAGE_STYLE_POINTER) && gBrowserWork->stickTilt != 0) {
        if (gBrowserWork->stickReleased == 1) {
            gBrowserWork->stickFirst = 1;
        } else {
            gBrowserWork->stickFirst = 0;
        }
        gBrowserWork->stickReleased = 0;
        i = gBrowserWork->stickDir;
        if (i >= 2 && i < 10) {
#ifndef VERSION_F2
            gBrowserSub->activeObj = 0;
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || gBrowserWork->stickFirst != 0) {
                gBrowserSub->stickRepeat = 0;
                goto next;
            }
        } else if ((i >= 10 && i <= 15) || (i >= 0 && i < 2)) {
#ifndef VERSION_F2
            gBrowserSub->activeObj = 0;
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || gBrowserWork->stickFirst != 0) {
                gBrowserSub->stickRepeat = 0;
                goto prev;
            }
        }
#ifdef VERSION_F2
    } else if (D_003226C0.keys[0] == USB_KEY_ESCAPE && gBrowserSub->listCount > 0) {
        close_open_select_list();
    } else if (lpSKey->usbKey == USB_KEY_TAB && gBrowserSub->listCount == 0) {
        goto next;
    } else if (lpSKey->usbKey == USB_KEY_PAGE_UP && gBrowserSub->listCount > 0) {
        if (gBrowserSub->listCount <= DROPLIST_ROWS || gBrowserSub->listTop < DROPLIST_ROWS) {
            gBrowserSub->listTop = 1;
        } else {
            gBrowserSub->listTop -= DROPLIST_ROWS - 1;
        }
    } else if (lpSKey->usbKey == USB_KEY_PAGE_DOWN && gBrowserSub->listCount > 0) {
        if (gBrowserSub->listTop + (DROPLIST_ROWS - 1) < gBrowserSub->listCount) {
            gBrowserSub->listTop += DROPLIST_ROWS - 1;
        }
#endif
    } else if (D_003226C0.keys[0] >= USB_KEY_RIGHT && D_003226C0.keys[0] < USB_KEY_UP + 1) {
#ifndef VERSION_F2
        gBrowserWork->stickReleased = 1;
        gBrowserSub->activeObj = 0;
#endif
        switch (D_003226C0.keys[0]) {
        case USB_KEY_DOWN:
        case USB_KEY_RIGHT:
#ifdef VERSION_F2
            if ((lpSKey->usbPrevKey == USB_KEY_DOWN || lpSKey->usbPrevKey == USB_KEY_RIGHT) &&
                gBrowserSub->listCount > 0) {
                goto down;
            }
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || lpSKey->usbPrevKey == USB_KEY_RIGHT ||
                lpSKey->usbPrevKey == USB_KEY_DOWN) {
#ifdef VERSION_F2
                if (gBrowserSub->activeObj != 0) {
                    goto down;
                }
#endif
                goto next;
            }
            break;
        case USB_KEY_UP:
        case USB_KEY_LEFT:
#ifdef VERSION_F2
            if ((lpSKey->usbPrevKey == USB_KEY_UP || lpSKey->usbPrevKey == USB_KEY_LEFT) &&
                gBrowserSub->listCount > 0) {
                goto up;
            }
#endif
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || lpSKey->usbPrevKey == USB_KEY_LEFT ||
                lpSKey->usbPrevKey == USB_KEY_UP) {
#ifdef VERSION_F2
                if (gBrowserSub->activeObj != 0) {
                    goto up;
                }
#endif
                goto prev;
            }
            break;
        }
#ifdef VERSION_F2
    } else if (((pressed = gBrowserWork->padPressed) & BROWSER_PAD_CANCEL) && gBrowserSub->listCount > 0) {
        close_open_select_list();
#endif
    } else if (((held = gBrowserWork->padHeld) & BROWSER_PAD_RIGHT) || (held & BROWSER_PAD_DOWN)) {
#ifdef VERSION_F2
        if (((pressed & BROWSER_PAD_RIGHT) || (pressed & BROWSER_PAD_DOWN)) && gBrowserSub->listCount > 0) {
        down:
            Select_Down();
            return;
        }
#else
        gBrowserWork->stickReleased = 1;
        gBrowserSub->activeObj = 0;
#endif
        if (gBrowserSub->stickRepeat > 1000) {
            gBrowserSub->stickRepeat = 0;
        }
        if (++gBrowserSub->stickRepeat % 8 == 0 || ((pressed = gBrowserWork->padPressed) & BROWSER_PAD_RIGHT) ||
            (pressed & BROWSER_PAD_DOWN)) {
#ifdef VERSION_F2
            if (gBrowserSub->activeObj != 0 && gBrowserSub->listCount > 0) {
                Select_Down();
                return;
            }
#endif
        next:
            for (i = gBrowserWork->focus + 1; i < PAGE_OBJ_COUNT; i++) {
                if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
                    if (gBrowserState->style & PAGE_STYLE_POINTER) {
                        for (i = gBrowserWork->focus; i < PAGE_OBJ_COUNT; i++) {
                            if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                                return;
                            }
                        }
                        return;
                    } else {
                        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                            if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                                return;
                            }
                        }
                    }
                    break;
                }
                if (PageObj_Activate(i, 1)) {
                    return;
                }
            }
        }
    } else if ((held & BROWSER_PAD_LEFT) || (held & BROWSER_PAD_UP)) {
#ifdef VERSION_F2
        if (((pressed & BROWSER_PAD_LEFT) || (pressed & BROWSER_PAD_UP)) && gBrowserSub->listCount > 0) {
        up:
            Select_Up();
            return;
        }
#else
        gBrowserWork->stickReleased = 1;
        gBrowserSub->activeObj = 0;
#endif
        if (gBrowserSub->stickRepeat > 1000) {
            gBrowserSub->stickRepeat = 0;
        }
        if (++gBrowserSub->stickRepeat % 8 == 0 || ((pressed = gBrowserWork->padPressed) & BROWSER_PAD_LEFT) ||
            (pressed & BROWSER_PAD_UP)) {
#ifdef VERSION_F2
            if (gBrowserSub->activeObj != 0 && gBrowserSub->listCount > 0) {
                Select_Up();
                return;
            }
#endif
        prev:
            for (i = gBrowserWork->focus - 1; i > 0; i--) {
                if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                    return;
                }
            }
            if (gBrowserState->style & PAGE_STYLE_POINTER) {
                for (i = gBrowserWork->focus; i > 0; i--) {
                    if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                        return;
                    }
                }
                return;
            } else {
                for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                    if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0) {
                        break;
                    }
                }
                for (i--; i > 0; i--) {
                    if (PAGE_OBJ(i) == NULL || PAGE_OBJ(i)->active == 0 || PageObj_Activate(i, 1)) {
                        return;
                    }
                }
            }
        }
    } else {
        gBrowserWork->stickReleased = 1;
        gBrowserSub->stickRepeat = 0;
    }
}

/* Opens the next page of the history, or shows this one again when there is none.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F9440
void historyForward(void) {
    char *url;

    if (BsRouteForwardCheck() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    url = BsRouteForward();
    if (url == NULL) {
        To_BodyMain_ActDsp();
        return;
    }
    gBrowserState->fromTop = 0;
    SetNextURL(url);
    To_BodyMain_RcvSrc();
}

/* Goes back in the history: shows the page again when there is nowhere to go, else opens the page before.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0073C2A0
// src: MH1 0x005F94B0
void Browser_GoBack(void) {
    char *url;

    if (BrowserHist_CanBack() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    url = BrowserHist_Back();
    if (url == NULL) {
        To_BodyMain_ActDsp();
        return;
    }
    SetNextURL(url);
    To_BodyMain_RcvSrc();
}

/* Asks for the page again when the browser may reload it and no style wait is running; with nothing to ask for, shows
   the page as it is.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_ReloadOrShow(void) {
    char *url;

#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    if (BsRouteReloadCheck() != 0) {
        /* the US and PAL discs do not reload during a fade either */
        if (gBrowserState->styleWait != 0) {
            return;
        }
        switch (gBrowserState->fade) {
        case 0:
            break;
        default:
            return;
        }
        url = BrowserReq_Reload();
        if (url == NULL) {
            To_BodyMain_ActDsp();
        } else {
            gBrowserWork->dlgMenuState = 0;
            gBrowserSub->dlgMode = 0;
            gBrowserSub->listCount = 0;
            SetNextURL(url);
            To_BodyMain_RcvSrc();
        }
    }
#else
    if (BsRouteReloadCheck() != 0) {
        /* match: a switch on the one value; an if compiles to three instructions fewer. */
        switch (gBrowserState->styleWait) {
        default:
            return;
        case 0:
            url = BrowserReq_Reload();
            if (url == NULL) {
                To_BodyMain_ActDsp();
            } else {
                gBrowserWork->dlgMenuState = 0;
                gBrowserSub->dlgMode = 0;
                gBrowserSub->listCount = 0;
                SetNextURL(url);
                To_BodyMain_RcvSrc();
            }
            return;
        }
    }
#endif
}

/* Scrolls a page that has the right scroll bar (PAGE_STYLE_VSCROLL): by 20 when the pointer, moved by the left stick or
   by the directions and arrow keys, is at the view's edges; by the right stick (2 a step, 4 when fully tilted); with
   the four scroll buttons; by 360 with Page Up and Page Down; to the top or the end with Home and End.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Page_ScrollInput (mh2-decomp, CC0): src/lobby/page_input.c (MH2 tests the pointer style bit)
void Page_ScrollInput(void) {
    StickSteps dx = D_005E1A60;
    StickSteps dy = D_005E1A70;
    s8 stepY;
    s8 stepX;
    u16 held;

    if (!((gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1)) {
        return;
    }
    if (gBrowserWork->stickTilt != 0) {
        if (gBrowserSub->cursorX <= gBrowserState->marginLeft) {
            Browser_ScrollBy(-20, 0);
        }
        if (gBrowserSub->cursorX >= 636 - gBrowserState->marginRight) {
            Browser_ScrollBy(20, 0);
        }
        if (gBrowserSub->cursorY <= gBrowserState->marginTop) {
            Browser_ScrollBy(0, -20);
        }
        if (gBrowserSub->cursorY >= 444 - gBrowserState->marginBottom) {
            Browser_ScrollBy(0, 20);
        }
    }
    held = gBrowserWork->padHeld;
    if ((held & BROWSER_PAD_UP) || (held & BROWSER_PAD_DOWN) || (held & BROWSER_PAD_LEFT) ||
        (held & BROWSER_PAD_RIGHT) || (D_003226C0.keys[0] >= USB_KEY_RIGHT && D_003226C0.keys[0] <= USB_KEY_UP)) {
        if (!(gBrowserSub->cursorX >= gBrowserState->marginLeft)) {
            Browser_ScrollBy(-20, 0);
        }
        if (gBrowserSub->cursorX > 632 - gBrowserState->marginRight) {
            Browser_ScrollBy(20, 0);
        }
        if (!(gBrowserSub->cursorY >= gBrowserState->marginTop)) {
            Browser_ScrollBy(0, -20);
        }
        if (gBrowserSub->cursorY > 440 - gBrowserState->marginBottom) {
            Browser_ScrollBy(0, 20);
        }
    }
    stepX = stepY = 0;
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    {
        s32 tilt = gBrowserWork->stick2Tilt;
        if (tilt != 0) {
            u8 dir = gBrowserWork->stick2Dir;

            stepX += dx.v[dir];
            stepY += dy.v[dir];
            if ((u8)tilt == BROWSER_STICK_FULL) {
                gBrowserState->x += stepX * 4;
                gBrowserState->y += stepY * 4;
            } else {
                gBrowserState->x += stepX * 2;
                gBrowserState->y += stepY * 2;
            }
        }
    }
#else
    if (gBrowserWork->stick2Tilt != 0) {
        u8 dir = gBrowserWork->stick2Dir;

        stepX += dx.v[dir];
        stepY += dy.v[dir];
        gBrowserSub->activeObj = 0;
        if (gBrowserWork->stick2Tilt == BROWSER_STICK_FULL) {
            gBrowserState->x += stepX * 4;
            gBrowserState->y += stepY * 4;
        } else {
            gBrowserState->x += stepX * 2;
            gBrowserState->y += stepY * 2;
        }
    }
#endif
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_UP) {
        Browser_ScrollBy(0, -20);
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_DOWN) {
        Browser_ScrollBy(0, 20);
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_LEFT) {
        Browser_ScrollBy(-20, 0);
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_SCROLL_RIGHT) {
        Browser_ScrollBy(20, 0);
    }
    if (lpSKey->usbKey == USB_KEY_PAGE_UP) {
        Browser_ScrollBy(0, -360);
    }
    if (lpSKey->usbKey == USB_KEY_PAGE_DOWN) {
        Browser_ScrollBy(0, 360);
    }
    if (lpSKey->usbKey == USB_KEY_HOME) {
        Browser_ScrollBy(0, -gBrowserState->pageH);
    }
    if (lpSKey->usbKey == USB_KEY_END) {
        Browser_ScrollBy(0, gBrowserState->pageH);
    }
}

/* Drags a scroll bar's thumb with the pointer while confirm is held. An open select list of more than 10 options has
   its own bar: the press on the thumb notes where it was taken (dragX, dragY, dragOfs), and the drag moves the thumb
   and the first option shown. Otherwise the page's bars: the drag moves the thumb and the page with it, the thumbs
   kept on their tracks (the right one is shorter by the status bar when the page has one).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Page_DragScroll (mh2-decomp, CC0): src/lobby/page_input.c
void Page_DragScroll(void) {
    BrowserObj *select;
    f32 top;
    f32 right;
    f32 left;
    s16 x;
    s32 limit;
    s32 track;
    u8 optionCount;

    optionCount = gBrowserSub->listCount;
    if (optionCount) {
        select = (BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj];
        top = select->y - (f32)gBrowserState->y;
        left = select->x - (f32)gBrowserState->x;
        right = left + select->w;
        if (optionCount > 10) {
            if (gBrowserWork->padPrevHeld & BROWSER_PAD_CONFIRM) {
                if (gBrowserSub->dragOfs != 0 && (f32)gBrowserSub->cursorX >= right - 16.0f &&
                    (f32)gBrowserSub->cursorX <= right && gBrowserSub->cursorY != gBrowserSub->dragY) {
                    if (gBrowserSub->listUp != 0) {
                        if ((f32)gBrowserSub->cursorY < top - 180.0f + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= top - 180.0f + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    } else {
                        if ((f32)gBrowserSub->cursorY < top + 18.0f + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= top + 18.0f + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    }
                    gBrowserSub->thumbTop = gBrowserSub->cursorY - gBrowserSub->dragOfs;
                    if (gBrowserSub->thumbTop < 18) {
                        gBrowserSub->listTop = 1;
                        gBrowserSub->thumbTop = 18;
                        gBrowserSub->thumbBottom = gBrowserSub->thumbLen + 18;
                    } else {
                        gBrowserSub->listTop = gBrowserSub->listCount * (gBrowserSub->thumbTop - 18) / 144 + 1;
                        if (gBrowserSub->listTop <= 0) {
                            gBrowserSub->listTop = 1;
                        }
                    }
                    return;
                }
            } else {
                x = gBrowserSub->cursorX;
                if ((f32)x >= right - 16.0f && (f32)x <= right) {
                    if (gBrowserSub->listUp != 0) {
                        if ((f32)gBrowserSub->cursorY < top - 180.0f + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= top - 180.0f + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    } else {
                        if ((f32)gBrowserSub->cursorY < 18.0f + top + gBrowserSub->thumbTop) {
                            return;
                        }
                        if (!((f32)gBrowserSub->cursorY <= 18.0f + top + gBrowserSub->thumbBottom)) {
                            return;
                        }
                    }
                    gBrowserSub->dragX = x;
                    gBrowserSub->dragY = gBrowserSub->cursorY;
                    gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserSub->thumbTop;
                }
            }
        }
    } else {
        if (gBrowserWork->padPrevHeld & BROWSER_PAD_CONFIRM) {
            if (gBrowserSub->cursorX > PAGE_VIEW_W && gBrowserSub->cursorX < 640 && gBrowserSub->cursorY > 16 &&
                gBrowserSub->cursorY < PAGE_VIEW_H && gBrowserSub->dragX > PAGE_VIEW_W) {
                if (gBrowserSub->cursorY == gBrowserSub->dragY) {
                    return;
                }
                gBrowserState->vThumbY = gBrowserSub->cursorY - gBrowserSub->dragOfs;
                if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                    track = PAGE_VIEW_H - gBrowserState->marginTop - gBrowserState->marginBottom;
                } else {
                    track = 416 - gBrowserState->marginTop - gBrowserState->marginBottom;
                }
                gBrowserState->y = gBrowserState->pageH * (gBrowserState->vThumbY - 16) / track;
            }
            if (gBrowserSub->cursorX > 16 && gBrowserSub->cursorX < 588 && gBrowserSub->cursorY > PAGE_VIEW_H &&
                gBrowserSub->dragY > PAGE_VIEW_H) {
                if (gBrowserSub->cursorX == gBrowserSub->dragX) {
                    return;
                }
                gBrowserState->hThumbX = gBrowserSub->cursorX - gBrowserSub->dragOfs;
                gBrowserState->x = gBrowserState->pageW * (gBrowserState->hThumbX - 16) / 552;
            }
        } else {
            if (gBrowserSub->cursorX > PAGE_VIEW_W && gBrowserSub->cursorX < 640) {
                gBrowserSub->dragX = gBrowserSub->cursorX;
                gBrowserSub->dragY = gBrowserSub->cursorY;
                gBrowserSub->dragOfs = gBrowserSub->cursorY - gBrowserState->vThumbY;
            }
            if (gBrowserSub->cursorY > PAGE_VIEW_H && gBrowserSub->cursorY < 448) {
                gBrowserSub->dragX = gBrowserSub->cursorX;
                gBrowserSub->dragY = gBrowserSub->cursorY;
                gBrowserSub->dragOfs = gBrowserSub->cursorX - gBrowserState->hThumbX;
            }
        }
        if (gBrowserSub->cursorX < gBrowserState->marginLeft + PAGE_VIEW_W &&
            gBrowserSub->cursorY < gBrowserState->marginTop + PAGE_VIEW_H) {
            return;
        }
        limit = PAGE_VIEW_H - gBrowserState->vThumbLen;
        if (limit < gBrowserState->vThumbY) {
            gBrowserState->vThumbY = limit;
            gBrowserState->y = gBrowserState->pageH - PAGE_VIEW_H;
        }
        if (gBrowserState->vThumbY < 16) {
            gBrowserState->vThumbY = 16;
            gBrowserState->y = 0;
        }
        limit = 588 - gBrowserState->hThumbLen;
        if (limit < gBrowserState->hThumbX) {
            gBrowserState->hThumbX = limit;
            gBrowserState->x = gBrowserState->pageW - PAGE_VIEW_W;
        }
        if (gBrowserState->hThumbX < 16) {
            gBrowserState->hThumbX = 16;
            gBrowserState->x = 0;
        }
    }
}
