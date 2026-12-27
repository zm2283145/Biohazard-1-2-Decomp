/* FILE 1 ONLY | online > lobby > menus > lobby_small_tables_f1.c */
/* NETWK.BIN: small tables, menu labels and format strings of the online lobby. */
#include "common.h"

void LobbyNotify_LoginDone();
void RoomData_CopyThreeTables();
void _cnet_RecvFromLbs_AnswerAnnexEntry();
void _cnet_RecvFromLbs_AnswerAnnexExit();
void _cnet_RecvFromLbs_AnswerAnnexMember();
void _cnet_RecvFromLbs_AnswerAppointJump();
void _cnet_RecvFromLbs_AnswerBillEstimate();
void _cnet_RecvFromLbs_AnswerChatBinaryTU();
void _cnet_RecvFromLbs_AnswerChatMessageTU();
void _cnet_RecvFromLbs_AnswerDlData();
void _cnet_RecvFromLbs_AnswerEchoPacket();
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
void _cnet_RecvFromLbs_AnswerPersonalRecordData();
void _cnet_RecvFromLbs_AnswerPersonalRecordHeader();
void _cnet_RecvFromLbs_AnswerPersonalRecordVide();
void _cnet_RecvFromLbs_AnswerPlazaEntry();
void _cnet_RecvFromLbs_AnswerPlazaExit();
void _cnet_RecvFromLbs_AnswerPlazaName();
void _cnet_RecvFromLbs_AnswerPlazaNumOfPlaza();
void _cnet_RecvFromLbs_AnswerRegurationAgree();
void _cnet_RecvFromLbs_AnswerRegurationData();
void _cnet_RecvFromLbs_AnswerRoomCreate();
void _cnet_RecvFromLbs_AnswerRoomEntry();
void _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList();
void _cnet_RecvFromLbs_AnswerRoomMember();
void _cnet_RecvFromLbs_AnswerRoomNamePermission();
void _cnet_RecvFromLbs_AnswerRoomNumOfRoom();
void _cnet_RecvFromLbs_AnswerRoomNumOfRule();
void _cnet_RecvFromLbs_AnswerRoomPasswordPermission();
void _cnet_RecvFromLbs_AnswerRoomRestTime();
void _cnet_RecvFromLbs_AnswerRoomSetFinish();
void _cnet_RecvFromLbs_AnswerRoomSetName();
void _cnet_RecvFromLbs_AnswerRoomSetRule();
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
void _cnet_RecvFromLbs_NoticeAnnexLeaver();
void _cnet_RecvFromLbs_NoticeChatBinary();
void _cnet_RecvFromLbs_NoticeChatBinaryTU();
void _cnet_RecvFromLbs_NoticeChatMessage();
void _cnet_RecvFromLbs_NoticeChatMessageTU();
void _cnet_RecvFromLbs_NoticeLobbyCommer();
void _cnet_RecvFromLbs_NoticeLobbyFull();
void _cnet_RecvFromLbs_NoticeLobbyLeaver();
void _cnet_RecvFromLbs_NoticeLobbyRemove();
void _cnet_RecvFromLbs_NoticeMailMessage();
void _cnet_RecvFromLbs_NoticeMatchCancel();
void _cnet_RecvFromLbs_NoticeMatchEntryUser();
void _cnet_RecvFromLbs_NoticePatchData();
void _cnet_RecvFromLbs_NoticePatchFooter();
void _cnet_RecvFromLbs_NoticePatchStart();
void _cnet_RecvFromLbs_NoticePlazaRemove();
void _cnet_RecvFromLbs_NoticeRegurationAddress();
void _cnet_RecvFromLbs_NoticeRoomCommer();
void _cnet_RecvFromLbs_NoticeRoomLeaver();
void _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList();
void _cnet_RecvFromLbs_NoticeRoomRemove();
void _cnet_RecvFromLbs_NoticeShutDown();
void _cnet_RecvFromLbs_NoticeShutDownOpponent();
void _cnet_RecvFromLbs_NoticeUserId();
void _cnet_RecvFromLbs_ReqestPatchLineCheck();
void _cnet_RecvFromLbs_RequestAdminMessage();
void _cnet_RecvFromLbs_RequestBattleResult();
void _cnet_RecvFromLbs_RequestConnectionPair();
void _cnet_RecvFromLbs_RequestFirstData();
void _cnet_RecvFromLbs_RequestLineCheck();
void _cnet_RecvFromLbs_RequestPatchFinish();
void _cnet_RecvFromLbs_RequestPersonalDataRegist();
void _cnet_RecvFromLbs_RequestRegurationVersion();
void _cnet_RecvFromLbs_RequestTelephoneNumber();
void _cnet_RecvFromLbs_RequestWarningMessage();
void api_allfix();
void api_backbunsetu();
void api_dicclose();
void api_dicopen();
void api_henkan();
void api_khhenkan();
void api_khlong();
void api_khshort();
void api_moveblk();
void api_movekh();
void api_nextbunsetu();
void api_none();
void api_select();
void apis_dicname();
void convert_command_text_to_external_two_byte_romanization();
void func_005A4990();
void read_file_sizes_answer();

