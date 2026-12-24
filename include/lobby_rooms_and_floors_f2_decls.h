/* BOTH GAMES | include > lobby_rooms_and_floors_f2_decls.h */
#ifndef LOBBY_ROOMS_AND_FLOORS_F2_DECLS_H
#define LOBBY_ROOMS_AND_FLOORS_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"

s32 Mailbox_StepList();
s32 Mailbox_StepMessageMenu();
s32 Lobby_FindBlocker();
void Lobby_EnterChosenClass(NetF2Work*);
s32 FriendPicker_Step();
s32 MsgTarget_StepNameEntry();
void Notice_StepCountdown(NetF2Work *);
void Notice_StepConfirm(NetF2Work *);
void Download_StepFiles(NetF2Work *);
void Notice_StepMessage(NetF2Work *);
extern char **f2_D_005DCED0[];
extern s16 D_0024AB10[4];
void func_005D3450();
s32 async_request_begin(s32 base, void (*cb)());
extern char D_005FA930[];
extern s8 D_0024B4A0;
void PlazaList_StepChoose();
void Lobby_StepEnter();
void PlazaList_StepEnterChosen();
extern u16 D_0062D87A[];
extern s8 D_0062E231[];
extern u8 D_0062EE36[];
void QuickEntry_MakeRoom(u8 *b);
extern char f2_D_005EC1E0[]; /* "%4d人" ("%4d people") */
extern u16 D_0062B672[];
extern s16 D_005E8208[];
extern u8 gLobbyRowScenarios[8];
extern char f2_D_005F8DF8[];
void LobbyList_DrawCursor(NetWidget *);
void Panel_Setup();
void PlazaList_ReadPlayerCounts(u8, u16 *);
void ChatWindow_DrawRowsF2(s32);
void LobbyListScreen_Open(NetF2Work *);
void PersonalData_Open(NetF2Work *);
extern u8 *D_0062E6D8[];
extern s8 gServerMessageBlocked[];
extern s8 f2_D_0062E24B[];
extern s32 D_0062E684[];
extern u8 f2_D_0062E234[];
void PlazaMenu_StepChoose();
void FrontEnd_RunFirstStep();
void Room_SendMatchData(struct NetFrontWork *w);
extern s16 f2_D_005E88B0[]; /* 5 an id */
s32 MemberPage_AddFriends();
extern u8 D_0062E6D4[];
extern u8 D_0062E24C[][4];
extern u16 D_005EBFAE[];
extern char **D_005DCED8[];
extern u32 D_00312758[];

#endif
