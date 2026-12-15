/* BOTH GAMES | online > lobby > web pages > dialogs > dialog_steps.c */
/* NETWK.BIN: the steps the browser's dialogs run while open and when a choice is made.
   Dialog_RunStep picks one a frame by BrowserSub.dlgMode. They set the keyboard's state, close a dialog, save the
   account, leave the browser or put up the network error. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"

void func_005D5960(void);
extern u8 *D_0023C050;              /* the keyboard's work */
extern s8 D_0023C0C4;
extern u8 D_008B59E0[];
void *memcpy(void *, const void *, unsigned int);
void To_QuitMain_Init(u8 mode);
void To_ReqCancelWait(s32);
void Dialog_Close(s32 yes);
void List_MoveCursor(u8 count);
void play_confirm_sound(void);

/* the confirm and cancel buttons of the pad, and the Enter and Escape keys of a USB keyboard */
#define PAGE_CONFIRM() ((D_0023C08C->unk4F8A4 & 0x20) || D_0023C050[BY_GAME(0x65C, 0x660)] == 0x28)
#define PAGE_CANCEL() ((D_0023C08C->unk4F8A4 & 0x10) || D_0023C050[BY_GAME(0x65C, 0x660)] == 0x29)
extern s8 D_0023BD3C;
extern void (*gDialogModeSteps[])(void);

/* Puts the soft keyboard in state 1. */
void Dialog_InputStep(void) {
    D_0023C08C->unk68E84 = 1;
}

/* Closes the menu of three choices: back to dialog step 0 with the pointer in state 1. */
void Dialog_CloseMenu(void) {
    D_0023C08C->unk68E83 = 0;
    D_0023C08C->unk68E86 = 1;
    D_0023C094[1] = 0;
}

/* Closes the account dialog: back to dialog step 0 with the box and the pointer in state 1. */
void Dialog_ResetBoxState(void) {
    D_0023C090[0x33] = 0;
    D_0023C08C->unk68E85 = 1;
    D_0023C08C->unk68E86 = 1;
    D_0023C094[1] = 0;
}

/* Dialog step: saves the changed account. */
void Dialog_SaveLogin(void) {
    func_005D5960();
}

/* Dialog step with two choices: 1 leaves the browser (a page still loading is stopped first), 2 and cancel close it. */
void Dialog_Register(void) {
    List_MoveCursor(2);
    if (PAGE_CONFIRM()) {
        switch (D_0023C094[2]) {
        case 1:
            memcpy(D_008B59E0, gPersonalDataEdit, 0x1D0);
            if (D_0023C090[0x2E] == 8) {
                To_ReqCancelWait(0xB);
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

/* Dialog step with nothing to choose: confirm and cancel both close it. */
void Dialog_Ok(void) {
    if (PAGE_CONFIRM()) {
        Dialog_Close(1);
    }
    if (PAGE_CANCEL()) {
        Dialog_Close(0);
    }
}

/* Empty. */
void Dialog_NoStep(void) {
}

/* Clears D_0023BD3C. */
void Browser_ClearKeepAccount(void) {
    D_0023BD3C = 0;
}

/* Puts up the network error dialog (dialog step 7). File 2 also goes to the step that shows the page. */
void To_NetErrorDialog(void) {
    D_0023C094[1] = 7;
#ifdef VERSION_F2
    D_0023C090[0] = 0;
    D_0023C090[1] = 1;
    D_0023C090[2] = 5;
    D_0023C090[3] = 0;
#endif
    D_0023C08C->unk68E85 = 0xB;
    D_0023C08C->unk68E86 = 2;
}

/* Runs the current dialog step through its table, indexed by D_0023C094[1]. */
void Dialog_RunStep(void) {
    gDialogModeSteps[D_0023C094[1]]();
}
