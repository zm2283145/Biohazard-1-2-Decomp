/* BOTH GAMES | include > plaza_and_lobby_lists_f2_decls.h */
#ifndef PLAZA_AND_LOBBY_LISTS_F2_DECLS_H
#define PLAZA_AND_LOBBY_LISTS_F2_DECLS_H

#include "common.h"
#include "netwk_front.h"

s32 Cnet_GetPlazaCountF2(u16 *);
s32 Lbs_GetLobbyCount(u16 *);
void LobbyEnter_TakeAnswerF2(NetResult res);
extern NetPlazaInfo gLobbyRecords[];
void Lb_mix_init_member(void);
void fade_screen_in(s32, s32);
void Movie_PlaySmallLoop();
extern NetPlazaInfo gPlazaInfo[10];
void init_dir3_room_frontend(void);
extern u16 gLobbyCount[];
void NetFront_ResetBackground();
int LobbyReq_EnterLevels(u16 plaza, u16 lobby, u16 room, void (*done)());
void CharChoice_Build(u8 *w);
void show_notice_then_return_to_menu();
extern NetPlazaInfo PlazaInfo[];

#endif
