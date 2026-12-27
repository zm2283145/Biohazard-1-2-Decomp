/* FILE 1 ONLY | online > lobby > menus > lobby_small_tables_f1.c */
/* NETWK.BIN: small tables, menu labels and format strings of the online lobby. */
#include "common.h"

void BsPoster00_PostData0();
void BsPosterInit();
void BsPosterMain();
void BsPosterQuit();
void BsRetValOnly();
void LobbyNotify_LoginDone();
void NetFile_RunScreen();
void NetMenu_ChooseConnection();
void NetMenu_EraseLogin();
void NetMenu_Run();
void NetSettings_RunSession();
void NetSetup_Dnas();
void Netcnf_CloseScreens();
void RoomData_CopyThreeTables();
void TitleNotice_Run();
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
void connect_to_network();
void convert_command_text_to_external_two_byte_romanization();
void disconnect_from_network();
void func_005619D0();
void func_005619F0();
void func_00561A20();
void func_00561A70();
void func_00561B10();
void func_00561B50();
void func_00561BB0();
void func_00561BF0();
void func_00596D80();
void func_00598800();
void func_005A4990();
void go_to_lobby();
void leave_net_menus();
void open_portal_page();
void read_file_sizes_answer();
void run_join_yes_no();
void run_network_start_steps();
void set_network_start_flags();
void skip_post_step_four();
void skip_post_step_one();
void skip_post_step_three();
void skip_post_step_two();
void wait_for_last_post_answer();
void wait_for_post_answer();

extern char D_005F2AF8[];
extern char D_005F2B00[];
extern char D_005F2B40[];
extern char D_005F2B48[];
extern char D_005F2B50[];
extern char D_0023B5C8[];
extern char D_0023B5CC[];
extern char D_0023B5D0[];
extern char D_0023B5D8[];
extern char D_0023B5E0[];
extern char D_0023B850[];
extern char D_0023B858[];
extern char D_0023B860[];
extern char D_0023B868[];
extern char D_0023B870[];
extern char D_0023B878[];
extern char D_0023B880[];
extern char D_0023B888[];
extern char D_005E2590[];
extern char D_005E2720[];
extern char D_005E27E0[];
extern char D_005E2910[];
extern char D_005E2990[];
extern char D_005E2A10[];
extern char D_005E2B00[];
extern char D_005E2B50[];
extern char D_005E2BA0[];
extern char D_005E2E60[];
extern char D_005E2E80[];
extern char D_005E2EA0[];
extern char D_005E2ED0[];
extern char D_005EC090[];
extern char D_005EC0B0[];
extern char D_005EC0E0[];
extern char D_005EC110[];
extern char D_005EC130[];
extern char D_005EC150[];
extern char D_005EC160[];
extern char D_005EC170[];
extern char D_005EC1A0[];
extern char D_005EC1B0[];
extern char D_005EC1E0[];
extern char D_005EC200[];
extern char D_005EC210[];
extern char D_005EC220[];
extern char D_005EC240[];
extern char D_005EC250[];
extern char D_005EC270[];
extern char D_005EC290[];
extern char D_005EC2B0[];
extern char D_005EC2D0[];
extern char D_005EC2F0[];
extern char D_005EC320[];
extern char D_005EC330[];
extern char D_005EC350[];
extern char D_005EC370[];
extern char D_005EC3A0[];
extern char D_005EC3C0[];
extern char D_005EC3E0[];
extern char D_005EC400[];
extern char D_005EC420[];
extern char D_005EC440[];
extern char D_005EC480[];
extern char D_005EC4B0[];
extern char D_005EC4E0[];
extern char D_005EC510[];
extern char D_005EC540[];
extern char D_005EC560[];
extern char D_005EC580[];
extern char D_005EC590[];
extern char D_005EC5B0[];
extern char D_005EC5E0[];
extern char D_005EC600[];
extern char D_005EC630[];
extern char D_005EC660[];
extern char D_005EC670[];
extern char D_005EC690[];
extern char D_005EC6C0[];
extern char D_005EC6E0[];
extern char D_005EC710[];
extern char D_005F8150[];
extern char D_005F8170[];
extern char D_005F9F60[];
extern char D_005F9FA0[];
extern char D_005F9FE0[];
extern char D_005FA020[];
extern char D_005FA070[];
extern char D_005FA0B0[];

/* Used by select_popup_menu_items. */
u8 D_005D62E8[11] = {
    7, 3, 5, 10, 12, 11, 6, 7, 7, 7, 7,
};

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

/* Used by func_005616A0. */
void (*jtbl_005E1940[4])() = {
    BsPosterInit, BsPosterMain, BsPosterQuit, BsRetValOnly,
};

/* Used by BsPosterMain. */
void (*jtbl_005E1950[7])() = {
    BsPoster00_PostData0, skip_post_step_one, skip_post_step_two, skip_post_step_three, skip_post_step_four,
    wait_for_post_answer, wait_for_last_post_answer,
};

