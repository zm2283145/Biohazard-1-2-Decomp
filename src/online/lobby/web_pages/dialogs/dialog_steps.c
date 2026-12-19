/* BOTH GAMES | online > lobby > web pages > dialogs > dialog_steps.c */
/* NETWK.BIN: the steps the browser's dialogs run while open and when a choice is made.
   Dialog_RunStep picks one a frame by BrowserSub.dlgMode. They set the keyboard's state, close a dialog, save the
   account, leave the browser or put up the network error.

   Dialog modes (BrowserSub.dlgMode, BDLG_MODE_*; the table is gDialogModeSteps):
     0 Dialog_PageStep (assembly)         1 Dialog_InputStep (here)        2 func_00566820 (assembly: the menu)
     3 Dialog_ChoiceStep (assembly)       4 Dialog_SaveLogin (here)  5 BsCsMove05_CapRegist (here)
     6 Dialog_Ok (here)                   7 func_00567780 (the leave dialog, in net_level1_list_f1.c)
     8 Dialog_NoStep (here)
   The rest are called by these. */
#define lpSKey D_0023C050
#include "common.h"
#include "browser_calls.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "keyboard.h"

#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserSub ((BrowserSub *)D_0023C094)

void func_005D5960(void);
extern s8 D_0023C0C4;
extern u8 D_008B59E0[];
void *memcpy(void *, const void *, unsigned int);
void To_ReqCancelWait(s32);
void Dialog_Close(s32 yes);
void List_MoveCursor(u8 count);
void play_confirm_sound(void);

/* the confirm and cancel buttons of the pad, and the Enter and Escape keys of a USB keyboard */
#define PAGE_CONFIRM() ((D_0023C08C->padPressed & BROWSER_PAD_CONFIRM) || lpSKey->usbKey == USB_KEY_ENTER)
#define PAGE_CANCEL() ((D_0023C08C->padPressed & BROWSER_PAD_CANCEL) || lpSKey->usbKey == USB_KEY_ESCAPE)
extern s8 D_0023BD3C;
extern void (*gDialogModeSteps[])(void);

/* Puts the soft keyboard in state 1.
   Both games. */
void Dialog_InputStep(void) {
    D_0023C08C->dlgInputState = BDLG_INPUT_OPEN;
}

/* Closes the menu of three choices: back to dialog step 0 with the pointer in state 1.
   Both games. */
void Dialog_CloseMenu(void) {
    D_0023C08C->dlgMenuState = BDLG_MENU_HIDDEN;
    D_0023C08C->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
}

/* Closes the account dialog: back to dialog step 0 with the box and the pointer in state 1.
   Both games. */
void Dialog_ResetBoxState(void) {
    gBrowserState->fromTop = 0;
    D_0023C08C->dlgBoxKind = BDLG_KIND_NONE;
    D_0023C08C->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
}

/* Dialog step: saves the changed account.
   Both games. */
void Dialog_SaveLogin(void) {
    func_005D5960();
}

/* Dialog step with two choices: 1 leaves the browser (a page still loading is stopped first), 2 and cancel close it.
   Both games. */
void BsCsMove05_CapRegist(void) {
    List_MoveCursor(2);
    if (PAGE_CONFIRM()) {
        switch (gBrowserSub->dlgCursor) {
        case 1:
            memcpy(D_008B59E0, gPersonalDataEdit, 0x1D0);
            if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                To_ReqCancelWait(PAGE_STEP_GAME_MENU);
                return;
            }
            play_confirm_sound();
            D_0023C0C4 = 1;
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
   Both games. */
void Dialog_Ok(void) {
    if (PAGE_CONFIRM()) {
        Dialog_Close(1);
    }
    if (PAGE_CANCEL()) {
        Dialog_Close(0);
    }
}

/* Empty.
   Both games. */
void Dialog_NoStep(void) {
}

/* Clears D_0023BD3C.
   File 1 only. */
void Browser_ClearKeepAccount(void) {
    D_0023BD3C = 0;
}

/* To_NetErrorDialog: web browser, go to step net error dialog.
   Puts up the network error dialog (dialog step 7). File 2 also goes to the step that shows the page.
   Both games. */
void To_NetErrorDialog(void) {
    gBrowserSub->dlgMode = BDLG_MODE_EXIT;
#ifdef VERSION_F2
    gBrowserState->prevPage = 0;
    gBrowserState->mode = BMODE_RUN;
    gBrowserState->step = PAGE_STEP_DIALOG;
    gBrowserState->sub = 0;
#endif
    D_0023C08C->dlgBoxKind = BDLG_KIND_EXIT;
    D_0023C08C->dlgPointerState = BDLG_POINTER_HIDDEN;
}

/* Runs the current dialog step through its table, indexed by BrowserSub.dlgMode.
   File 1 only. */
void Dialog_RunStep(void) {
    gDialogModeSteps[gBrowserSub->dlgMode]();
}
