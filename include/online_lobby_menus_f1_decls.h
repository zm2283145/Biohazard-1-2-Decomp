/* BOTH GAMES | include > online_lobby_menus_f1_decls.h */
#ifndef ONLINE_LOBBY_MENUS_F1_DECLS_H
#define ONLINE_LOBBY_MENUS_F1_DECLS_H

#include "common.h"
#include "netwk_ver.h"
#include "netwk_front.h"
#include "netwk_list_name.h"

s32 func_005A9A20(NetFrontWork *w, u8 *sub);
extern s8 D_0062EB09[]; /* the rows shown at once */
extern u8 D_00633E24[]; /* the rows in all */
extern s16 D_0062EB14[]; /* the part of a row scrolled so far, in hundredths */

/* The mail sub-screen's own work (func_005A9A20), kept in the front work's unk8D0. */
typedef struct {
    s8 step;                        /* 0x00 */
    s8 sub1;                        /* 0x01: the step inside step */
    s8 sub2;                        /* 0x02: the step inside sub1 */
    u8 unk3[3];
    s8 pick;                        /* 0x06: the mail chosen in the list */
    s8 cur7;                        /* 0x07: the cursor of the opened mail's menu */
    s8 cur8;                        /* 0x08: the cursor of the reply menu */
    u8 unk9;
    s8 curA;                        /* 0x0A: the cursor of a yes/no question */
    s8 unkB;                        /* 0x0B: set while a choice is being confirmed */
    s8 unkC;
    s8 unkD;
    u8 unkE[0x18 - 0xE];
    s32 timer;                      /* 0x18: frames to wait */
} MailSubStep;

extern u8 gNetUsbKey[], gNetUsbMods[];
extern u8 D_8B5440[];
extern s32 D_0062DCD0[], gNetPadPressed[], gNetPadRepeat[];
s32 add_name_to_first_free_slot(char (*tbl)[NET_FRIEND_SIZE], const char *name);
void Screen_BuildKindWidgets(s8 kind);
void alloc_message_browser_text_cb(s32 chan);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
s32 Cursor_NavRepeat(s8 *, s8, s32);
s32 Cursor_NavRepeatKeyboard(s8 *, s8, s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void *memset(void *, s32, u32);
char *strcpy(char *, char *);
s32 strncmp(char *, char *, s32);
s8 SoftKeyboard_move(char *, s32, s32);
void SoftKeyboard_exit(void);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set(int type, u8 mode, u16 maxLen, char *text);
void request_modal_close_by_id_or_all_marker(s8);
void create_modal_for_tagged_text(u8 kind, void *arg);
void UserSearch_SendMessage(NetFrontWork *w);
s8 MemberRequest_GetResult();

#endif
