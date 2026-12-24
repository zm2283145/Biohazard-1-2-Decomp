/* BOTH GAMES | include > netwk_f2_screens.h */
#ifndef NETWK_F2_SCREENS_H
#define NETWK_F2_SCREENS_H
/* NETWK.BIN, File 2 only: what the lobby's screens share. They step through the same front-end work (gNetFront),
   draw their widgets from one pool (src/online/lobby/menus/online_front_end_small.c) and read the same few
   flags and lists. Types are in netwk_f2.h and netwk_widget.h. */

#include "netwk_f2.h"
#include "netwk_widget.h"

extern s8 gNetFront[];                         /* the front-end work: its first byte is the screen */
extern s8 gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[], gNetFrontSubStep[];
extern u8 gNetFrontAwaitedRequest[];
extern u8 gNetFrontServerMessage[];
extern u8 D_0062EE34[], ClassInfo_by39[];
extern u16 D_0062EE38[], D_0062EE3A[], D_0062EE3C[];
extern s8 gNetFrontStep[];
extern u8 gLobbyArea[], gLobbyFloor[];
extern s32 D_00313814[];
extern NetMenuPos D_005EBAC0[], D_005EBD40[];  /* where the menu widgets go */

/* The widget pool. */
NetWidget *allocate_first_free_overlay_callback(void);
void clear_overlay_callback_pool(void);
/* match: the function takes its last parameter as s32; its callers here were built against this declaration. */
void spawn_menu_widgets_from_table(s32, s32, void *, s8);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void clear_task_busy_flag(u8 *o);
void request_modal_close_by_id_or_all_marker(s8 id);

void start_request_timeout(void);
s32 wait_request_or_leave(void);
void enter_roomlist_screen(s32 n);
s32 UserSearch_Step(NetF2Work *);
void SoftKeyboard_exit(void);

#if GAME == 2
extern NetPlazaInfo gPlazaInfo[10];
#endif
#endif
