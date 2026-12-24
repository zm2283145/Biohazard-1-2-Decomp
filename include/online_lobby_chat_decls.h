/* BOTH GAMES | include > online_lobby_chat_decls.h */
#ifndef ONLINE_LOBBY_CHAT_DECLS_H
#define ONLINE_LOBBY_CHAT_DECLS_H

#include "common.h"

void ChatLog_AddMessage(char *from, char *name, char *text, s32 a, s32 b, s32 c, s32 d);
s8 * Map_FindLabel(u16 id);
void Text_DecodeInverted(s8 *src, s8 *dst);
void ChatLog_SpawnLineObjs(s32 side);
void clear_chat_log(void);
void clr_move_work(void);
int RoomRule_RequestChoiceValues(int room, int rule, int choice, void (*done)());
void Text_CensorEntry(u8 *text, s32 size);

#endif
