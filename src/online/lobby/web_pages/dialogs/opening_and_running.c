/* BOTH GAMES | online > lobby > web pages > dialogs > opening_and_running.c */
/* NETWK.BIN: opens a dialog for what a page is to the game, runs the open dialog's step, and closes it.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/dialog_steps.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c, src/lobby/f/lb_z61.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Dialog run steps (BrowserSub.dlgStep; the table is gDialogRunSteps):
     0 reset_pointer_and_dialog (browser_steps/page_steps.c)
     1 Dialog_RunStep (dialog_steps.c; it runs the step of the dialog's mode)
     2 Dialog_EmptyStep (browser_steps/changing_step.c)
   BsCsMain runs the current one; Browser_OpenDialog and Dialog_Close start and end a dialog. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "cri/string_2.h"
#include "opening_and_running_decls.h"

extern void (*gDialogRunSteps[])(void);

#ifndef VERSION_F2
void Dialog_EmptyStep();
void reset_pointer_and_dialog();
#endif

#ifndef VERSION_F2
void (*gDialogRunSteps[4])(void) = {
    (void (*)(void))reset_pointer_and_dialog,
    (void (*)(void))Dialog_RunStep,
    (void (*)(void))Dialog_EmptyStep,
    NULL,
};
#endif

/* Runs the dialogs' step (BrowserSub.dlgStep, DLG_STEP_*).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00739070
void BsCsMain(void) {
    gDialogRunSteps[gBrowserSub->dlgStep]();
}

/* Closes the dialog with the sound of its answer (1 yes, 0 no) and gives the pad back to the page.
   File 1 JP/US + File 2 only.
   Both games. */
void Dialog_Close(s32 yes) {
    switch ((u8)yes) {
    case 0:
        Lobby_PlayCancelSound();
        break;
    case 1:
        play_confirm_sound();
        break;
    }
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
    gBrowserWork->dlgBoxKind = BDLG_KIND_NONE;
}

/* Keeps the login id a sign-up page gives in its comment (MH2's Form_SetLoginId, without the second copy).
   File 1 JP/US + File 2 only.
   Both games. */
void Form_SetLoginId(u8 *id) {
    strcpy(gBrowserState->formLoginId, (char *)id);
    /* match: the byte read stays only with a return after the test. */
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    /* the US and PAL discs also keep the id outside the browser's work, for the game's own use */
    {
        extern char D_us_008A6950[];
        void *plMemset(void *dst, int c, int n);

        if (id == 0 || id[0] == 0) {
            return;
        }
        gBrowserState->menuReached = 0;
        plMemset(D_us_008A6950, 0, 0x10);
        strcpy(D_us_008A6950, (char *)id);
    }
#else
    if (id != 0 && id[0] == 0) {
        return;
    }
#endif
}

/* Opens the dialog box of a kind (BDLG_KIND_*) with the choice cursor on choice number cursor (MH2's
   Browser_OpenDialog).
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_OpenDialog(s8 kind, s8 cursor) {
    gBrowserWork->dlgBoxKind = kind;
    gBrowserWork->dlgPointerState = BDLG_POINTER_HIDDEN;
    gBrowserSub->dlgCursor = cursor;
    gBrowserSub->dlgMode = BDLG_MODE_CHOICE;
}

/* Keeps what the page is to the game and opens the dialog it asks for (MH2's Page_SetKind): on the menu reached from
   the top page with another login id than the one kept, and after a sign-up or a password change, the box about
   keeping the login; on the sign-up's top page with a login id kept, the yes or no box.
   File 1 JP/US + File 2 only.
   Both games. */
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
