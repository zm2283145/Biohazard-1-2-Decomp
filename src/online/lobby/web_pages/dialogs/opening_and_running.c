/* BOTH GAMES | online > lobby > web pages > dialogs > opening_and_running.c */
/* NETWK.BIN: opens a dialog for what a page is to the game, runs the open dialog's step, and closes it.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/dialog_steps.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c, src/lobby/f/lb_z61.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gBrowserSub D_0023C094
#define gBrowserState D_0023C090

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

extern void (*gDialogRunSteps[])(void);
void play_confirm_sound(void);
void func_0058D450(void);
char *strcpy(char *, const char *);
s32 strcmp(const char *, const char *);

#pragma push
#pragma optimization_level 4
/* Runs the dialogs' step (BrowserSub.dlgStep, DLG_STEP_*). */
// src: MH2 0x00739070
void BsCsMain(void) {
    gDialogRunSteps[gBrowserSub->dlgStep]();
}

#pragma pop

/* Closes the dialog with the sound of its answer (1 yes, 0 no) and gives the pad back to the page. */
void Dialog_Close(s32 yes) {
    switch ((u8)yes) {
    case 0:
        func_0058D450();
        break;
    case 1:
        play_confirm_sound();
        break;
    }
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
    D_0023C08C->unk68E85 = BDLG_KIND_NONE;
}

/* Keeps the login id a sign-up page gives in its comment (MH2's Form_SetLoginId, without the second copy). */
void Form_SetLoginId(u8 *id) {
    strcpy(gBrowserState->formLoginId, (char *)id);
    /* match: the byte read stays only with a return after the test. */
    if (id != 0 && id[0] == 0) {
        return;
    }
}

/* Opens the dialog box of a kind (BDLG_KIND_*) with the choice cursor on choice number cursor (MH2's
   Browser_OpenDialog). */
void Browser_OpenDialog(s8 kind, s8 cursor) {
    D_0023C08C->unk68E85 = kind;
    D_0023C08C->unk68E86 = BDLG_POINTER_HIDDEN;
    gBrowserSub->dlgCursor = cursor;
    gBrowserSub->dlgMode = BDLG_MODE_CHOICE;
}

/* Keeps what the page is to the game and opens the dialog it asks for (MH2's Page_SetKind): on the menu reached from
   the top page with another login id than the one kept, and after a sign-up or a password change, the box about
   keeping the login; on the sign-up's top page with a login id kept, the yes or no box. */
void Page_SetKind(s8 kind) {
    gBrowserState->pageKind = kind;
    switch (kind) {
    case PAGE_KIND_TOP:
        gBrowserState->fromTop = 1;
        break;
    case PAGE_KIND_MENU:
        gBrowserState->menuReached = 1;
        if (gBrowserState->fromTop != 0) {
            if (strcmp((char *)gBrowserState->loginId, gBrowserState->formLoginId) != 0) {
                Browser_OpenDialog(BDLG_KIND_MESSAGE, 1);
                break;
            }
            gBrowserState->fromTop = 0;
        }
        break;
    case PAGE_KIND_SIGNUP_TOP:
        if (gBrowserState->loginId[0] != 0) {
            u8 *fromTop = &gBrowserState->fromTop;

            if (*fromTop != 0) {
                *fromTop = 0;
                Browser_OpenDialog(BDLG_KIND_YES_NO, 2);
            }
        }
        break;
    case PAGE_KIND_SIGNUP_DONE:
        gBrowserState->menuReached = 1;
        Browser_OpenDialog(BDLG_KIND_MESSAGE, 1);
        gBrowserState->fromTop = 0;
        break;
    case PAGE_KIND_PASSWORD_FORM:
        gBrowserState->fromTop = 1;
        break;
    case PAGE_KIND_PASSWORD_DONE:
        Browser_OpenDialog(BDLG_KIND_MESSAGE, 1);
        gBrowserState->fromTop = 0;
        break;
    case PAGE_KIND_MMBB_KEICAN:
        Browser_OpenDialog(BDLG_KIND_CLEAR_LOGIN, 1);
        break;
    case PAGE_KIND_SIGNUP_FORM:
    case PAGE_KIND_LOGIN_DONE:
    case PAGE_KIND_MMBB_CANCAN:
        break;
    }
}
