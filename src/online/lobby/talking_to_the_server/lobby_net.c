/* BOTH GAMES | online > lobby > talking to the server > lobby_net.c */
/* NETWK.BIN: the lobby client's callbacks, request slots and message helpers, with Monster Hunter 2's types: the
 * game registers a callback per event (cnLBS_Set_CallBackNoticeEvent), a request books a slot
 * (__cnetSub_Set_BgProcess) and its answer runs the slot's callback. Also the request to leave the annex
 * (Annex_RequestExit, under a name that does not fit it yet). Start at __cnetSub_Set_BgProcess.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c, and Annex_RequestExit from its
 * src/lobby/net_level1_users_reply.c. */
#define LobbyMsg_GetU16 GetRecvData16
#define LobbyMsg_GetU32 GetRecvData32
#define LobbyMsg_GetU8 GetRecvData8
#define LobbyMsg_RecvU16 __cnet_Recv_Word
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define LobbyPkt_Begin Mcs_SetSendCommand
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_PutBytes SetSendStringData
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_PutU32 SetSendData32
#define LobbyPkt_PutU8 SetSendData8
#define LobbyPkt_Send Write_Socket
#define LobbyPkt_SetError SetSendResult
#define gLobbyPkt send_work
#define gLobbyRecvData recv_work
#define gLobbyRecvHdr recv_header
#define gNetHandlers pFunc
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"
#include "netwk_ver.h"

extern void (*gNetHandlers[])(NetMsg m, NetMsg *pm);

extern LobbyNet gLobbyNet;
extern LobbyHdr gLobbyRecvHdr;

