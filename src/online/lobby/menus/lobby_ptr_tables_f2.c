/* FILE 2 ONLY | online > lobby > menus > lobby_ptr_tables_f2.c */
/* NETWK.BIN: initialized lobby command handler, HTML tag, keyboard, and UI pointer tables. */
#include "common.h"
#include "src/online/lobby/menus/lobby_ptr_tables_f2.h"

u32 D_005DC2B0[16] = {
    0x00001000U, 0x00440030U, (u32)D_005F12C8, 0x00001000U, 0x004400F8U, (u32)D_005F12D0, 0x00001001U,
    0x006C0030U, (u32)D_005EF8C8, 0x00001402U, 0x00460064U, (u32)D_005EF8D0, 0x00001402U, 0x00880046U,
    (u32)D_005EF8D0, 0x00000000U,
};

u32 D_005DC2F0[24] = {
    0x00151000U, (u32)f2_D_00640035, (u32)D_005F12E8, 0x00151000U, (u32)f2_D_00640070, (u32)D_005F12C8,
    0x00151000U, (u32)f2_D_006400D8, (u32)D_005F12D0, 0x00151000U, (u32)D_00640194, (u32)f2_D_005EF8E0,
    0x00151001U, (u32)D_00640220, (u32)D_005EF8F0, 0x00001002U, 0x004001C8U, (u32)D_005F1310, 0x00001002U,
    0x004001C8U, (u32)D_005F1418, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005DC350[28] = {
    0x00001000U, 0x00440035U, (u32)D_005EF910, 0x00001000U, 0x00440098U, (u32)D_005EF918, 0x00001001U,
    0x00440100U, (u32)D_005F12D0, 0x00000000U, 0x00001001U, 0x00AC003CU, (u32)D_005EF8C8, 0x00000000U,
    0x00001001U, 0x00AC0038U, (u32)f2_D_005EF920, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_005DC2B0,
    (u32)D_005DC2F0, (u32)D_005DC350, (u32)f2_D_005DC378, (u32)D_005DC388, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_005DE358[8] = {
    (u32)f2_D_005EF690, (u32)f2_D_005F1020, (u32)D_005F1028, (u32)D_005F1030, (u32)D_005F1038, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 board_tbl[100] = {
    (u32)moji_tbl_hira, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484880U, (u32)moji_tbl_kata,
    (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484800U, (u32)moji_tbl_abn, (u32)D_005DE3A0,
    (u32)D_005DE6A0, 0x00000000U, 0x00484800U, (u32)moji_tbl_mark, (u32)D_005DE3A0, (u32)D_005DE6A0,
    0x00000000U, 0x00484880U, (u32)moji_tbl_free, 0x00000000U, 0x00000000U, 0x00000000U, 0x000C1880U,
    (u32)moji_tbl_illust, 0x00000000U, 0x00000000U, 0x00000000U, 0x000C1880U, (u32)moji_tbl_kata_h,
    (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)moji_tbl_abn_h, (u32)D_005DE3A0,
    (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)moji_tbl_hira_s, (u32)D_005DE3A0, (u32)D_005DE6A0,
    0x00000000U, 0x00484880U, (u32)moji_tbl_kata_s, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U,
    0x00484800U, (u32)moji_tbl_abn_s, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484800U,
    (u32)moji_tbl_mark, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484880U, (u32)moji_tbl_free,
    0x00000000U, 0x00000000U, 0x00000000U, 0x000C1880U, (u32)moji_tbl_illust, 0x00000000U, 0x00000000U,
    0x00000000U, 0x000C1880U, (u32)moji_tbl_kata_sh, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U,
    0x00484801U, (u32)moji_tbl_abn_sh, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484801U,
    (u32)D_005DFB60, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)D_005DFC80,
    (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)D_005DEAE0, (u32)D_005DE3A0,
    (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)D_005DEF60, (u32)D_005DE3A0, (u32)D_005DE6A0,
    0x00000000U, 0x00484801U,
};

u32 D_005E1080[20] = {
    (u32)D_005DF6E0, (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)D_005DFA40,
    (u32)D_005DE3A0, (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)D_005DF3E0, (u32)D_005DE3A0,
    (u32)D_005DE6A0, 0x00000000U, 0x00484801U, (u32)D_005DF800, (u32)D_005DE3A0, (u32)D_005DE6A0,
    0x00000000U, 0x00484801U,
};

void (*gLobbyCmdHandler[260])() = {
    _cnet_RecvFromLbs_RequestLineCheck, NULL, NULL, _cnet_RecvFromLbs_AnswerLogOut,
    NULL, _cnet_RecvFromLbs_AnswerShutDown, Lbs_RecvServerMsg,
    _cnet_RecvFromLbs_NoticeShutDownOpponent, _cnet_RecvFromLbs_NoticeMatchCancel,
    _cnet_RecvFromLbs_NoticeLobbyFull, NULL, Cnet_TakeEcho, Cnet_SendConnPair,
    NULL, Cnet_SendPhone, NULL, _cnet_RecvFromLbs_RequestFirstData, NULL,
    LobbyNotify_LoginDone, _cnet_RecvFromLbs_RequestWarningMessage, NULL,
    _cnet_RecvFromLbs_NoticeUserId, NULL, _cnet_RecvFromLbs_AnswerUserId,
    Lbs_SendMatchRecord, NULL, NULL, NULL, _cnet_RecvFromLbs_AnswerBillEstimate,
            NULL,
    _cnet_RecvFromLbs_AnswerUserBinary, NULL, _cnet_RecvFromLbs_AnswerTopInformation,
    NULL, _cnet_RecvFromLbs_AnswerMiniDataRegist, NULL, Notice_Read, NULL,
    _cnet_RecvFromLbs_AnswerTimeLimits, NULL, _cnet_RecvFromLbs_AnswerPersonalRecordHeader,
    NULL, Record_ReadPersonal, NULL, Record_ReadPersonalText,
    _cnet_RecvFromLbs_BothGameJoin, _cnet_RecvFromLbs_BothGameJoin, NULL,
    _cnet_RecvFromLbs_AnswerTopPageJump, NULL, _cnet_RecvFromLbs_AnswerAppointJump,
    NULL, _cnet_RecvFromLbs_AnswerPlazaEntry, NULL, func_00559300, NULL,
    _cnet_RecvFromLbs_AnswerPlazaName, NULL, _cnet_RecvFromLbs_BothPlazaJoinUser,
    _cnet_RecvFromLbs_BothPlazaJoinUser, NULL, _cnet_RecvFromLbs_BothPlazaStatus,
    _cnet_RecvFromLbs_BothPlazaStatus, NULL, _cnet_RecvFromLbs_BothPlazaExplain,
    _cnet_RecvFromLbs_BothPlazaExplain, NULL, _cnet_RecvFromLbs_AnswerPlazaExit,
    _cnet_RecvFromLbs_NoticePlazaRemove, NULL, _cnet_RecvFromLbs_AnswerLobbyEntry,
    NULL, _cnet_RecvFromLbs_AnswerLobbyExit, NULL,
    _cnet_RecvFromLbs_AnswerLobbyNumOfLobby, NULL, _cnet_RecvFromLbs_AnswerLobbyName,
    NULL, _cnet_RecvFromLbs_BothLobbyJoinUser, _cnet_RecvFromLbs_BothLobbyJoinUser,
    NULL, _cnet_RecvFromLbs_BothLobbyStatus, _cnet_RecvFromLbs_BothLobbyStatus,
    NULL, _cnet_RecvFromLbs_AnswerLobbyExplain, _cnet_RecvFromLbs_NoticeLobbyRemove,
    NULL, _cnet_RecvFromLbs_AnswerRoomCreate, NULL, func_0055B2B0, NULL,
    func_0055B3E0, NULL, func_0055BDF0, NULL,
    _cnet_RecvFromLbs_AnswerRuleListHeadWord, NULL,
    _cnet_RecvFromLbs_AnswerRuleListPermission, NULL, _cnet_RecvFromLbs_AnswerRuleListNow,
    NULL, _cnet_RecvFromLbs_AnswerRuleListNumOf, NULL,
    _cnet_RecvFromLbs_AnswerRuleListName, NULL, _cnet_RecvFromLbs_AnswerRuleControl,
    NULL, func_0055C220, NULL, NULL, NULL, func_0055C230, NULL,
    _cnet_RecvFromLbs_AnswerRoomSetFinish, NULL, _cnet_RecvFromLbs_AnswerRoomEntry,
    NULL, _cnet_RecvFromLbs_BothRoomExit, NULL, _cnet_RecvFromLbs_NoticeRoomLeaver,
    _cnet_RecvFromLbs_NoticeRoomCommer, _cnet_RecvFromLbs_NoticeRoomRemove, NULL,
    Cnet_RecvLobbyCount, NULL, _cnet_RecvFromLbs_BothRoomName,
    _cnet_RecvFromLbs_BothRoomName, NULL, _cnet_RecvFromLbs_BothRoomJoinUser,
    _cnet_RecvFromLbs_BothRoomJoinUser, NULL, _cnet_RecvFromLbs_BothRoomStatus,
    _cnet_RecvFromLbs_BothRoomStatus, NULL, _cnet_RecvFromLbs_BothRoomPasswordInfo,
    _cnet_RecvFromLbs_BothRoomPasswordInfo, NULL, _cnet_RecvFromLbs_AnswerRoomRestTime,
    NULL, _cnet_RecvFromLbs_AnswerRoomMember, NULL,
    _cnet_RecvFromLbs_BothRoomJoinInfo, _cnet_RecvFromLbs_BothRoomJoinInfo, NULL,
    _cnet_RecvFromLbs_BothRoomExplain, _cnet_RecvFromLbs_BothRoomExplain, NULL,
    _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList,
    _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList, NULL,
    _cnet_RecvFromLbs_AnswerSetRoomProperty, NULL, _cnet_RecvFromLbs_BothRoomProperty,
    _cnet_RecvFromLbs_BothRoomProperty, NULL, _cnet_RecvFromLbs_MatchEntry, NULL,
    _cnet_RecvFromLbs_AnswerMatchEntryUser, _cnet_RecvFromLbs_AnswerMatchEntryUser,
    _cnet_RecvFromLbs_NoticeMatchEntryUser, NULL, _cnet_RecvFromLbs_MatchStart,
    NULL, _cnet_RecvFromLbs_MatchJoin, NULL, _cnet_RecvFromLbs_MatchPlSide,
    NULL, _cnet_RecvFromLbs_MatchGameRule, NULL,
    _cnet_RecvFromLbs_MatchOpponentInfo, NULL, _cnet_RecvFromLbs_MatchOpponentStatus,
    NULL, NULL, _cnet_RecvFromLbs_MatchBattleCode, NULL,
    _cnet_RecvFromLbs_MatchGameServerAddr, NULL,
    _cnet_RecvFromLbs_AnswerPersonalDataChange, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, _cnet_RecvFromLbs_AnswerPersonalDataRegisted,
    func_005565B0, NULL, _cnet_RecvFromLbs_NoticePatchStart, Patch_Recv,
    func_005607A0, _cnet_RecvFromLbs_ReqestPatchLineCheck, NULL,
    _cnet_RecvFromLbs_RequestPatchFinish, NULL, func_00560960, NULL,
    func_00560970, NULL, func_00560990, NULL, func_00560980, NULL,
    NULL, NULL, NULL, read_file_sizes_answer, NULL,
    _cnet_RecvFromLbs_AnswerDlData, Lbs_RecvServerMsgCb, NULL,
    _cnet_RecvFromLbs_AnswerLobbyMatchEntry, NULL,
    _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser, _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser,
    NULL, _cnet_RecvFromLbs_AnswerAnnexEntry, NULL,
    _cnet_RecvFromLbs_AnswerAnnexExit, NULL, _cnet_RecvFromLbs_BothAnnexJoinUser,
    _cnet_RecvFromLbs_BothAnnexJoinUser, NULL, _cnet_RecvFromLbs_AnswerAnnexMember,
    _cnet_RecvFromLbs_NoticeAnnexLeaver, _cnet_RecvFromLbs_NoticeAnnexCommer, NULL,
    _cnet_RecvFromLbs_NoticeChatMessage, NULL, _cnet_RecvFromLbs_AnswerSearchUser,
    NULL, func_0055F6D0, NULL, _cnet_RecvFromLbs_AnswerUserSearch, NULL,
    _cnet_RecvFromLbs_AnswerUserSearch, NULL, _cnet_RecvFromLbs_AnswerSendMail,
    _cnet_RecvFromLbs_NoticeMailMessage, _cnet_RecvFromLbs_RequestAdminMessage, NULL,
    NULL, func_00560B80, NULL, _cnet_RecvFromLbs_AnswerChatMessageTU,
    _cnet_RecvFromLbs_NoticeChatMessageTU, NULL, _cnet_RecvFromLbs_AnswerChatBinaryTU,
    func_00560DE0, NULL, _cnet_RecvFromLbs_AnswerLobbyMember,
    _cnet_RecvFromLbs_NoticeLobbyLeaver, _cnet_RecvFromLbs_NoticeLobbyCommer, BsNormalMode,
    func_005616A0, func_005619A0, NULL, NULL, NULL,
};

void (*D_005E0850[4])() = {
    BsPosterInit, BsPosterMain, Browser_Leave, func_00561B20,
};

void (*D_005E0860[8])() = {
    BsPoster00_PostData0, skip_post_step_two, BsPoster_NextStep, skip_post_step_three,
    skip_post_step_four, wait_for_post_answer, wait_for_last_post_answer, NULL,
};

void (*D_005E0880[4])() = {
    func_005619D0, func_005619F0, func_00561BF0, func_00561B20,
};

void (*D_005E0890[8])() = {
    func_00561A20, func_00561A70, func_00561B10, func_00561B50,
    func_00561BB0,
    NULL, NULL, NULL,
};

void (*gBrowserLobbySteps[16])() = {
    Page_RequestStep, Browser_WaitForPage, Page_ParseStep, BsBody03_PrsSrc,
            lay_out_arrived_page,
    run_shown_page, wait_for_cancel_then_show_page, wait_for_cancel_then_go_in_history,
    end_wait_and_reset_browser, Browser_AddressAction,
    end_wait_and_reload_page, wait_for_cancel_then_quit_one, wait_for_cancel_then_quit_two,
            wait_for_answer_then_show_error,
    wait_for_cancel_then_show_error, Page_WaitPostThenLeave,
};

u32 D_005E2B60[20] = {
    (u32)f2_D_005F3160, 0x00000005U, (u32)D_005F3168, 0x00000109U, (u32)D_005F3178, 0x00000207U,
    (u32)f2_D_005F3180, 0x00000306U, (u32)D_005F3188, 0x00000406U, (u32)D_005F3190, 0x00000509U,
    (u32)f2_D_005F31A0, 0x00000607U, (u32)D_005F31A8, 0x00000706U, (u32)D_005F31B0, 0x00000207U,
    0x00000000U, 0x00000000U,
};

u32 tr_align_dat[8] = {
    (u32)D_005F31B8, 0x00000105U, (u32)f2_D_005F31C0, 0x00000207U, (u32)D_005F31C8, 0x00000207U,
    (u32)D_005F31D0, 0x00000306U,
};

u32 D_005E2BD0[8] = {
    (u32)D_005F31C8, 0x00000107U, (u32)f2_D_005F31C0, 0x00000107U, (u32)D_005F31D8, 0x00000204U,
    (u32)f2_D_005F31E0, 0x00000307U,
};

u32 D_005E69E0[44] = {
    0x00AAFFFFU, 0x00000014U, 0x00160003U, 0x00AAFFFFU, 0x00000014U, 0x00160003U, 0x0094FFFFU, 0x00000014U,
    0x00160003U, 0x00AAFFFFU, 0x00000014U, 0x00160003U, 0x007EFFFFU, 0x00000014U, 0x00160003U, 0x007EFFFFU,
    0x00000014U, 0x00160003U, 0x00C0FFFFU, 0x00000014U, 0x00160003U, 0x00AAFFFFU, 0x00000014U, 0x00160003U,
    0x00AAFFFFU, 0x00000014U, 0x00160003U, 0x007EFFFFU, 0x00000014U, 0x00160003U, 0x00C0FFFFU, 0x00000014U,
    0x00160003U, 0x00C0FFFFU, 0x00000014U, 0x00160003U, 0x00D6FFFFU, 0x00000014U, 0x00160003U, 0x00C0FFFFU,
    0x00000014U, 0x00160003U, (u32)f2_D_005F6BA0, (u32)D_005F6BA8,
};

u32 D_005E55E0[4] = {
    (u32)D_005F6BB0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005E7A30[4] = {
    (u32)D_005E6520, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005E89A0[16] = {
    0x64A7A7FFU, 0x64A7F1A7U, 0x64FFA7A7U, 0x64FFF1A7U, 0x64BDBDBDU, 0x64FFC294U, 0x64FFA7CEU, 0x64CEA7FFU,
    0x64A7EBFFU, 0x64A7FFEBU, (u32)f2_D_005F92D0, (u32)f2_D_005F92D8, (u32)f2_D_005F92E0, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_005E8A90[76] = {
    0x00800095U, 0x00000000U, (u32)func_005B8390, 0x00800095U, 0x00000100U, (u32)func_005B8390, 0x00800095U,
    0x00000200U, (u32)func_005B8390, 0x00810095U, 0x00000000U, (u32)func_005B8390, 0x00810095U, 0x00000100U,
    (u32)func_005B8390, 0x00810095U, 0x00000200U, (u32)func_005B8390, 0x00820095U, 0x00000000U,
    (u32)func_005B8390, 0x00820095U, 0x00000100U, (u32)func_005B8390, 0x00820095U, 0x00000200U,
    (u32)func_005B8390, 0x00830095U, 0x00000000U, (u32)func_005B8390, 0x00830095U, 0x00000100U,
    (u32)func_005B8390, 0x00830095U, 0x00000200U, (u32)func_005B8390, 0x00840095U, 0x00000000U,
    (u32)func_005B8390, 0x00840095U, 0x00000100U, (u32)func_005B8390, 0x00840095U, 0x00000200U,
    (u32)func_005B8390, 0x00850095U, 0x00000000U, (u32)func_005B8390, 0x00850095U, 0x00000100U,
    (u32)func_005B8390, 0x00850095U, 0x00000200U, (u32)func_005B8390, 0x00000099U, 0x00000000U, 0x00000000U,
    0x0000009AU, 0x00000000U, (u32)func_005B8CF0, 0x0000013CU, 0x00000000U, (u32)func_005B8E60, 0x0000FFFFU,
    0x00000000U, 0x00000000U, (u32)D_005E8A90, (u32)D_005E8A90, (u32)D_005E8A90, 0x00000000U, 0x00000000U,
    0x00180020U, 0x00200130U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 inflate_mask[20] = {
    0x00000000U, 0x00000001U, 0x00000003U, 0x00000007U, 0x0000000FU, 0x0000001FU, 0x0000003FU, 0x0000007FU,
    0x000000FFU, 0x000001FFU, 0x000003FFU, 0x000007FFU, 0x00000FFFU, 0x00001FFFU, 0x00003FFFU, 0x00007FFFU,
    0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005EBD50[8] = {
    (u32)D_005F9D70, (u32)D_005F9D80, (u32)D_005F9DA0, (u32)D_005F9DC0, (u32)f2_D_005F9DE0, 0x00000000U,
    0x00000000U, 0x00000000U,
};

/* The id cnlbse.c gives the fourth login user. (The six words before it are palette_ng_sub's switch table, which
   its C now makes.) */
char D_005F2E18[8] = "******";

u32 D_005F4040[8] = {
    0x50824F82U, 0x52825182U, 0x54825382U, 0x56825582U, 0x58825782U, 0x00000000U, 0x00000000U, 0x00000000U,
};