extern char D_005F2AF8[];
extern char D_005F2B00[];
extern char D_005F2B40[];
extern char D_005F2B48[];
extern char D_005F2B50[];
extern char D_005F8150[];
extern char D_005F8170[];

/* Used by __cnet_RecvFromLbs. */
void (*gLobbyCmdHandler[247])() = {
    _cnet_RecvFromLbs_RequestLineCheck, 0, 0, _cnet_RecvFromLbs_AnswerLogOut, 0,
    _cnet_RecvFromLbs_AnswerShutDown, _cnet_RecvFromLbs_NoticeShutDown,
    _cnet_RecvFromLbs_NoticeShutDownOpponent, _cnet_RecvFromLbs_NoticeMatchCancel,
    _cnet_RecvFromLbs_NoticeLobbyFull, 0, _cnet_RecvFromLbs_AnswerEchoPacket,
    _cnet_RecvFromLbs_RequestConnectionPair, 0, _cnet_RecvFromLbs_RequestTelephoneNumber, 0,
    _cnet_RecvFromLbs_RequestFirstData, 0, LobbyNotify_LoginDone, _cnet_RecvFromLbs_RequestWarningMessage, 0,
    _cnet_RecvFromLbs_NoticeUserId, 0, _cnet_RecvFromLbs_AnswerUserId, _cnet_RecvFromLbs_RequestBattleResult, 0,
    0, 0, _cnet_RecvFromLbs_AnswerBillEstimate, 0, _cnet_RecvFromLbs_AnswerUserBinary, 0,
    _cnet_RecvFromLbs_AnswerTopInformation, 0, _cnet_RecvFromLbs_AnswerMiniDataRegist, 0,
    _cnet_RecvFromLbs_AnswerPersonalRecordHeader, 0, _cnet_RecvFromLbs_AnswerPersonalRecordData, 0,
    _cnet_RecvFromLbs_AnswerPersonalRecordVide, _cnet_RecvFromLbs_BothGameJoin, _cnet_RecvFromLbs_BothGameJoin,
    0, _cnet_RecvFromLbs_AnswerTopPageJump, 0, _cnet_RecvFromLbs_AnswerAppointJump, 0,
    _cnet_RecvFromLbs_AnswerPlazaEntry, 0, _cnet_RecvFromLbs_AnswerPlazaNumOfPlaza, 0,
    _cnet_RecvFromLbs_AnswerPlazaName, 0, _cnet_RecvFromLbs_BothPlazaJoinUser,
    _cnet_RecvFromLbs_BothPlazaJoinUser, 0, _cnet_RecvFromLbs_BothPlazaStatus,
    _cnet_RecvFromLbs_BothPlazaStatus, 0, _cnet_RecvFromLbs_BothPlazaExplain,
    _cnet_RecvFromLbs_BothPlazaExplain, 0, _cnet_RecvFromLbs_AnswerPlazaExit,
    _cnet_RecvFromLbs_NoticePlazaRemove, 0, _cnet_RecvFromLbs_AnswerLobbyEntry, 0,
    _cnet_RecvFromLbs_AnswerLobbyExit, 0, _cnet_RecvFromLbs_AnswerLobbyNumOfLobby, 0,
    _cnet_RecvFromLbs_AnswerLobbyName, 0, _cnet_RecvFromLbs_BothLobbyJoinUser,
    _cnet_RecvFromLbs_BothLobbyJoinUser, 0, _cnet_RecvFromLbs_BothLobbyStatus,
    _cnet_RecvFromLbs_BothLobbyStatus, 0, _cnet_RecvFromLbs_AnswerLobbyExplain,
    _cnet_RecvFromLbs_NoticeLobbyRemove, 0, _cnet_RecvFromLbs_AnswerRoomCreate, 0,
    _cnet_RecvFromLbs_AnswerRoomNamePermission, 0, _cnet_RecvFromLbs_AnswerRoomPasswordPermission, 0,
    _cnet_RecvFromLbs_AnswerRoomNumOfRule, 0, _cnet_RecvFromLbs_AnswerRuleListHeadWord, 0,
    _cnet_RecvFromLbs_AnswerRuleListPermission, 0, _cnet_RecvFromLbs_AnswerRuleListNow, 0,
    _cnet_RecvFromLbs_AnswerRuleListNumOf, 0, _cnet_RecvFromLbs_AnswerRuleListName, 0,
    _cnet_RecvFromLbs_AnswerRuleControl, 0, _cnet_RecvFromLbs_AnswerRoomSetName, 0, 0, 0,
    _cnet_RecvFromLbs_AnswerRoomSetRule, 0, _cnet_RecvFromLbs_AnswerRoomSetFinish, 0,
    _cnet_RecvFromLbs_AnswerRoomEntry, 0, _cnet_RecvFromLbs_BothRoomExit, 0, _cnet_RecvFromLbs_NoticeRoomLeaver,
    _cnet_RecvFromLbs_NoticeRoomCommer, _cnet_RecvFromLbs_NoticeRoomRemove, 0,
    _cnet_RecvFromLbs_AnswerRoomNumOfRoom, 0, _cnet_RecvFromLbs_BothRoomName, _cnet_RecvFromLbs_BothRoomName, 0,
    _cnet_RecvFromLbs_BothRoomJoinUser, _cnet_RecvFromLbs_BothRoomJoinUser, 0, _cnet_RecvFromLbs_BothRoomStatus,
    _cnet_RecvFromLbs_BothRoomStatus, 0, _cnet_RecvFromLbs_BothRoomPasswordInfo,
    _cnet_RecvFromLbs_BothRoomPasswordInfo, 0, _cnet_RecvFromLbs_AnswerRoomRestTime, 0,
    _cnet_RecvFromLbs_AnswerRoomMember, 0, _cnet_RecvFromLbs_BothRoomJoinInfo,
    _cnet_RecvFromLbs_BothRoomJoinInfo, 0, _cnet_RecvFromLbs_BothRoomExplain, _cnet_RecvFromLbs_BothRoomExplain,
    0, _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList, _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList, 0,
    _cnet_RecvFromLbs_AnswerSetRoomProperty, 0, _cnet_RecvFromLbs_BothRoomProperty,
    _cnet_RecvFromLbs_BothRoomProperty, 0, RoomData_CopyThreeTables, 0, _cnet_RecvFromLbs_AnswerMatchEntryUser,
    _cnet_RecvFromLbs_AnswerMatchEntryUser, _cnet_RecvFromLbs_NoticeMatchEntryUser, 0,
    _cnet_RecvFromLbs_MatchStart, 0, _cnet_RecvFromLbs_MatchJoin, 0, _cnet_RecvFromLbs_MatchPlSide, 0,
    _cnet_RecvFromLbs_MatchGameRule, 0, _cnet_RecvFromLbs_MatchOpponentInfo, 0,
    _cnet_RecvFromLbs_MatchOpponentStatus, 0, 0, _cnet_RecvFromLbs_MatchBattleCode, 0,
    _cnet_RecvFromLbs_MatchGameServerAddr, 0, _cnet_RecvFromLbs_AnswerPersonalDataChange, 0, 0, 0, 0, 0, 0, 0,
    _cnet_RecvFromLbs_AnswerPersonalDataRegisted, _cnet_RecvFromLbs_RequestPersonalDataRegist, 0,
    _cnet_RecvFromLbs_NoticePatchStart, _cnet_RecvFromLbs_NoticePatchData, _cnet_RecvFromLbs_NoticePatchFooter,
    _cnet_RecvFromLbs_ReqestPatchLineCheck, 0, _cnet_RecvFromLbs_RequestPatchFinish, 0,
    _cnet_RecvFromLbs_RequestRegurationVersion, 0, _cnet_RecvFromLbs_NoticeRegurationAddress, 0,
    _cnet_RecvFromLbs_AnswerRegurationAgree, 0, _cnet_RecvFromLbs_AnswerRegurationData, 0, 0, 0, 0,
    read_file_sizes_answer, 0, _cnet_RecvFromLbs_AnswerDlData, 0, _cnet_RecvFromLbs_AnswerLobbyMatchEntry, 0,
    _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser, _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser, 0,
    _cnet_RecvFromLbs_AnswerAnnexEntry, 0, _cnet_RecvFromLbs_AnswerAnnexExit, 0,
    _cnet_RecvFromLbs_BothAnnexJoinUser, _cnet_RecvFromLbs_BothAnnexJoinUser, 0,
    _cnet_RecvFromLbs_AnswerAnnexMember, _cnet_RecvFromLbs_NoticeAnnexLeaver,
    _cnet_RecvFromLbs_NoticeAnnexCommer, 0, _cnet_RecvFromLbs_NoticeChatMessage, 0,
    _cnet_RecvFromLbs_AnswerSearchUser, 0, _cnet_RecvFromLbs_AnswerUserSearch, 0,
    _cnet_RecvFromLbs_AnswerUserSearch, 0, _cnet_RecvFromLbs_AnswerSendMail,
    _cnet_RecvFromLbs_NoticeMailMessage, _cnet_RecvFromLbs_RequestAdminMessage, 0, 0,
    _cnet_RecvFromLbs_NoticeChatBinary, 0, _cnet_RecvFromLbs_AnswerChatMessageTU,
    _cnet_RecvFromLbs_NoticeChatMessageTU, 0, _cnet_RecvFromLbs_AnswerChatBinaryTU,
    _cnet_RecvFromLbs_NoticeChatBinaryTU, 0, _cnet_RecvFromLbs_AnswerLobbyMember,
    _cnet_RecvFromLbs_NoticeLobbyLeaver, _cnet_RecvFromLbs_NoticeLobbyCommer,
};

