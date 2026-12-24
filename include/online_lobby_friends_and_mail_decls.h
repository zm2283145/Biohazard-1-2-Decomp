/* BOTH GAMES | include > online_lobby_friends_and_mail_decls.h */
#ifndef ONLINE_LOBBY_FRIENDS_AND_MAIL_DECLS_H
#define ONLINE_LOBBY_FRIENDS_AND_MAIL_DECLS_H

#include "common.h"

void UserList_DrawLine();
extern char CNFile[]; /* the friend list in the save data (50 friends) */
extern char Friend_data[];
extern u8 D_0062EB04[];
s32 AccountList_ChooseCurrent(void);
void arm_screen_state1_mode7(void);
s32 run_account_menu_step(s8 *);
s32 FriendList_IsNewName(char *name);
char *strcat(char *dst, char *src);
int sprintf(char *, const char *, ...);
void FriendData_CopyToTemp(void);
void draw_text_items();
void draw_text_item();
void clear_overlay_callback_pool(void);
void set_active_font_render_flag(s32);
int LobbyReq_SearchUser(char *id, void (*done)());

#endif