/* Used by func_005619A0. */
void (*jtbl_005E1970[4])() = {
    func_005619D0, func_005619F0, func_00561BF0, BsRetValOnly,
};

/* Used by func_005619F0. */
void (*jtbl_005E1980[5])() = {
    func_00561A20, func_00561A70, func_00561B10, func_00561B50, func_00561BB0,
};

char D_005E2538[] = " \215\304\223\307\202\335\215\236\202\335";

char D_005E2548[] = " \203l\203b\203g\217I\227\271";

char D_005E2558[] = "  \202d\202w\202h\202s";

char D_005E2568[] = "\203A\203h\203\214\203X";

/* Used by BsStrtblGet. */
void *gBrowserMenuLabels[3] = {
    D_005E2538, D_005E2548, D_005E2558,
};

/* Used by BsStrtblGet. */
void *gLoginDialogTexts[11] = {
    D_005E2590, D_0023B5C8, D_0023B5CC, D_005E2720, D_005E27E0, D_005E2910, D_005E2990, D_005E2A10, D_005E2B00,
    D_005E2B50, D_005E2BA0,
};

/* Used by BsStrtblGet. */
void *gRegisterDialogTexts[7] = {
    D_005E2E60, D_0023B5D0, D_0023B5D8, D_005E2E80, D_0023B5E0, D_005E2EA0, D_005E2ED0,
};

char D_005E2F60[] = "\201@ \222\312\220M\203G\203\211\201[\202\252\224\255\220\266\202\265\202\334\202\265\202\275\n\202"
    "\340\202\244\210\352\223x\220\332\221\261\202\265\202\310\202\250\202\265\202\304\202\255\202\276"
    "\202\263\202\242\n";

/* Used by ms_network_sub. */
void (*D_005E6AC0[44])() = {
    Netcnf_CloseScreens, TitleNotice_Run, NetFile_RunScreen, NetMenu_ChooseConnection, NetMenu_Run,
    run_join_yes_no, NetSettings_RunSession, connect_to_network, NetMenu_EraseLogin, func_00596D80,
    func_00596D80, func_00596D80, func_00596D80, func_00596D80, func_00596D80, func_00596D80, func_00596D80,
    func_00596D80, func_00596D80, func_00596D80, func_00596D80, func_00596D80, func_00596D80, func_00596D80,
    func_00596D80, func_00596D80, set_network_start_flags, func_00596D80, func_00596D80, func_00596D80,
    func_00596D80, run_network_start_steps, func_00596D80, NetSetup_Dnas, func_00596D80, open_portal_page,
    func_00596D80, go_to_lobby, func_00596D80, func_00598800, disconnect_from_network, disconnect_from_network,
    disconnect_from_network, leave_net_menus,
};

/* Used by set_num. */
void *D_005E7A28[2] = {
    D_005F8150, D_005F8170,
};

/* Used by read_head. */
char title[] = "ASK Copyright (C) ACCESS CO.,LTD.";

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

/* Used by hk_kbd_input_sub. */
void *kbd_han_moji[6] = {
    D_005F9F60, D_005F9FA0, D_005F9FE0, D_005FA020, D_005FA070, D_005FA0B0,
};

u32 D_005E95E0[76] = {
    0, 0, 0, 0, 0x79, 0, 0, 0x25, 0, 0, 0x10068, 0, 0, 0x20068, 0, 0, 0x30068, 0, 0, 0x40068, 0, 0, 0x50068, 0,
    0, 0x60068, 0, 0, 0x70068, 0, 0, 0x80068, 0, 0, 0x69, 0, 0x5aab20, 0x69, 0x100, 0x5aab20, 0x9007a, 0,
    0x5aac10, 0xa007a, 0x100, 0x5aac10, 0xb007a, 0x200, 0x5aac10, 0xc007a, 0x300, 0x5aac10, 0xd007a, 0x400,
    0x5aac10, 0xe007a, 0x500, 0x5aac10, 0xf007a, 0x600, 0x5aac10, 0x10007a, 0x700, 0x5aac10, 0xffff, 0, 0, 0,
    0x7c, 0, 0x5aac00, 0xffff, 0, 0, 0, 0,
};