#ifndef VERSION_F2
void RoomData_CopyThreeTables();
void _cnet_RecvFromLbs_AnswerEchoPacket();
void _cnet_RecvFromLbs_AnswerPersonalRecordData();
void _cnet_RecvFromLbs_AnswerPersonalRecordVide();
void _cnet_RecvFromLbs_AnswerPlazaNumOfPlaza();
void _cnet_RecvFromLbs_AnswerRegurationAgree();
void _cnet_RecvFromLbs_AnswerRegurationData();
void _cnet_RecvFromLbs_AnswerRoomNamePermission();
void _cnet_RecvFromLbs_AnswerRoomNumOfRoom();
void _cnet_RecvFromLbs_AnswerRoomNumOfRule();
void _cnet_RecvFromLbs_AnswerRoomPasswordPermission();
void _cnet_RecvFromLbs_AnswerRoomSetName();
void _cnet_RecvFromLbs_AnswerRoomSetRule();
void _cnet_RecvFromLbs_NoticeChatBinary();
void _cnet_RecvFromLbs_NoticeChatBinaryTU();
void _cnet_RecvFromLbs_NoticePatchData();
void _cnet_RecvFromLbs_NoticePatchFooter();
void _cnet_RecvFromLbs_NoticeRegurationAddress();
void _cnet_RecvFromLbs_NoticeShutDown();
void _cnet_RecvFromLbs_RequestBattleResult();
void _cnet_RecvFromLbs_RequestConnectionPair();
void _cnet_RecvFromLbs_RequestPersonalDataRegist();
void _cnet_RecvFromLbs_RequestRegurationVersion();
void _cnet_RecvFromLbs_RequestTelephoneNumber();
#endif
void _cnet_RecvFromLbs_AnswerAnnexEntry();
void _cnet_RecvFromLbs_AnswerAnnexExit();
void _cnet_RecvFromLbs_AnswerAnnexMember();
void _cnet_RecvFromLbs_AnswerAppointJump();
void _cnet_RecvFromLbs_AnswerChatBinaryTU();
void _cnet_RecvFromLbs_AnswerChatMessageTU();
void _cnet_RecvFromLbs_AnswerDlData();
void _cnet_RecvFromLbs_AnswerLobbyEntry();
void _cnet_RecvFromLbs_AnswerLobbyExit();
void _cnet_RecvFromLbs_AnswerLobbyExplain();
void _cnet_RecvFromLbs_AnswerLobbyMatchEntry();
void _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser();
void _cnet_RecvFromLbs_AnswerLobbyMember();
void _cnet_RecvFromLbs_AnswerLobbyName();
void _cnet_RecvFromLbs_AnswerLobbyNumOfLobby();
void _cnet_RecvFromLbs_AnswerLogOut();
void _cnet_RecvFromLbs_AnswerMatchEntryUser();
void _cnet_RecvFromLbs_AnswerMiniDataRegist();
void _cnet_RecvFromLbs_AnswerPersonalDataChange();
void _cnet_RecvFromLbs_AnswerPersonalDataRegisted();
void _cnet_RecvFromLbs_AnswerPersonalRecordHeader();
void _cnet_RecvFromLbs_AnswerPlazaEntry();
void _cnet_RecvFromLbs_AnswerPlazaExit();
void _cnet_RecvFromLbs_AnswerPlazaName();
void _cnet_RecvFromLbs_AnswerRoomCreate();
void _cnet_RecvFromLbs_AnswerRoomEntry();
void _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList();
void _cnet_RecvFromLbs_AnswerRoomMember();
void _cnet_RecvFromLbs_AnswerRoomRestTime();
void _cnet_RecvFromLbs_AnswerRoomSetFinish();
void _cnet_RecvFromLbs_AnswerRuleControl();
void _cnet_RecvFromLbs_AnswerRuleListHeadWord();
void _cnet_RecvFromLbs_AnswerRuleListName();
void _cnet_RecvFromLbs_AnswerRuleListNow();
void _cnet_RecvFromLbs_AnswerRuleListNumOf();
void _cnet_RecvFromLbs_AnswerRuleListPermission();
void _cnet_RecvFromLbs_AnswerSearchUser();
void _cnet_RecvFromLbs_AnswerSendMail();
void _cnet_RecvFromLbs_AnswerSetRoomProperty();
void _cnet_RecvFromLbs_AnswerShutDown();
void _cnet_RecvFromLbs_AnswerTopInformation();
void _cnet_RecvFromLbs_AnswerTopPageJump();
void _cnet_RecvFromLbs_AnswerUserBinary();
void _cnet_RecvFromLbs_AnswerUserId();
void _cnet_RecvFromLbs_AnswerUserSearch();
void _cnet_RecvFromLbs_BothAnnexJoinUser();
void _cnet_RecvFromLbs_BothGameJoin();
void _cnet_RecvFromLbs_BothLobbyJoinUser();
void _cnet_RecvFromLbs_BothLobbyStatus();
void _cnet_RecvFromLbs_BothPlazaExplain();
void _cnet_RecvFromLbs_BothPlazaJoinUser();
void _cnet_RecvFromLbs_BothPlazaStatus();
void _cnet_RecvFromLbs_BothRoomExit();
void _cnet_RecvFromLbs_BothRoomExplain();
void _cnet_RecvFromLbs_BothRoomJoinInfo();
void _cnet_RecvFromLbs_BothRoomJoinUser();
void _cnet_RecvFromLbs_BothRoomName();
void _cnet_RecvFromLbs_BothRoomPasswordInfo();
void _cnet_RecvFromLbs_BothRoomProperty();
void _cnet_RecvFromLbs_BothRoomStatus();
void _cnet_RecvFromLbs_MatchBattleCode();
void _cnet_RecvFromLbs_MatchGameRule();
void _cnet_RecvFromLbs_MatchGameServerAddr();
void _cnet_RecvFromLbs_MatchJoin();
void _cnet_RecvFromLbs_MatchOpponentInfo();
void _cnet_RecvFromLbs_MatchOpponentStatus();
void _cnet_RecvFromLbs_MatchPlSide();
void _cnet_RecvFromLbs_MatchStart();
void _cnet_RecvFromLbs_NoticeAnnexCommer();
void _cnet_RecvFromLbs_NoticeAnnexLeaver(void);
void _cnet_RecvFromLbs_NoticeChatMessage();
void _cnet_RecvFromLbs_NoticeChatMessageTU();
void _cnet_RecvFromLbs_NoticeLobbyCommer();
void _cnet_RecvFromLbs_NoticeLobbyFull();
void _cnet_RecvFromLbs_NoticeLobbyLeaver();
void _cnet_RecvFromLbs_NoticeLobbyRemove();
void _cnet_RecvFromLbs_NoticeMailMessage();
void _cnet_RecvFromLbs_NoticeMatchCancel();
void _cnet_RecvFromLbs_NoticeMatchEntryUser();
void _cnet_RecvFromLbs_NoticePatchStart();
void _cnet_RecvFromLbs_NoticePlazaRemove();
void _cnet_RecvFromLbs_NoticeRoomCommer();
void _cnet_RecvFromLbs_NoticeRoomLeaver();
void _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList();
void _cnet_RecvFromLbs_NoticeRoomRemove();
void _cnet_RecvFromLbs_NoticeShutDownOpponent();
void _cnet_RecvFromLbs_NoticeUserId();
void _cnet_RecvFromLbs_ReqestPatchLineCheck();
void _cnet_RecvFromLbs_RequestAdminMessage();
void _cnet_RecvFromLbs_RequestFirstData();
void _cnet_RecvFromLbs_RequestPatchFinish();
void _cnet_RecvFromLbs_RequestWarningMessage();
void read_file_sizes_answer();
#ifdef VERSION_F2
void BsNormalMode();
void Cnet_RecvLobbyCount();
void Cnet_SendConnPair();
void Cnet_SendPhone();
void Cnet_TakeEcho();
void Lbs_RecvServerMsg();
void Lbs_RecvServerMsgCb();
void Lbs_SendMatchRecord();
void Notice_Read();
void Patch_Recv();
void Record_ReadPersonal();
void Record_ReadPersonalText();
void _cnet_RecvFromLbs_AnswerTimeLimits();
void _cnet_RecvFromLbs_MatchEntry();
void func_005565B0();
void func_00559300();
void func_0055B2B0();
void func_0055B3E0();
void func_0055BDF0();
void func_0055C220();
void func_0055C230();
void func_0055F6D0();
void func_005607A0();
void func_00560960();
void func_00560970();
void func_00560980();
void func_00560990();
void func_00560B80();
void func_00560DE0();
void func_005616A0();
void func_005619A0();
#endif

