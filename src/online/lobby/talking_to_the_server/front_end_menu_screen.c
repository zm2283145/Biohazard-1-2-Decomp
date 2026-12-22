/* BOTH GAMES | online > lobby > talking to the server > front_end_menu_screen.c */
/* NETWK.BIN: front-end screen 10, a menu of choices from menu table 0x1F. Which menu it is is not known yet.
 * Start at func_005BF710, which runs the screen's set-up step and then its running step.
 *
 * Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
 * itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsh.c. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"

void clear_overlay_callback_pool(void);
void func_005AB5C0(void);
void func_005BF760(NetFrontWork *w);
void func_005BF7B0(NetFrontWork *w);
s32 func_005BF800(NetFrontWork *w);
s32 func_005BF880(void *, s8 *);
s32 func_005BF8E0(void *, s8 *);
s32 func_005BF9A0(void *, s8 *);
s32 PagedList_Scroll();
void func_005BFC60(void *, s32);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);

/* Runs front-end screen 10: its first step sets it up, the second runs it.
   Both games. */
void func_005BF710(NetFrontWork *w) {
    switch (w->step) {
    case 0:
        func_005BF760(w);
        break;
    case 1:
        func_005BF7B0(w);
        break;
    }
}

/* Sets the menu screen up: clears the widgets and the screen's work, then runs its first step.
   Both games. */
void func_005BF760(NetFrontWork *w) {
    w->step++;
    clear_overlay_callback_pool();
    memset(w->unk8D0, 0, sizeof(w->unk8D0));
    func_005BF800(w);
}

/* The running step of front-end screen 10: runs the menu's current step; when the player backs out (-2),
   func_005AB5C0 leaves for front-end screen 2 (in File 1, screen 12 when byte 3 of D_008B90A0 is 0), with the
   screen's steps back at 0.
   Both games. */
void func_005BF7B0(NetFrontWork *w) {
    w->unk456 = 1;
    switch (func_005BF800(w)) {
    case 1:
        break;
    case -1:
        break;
    case -2:
        func_005AB5C0();
        break;
    }
}

/* Runs the step held in the menu screen's work (File 2 has only the first two); -1 for any other step.
   Both games. */
s32 func_005BF800(NetFrontWork *w) {
    s8 *step = (s8 *)w->unk8D0;

    switch (*step) {
    case 0:
        return func_005BF880(w, step);
    case 1:
        return func_005BF8E0(w, step);
#ifndef VERSION_F2
    case 2:
        return func_005BF9A0(w, step);
    case 3:
        return PagedList_Scroll(w, step);
#endif
    }
    return -1;
}

/* NOT USED BY FILE 2: its own is in online/lobby/menus/menu_screens_f2.c. */
/* Screen 10's first step: puts up the widgets of menu table 0x1F with the cursor on the choice made last time. Which
   menu this is is not known yet.
   File 1 only. */
s32 func_005BF880(void *a, s8 *p) {
    p[0]++;
    p[6] = p[4];
    func_005BFC60(a, 0);
    spawn_menu_widgets_from_table(0x1F, 1, p + 6, 4);
    return 1;
}

s32 cursor_nav_byte(s8 *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The menu screen's second step: moves the cursor; confirming takes the entry and goes on, cancelling returns -2.
   File 1 only. */
s32 func_005BF8E0(void *w, s8 *step) {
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