/* Used by print_message_lines, yn_dialog_font_memcard, yn_dialog_font_once and others. */
void *gNetSettingsMsgLines[57] = {
    D_0023B850, D_005EC090, D_005EC0B0, D_005EC0E0, D_005EC110, D_005EC130, D_005EC150, D_005EC160, D_005EC170,
    D_005EC1A0, D_005EC1B0, D_005EC1E0, D_005EC200, D_005EC210, D_005EC220, D_005EC240, D_005EC250, D_005EC270,
    D_005EC290, D_0023B858, D_0023B860, D_0023B868, D_0023B870, D_005EC2B0, D_005EC2D0, D_0023B878, D_005EC2F0,
    D_005EC320, D_005EC330, D_005EC350, D_0023B880, D_005EC370, D_005EC3A0, D_005EC3C0, D_005EC3E0, D_005EC400,
    D_005EC420, D_005EC440, D_005EC480, D_005EC4B0, D_005EC4E0, D_005EC510, D_005EC540, D_005EC560, D_005EC580,
    D_005EC590, D_005EC5B0, D_005EC5E0, D_005EC600, D_005EC630, D_0023B888, D_005EC660, D_005EC670, D_005EC690,
    D_005EC6C0, D_005EC6E0, D_005EC710,
};

char D_005F0F48[] = "\202g\202m";

char D_005F1158[] = "\223\374  \216\272";

char D_005F12C8[] = "ID";

char D_005F13B8[] = "HEADS";

char D_005F13F8[] = "ID:";

char D_005F1448[] = "\223o\230^\220\330\202\350\221\326\202\246";

char D_005F1458[] = "\223o\230^\215\317\202\335";

char D_005F1468[] = " HN\225\317\215X";

char D_005F14A8[] = "\202\240\202\350";

char D_005F14D8[] = "\224\255\214\276\216\322\210\352\227\227";

char D_005F14E8[] = "\223\301\222\350\202\314\220l\202\360\221{\202\267";

char D_005F1518[] = "\203l\203b\203g\217I\227\271";

char D_005F1528[] = "\202d\202w\202h\202s";

char D_005F1538[] = "\203\213\201[\203\213";

/* Used by save_personal_data_and_load_dictionary. */
char D_005F29D8[] = "afs://02/3";

/* Used by draw_id_and_handle_windows. */
char D_005F2A18[] = "%s %s";

char D_005F2B98[] = "\202\240\202\350\202\252\202\306\202\244";

char D_005F2BA8[] = "\225\224\211\256\215\354\202\350\202\334\202\267";

char D_005F2BB8[] = "\203p\203X\203\217\201[\203h\202\315";

char D_005F2BE8[] = "\212J\216n\202\265\202\334\202\267\202\346";

char D_005F2BF8[] = "\202\250\224\346\202\352\227l\202\305\202\265\202\275";

/* Used by Link_Follow. */
char gLinkExit[] = "mmbb://EXIT;";

/* Used by Link_Follow. */
char gLinkArgSeparator[] = ";";

/* Used by Link_Follow. */
char gAnchorMark[] = "#";

char D_005F35E8[] = "file://";

char D_005F3BB0[] = "<AREA";

char D_005F3D20[] = "USEMAP";

/* Used by Html_Comment, Html_ParseSome. */
char gStrCommentEnd[] = "-->";

char D_005F42C0[] = "BOTTOM";

/* Used by read_meta_http_equiv_attribute. */
char gHtmlRefreshWord[] = "REFRESH";

/* Used by get_numeric_parameter5. */
char gStrHash[] = "#";

/* Used by RoomSummary_DrawTexts, draw_room_entry_page. */
char D_005FA508[] = "%s%s";

/* Used by PlayRecord_FillPage. */
char D_005FA658[] = "%10d\203|\203C\203\223\203g";

/* Used by PlayRecord_FillPage. */
char D_005FA668[] = "%s=%3d\201\223  ";

/* Used by PlayRecord_FillPage. */
char D_005FA678[] = "%7d.%03dkm";

/* Used by PlayRecord_FillPage. */
char D_005FA688[] = "%3d\201\223";

/* Used by FriendList_DrawSaved. */
char D_005FA7D8[] = "%s%2d%s";

/* Used by draw_friend_list_heading. */
char D_005FA808[] = "%s%4d%s%s%2d%s";

/* Used by draw_friend_list_heading. */
char D_005FA818[] = "%s%4d%s    %s";

/* Used by draw_friend_list_heading. */
char D_005FA828[] = "%s%2d%s";

u8 D_005FA970[4] = {
    221, 0, 0, 0,
};

/* Used by yn_netcnf_work_to_ifc. */
char D_005FB358[] = "*";

char D_005FB3F8[] = "\214\210\222\350";

/* Used by yn_setup_allwork. */
char D_005FE0F8[] = "http://%s:%d";

char D_005FE108[] = "https://%s:%d";

char D_005FE120[] = "cdrom0:\\SLPM_654.28;1";

char D_005FE138[] = "1";

/* Used by PlayerSlot_DrawDetails. */
char D_005FE678[] = "%s%s";

char D_005FE780[] = "TYPE-C";

/* Used by func_005511B0, from the second entry. */
char *D_005DF188[3] = {
    D_005F2AF8, D_005F2AF8, D_005F2B00,
};

/* Used by draw_message_box_text, from the second entry. */
char *D_005DF1F8[3] = {
    D_005F2B40, D_005F2B48, D_005F2B50,
};
