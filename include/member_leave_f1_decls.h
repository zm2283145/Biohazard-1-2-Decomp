/* BOTH GAMES | include > member_leave_f1_decls.h */
#ifndef MEMBER_LEAVE_F1_DECLS_H
#define MEMBER_LEAVE_F1_DECLS_H

#include "common.h"

extern s8 gNetFront[]; /* the front end work; its first byte is the screen */
extern s8 D_0062EB7E[];
extern u8 D_00306645[];
int cnLBS_Set_RoomProperty(int attr, int callback);
int cnLBS_Send_ChatBinaryTU();
s32 lookup_id_to_byte(s32 id);
void activate_lobby_avatar_slot(s32 slot, s32 id, u8 state);
extern s16 D_0062FCF0[];

#endif
