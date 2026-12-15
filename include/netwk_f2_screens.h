#ifndef NETWK_F2_SCREENS_H
#define NETWK_F2_SCREENS_H
/* NETWK.BIN, File 2 only: what the lobby's screens share. They step through the same front-end work (D_0062E230),
   draw their widgets from one pool (src/online/lobby/menus/online_front_end_small.c) and read the same few
   flags and lists. Types are in netwk_f2.h and netwk_widget.h. */

#include "netwk_f2.h"
#include "netwk_widget.h"

extern s8 D_0062E230[];                         /* the front-end work: its first byte is the screen */
extern s8 D_0062E23F[], D_0062E240[], D_0062E241[], D_0062E242[];
extern u8 D_0062E65B[];
extern u8 D_0062E7F8[];
extern u8 D_0062EE34[], ClassInfo_by39[];
extern u16 D_0062EE38[], D_0062EE3A[], D_0062EE3C[];
extern s8 D_0062E23E[];
extern u8 D_0062DCBC[], D_0062DCC0[], f2_D_0062CAE0[];
extern s32 D_00313814[];
extern NetMenuPos D_005EBAC0[], D_005EBD40[];  /* where the menu widgets go */

/* The widget pool. */
NetWidget *allocate_first_free_overlay_callback(void);
void clear_overlay_callback_pool(void);
void spawn_menu_widgets_from_table(s32, s32, void *, s8);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void clear_task_busy_flag(u8 *o);
void request_modal_close_by_id_or_all_marker(s8 id);

void timeout_counter_reset(void);
s32 timeout_counter_tick(void);
void enter_roomlist_screen(s32 n);
s32 UserSearch_Step(NetF2Work *);
void SoftKeyboard_exit(void);

#endif
