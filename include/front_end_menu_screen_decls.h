/* BOTH GAMES | include > front_end_menu_screen_decls.h */
#ifndef FRONT_END_MENU_SCREEN_DECLS_H
#define FRONT_END_MENU_SCREEN_DECLS_H

#include "common.h"
#include "netwk_list_scroll.h"
#include "netwk_widget.h"

void FrontEnd_GoToScreen2(void);
s32 PagedList_Scroll();
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
s32 input_pressed(s32);
#ifdef VERSION_F2
s32 PlazaTable_GetTrailingByte(void);
void Screen_BuildWidgets(void *unused, s32 kind);
s32 test_requested_held_menu_input_mask(s32);
void request_bank12_sound_by_event(s32);
#endif

#endif
