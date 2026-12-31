/* BOTH GAMES | online > lobby > web pages > dialogs > dialog_steps.c */
/* NETWK.BIN: the steps the browser's dialogs run while open and when a choice is made.
   Dialog_RunStep picks one a frame by BrowserSub.dlgMode. They set the keyboard's state, close a dialog, save the
   account, leave the browser or put up the network error.

   Dialog modes (BrowserSub.dlgMode, BDLG_MODE_*; the table is gDialogModeSteps):
     0 Dialog_PageStep (here)             1 Dialog_InputStep (here)        2 QuitMenu_ReadInput (assembly: the menu)
     3 Dialog_ChoiceStep (here)           4 Dialog_SaveLogin (here)  5 BsCsMove05_CapRegist (here)
     6 Dialog_Ok (here)                   7 QuitPage_Run (the leave dialog, here)
     8 Dialog_NoStep (here)
   The rest are called by these. */
#include "common.h"
#include "browser_calls.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "keyboard.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "dialog_steps_decls.h"
#include "watching_the_connection_decls.h"


void To_ReqCancelWait(s32);

/* the confirm and cancel buttons of the pad, and the Enter and Escape keys of a USB keyboard */
#define PAGE_CONFIRM() ((gBrowserWork->padPressed & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER)
#define PAGE_CANCEL() ((gBrowserWork->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_ESCAPE)
extern void (*gDialogModeSteps[])(void);
#if defined(VERSION_F2) || defined(VERSION_F1_US)
/* start or Esc on a page with the menu and the pointer, no list open, the page in */
#define PAGE_MENU_PRESSED(flags, page) \
    (((flags & PAGE_STYLE_CANCEL) >> 5) != 0 && (flags & PAGE_STYLE_POINTER) && gBrowserSub->listCount == 0 && \
     ((gBrowserWork->padPressed & BROWSER_PAD_START) || lpSKey->usbKey == USB_KEY_ESCAPE) && \
     page == PAGE_LOAD_DONE && gBrowserState->plain == 0)
/* the reload button or F5, on a page with the reload style */
#define PAGE_RELOAD_PRESSED(flags) \
    (((flags & PAGE_STYLE_RELOAD) >> 6) != 0 && \
     ((gBrowserWork->padPressed & BROWSER_PAD_RELOAD) || lpSKey->usbKey == USB_KEY_F5))
#else
/* start or Esc on a page with the menu and the pointer, the page in and laid out (BrowserState.itemsReady,
   which AppendWork sets) */
#define PAGE_MENU_PRESSED(flags, page) \
    (((flags & PAGE_STYLE_CANCEL) >> 5) != 0 && (flags & PAGE_STYLE_POINTER) && \
     ((gBrowserWork->padPressed & BROWSER_PAD_START) || lpSKey->usbKey == USB_KEY_ESCAPE) && \
     page == PAGE_LOAD_DONE && gBrowserState->plain == 0 && gBrowserState->itemsReady != 0)
/* the reload button on a page with the reload style, or F5 on any page */
#define PAGE_RELOAD_PRESSED(flags) \
    ((((flags & PAGE_STYLE_RELOAD) >> 6) != 0 && (gBrowserWork->padPressed & BROWSER_PAD_RELOAD)) || \
     lpSKey->usbKey == USB_KEY_F5)
#endif

/* match: optimization level 4, as MH2's dialog_steps.c (Dialog_PageStep matches only so; the rest match at 3 and 4) */
#pragma optimization_level 4

#ifdef VERSION_F2
void QuitMenu_ReadInput();
void QuitPage_Run(void);
#else
void func_00566820();
void func_00567780();
#endif

#ifdef VERSION_F2
void (*gDialogModeSteps[12])(void) = {
    (void (*)(void))Dialog_PageStep, (void (*)(void))Dialog_InputStep, (void (*)(void))QuitMenu_ReadInput,
    (void (*)(void))Dialog_ChoiceStep, (void (*)(void))Dialog_SaveLogin, (void (*)(void))BsCsMove05_CapRegist,
    (void (*)(void))Dialog_Ok, (void (*)(void))QuitPage_Run, (void (*)(void))Dialog_NoStep, NULL, NULL, NULL,
};
#else
void (*gDialogModeSteps[12])(void) = {
    (void (*)(void))Dialog_PageStep, (void (*)(void))Dialog_InputStep, (void (*)(void))func_00566820,
    (void (*)(void))Dialog_ChoiceStep, (void (*)(void))Dialog_SaveLogin, (void (*)(void))BsCsMove05_CapRegist,
    (void (*)(void))Dialog_Ok, (void (*)(void))func_00567780, (void (*)(void))Dialog_NoStep, NULL, NULL, NULL,
};
#endif

