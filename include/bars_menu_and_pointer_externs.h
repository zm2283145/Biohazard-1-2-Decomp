/* BOTH GAMES | include > bars_menu_and_pointer_externs.h */
#ifndef BARS_MENU_AND_POINTER_EXTERNS_H
#define BARS_MENU_AND_POINTER_EXTERNS_H

#include "common.h"

extern const char gStrEmpty[];
extern s16 gCtrlCur[];
extern u32 gCtrl[];
void SoftKeyboard_set(s32, u8, u16, char *);
void DispSoftkeyboard(s32);
void SoftKeyboard_pos_set(f32 x, s16 y);

void Font_SetHalfType();
void Font_EndText(void);
void Browser_ResetToModeOne(void);

#endif
