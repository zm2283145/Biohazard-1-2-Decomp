/* BOTH GAMES | online > lobby > menus > quit_input.c */
/* NETWK.BIN: the quit menu's input: confirming a choice and moving between the three. */
#include "common.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

extern u8 *D_0023C050;              /* the pad and keyboard state */
extern u8 *D_0023C090;              /* the browser's state */
extern u8 *D_0023C094;              /* the menus' state */
extern s8 D_0023C0C4;

/* What a held direction adds to the choice, by direction number. */
typedef struct {
    s8 step[16];
} NetQuitSteps;

extern NetQuitSteps D_005E1A30;

void Dialog_CloseMenu(void);
void Page_ReloadOrShow(void);
void play_cursor_sound(void);
void play_confirm_sound(void);
void func_0058D450(void);
void To_QuitMain_Init(s32);

#define PRESSED (*(u16 *)((u8 *)D_0023C08C + 0x4F8A4))
#define HELD (*((u8 *)D_0023C08C + 0x4F8A8))
#define HELD_DIR (*((u8 *)D_0023C08C + 0x4F8A9))
#define REPEAT_TIMER (*(s16 *)(D_0023C094 + 0xE))
#define KEY (D_0023C050[BY_GAME(0x65C, 0x660)])

#ifdef NON_MATCHING /* 228 of 230 instructions: the direction flags' register use differs */
/* Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame.
   Both games. */
void func_00566820(void) {
    NetQuitSteps steps = D_005E1A30;
    s8 choice;
    u8 i;
    u8 *sel;

    if ((PRESSED & 0x8000) || KEY == 0x29) {
        func_0058D450();
        D_0023C08C->dlgMenuState = 0;
        D_0023C094[1] = 0;
        D_0023C08C->dlgPointerState = 1;
    }
    if ((PRESSED & 0x20) || KEY == 0x28) {
        play_confirm_sound();
        if (D_0023C090[0x2E] == 8) {
            return;
        }
        sel = &D_0023C094[2];
        for (i = 0; i < 3; i++) {
            if (i == *sel - 1) {
                switch (i) {
                case 0:
                    if (D_0023C090[0x38] != 0) {
                        return;
                    }
                    Dialog_CloseMenu();
                    Page_ReloadOrShow();
                    return;
                case 1:
                    D_0023C0C4 = 0;
                    To_QuitMain_Init(0);
                    return;
                case 2:
                    Dialog_CloseMenu();
                    return;
                }
            }
        }
    }
    choice = D_0023C094[2];
    if (HELD != 0) {
        if (D_0023C08C->unk68E7C[1] == 1) {
            D_0023C08C->unk68E7C[0] = 1;
        } else {
            D_0023C08C->unk68E7C[0] = 0;
        }
        D_0023C08C->unk68E7C[1] = 0;
        if (REPEAT_TIMER > 1000) {
            REPEAT_TIMER = 0;
        }
        if (++REPEAT_TIMER % 8 != 0 && D_0023C08C->unk68E7C[0] == 0) {
            return;
        }
        REPEAT_TIMER = 0;
        choice += steps.step[HELD_DIR];
        D_0023C094[2] = choice;
    } else if ((PRESSED & 1) || (PRESSED & 2)) {
        if (PRESSED & 1) {
            choice--;
        }
        if (PRESSED & 2) {
            choice++;
        }
    } else if (KEY == 0x52 || KEY == 0x51) {
        if (KEY == 0x52) {
            choice--;
        }
        if (KEY == 0x51) {
            choice++;
        }
    } else {
        D_0023C08C->unk68E7C[1] = 1;
        REPEAT_TIMER = 0;
        return;
    }
    if (choice <= 0) {
        choice = 3;
    }
    if (choice >= 4) {
        choice = 1;
    }
    play_cursor_sound();
    D_0023C094[2] = choice;
}
#endif