StickSteps D_005E1A40 = {
    { -1, -1, -1, -1, 0, 1, 1, 1, 1, 1, 1, 1, 0, -1, -1, -1 },
};

char gPageFocusBackKey[16] = "FOCUS_BACK_LINK";

char gPageCancelLink[32] = "mmbb://BUTTON_NG";

#ifdef VERSION_F2
char gPortalTopUrl[48] = "https://www01.kddi-mmbb.jp/00000010/CRS-top.jsp";
#endif

/* No dialog: the page has the pad. Nothing in the refresh timer's last three frames, nor while the page is parsed;
   only the moves while it is requested, and from PAGE_STEP_RESHOW on. By the page's style: start or Esc opens the
   menu of three; the reload button or F5 reloads; the forward button goes forward; cancel, Backspace or Esc follows
   the page's message link or goes back (without that style, FOCUS_BACK_LINK puts the pointer on the back button).
   Then confirm or Enter clicks, and the pointer, the drag, the moves and the scrolling follow the pad. File 2 also
   keeps the menu and the scrolling out while a list is open, needs no laid-out byte for the menu, and takes F5
   only on a page with the reload style.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Dialog_PageStep (mh2-decomp, CC0): src/lobby/dialog_steps.c
void Dialog_PageStep(void) {
    u16 i;
    s32 flags;
    BrowserObj *obj;
    u8 page;

    if (gBrowserWork->refreshTimer > 0 && gBrowserWork->refreshTimer < 4) {
        return;
    }
    page = gBrowserState->page;
    switch (page) {
    case PAGE_LOAD_NONE:
        return;
    case PAGE_LOAD_REQUESTED:
        Page_Navigate();
        Page_Clamp();
        return;
    case PAGE_LOAD_IMAGES:
        if (gBrowserState->initMode != 0) {
            return;
        }
        break;
    case PAGE_LOAD_DONE:
        break;
    case PAGE_LOAD_PARSING:
    case PAGE_LOAD_PARSING_ON:
    case PAGE_LOAD_PARSED:
        return;
    }
    if (gBrowserState->step >= PAGE_STEP_RESHOW) {
        Page_Navigate();
        Page_Clamp();
        return;
    }
    flags = gBrowserState->style;
    if (PAGE_MENU_PRESSED(flags, page)) {
        play_confirm_sound();
        gBrowserWork->dlgMenuState = BDLG_MENU_SHOWN;
        gBrowserSub->dlgMode = BDLG_MODE_MENU;
        gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
        gBrowserSub->dlgCursor = BMENU_CLOSE;
        gBrowserSub->listCount = 0;
        gBrowserSub->activeObj = 0;
        gBrowserWork->dlgPointerState = BDLG_POINTER_HIDDEN;
        return;
    }
    if (PAGE_RELOAD_PRESSED(flags)) {
        if (gBrowserState->styleWait != 0) {
            return;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {     /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        if (BsRouteReloadCheck() == 0) {
            return;
        }
        if (memcmp(BsRouteCurrent(), gOwnPagePrefix, strlen(gOwnPagePrefix)) == 0) {
            return;
        }
        page = gBrowserState->page;
        if (page == PAGE_LOAD_REQUESTED) {
            return;
        }
        if (page == PAGE_LOAD_DONE) {
            Page_ReloadOrShow();
            return;
        }
        if (page == PAGE_LOAD_IMAGES) {
            To_ReqCancelWait(PAGE_STEP_BACK);
            return;
        }
    }
    if (((gBrowserState->style & PAGE_STYLE_FORWARD) >> 4) != 0 && (gBrowserWork->padPressed & BROWSER_PAD_FORWARD)) {
        if (gBrowserState->styleWait != 0) {
            return;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {     /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        if (page == PAGE_LOAD_REQUESTED) {
            return;
        }
        if (page == PAGE_LOAD_DONE) {
            historyForward();
            return;
        }
        if (page == PAGE_LOAD_IMAGES) {
            if (BsRouteForwardCheck() == 0) {
                return;
            }
            To_ReqCancelWait(PAGE_STEP_HISTORY);
            gBrowserState->histDir = BHIST_FORWARD;
            return;
        }
    }
    flags = (gBrowserState->style & PAGE_STYLE_BACK) >> 3;
    if (flags != 0 && ((gBrowserWork->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_BACKSPACE ||
                       lpSKey->usbKey == USB_KEY_ESCAPE)) {
        if (gBrowserState->styleWait != 0) {
            return;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {     /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        if (strlen(gBrowserState->msg) != 0) {
            if (gBrowserState->page == PAGE_LOAD_REQUESTED) {
                return;
            }
            Lobby_PlayCancelSound();
            if (memcmp(gBrowserState->msg, gPageCancelLink, strlen(gPageCancelLink)) == 0) {
                if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                    To_ReqCancelWait(PAGE_STEP_CANCEL);
                    return;
                }
                bs_end_type = 2;
                To_QuitMain_Init(0);
                return;
            }
            SetNextURL(gBrowserState->msg);
            gBrowserSub->activeObj = 0;
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_RELOAD);
                return;
            }
            Browser_ResetToModeOne();
        } else {
            if (gBrowserState->page == PAGE_LOAD_REQUESTED) {
                return;
            }
            Lobby_PlayCancelSound();
            if (gBrowserState->page == PAGE_LOAD_DONE) {
                historyBack();
                return;
            }
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                if (BrowserHist_CanBack() == 0) {
                    return;
                }
                To_ReqCancelWait(PAGE_STEP_HISTORY);
                gBrowserState->histDir = BHIST_BACK;
                return;
            }
        }
    } else if (flags == 0 &&
               ((gBrowserWork->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_BACKSPACE ||
                lpSKey->usbKey == USB_KEY_ESCAPE) &&
               strlen(gBrowserState->msg) != 0) {
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            obj = (BrowserObj *)gBrowserWork->pageObj[i];
            if (obj == NULL || !obj->active) {
                break;
            }
            if (obj->kind == PAGE_OBJ_IMAGE && obj->active == PAGE_IMG_MAP && ((obj->field & 0x10) >> 4) == 1 &&
                strcmp(gBrowserState->msg, gPageFocusBackKey) == 0) {
                gBrowserWork->focus = i;
                obj = (BrowserObj *)gBrowserWork->pageObj[i];
                gBrowserSub->cursorX = obj->x + obj->w / 2.0f - (f32)gBrowserState->x;
                obj = (BrowserObj *)gBrowserWork->pageObj[i];
                gBrowserSub->cursorY = obj->y + obj->h / 2.0f - (f32)gBrowserState->y;
                Page_PointAt();
                Lobby_PlayCancelSound();
                return;
            }
        }
    }
    if (gBrowserState->page >= PAGE_LOAD_IMAGES) {
        if ((gBrowserWork->padPressed & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER) {
            Page_Click();
        }
    }
    if (gBrowserWork->padPressed & BROWSER_PAD_CONFIRM) {
        Page_PointerScroll();
    }
    if (gBrowserWork->padHeld & BROWSER_PAD_CONFIRM) {
        Page_DragScroll();
    }
    if (!(gBrowserWork->padPressed & BROWSER_PAD_CONFIRM)) {
        Page_Navigate();
    }
#if defined(VERSION_F2) || defined(VERSION_F1_US)
    if (gBrowserSub->listCount == 0) {
        Page_ScrollInput();
    }
#else
    Page_ScrollInput();
#endif
    Page_Clamp();
    if (gBrowserSub->activeObj == 0) {
        Page_PointAt();
    }
}

/* The message boxes' choices (BDLG_MODE_CHOICE): the kept login's question (dialog kind 4), yes or no (kind 5) and
   keep or clear the kept login (kind 6). Confirm acts on the chosen line; otherwise the stick, the pad or the arrow
   keys move it over three lines or two, without wrapping.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Dialog_ChoiceStep (mh2-decomp, CC0): src/lobby/dialog_steps.c
void Dialog_ChoiceStep(void) {
    StickSteps dirs = D_005E1A40;
    s8 max;
    s8 sel;
    u16 pad;
    u16 padCursor;
    u8 k;

    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_MESSAGE:
        max = 3;
        break;
    case BDLG_KIND_YES_NO:
        max = 2;
        break;
    case BDLG_KIND_CLEAR_LOGIN:
        max = 2;
        break;
    default:
        max = 2;
        break;
    }
    gBrowserWork->loginSave = 0;
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_MESSAGE:
        if (PAGE_CONFIRM()) {
            play_confirm_sound();
            switch (gBrowserSub->dlgCursor) {
            case 1:
                gBrowserWork->loginSave = LOGIN_KEEP_ID_PASSWORD;
                break;
            case 2:
                gBrowserWork->loginSave = LOGIN_KEEP_ID;
                break;
            case 3:
                gBrowserWork->loginSave = LOGIN_KEEP_NONE;
                Dialog_ResetBoxState();
                return;
            }
            gBrowserWork->loginSave += (s8)(gBrowserState->pageKind * 10);
            gBrowserWork->errorKind = 0;
#if defined(VERSION_F1_US) || defined(VERSION_F2_PAL)
            Dialog_ResetBoxState();
#else
            gBrowserSub->dlgMode = BDLG_MODE_SAVE_LOGIN;
            gBrowserWork->keepLoginStep = 0;
#endif
            return;
        }
        goto move;
    case BDLG_KIND_YES_NO:
        pad = gBrowserWork->padPressed;
        if ((pad & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER) {
            play_confirm_sound();
            Dialog_ResetBoxState();
            switch (gBrowserSub->dlgCursor) {
            case 1:
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_SIGNUP_TOP, LOGIN_KEEP_ID);
                break;
            case 2:
                if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                    gBrowserState->styleWait = 0;
                    To_ReqCancelWait(PAGE_STEP_HISTORY);
                    gBrowserState->histDir = BHIST_BACK;
                    return;
                }
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_SIGNUP_TOP, LOGIN_KEEP_NONE);
                historyBack();
                break;
            }
            return;
        }
        if ((pad & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_ESCAPE) {
            Lobby_PlayCancelSound();
            Dialog_ResetBoxState();
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                gBrowserState->styleWait = 0;
                To_ReqCancelWait(PAGE_STEP_HISTORY);
                gBrowserState->histDir = BHIST_BACK;
                return;
            }
            gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_SIGNUP_TOP, LOGIN_KEEP_NONE);
            historyBack();
            return;
        }
        goto move;
    case BDLG_KIND_CLEAR_LOGIN:
        if (PAGE_CONFIRM()) {
            play_confirm_sound();
            switch (gBrowserSub->dlgCursor) {
            case 1:
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_MMBB_KEICAN, LOGIN_CLEAR);
                gBrowserWork->errorKind = 0;
                gBrowserSub->dlgMode = BDLG_MODE_SAVE_LOGIN;
                gBrowserWork->keepLoginStep = 0;
                break;
            case 2:
                gBrowserWork->loginSave = LOGIN_SAVE(PAGE_KIND_MMBB_KEICAN, LOGIN_KEEP_NONE);
                Dialog_ResetBoxState();
                break;
            }
            return;
        }
    default:
    move:
        sel = gBrowserSub->dlgCursor;
        if (gBrowserWork->stickTilt != 0) {
            if (gBrowserWork->stickReleased == 1) {
                gBrowserWork->stickFirst = 1;
            } else {
                gBrowserWork->stickFirst = 0;
            }
            gBrowserWork->stickReleased = 0;
            if (gBrowserSub->stickRepeat > 1000) {
                gBrowserSub->stickRepeat = 0;
            }
            if (++gBrowserSub->stickRepeat % 8 == 0 || gBrowserWork->stickFirst != 0) {
                sel += dirs.v[gBrowserWork->stickDir];
                gBrowserSub->stickRepeat = 0;
            } else {
                return;
            }
        } else {
            padCursor = gBrowserWork->padPressed;
            if ((padCursor & BROWSER_PAD_UP) || (padCursor & BROWSER_PAD_DOWN)) {
                if (padCursor & BROWSER_PAD_UP) {
                    sel--;
                }
                if (padCursor & BROWSER_PAD_DOWN) {
                    sel++;
                }
            } else {
                k = lpSKey->usbKey;
                if (k == USB_KEY_UP || k == USB_KEY_DOWN) {
                    if (k == USB_KEY_UP) {
                        sel--;
                    }
                    if (k == USB_KEY_DOWN) {
                        sel++;
                    }
                } else {
                    gBrowserWork->stickReleased = 1;
                    gBrowserSub->stickRepeat = 0;
                    return;
                }
            }
        }
        if (sel <= 0) {
            sel = 1;
        } else if (sel > max) {
            sel = max;
        } else {
            play_cursor_sound();
        }
        gBrowserSub->dlgCursor = sel;
        break;
    }
}

/* Puts the soft keyboard in state 1.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_InputStep(void) {
    gBrowserWork->dlgInputState = BDLG_INPUT_OPEN;
}

/* Closes the menu of three choices: back to dialog step 0 with the pointer in state 1.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_CloseMenu(void) {
    gBrowserWork->dlgMenuState = BDLG_MENU_HIDDEN;
    gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
}

/* Closes the account dialog: back to dialog step 0 with the box and the pointer in state 1.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_ResetBoxState(void) {
    gBrowserState->fromTop = 0;
    gBrowserWork->dlgBoxKind = BDLG_KIND_NONE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
}

/* Dialog step: saves the changed account.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_SaveLogin(void) {
    Account_SaveChanged();
}

/* Dialog step with two choices: 1 leaves the browser (a page still loading is stopped first), 2 and cancel close it.
   File 1 JP/US + File 2 only.
   Both games. */
