#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > message_dialogs_f2_decls.h */
#ifndef MESSAGE_DIALOGS_F2_DECLS_H
#define MESSAGE_DIALOGS_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"

extern NetF2Work gNetFront;
extern NetF2Dialog D_005FE640[];
void start_request_timeout(void);
void spawn_menu_widgets_from_table(s32 id, s32 unk38, void *obj, s32 unkB);
s32 cursor_nav_byte(u8*, s32, s32);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s8);
extern u16 gFriendCheckSlot[], D_006AE41A[];
extern s16 D_005EBAEC[], D_005EBAF0[];
typedef struct { u8 unk0[NETF2_ID_LEN]; s8 on; u8 unk9; s16 frames; } F2Mark;
typedef struct { u8 step; u8 unk1[3]; s32 timer; } F2SendState;
extern F2Mark gFriendTimers[];
extern F2SendState gFriendCheckJob[];
extern NetF2Friend tmp_friend_data[];

#endif

#else
/* BOTH GAMES | include > message_dialogs_f2_decls.h */
#ifndef MESSAGE_DIALOGS_F2_DECLS_H
#define MESSAGE_DIALOGS_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"

extern NetF2Work gNetFront;
extern NetF2Dialog D_005FE640[];
void start_request_timeout(void);
void spawn_menu_widgets_from_table(s32 id, s32 unk38, void *obj, s32 unkB);
s32 cursor_nav_byte(u8*, s32, s32);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s8);
extern u16 D_006AE418[], D_006AE41A[];
extern s16 D_005EBAEC[], D_005EBAF0[];
typedef struct { u8 unk0[NETF2_ID_LEN]; s8 on; u8 unk9; s16 frames; } F2Mark;
typedef struct { u8 step; u8 unk1[3]; s32 timer; } F2SendState;
extern F2Mark f2_D_006AE420[];
extern F2SendState D_006AE400[];
extern NetF2Friend tmp_friend_data[];

#endif

#endif
