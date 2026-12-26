/* BOTH GAMES | online > lobby > talking to the server > front_end_menu_screen.c */
/* NETWK.BIN: front-end screen 10, a menu of choices from menu table 0x1F. Which menu it is is not known yet.
 * Start at FrontMenu_Run, which runs the screen's set-up step and then its running step.
 *
 * Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
 * itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsh.c. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "keyboard_functions.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "front_end_menu_screen_decls.h"

void FrontMenu_Setup(NetFrontWork *w);
void FrontMenu_RunStep(NetFrontWork *w);
s32 func_005BF800(NetFrontWork *w);
s32 FrontMenu_FirstStep(void *, s8 *);
s32 FrontMenu_MoveCursor(void *, s8 *);
s32 FrontMenu_NextState(void *, s8 *);
void Screen_MakeKindWidgets(void *, s32);

/* Runs front-end screen 10: its first step sets it up, the second runs it.
   File 1 JP/US + File 2 only.
   Both games. */
void FrontMenu_Run(NetFrontWork *w) {
    switch (w->step) {
    case 0:
        FrontMenu_Setup(w);
        break;
    case 1:
        FrontMenu_RunStep(w);
        break;
    }
}

/* Sets the menu screen up: clears the widgets and the screen's work, then runs its first step.
   File 1 JP/US + File 2 only.
   Both games. */
void FrontMenu_Setup(NetFrontWork *w) {
    w->step++;
    clear_overlay_callback_pool();
    memset(w->unk8D0, 0, sizeof(w->unk8D0));
    func_005BF800(w);
}

/* The running step of front-end screen 10: runs the menu's current step; when the player backs out (-2),
   FrontEnd_GoToScreen2 leaves for front-end screen 2 (in File 1, screen 12 when byte 3 of gLobbyRecord is 0), with the
   screen's steps back at 0.
   File 1 JP/US + File 2 only.
   Both games. */
void FrontMenu_RunStep(NetFrontWork *w) {
    w->unk456 = 1;
    switch (func_005BF800(w)) {
    case 1:
        break;
    case -1:
        break;
    case -2:
        FrontEnd_GoToScreen2();
        break;
    }
}

/* Runs the step held in the menu screen's work (File 2 has only the first two); -1 for any other step.
   File 1 JP/US + File 2 only.
   Both games. */
s32 func_005BF800(NetFrontWork *w) {
    s8 *step = (s8 *)w->unk8D0;

    switch (*step) {
    case 0:
        return FrontMenu_FirstStep(w, step);
    case 1:
        return FrontMenu_MoveCursor(w, step);
#ifndef VERSION_F2
    case 2:
        return FrontMenu_NextState(w, step);
    case 3:
        return PagedList_Scroll(w, step);
#endif
    }
    return -1;
}

/* NOT USED BY FILE 2: its own is in online/lobby/menus/menu_screens_f2.c. */
/* Screen 10's first step: puts up the widgets of menu table 0x1F with the cursor on the choice made last time. Which
   menu this is is not known yet.
   File 1 JP/US only.
   File 1 only. */
s32 FrontMenu_FirstStep(void *a, s8 *p) {
    p[0]++;
    p[6] = p[4];
    Screen_MakeKindWidgets(a, 0);
    spawn_menu_widgets_from_table(0x1F, 1, p + 6, 4);
    return 1;
}

s32 cursor_nav_byte(s8 *, s32, s32);

#ifdef VERSION_F2
/* The list screen's running step (File 2's screen 10): the two shoulder buttons (0x800, 0x400) switch between its two
   lists (three when PlazaTable_GetTrailingByte is set), the pad scrolls the list as PagedList_Scroll does, and cancel
   returns -2.
   File 2 only. */
s32 FrontMenu_MoveCursor(void *work, s8 *step) {
    ListScroll *list = (ListScroll *)step;

    if (input_pressed(0x800) != 0) {
        list->page--;
        if (PlazaTable_GetTrailingByte() != 0) {
            if (list->page < 0) {
                list->page = 2;
            }
        } else {
            list->page &= 1;
        }
        Screen_BuildWidgets(work, list->page);
        ListWidget_Setup((s32)work, list);
        request_bank12_sound_by_event(0);
    } else if (input_pressed(0x400) != 0) {
        list->page++;
        if (PlazaTable_GetTrailingByte() != 0) {
            if (list->page > 2) {
                list->page = 0;
            }
        } else {
            list->page &= 1;
        }
        Screen_BuildWidgets(work, list->page);
        ListWidget_Setup((s32)work, list);
        request_bank12_sound_by_event(0);
    } else if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        return -2;
    } else {
        if (test_requested_held_menu_input_mask(0x10001) != 0) {
            list->offset += list->lineHeight;
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x20002) != 0) {
            list->offset -= list->lineHeight;
            if (list->top > list->rows - (s8)list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x40004) != 0) {
            list->offset += (s16)(list->lineHeight * 2);
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x80008) != 0) {
            list->offset -= (s16)(list->lineHeight * 2);
            if (list->top > list->rows - (s8)list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        }
        if (list->offset < -100) {
            list->top++;
            if (list->rows - (s8)list->shown < list->top) {
                list->top = list->top - 1;
            }
            list->offset = 0;
        } else if (list->offset > 100) {
            list->top--;
            if (list->top < 0) {
                list->top = 0;
            }
            list->offset = 0;
        }
    }
    return 1;
}
#else
/* The menu screen's second step: moves the cursor; confirming takes the entry and goes on, cancelling returns -2.
   File 1 JP/US only.
   File 1 only. */
s32 FrontMenu_MoveCursor(void *w, s8 *step) {
    switch (step[1]) {
    case 0:
        if (cursor_nav_byte(step + 6, 3, 2) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                step[1]++;
                step[2] = 0;
                step[4] = step[6];
                request_bank12_sound_by_event(1);
            } else if (input_pressed(PAD_BACK) != 0) {
                request_bank12_sound_by_event(2);
                return -2;
            }
        }
        break;
    case 1:
        step[0]++;
        step[1] = 0;
        break;
    }
    return 1;
}
#endif
