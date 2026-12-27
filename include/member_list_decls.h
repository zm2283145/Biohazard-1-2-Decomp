/* BOTH GAMES | include > member_list_decls.h */
#ifndef MEMBER_LIST_DECLS_H
#define MEMBER_LIST_DECLS_H

#include "common.h"

s32 FriendList_IsNewName(char *name);
extern s8 D_006A72F0[0x32];
extern u8 tmp_friend_data[];
extern s32 gScreenWorkMem[];
typedef struct {
char id[NET_ID_LEN];
char handle[0x10];
s32 state;
u8 unk1C[0x30 - 0x1C];
} NetMember;
extern NetMember D_006A7330[0x32];
s32 Menu_MoveListCursor();
s32 cursor_nav_byte();
s32 input_pressed();
void request_bank12_sound_by_event();
s32 classify_pending_names(void);
void create_modal_with_choice_cursor();
s32 FriendList_PutName();
s32 FriendList_CountName();
void copy_temp_friends_to_cnfile(void);
void MatchEntry_Reset();
s32 MatchEntry_Cancel();
s32 MatchEntry_Enter();
s32 SaveNetFile_ForLobby(void);
void FriendData_CopyToTemp(void);
void restore_friends_from_temp(void);
void create_predefined_modal_text_callback();
void FriendMarks_Update();
s32 MemberPage_AddFriends(u8 *w);

#endif
