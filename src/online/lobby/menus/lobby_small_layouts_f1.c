/* FILE 1 ONLY | online > lobby > menus > lobby_small_layouts_f1.c */
/* NETWK.BIN: the software keyboard's set-ups. */
#include "common.h"
#include "keyboard_functions.h"

extern char D_005DF2D0[];
extern char D_005DF390[];

/* Used by SoftKeyboard_set. */
SoftKeyboardSetup softkey_setup[4] = {
    { 0xff3f4471, 0xff050e20, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 44, 0, 0, 0, 0, 0, 1, (u8 *)D_005DF2D0 },
    { 0xff3f4471, 0xff050e20, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 16, 0, 0, 0, 0, 0, 0, 0 },
    { 0xff3f4471, 0xff202020, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 0, 7, 0, 0, 0, 0, 1, (u8 *)D_005DF390 },
    { 0xff3f4471, 0xff202020, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 0, 7, 0, 0, 0, 0, 0, 0 },
};
