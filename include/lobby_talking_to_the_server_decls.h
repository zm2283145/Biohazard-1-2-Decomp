/* BOTH GAMES | include > lobby_talking_to_the_server_decls.h */
#ifndef LOBBY_TALKING_TO_THE_SERVER_DECLS_H
#define LOBBY_TALKING_TO_THE_SERVER_DECLS_H

#include "common.h"
#include "netwk_front.h"
#include "lobby_talking_to_the_server_types.h"

void Chat_Send(void);
s32 Cnet_GetLobbyExplanation(s32 room, char *dst);
s32 Cnet_GetLobbyName(s32 room, char *dst);
s32 Cnet_GetLobbyStatus(s32 room, u8 *out);
s32 Cnet_GetPlazaExplanation(s32 room, char *dst);
s32 Cnet_GetPlazaName(s32 room, char *dst);
s32 Cnet_GetPlazaPlayerCounts(u16 room, u16 n, u16 *out);
extern s8 gConnErrorKind[];
extern char D_0063194C[], D_00631954[];
extern u8 D_00631968[];
extern u8 D_0064C4E8[];
extern s8 D_0064C69C[];
s32 Lbs_GetLobbyCount(u16 *out);
s16 LobbyDialog_GetGrow(void);
void LobbyRecv_Reset(void);
int Lobby_AskRoomTimeLeft(int room, int cb);
int Lobby_ReadLobbyJoinedUsers(int idx, u16 *d);
int Lobby_ReadPlazaJoinedUsers(int idx, u16 *d);
int Lobby_ReadRoomJoinedUsers(int idx, u16 *d);
int Lobby_ReadRoomName(int idx, char *d);
void UserSearch_CopyPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind);
void UserSearch_GetPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind);
void UserSearch_ReadPlace(void);
int UserSearch_Send(int arg0, int arg1);
void __cnet_SendAns_WarningMessage(int answer);
int __cnet_SendReq_AnnexMember(void);
s32 async_request_begin(s32 base, void (*cb)());
s32 check_top_information_level(s32 level);
s32 cnLBS_Get_FileDownloadInfo(u8 *count, u8 **list);
s32 connect_ps2(u32 addr, u16 port, s32 openArg);
void Reply_ReadIdAndValues(u16 n, u16 *id, u16 *vals);
void Lbs_AnswerMatchRecord(void);
void ServerNotice_GetFirst(s32 *out);
void func_00557770(void);
void Request_SetResult(void *request, s8 result);
s32 Cnet_GetPlazaCountF2(u16 *count);
int Lbs_StartPlazaBurst(int unused, int val, int cb);
s32 Cnet_GetPlazaCount(u16 *count);
int Lbs_RefreshLobbyList(int unused, int val, int cb);
s32 Cnet_GetLobbyCount(u16 *count);
int Cnet_GetLobbyStatusAt(int idx, u8 *d);
int Lobby_CopyExplanation(int idx, char *d);
s32 Cnet_GetRoomCount(u16 *count);
int RoomRule_RequestCaption(int room, int rule, int cb);
int RoomRule_RequestChoiceCount(int room, int rule, int cb);
int RoomRule_RequestChoice(int room, int rule, int cb);
s32 Room_GetRestTime(u16 a, u16 *out);
int Annex_RequestPlayerCount(int cb);
s32 Cnet_GetAnnexPlayerCount(u16 *value);
int Annex_RequestMemberList(int cb);
int Cnet_GetAnnexMember(int idx, char *id, char *name, void *mini);
int Mail_RequestSend(int user_id, int text, int cb);
int UserSearch_RequestByIdF2(int user_id);
void func_00560F80(void);
void Lobby_PlayCancelSound(void);
s32 ConnError_Show(void);
void Lobby_StartOver(void);
void FrontMenu_Run(NetFrontWork *w);
void CnfWork_Start(void);
int Lbs_RequestFileList(void);
void LobbyEnter_TakeAnswerF2(NetResult res);
void RoomMembers_TakeList(NetResult res);
void RoomPlayers_TakeCount(NetResult res);
s32 get_selected_room_field(s32 field);
s32 reset_net_session_state(void);
void service_auto_room_flow(u8 *w);
void cnLBS_Get_GameServerAddress(u32 *, u16 *);
extern char D_005F2E18[];
extern s32 gDownloadBase[]; /* where the first file goes */
extern u8 gDlFileCount[]; /* the number of files */
extern NetPiece gDlFiles[]; /* the files: 0x20 of them */
void Download_RunJob(int);
extern u8 D_006876D8[]; /* how many entries of the player's record to ask for */
extern u8 D_006876D9[]; /* and their numbers */
int cnLBS_Get_TopInformation();

#endif