#ifdef VERSION_F2
void (*gLobbyCmdHandler[260])(void) = {
    (void (*)(void))_cnet_RecvFromLbs_RequestLineCheck, NULL, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLogOut,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerShutDown, (void (*)(void))Lbs_RecvServerMsg,
    (void (*)(void))_cnet_RecvFromLbs_NoticeShutDownOpponent, (void (*)(void))_cnet_RecvFromLbs_NoticeMatchCancel,
    (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyFull, NULL, (void (*)(void))Cnet_TakeEcho,
    (void (*)(void))Cnet_SendConnPair, NULL, (void (*)(void))Cnet_SendPhone, NULL,
    (void (*)(void))_cnet_RecvFromLbs_RequestFirstData, NULL, (void (*)(void))LobbyNotify_LoginDone,
    (void (*)(void))_cnet_RecvFromLbs_RequestWarningMessage, NULL, (void (*)(void))_cnet_RecvFromLbs_NoticeUserId,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerUserId, (void (*)(void))Lbs_SendMatchRecord, NULL, NULL, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerBillEstimate, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerUserBinary,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerTopInformation, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerMiniDataRegist, NULL, (void (*)(void))Notice_Read, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerTimeLimits, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalRecordHeader, NULL, (void (*)(void))Record_ReadPersonal, NULL,
    (void (*)(void))Record_ReadPersonalText, (void (*)(void))_cnet_RecvFromLbs_BothGameJoin,
    (void (*)(void))_cnet_RecvFromLbs_BothGameJoin, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerTopPageJump, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerAppointJump, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaEntry,
    NULL, (void (*)(void))func_00559300, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaName, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothPlazaJoinUser, (void (*)(void))_cnet_RecvFromLbs_BothPlazaJoinUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothPlazaStatus, (void (*)(void))_cnet_RecvFromLbs_BothPlazaStatus, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothPlazaExplain, (void (*)(void))_cnet_RecvFromLbs_BothPlazaExplain, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaExit, (void (*)(void))_cnet_RecvFromLbs_NoticePlazaRemove, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyEntry, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyExit, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyNumOfLobby, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyName,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothLobbyJoinUser, (void (*)(void))_cnet_RecvFromLbs_BothLobbyJoinUser,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothLobbyStatus, (void (*)(void))_cnet_RecvFromLbs_BothLobbyStatus, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyExplain, (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyRemove, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomCreate, NULL, (void (*)(void))func_0055B2B0, NULL,
    (void (*)(void))func_0055B3E0, NULL, (void (*)(void))func_0055BDF0, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListHeadWord, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListPermission, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListNow, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListNumOf,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListName, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleControl, NULL, (void (*)(void))func_0055C220, NULL, NULL, NULL,
    (void (*)(void))func_0055C230, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRoomSetFinish, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomEntry, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomExit, NULL,
    (void (*)(void))_cnet_RecvFromLbs_NoticeRoomLeaver, (void (*)(void))_cnet_RecvFromLbs_NoticeRoomCommer,
    (void (*)(void))_cnet_RecvFromLbs_NoticeRoomRemove, NULL, (void (*)(void))Cnet_RecvLobbyCount, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomName, (void (*)(void))_cnet_RecvFromLbs_BothRoomName, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinUser, (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomStatus, (void (*)(void))_cnet_RecvFromLbs_BothRoomStatus, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomPasswordInfo, (void (*)(void))_cnet_RecvFromLbs_BothRoomPasswordInfo,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRoomRestTime, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomMember, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinInfo,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinInfo, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomExplain,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomExplain, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList,
    (void (*)(void))_cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerSetRoomProperty, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomProperty,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomProperty, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchEntry, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerMatchEntryUser, (void (*)(void))_cnet_RecvFromLbs_AnswerMatchEntryUser,
    (void (*)(void))_cnet_RecvFromLbs_NoticeMatchEntryUser, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchStart, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchJoin, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchPlSide, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchGameRule, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchOpponentInfo, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchOpponentStatus, NULL, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchBattleCode, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchGameServerAddr,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalDataChange, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalDataRegisted, (void (*)(void))func_005565B0, NULL,
    (void (*)(void))_cnet_RecvFromLbs_NoticePatchStart, (void (*)(void))Patch_Recv, (void (*)(void))func_005607A0,
    (void (*)(void))_cnet_RecvFromLbs_ReqestPatchLineCheck, NULL,
    (void (*)(void))_cnet_RecvFromLbs_RequestPatchFinish, NULL, (void (*)(void))func_00560960, NULL,
    (void (*)(void))func_00560970, NULL, (void (*)(void))func_00560990, NULL, (void (*)(void))func_00560980, NULL,
    NULL, NULL, NULL, (void (*)(void))read_file_sizes_answer, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerDlData,
    (void (*)(void))Lbs_RecvServerMsgCb, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMatchEntry, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerAnnexEntry, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerAnnexExit, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothAnnexJoinUser, (void (*)(void))_cnet_RecvFromLbs_BothAnnexJoinUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerAnnexMember, (void (*)(void))_cnet_RecvFromLbs_NoticeAnnexLeaver,
    (void (*)(void))_cnet_RecvFromLbs_NoticeAnnexCommer, NULL, (void (*)(void))_cnet_RecvFromLbs_NoticeChatMessage,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerSearchUser, NULL, (void (*)(void))func_0055F6D0, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerUserSearch, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerUserSearch,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerSendMail, (void (*)(void))_cnet_RecvFromLbs_NoticeMailMessage,
    (void (*)(void))_cnet_RecvFromLbs_RequestAdminMessage, NULL, NULL, (void (*)(void))func_00560B80, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerChatMessageTU, (void (*)(void))_cnet_RecvFromLbs_NoticeChatMessageTU,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerChatBinaryTU, (void (*)(void))func_00560DE0, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMember, (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyLeaver,
    (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyCommer, (void (*)(void))BsNormalMode, (void (*)(void))func_005616A0,
    (void (*)(void))func_005619A0, NULL, NULL, NULL,
};
#else
void (*gLobbyCmdHandler[247])(void) = {
    (void (*)(void))_cnet_RecvFromLbs_RequestLineCheck, NULL, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLogOut,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerShutDown, (void (*)(void))_cnet_RecvFromLbs_NoticeShutDown,
    (void (*)(void))_cnet_RecvFromLbs_NoticeShutDownOpponent, (void (*)(void))_cnet_RecvFromLbs_NoticeMatchCancel,
    (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyFull, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerEchoPacket,
    (void (*)(void))_cnet_RecvFromLbs_RequestConnectionPair, NULL,
    (void (*)(void))_cnet_RecvFromLbs_RequestTelephoneNumber, NULL,
    (void (*)(void))_cnet_RecvFromLbs_RequestFirstData, NULL, (void (*)(void))LobbyNotify_LoginDone,
    (void (*)(void))_cnet_RecvFromLbs_RequestWarningMessage, NULL, (void (*)(void))_cnet_RecvFromLbs_NoticeUserId,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerUserId, (void (*)(void))_cnet_RecvFromLbs_RequestBattleResult, NULL,
    NULL, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerBillEstimate, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerUserBinary, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerTopInformation,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerMiniDataRegist, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalRecordHeader, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalRecordData, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalRecordVide, (void (*)(void))_cnet_RecvFromLbs_BothGameJoin,
    (void (*)(void))_cnet_RecvFromLbs_BothGameJoin, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerTopPageJump, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerAppointJump, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaEntry,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaNumOfPlaza, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaName, NULL, (void (*)(void))_cnet_RecvFromLbs_BothPlazaJoinUser,
    (void (*)(void))_cnet_RecvFromLbs_BothPlazaJoinUser, NULL, (void (*)(void))_cnet_RecvFromLbs_BothPlazaStatus,
    (void (*)(void))_cnet_RecvFromLbs_BothPlazaStatus, NULL, (void (*)(void))_cnet_RecvFromLbs_BothPlazaExplain,
    (void (*)(void))_cnet_RecvFromLbs_BothPlazaExplain, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPlazaExit,
    (void (*)(void))_cnet_RecvFromLbs_NoticePlazaRemove, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyEntry,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyExit, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyNumOfLobby, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyName,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothLobbyJoinUser, (void (*)(void))_cnet_RecvFromLbs_BothLobbyJoinUser,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothLobbyStatus, (void (*)(void))_cnet_RecvFromLbs_BothLobbyStatus, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyExplain, (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyRemove, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomCreate, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomNamePermission, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomPasswordPermission, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomNumOfRule, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListHeadWord, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListPermission, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListNow, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListNumOf,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRuleListName, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRuleControl, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRoomSetName,
    NULL, NULL, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRoomSetRule, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomSetFinish, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRoomEntry,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomExit, NULL, (void (*)(void))_cnet_RecvFromLbs_NoticeRoomLeaver,
    (void (*)(void))_cnet_RecvFromLbs_NoticeRoomCommer, (void (*)(void))_cnet_RecvFromLbs_NoticeRoomRemove, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomNumOfRoom, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomName,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomName, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinUser,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinUser, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomStatus,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomStatus, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomPasswordInfo,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomPasswordInfo, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomRestTime, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerRoomMember,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinInfo, (void (*)(void))_cnet_RecvFromLbs_BothRoomJoinInfo,
    NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomExplain, (void (*)(void))_cnet_RecvFromLbs_BothRoomExplain, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList,
    (void (*)(void))_cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerSetRoomProperty, NULL, (void (*)(void))_cnet_RecvFromLbs_BothRoomProperty,
    (void (*)(void))_cnet_RecvFromLbs_BothRoomProperty, NULL, (void (*)(void))RoomData_CopyThreeTables, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerMatchEntryUser, (void (*)(void))_cnet_RecvFromLbs_AnswerMatchEntryUser,
    (void (*)(void))_cnet_RecvFromLbs_NoticeMatchEntryUser, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchStart, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchJoin, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchPlSide, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchGameRule, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchOpponentInfo, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchOpponentStatus, NULL, NULL,
    (void (*)(void))_cnet_RecvFromLbs_MatchBattleCode, NULL, (void (*)(void))_cnet_RecvFromLbs_MatchGameServerAddr,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalDataChange, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerPersonalDataRegisted,
    (void (*)(void))_cnet_RecvFromLbs_RequestPersonalDataRegist, NULL,
    (void (*)(void))_cnet_RecvFromLbs_NoticePatchStart, (void (*)(void))_cnet_RecvFromLbs_NoticePatchData,
    (void (*)(void))_cnet_RecvFromLbs_NoticePatchFooter, (void (*)(void))_cnet_RecvFromLbs_ReqestPatchLineCheck, NULL,
    (void (*)(void))_cnet_RecvFromLbs_RequestPatchFinish, NULL,
    (void (*)(void))_cnet_RecvFromLbs_RequestRegurationVersion, NULL,
    (void (*)(void))_cnet_RecvFromLbs_NoticeRegurationAddress, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRegurationAgree, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerRegurationData, NULL, NULL, NULL, NULL,
    (void (*)(void))read_file_sizes_answer, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerDlData, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMatchEntry, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser,
    (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerAnnexEntry, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerAnnexExit, NULL,
    (void (*)(void))_cnet_RecvFromLbs_BothAnnexJoinUser, (void (*)(void))_cnet_RecvFromLbs_BothAnnexJoinUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerAnnexMember, (void (*)(void))_cnet_RecvFromLbs_NoticeAnnexLeaver,
    (void (*)(void))_cnet_RecvFromLbs_NoticeAnnexCommer, NULL, (void (*)(void))_cnet_RecvFromLbs_NoticeChatMessage,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerSearchUser, NULL,
    (void (*)(void))_cnet_RecvFromLbs_AnswerUserSearch, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerUserSearch,
    NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerSendMail, (void (*)(void))_cnet_RecvFromLbs_NoticeMailMessage,
    (void (*)(void))_cnet_RecvFromLbs_RequestAdminMessage, NULL, NULL,
    (void (*)(void))_cnet_RecvFromLbs_NoticeChatBinary, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerChatMessageTU,
    (void (*)(void))_cnet_RecvFromLbs_NoticeChatMessageTU, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerChatBinaryTU,
    (void (*)(void))_cnet_RecvFromLbs_NoticeChatBinaryTU, NULL, (void (*)(void))_cnet_RecvFromLbs_AnswerLobbyMember,
    (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyLeaver, (void (*)(void))_cnet_RecvFromLbs_NoticeLobbyCommer,
};
#endif

/* cnLBS_Set_CallBackNoticeEvent: lobby server request, set call back notice event.
   Keeps the handler of event route.
   Both games. */
// src: MH2 0x00718470
// src: MH1 0x005AD140
void cnLBS_Set_CallBackNoticeEvent(s32 route, void (*handler)(NetMsg, NetMsg *)) {
    gNetHandlers[route] = handler;
}

/* _cnetEvent_JumpCallBack: lobby client event jump call back.
   Calls the handler of event route, if there is one, with kind 1 and the event.
   Both games. */
// src: MH2 0x00718490
// src: MH1 0x005AD160
void _cnetEvent_JumpCallBack(s32 route, s32 unused) {
    NetMsg msg;

    msg.flag = route;
    msg.kind = 1;
    if (gNetHandlers[(u16)route] != NULL) {
#ifdef VERSION_F1_US
        ((void (*)(NetMsg *, NetMsg *))gNetHandlers[(u16)route])(&msg, NULL); /* US File 1 passes it by address */
#else
        gNetHandlers[(u16)route](msg, NULL);
#endif
    }
}

/* Frees every request slot.
   Both games. */
// src: MH2 0x00718570
// src: MH1 0x005AD240
void cnLBS_Init_LobbyBgProcess(void) {
    memset(gLobbyNet.req, 0, sizeof(gLobbyNet.req));
}

/* Takes a free request slot for a request about to be sent, with the callbacks of its reply; returns the slot, -1 if
   none is free.
   Both games. */
// src: MH2 0x007185B0
// src: MH1 0x005AD280
s32 __cnetSub_Set_BgProcess(u8 state, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    for (i = 0; i < NET_REQ_COUNT; i++) {
        if (gLobbyNet.req[i].state == NET_REQ_FREE) {
            gLobbyNet.req[i].state = state;
            gLobbyNet.req[i].unk19 = 0;
            gLobbyNet.req[i].onReply = onReply;
            gLobbyNet.req[i].onTick = onTick;
            return i;
        }
    }
    return -1;
}

/* The number of free request slots.
   Both games. */
// src: MH2 0x00718860
// src: MH1 0x005AD500
s32 __cnetSub_Get_RestBgWork(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < NET_REQ_COUNT; i++) {
        if (gLobbyNet.req[i].state == NET_REQ_FREE) {
            n++;
        }
    }
    return n;
}

/* __cnet_SendSet_Logout: lobby client, send set logout.
   Logs out of the lobby server (0x6002); returns the packet's sequence number.
   Both games. */
// src: MH2 0x00718C00
// src: MH1 0x005AD850
s32 __cnet_SendSet_Logout(void) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LOBBY_LEAVE);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

/* __cnet_SendSet_ShutDown: lobby client, send set shut down.
   Asks the server to shut the connection down (0x6006); returns the packet's sequence number.
   Both games. */
// src: MH2 0x00718D20
// src: MH1 0x005AD970
s32 __cnet_SendSet_ShutDown(void) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LOGOUT);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

/* _cnet_RecvFromLbs_RequestLineCheck: message from the lobby server, request line check.
   The server's request 0x6001, whether the line still holds: answers it and notes that it did.
   Both games. */
// src: MH2 0x00718E00
// src: MH1 0x005ADA50
void _cnet_RecvFromLbs_RequestLineCheck(void) {
    __cnet_SendSet_LineCheck();
    gLobbyNet.sentKeepalive = 1;
}

/* __cnet_SendSet_LineCheck: lobby client, send set line check.
   Answers 0x6001 (no payload).
   Both games. */
// src: MH2 0x00718E30
// src: MH1 0x005ADA80
void __cnet_SendSet_LineCheck(void) {
    LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_KEEPALIVE_ANSWER);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
}

/* _cnet_RecvFromLbs_NoticeAnnexLeaver: message from the lobby server, notice annex leaver.
   The server's notice 0x6214: event 5 for its handler.
   Both games. */
// src: MH2 0x00718EA0
// src: MH1 0x005A9520
void _cnet_RecvFromLbs_NoticeAnnexLeaver(void) {
    _sub_InOutRoomMember(5);
}

/* Reads a byte of a message; returns the next field.
   Both games. */
// src: MH2 0x00718F10
// src: MH1 0x005ADB60
u8 *LobbyMsg_GetU8(void *dst, u8 *src) {
    *(u8 *)dst = *src;
    return src + 1;
}

/* Reads a big-endian u16 of a message; returns the next field.
   Both games. */
// src: MH2 0x00718F20
// src: MH1 0x005ADB70
u8 *LobbyMsg_GetU16(void *dst, u8 *src) {
    ((u8 *)dst)[1] = src[0];
    ((u8 *)dst)[0] = src[1];
    return src + 2;
}

/* Reads a big-endian u32 of a message; returns the next field.
   Both games. */
// src: MH2 0x00718F40
// src: MH1 0x005ADB90
u8 *LobbyMsg_GetU32(void *dst, u8 *src) {
    ((u8 *)dst)[3] = src[0];
    ((u8 *)dst)[2] = src[1];
    ((u8 *)dst)[1] = src[2];
    ((u8 *)dst)[0] = src[3];
    return src + 4;
}

/* Reads a string (a big-endian u16 length, then the characters) and ends it with a 0; returns the next field.
   Both games. */
// src: MH2 0x00718F70
// src: MH1 0x005ADBC0
u8 *GetRecvDataString(void *dst, u8 *src) {
    u16 n;

    n = (u16)(src[0] << 8) | src[1];
    memcpy(dst, src + 2, n);
    ((u8 *)dst)[n] = 0;
    return src + (n + 2);
}

/* Reads n bytes; returns the next field.
   Both games. */
// src: MH2 0x00718FE0
// src: MH1 0x005ADC30
u8 *GetRecvDataOption(void *dst, u8 *src, u16 n) {
    memcpy(dst, src, n);
    return src + n;
}

/* Reads a big-endian u16 length and that many bytes, of which at most max are kept; returns the next field.
   Both games. */
// src: MH2 0x00719020
// src: MH1 0x005ADC70
u8 *GetRecvDataOption3(void *dst, u16 max, u8 *src) {
    u16 n;
    s32 copy;

    n = (u16)(src[0] << 8) | src[1];
    copy = n;
    if (max < n) {
        copy = max;
    }
    if (copy != 0) {
        memcpy(dst, src + 2, (u16)copy);
    }
    return src + (n + 2);
}

/* Reads the first field of the message received, a u16.
   Both games. */
// src: MH2 0x007190E0
// src: MH1-SYM lobby 0x005ADD30
u8 *LobbyMsg_RecvU16(void *dst) {
    return LobbyMsg_GetU16(dst, gLobbyRecvData);
}

/* Reads the message received as two bytes and a string.
   Both games. */
// src: MH2 0x00719240
u8 *__cnet_Recv_ByteByteString(void *first, void *second, void *third) {
    return GetRecvDataString(third, LobbyMsg_GetU8(second, LobbyMsg_GetU8(first, gLobbyRecvData)));
}

/* LobbyPkt_Begin: lobby packet, begin.
   Starts a message with its code rather than a command index, with the sequence number of the message received.
   Both games. */
// src: MH2 0x007193A0
// src: MH1 0x005ADFE0
void LobbyPkt_Begin(LobbyPkt *pkt, u16 rawCode) {
    s32 code;

    memset(pkt->data, 0, sizeof(pkt->data));
    code = rawCode;
    pkt->cmd[0] = code >> 8;
    pkt->cmd[1] = code;
    pkt->len = 0;
    pkt->pos = 0;
    pkt->magic = LOBBY_MAGIC_RAW;
    pkt->ff[0] = 255;
    pkt->ff[1] = 255;
    pkt->ff[2] = 255;
    pkt->flag = 0;
    pkt->err = 0;
    memcpy(pkt->echo, gLobbyRecvHdr.echo, 2);
}

/* LobbyPkt_SetError: lobby packet, set error.
   Sets a reply's error byte: 255 refuses the server's request.
   File 1 only. */
// src: MH2 0x00719440
// src: MH1 0x005AE080
void LobbyPkt_SetError(LobbyPkt *pkt, u8 err) {
    pkt->err = err;
}

/* LobbyPkt_End: lobby packet, end.
   Ends the message: puts the payload's size in its header.
   Both games. */
// src: MH2 0x00719450
// src: MH1 0x005AE090
void LobbyPkt_End(LobbyPkt *pkt) {
    pkt->size[0] = pkt->pos >> 8;
    pkt->size[1] = pkt->pos;
}

/* Appends a byte to the payload.
   match: data[pos] is written as an offset from the packet's start, so that the two are added in the original's
   order
   Both games. */
// src: MH2 0x00719470
// src: MH1 0x005AE0B0
void LobbyPkt_PutU8(LobbyPkt *pkt, u8 value) {
    *((u8 *)pkt + pkt->pos + 16) = value;
    pkt->len++;
    pkt->pos++;
}

/* Appends a big-endian u16 to the payload.
   Both games. */
// src: MH2 0x007194A0
// src: MH1 0x005AE0E0
void LobbyPkt_PutU16(LobbyPkt *pkt, u16 value) {
    s32 wide = value;
    u8 *dst = &pkt->data[pkt->pos];

    dst[0] = wide >> 8;
    dst[1] = wide;
    pkt->len += 2;
    pkt->pos += 2;
}

/* Appends a big-endian u32 to the payload.
   Both games. */
// src: MH2 0x007194E0
// src: MH1 0x005AE120
void LobbyPkt_PutU32(LobbyPkt *pkt, u32 value) {
    u8 *dst = &pkt->data[pkt->pos];

    dst[0] = value >> 24;
    dst[1] = value >> 16;
    dst[2] = value >> 8;
    dst[3] = value;
    pkt->len += 4;
    pkt->pos += 4;
}

/* LobbyPkt_PutBytes: lobby packet, put bytes.
   Appends n bytes to the payload as they are.
   Both games. */
// src: MH2 0x00719520
// src: MH1 0x005AE160
void LobbyPkt_PutBytes(LobbyPkt *pkt, void *src, u16 n) {
    memcpy(&pkt->data[pkt->pos], src, n);
    pkt->len += n;
    pkt->pos += n;
}

#define gLobbyCmdFlag lbs_category_tbl
#define gLobbyCmdHandler gLobbyCmdHandler
#define gLobbyCmdHi lbs_command_tbl_h
#define gLobbyCmdKind gLobbyCmdKind
#define gLobbyCmdLo lbs_command_tbl_l
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"
#include "netwk_ver.h"

extern void (*gLobbyCmdHandler[])(void);
#ifdef VERSION_F2
u8 gLobbyCmdHi[256] = {
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x61, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x62, 0x62, 0x62,
    0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62,
    0x62, 0x62, 0x63, 0x63, 0x63, 0x63, 0x63, 0x64, 0x64, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63,
    0x63, 0x63, 0x63, 0x63, 0x63, 0x64, 0x64, 0x64, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
    0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
    0x66, 0x66, 0x64, 0x64, 0x65, 0x65, 0x65, 0x65, 0x65, 0x65, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64,
    0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64,
    0x64, 0x64, 0x64, 0x64, 0x64, 0x65, 0x65, 0x65, 0x65, 0x65, 0x65, 0x65, 0x64, 0x64, 0x64, 0x65,
    0x65, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69,
    0x69, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68,
    0x68, 0x68, 0x60, 0x64, 0x64, 0x64, 0x64, 0x64, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62,
    0x62, 0x62, 0x62, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67,
    0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x63, 0x63, 0x64, 0x64, 0x00, 0x00,
};
#else
u8 gLobbyCmdHi[256] = {
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x61, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62,
    0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x63, 0x63,
    0x63, 0x63, 0x63, 0x64, 0x64, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63,
    0x63, 0x64, 0x64, 0x64, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
    0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x64, 0x64,
    0x65, 0x65, 0x65, 0x65, 0x65, 0x65, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64,
    0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64,
    0x64, 0x65, 0x65, 0x65, 0x65, 0x65, 0x65, 0x65, 0x64, 0x64, 0x64, 0x65, 0x65, 0x69, 0x69, 0x69,
    0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61,
    0x61, 0x61, 0x61, 0x61, 0x61, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x64, 0x64,
    0x64, 0x64, 0x64, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x62, 0x67, 0x67,
    0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67, 0x67,
    0x67, 0x67, 0x67, 0x63, 0x63, 0x64, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#endif
#ifdef VERSION_F2
u8 gLobbyCmdLo[256] = {
    0x01, 0x01, 0x02, 0x02, 0x06, 0x06, 0x03, 0x04, 0x05, 0x07, 0x0E, 0x0E, 0x01, 0x01, 0x02, 0x02,
    0x03, 0x03, 0x04, 0x05, 0x05, 0x31, 0x32, 0x32, 0x38, 0x38, 0x41, 0x42, 0x42, 0x43, 0x43, 0x4C,
    0x4C, 0x90, 0x90, 0xA0, 0xA0, 0xA1, 0xA1, 0x44, 0x44, 0x45, 0x45, 0x46, 0x46, 0x02, 0x02, 0x08,
    0x08, 0x09, 0x09, 0x07, 0x07, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x0A,
    0x0A, 0x0A, 0x06, 0x06, 0x07, 0x05, 0x05, 0x08, 0x08, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x03,
    0x04, 0x04, 0x04, 0x08, 0x08, 0x0C, 0x07, 0x07, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04,
    0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x08, 0x08, 0x0E, 0x0E, 0x09, 0x09, 0x0A, 0x0A, 0x0B, 0x0B,
    0x0C, 0x0C, 0x06, 0x06, 0x01, 0x01, 0x01, 0x02, 0x03, 0x05, 0x01, 0x01, 0x02, 0x02, 0x02, 0x03,
    0x03, 0x03, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x09, 0x09, 0x0A, 0x0A, 0x0B, 0x0B, 0x0B, 0x0D,
    0x0D, 0x0D, 0x13, 0x13, 0x14, 0x09, 0x09, 0x0A, 0x0A, 0x0A, 0x04, 0x04, 0x12, 0x12, 0x12, 0x06,
    0x08, 0x10, 0x11, 0x11, 0x12, 0x12, 0x14, 0x14, 0x13, 0x13, 0x17, 0x17, 0x18, 0x15, 0x15, 0x16,
    0x16, 0x81, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x88, 0x89, 0x89, 0x21, 0x22, 0x23,
    0x24, 0x24, 0x25, 0x25, 0x10, 0x10, 0x11, 0x12, 0x12, 0x01, 0x01, 0x01, 0x02, 0x02, 0x81, 0x81,
    0x82, 0x82, 0x10, 0x0E, 0x0E, 0x0F, 0x0F, 0x0F, 0x10, 0x10, 0x11, 0x11, 0x12, 0x12, 0x12, 0x13,
    0x13, 0x14, 0x15, 0x01, 0x02, 0x03, 0x03, 0x07, 0x07, 0x09, 0x09, 0x0A, 0x0A, 0x04, 0x04, 0x05,
    0x06, 0x06, 0x08, 0x08, 0x0B, 0x0B, 0x0C, 0x0D, 0x0D, 0x0E, 0x0A, 0x0A, 0x10, 0x11, 0x00, 0x00,
};
#else
u8 gLobbyCmdLo[256] = {
    0x01, 0x01, 0x02, 0x02, 0x06, 0x06, 0x03, 0x04, 0x05, 0x07, 0x0E, 0x0E, 0x01, 0x01, 0x02, 0x02,
    0x03, 0x03, 0x04, 0x05, 0x05, 0x31, 0x32, 0x32, 0x38, 0x38, 0x41, 0x42, 0x42, 0x43, 0x43, 0x4C,
    0x4C, 0x90, 0x90, 0x44, 0x44, 0x45, 0x45, 0x46, 0x46, 0x02, 0x02, 0x08, 0x08, 0x09, 0x09, 0x07,
    0x07, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x0A, 0x0A, 0x0A, 0x06, 0x06,
    0x07, 0x05, 0x05, 0x08, 0x08, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x03, 0x04, 0x04, 0x04, 0x08,
    0x08, 0x0C, 0x07, 0x07, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06,
    0x07, 0x07, 0x08, 0x08, 0x0E, 0x0E, 0x09, 0x09, 0x0A, 0x0A, 0x0B, 0x0B, 0x0C, 0x0C, 0x06, 0x06,
    0x01, 0x01, 0x01, 0x02, 0x03, 0x05, 0x01, 0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x04, 0x04,
    0x04, 0x05, 0x05, 0x05, 0x09, 0x09, 0x0A, 0x0A, 0x0B, 0x0B, 0x0B, 0x0D, 0x0D, 0x0D, 0x13, 0x13,
    0x14, 0x09, 0x09, 0x0A, 0x0A, 0x0A, 0x04, 0x04, 0x12, 0x12, 0x12, 0x06, 0x08, 0x10, 0x11, 0x11,
    0x12, 0x12, 0x14, 0x14, 0x13, 0x13, 0x17, 0x17, 0x18, 0x15, 0x15, 0x16, 0x16, 0x81, 0x81, 0x82,
    0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x88, 0x89, 0x89, 0x21, 0x22, 0x23, 0x24, 0x24, 0x25, 0x25,
    0x10, 0x10, 0x11, 0x12, 0x12, 0x01, 0x01, 0x01, 0x02, 0x02, 0x81, 0x81, 0x82, 0x82, 0x0E, 0x0E,
    0x0F, 0x0F, 0x0F, 0x10, 0x10, 0x11, 0x11, 0x12, 0x12, 0x12, 0x13, 0x13, 0x14, 0x15, 0x01, 0x02,
    0x03, 0x03, 0x09, 0x09, 0x0A, 0x0A, 0x04, 0x04, 0x05, 0x06, 0x06, 0x08, 0x08, 0x0B, 0x0B, 0x0C,
    0x0D, 0x0D, 0x0E, 0x0A, 0x0A, 0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#endif
#ifdef VERSION_F2
u8 gLobbyCmdKind[256] = {
    0x01, 0x08, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x08, 0x08, 0x01, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08,
    0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01,
    0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x08, 0x08, 0x01,
    0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08,
    0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08,
    0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01,
    0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x01,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x08, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08,
    0x01, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01,
    0x01, 0x08, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x01, 0x00, 0x00,
};
#else
u8 gLobbyCmdKind[256] = {
    0x01, 0x08, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x08, 0x08, 0x01, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08,
    0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x08, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x01, 0x01, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01,
    0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x01, 0x01, 0x08, 0x01, 0x08,
    0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x01, 0x08, 0x01,
    0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x08, 0x01, 0x01, 0x01, 0x08, 0x08, 0x01, 0x08, 0x01, 0x01,
    0x08, 0x01, 0x01, 0x08, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#endif
#ifdef VERSION_F2
u8 gLobbyCmdFlag[256] = {
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01,
    0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x02, 0x01,
    0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01,
    0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01,
    0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01,
    0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10,
    0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01,
    0x02, 0x01, 0x02, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10, 0x10,
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01,
    0x02, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10,
    0x01, 0x02, 0x10, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x10, 0x00, 0x00,
};
#else
u8 gLobbyCmdFlag[256] = {
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01,
    0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01,
    0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02,
    0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01,
    0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02,
    0x10, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x01, 0x02,
    0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02,
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02, 0x10, 0x10, 0x10, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x10, 0x10, 0x10,
    0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x10, 0x01, 0x02, 0x10,
    0x01, 0x02, 0x10, 0x01, 0x02, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#endif

/* Runs the handler of a message: the first entry of the command tables that is one to receive, with this code and
   category. Returns 1 when there was one.
   Both games. */
// src: MH2 0x007188F0 (same shape as __cnet_RecvFromLbs)
s32 __cnet_RecvFromLbs(u16 cmd, s32 kind, u8 flag) {
    s32 i;
    u16 code;

    for (i = 0; i < BY_GAME(0xF7, 0xFE); i++) {
        code = gLobbyCmdHi[i] << 8;
        code |= gLobbyCmdLo[i];
        if (gLobbyCmdKind[i] != LOBBY_KIND_SEND && cmd == code && gLobbyCmdFlag[i] == flag &&
            gLobbyCmdHandler[i] != NULL) {
            gLobbyCmdHandler[i]();
            return 1;
        }
    }
    return 0;
}

/* LobbyReq_LobbyLeave: lobby request, lobby leave.
   Shuts the connection down (0x6006); onReply gets the answer. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH2 0x00718B90
s32 LobbyReq_LobbyLeave(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendSet_ShutDown();
        return i;
    }
    return -1;
}

/* Annex_RequestExit: lobby server request, read current place.
   Leaves the annex (message 0x6211); onReply gets the server's answer. Returns the request's slot, -1 if none is
   free. The name is MH1's for a function of the same shape that asks something else; the right name waits for the
   callers' owner.
   Both games. */
// src: MH2 0x00705130
s32 Annex_RequestExit(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_AnnexExit();
        return i;
    }
    return -1;
}
