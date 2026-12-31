/* BOTH GAMES | online > lobby > menus > quit_input.c */
/* NETWK.BIN: the quit menu's input: confirming a choice and moving between the three. */
#include "common.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "browser_calls.h"
#include "online_lobby_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "capcom/browser.h"
#include "web_pages.h"
#include "quit_input_decls.h"
#include "keyboard.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"


/* What a held direction adds to the choice, by direction number. */


#define PRESSED (*(u16 *)((u8 *)gBrowserWork + 0x4F8A4))
#define HELD (*((u8 *)gBrowserWork + 0x4F8A8))
#define HELD_DIR (*((u8 *)gBrowserWork + 0x4F8A9))
#define REPEAT_TIMER (gBrowserSub->stickRepeat)
#define KEY (lpSKey->usbKey)

NetQuitSteps D_005E1A30 = {
    { -1, -1, -1, -1, 0, 1, 1, 1, 1, 1, 1, 1, 0, -1, -1, -1 },
};

/* Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/dialog_steps.c Dialog_MenuStep (mh2-decomp, CC0): the shape of the direction tests
void QuitMenu_ReadInput(void) {
    NetQuitSteps steps = D_005E1A30;
    s8 choice;
    u8 i;
    s32 pad;
    u8 k;
    u8 *sel;

    if ((PRESSED & 0x8000) || KEY == 0x29) {
        Lobby_PlayCancelSound();
        gBrowserWork->dlgMenuState = 0;
        gBrowserSub->dlgMode = 0;
        gBrowserWork->dlgPointerState = 1;
    }
    if ((PRESSED & BY_GAME(NET_PAD_OK, F2_WEST(NET_PAD_OK, PAD_OK))) || KEY == 0x28) {
        play_confirm_sound();
        if (gBrowserState->page == 8) {
            return;
        }
#ifndef VERSION_F2_PAL
        sel = &gBrowserSub->dlgCursor;
#endif
        for (i = 0; i < 3; i++) {
#ifdef VERSION_F2_PAL
            if (i == gBrowserSub->dlgCursor - 1) {
#else
            if (i == *sel - 1) {
#endif
                switch (i) {
                case 0:
                    if (gBrowserState->styleWait != 0) {
                        return;
                    }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
                    switch (gBrowserState->fade) {
                    case 0:
                        break;
                    default:
                        return;
                    }
#endif
                    Dialog_CloseMenu();
                    Page_ReloadOrShow();
                    return;
                case 1:
                    bs_end_type = 0;
                    To_QuitMain_Init(0);
                    return;
                case 2:
                    Dialog_CloseMenu();
                    return;
                }
            }
        }
    }
    choice = gBrowserSub->dlgCursor;
    if (HELD != 0) {
        if (gBrowserWork->stickReleased == 1) {
            gBrowserWork->stickFirst = 1;
        } else {
            gBrowserWork->stickFirst = 0;
        }
        gBrowserWork->stickReleased = 0;
        if (REPEAT_TIMER > 1000) {
            REPEAT_TIMER = 0;
        }
        if (++REPEAT_TIMER % 8 == 0 || gBrowserWork->stickFirst != 0) {
            choice += steps.step[HELD_DIR];
            REPEAT_TIMER = 0;
            gBrowserSub->dlgCursor = choice;
        } else {
            return;
        }
    } else {
        pad = PRESSED;
        if ((pad & 1) || (pad & 2)) {
            if (pad & 1) {
                choice--;
            }
            if (pad & 2) {
                choice++;
            }
        } else {
            k = KEY;
            if (k == 0x52 || k == 0x51) {
                if (k == 0x52) {
                    choice--;
                }
                if (k == 0x51) {
                    choice++;
                }
            } else {
                gBrowserWork->stickReleased = 1;
                REPEAT_TIMER = 0;
                return;
            }
        }
    }
    if (choice <= 0) {
        choice = 3;
    }
    if (choice > 3) {
        choice = 1;
    }
    play_cursor_sound();
    gBrowserSub->dlgCursor = choice;
}