/* Used by set_num. */
void *D_005E7A28[2] = {
    D_005F8150, D_005F8170,
};

void (*D_005E8360[63])() = {
    api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none, convert_command_text_to_external_two_byte_romanization,
    convert_command_text_to_external_two_byte_romanization, api_none, api_none, api_henkan, api_movekh,
    api_movekh, api_moveblk, api_moveblk, api_allfix, api_select, api_none, api_none, api_dicopen, api_dicclose,
    func_005A4990, func_005A4990, apis_dicname, api_khlong, api_khshort, api_backbunsetu, api_nextbunsetu,
    api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan,
    api_khhenkan, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none,
};

u32 D_005E95E0[76] = {
    0, 0, 0, 0, 0x79, 0, 0, 0x25, 0, 0, 0x10068, 0, 0, 0x20068, 0, 0, 0x30068, 0, 0, 0x40068, 0, 0, 0x50068, 0,
    0, 0x60068, 0, 0, 0x70068, 0, 0, 0x80068, 0, 0, 0x69, 0, 0x5aab20, 0x69, 0x100, 0x5aab20, 0x9007a, 0,
    0x5aac10, 0xa007a, 0x100, 0x5aac10, 0xb007a, 0x200, 0x5aac10, 0xc007a, 0x300, 0x5aac10, 0xd007a, 0x400,
    0x5aac10, 0xe007a, 0x500, 0x5aac10, 0xf007a, 0x600, 0x5aac10, 0x10007a, 0x700, 0x5aac10, 0xffff, 0, 0, 0,
    0x7c, 0, 0x5aac00, 0xffff, 0, 0, 0, 0,
};

char D_005FE120[] = "cdrom0:\\SLPM_654.28;1";

char D_005FE138[] = "1";

/* Used by func_005511B0, from the second entry. */
char *D_005DF188[3] = {
    D_005F2AF8, D_005F2AF8, D_005F2B00,
};

/* Used by draw_message_box_text, from the second entry. */
char *D_005DF1F8[3] = {
    D_005F2B40, D_005F2B48, D_005F2B50,
};