void BsCsMove05_CapRegist(void) {
    List_MoveCursor(2);
    if (PAGE_CONFIRM()) {
        switch (gBrowserSub->dlgCursor) {
        case 1:
            memcpy(gPersonalData, gPersonalDataEdit, 0x1D0);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_GAME_MENU);
                return;
            }
            play_confirm_sound();
            bs_end_type = 1;
            To_QuitMain_Init(0);
            return;
        case 2:
            Dialog_Close(0);
            break;
        }
    }
    if (PAGE_CANCEL()) {
        Dialog_Close(0);
    }
}

/* Dialog step with nothing to choose: confirm and cancel both close it.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_Ok(void) {
    if (PAGE_CONFIRM()) {
        Dialog_Close(1);
    }
    if (PAGE_CANCEL()) {
        Dialog_Close(0);
    }
}

/* Quit page: on the quit request, plays the sound, then leaves or waits for the open requests to stop.
   File 2 first sets its retry flag f2_D_0024B324 while the browser is ending without a network error: on the
   portal's top page the cursor moves between two choices and choice 2 clears the flag; anywhere else it is set.
   File 1 JP/US + File 2 only.
   Both games. */
void QuitPage_Run(void) {
    u16 i;
    s32 n;
    NetBrowserWork *w;
    u8 *node;

    gBrowserWork->dlgBoxKind = 0xB;
#ifdef VERSION_F2
    if ((s8)gBrowserWork->endReason > 0 && gBrowserWork->netError == 0) {
        if (strcmp(gBrowserState->url, gPortalTopUrl) == 0) {
            List_MoveCursor(2);
            switch (gBrowserSub->dlgCursor) {
            case 1:
            default:
                f2_D_0024B324 = 1;
                break;
            case 2:
                f2_D_0024B324 = 0;
                break;
            }
        } else {
            f2_D_0024B324 = 1;
        }
    }
#endif
    if (PAGE_CONFIRM()) {
        play_confirm_sound();
        switch (gBrowserKeepAccount) {
        case 0:
        case 2:
            gBrowserWork->endReason = 2;
            if (gBrowserTopMode == 0) {
                n = 0;
                w = gBrowserWork;
                for (i = 0; i < 500; i++) {
                    node = (u8 *)w->pageObj[i];
                    if (node == NULL || node[0] == 0) {
                        break;
                    }
                    if (node[2] == 0xD && node[5] == 1) {
                        n = (n + 1) & 0xFFFF;
                    }
                }
                if (n != 0) {
                    gBrowserState->page = 8;
                    To_ReqCancelWait(0xB);
                    return;
                }
            }
            bs_end_type = F1_US(0, -1);
            To_QuitMain_Init(0);
            break;
        case 1:
            if (gBrowserState->page == 8) {
                while (1) {
                }
            }
            To_QuitMain_Init(0);
#ifdef VERSION_F2
            return;
#else
            break;
#endif
        }
    }
}

/* Empty.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_NoStep(void) {
}

/* Clears gBrowserKeepAccount.
   File 1 JP/US only.
   File 1 only. */
void Browser_ClearKeepAccount(void) {
    gBrowserKeepAccount = 0;
}

/* To_NetErrorDialog: web browser, go to step net error dialog.
   Puts up the network error dialog (dialog step 7). File 2 also goes to the step that shows the page.
   File 1 JP/US + File 2 only.
   Both games. */
void To_NetErrorDialog(void) {
    gBrowserSub->dlgMode = BDLG_MODE_EXIT;
#ifdef VERSION_F2
    gBrowserState->prevPage = 0;
    gBrowserState->mode = BMODE_RUN;
    gBrowserState->step = PAGE_STEP_DIALOG;
    gBrowserState->sub = 0;
#endif
    gBrowserWork->dlgBoxKind = BDLG_KIND_EXIT;
    gBrowserWork->dlgPointerState = BDLG_POINTER_HIDDEN;
}

/* Runs the current dialog step through its table, indexed by BrowserSub.dlgMode.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_RunStep(void) {
    gDialogModeSteps[gBrowserSub->dlgMode]();
}
