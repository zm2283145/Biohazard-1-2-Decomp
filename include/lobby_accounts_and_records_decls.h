/* BOTH GAMES | include > lobby_accounts_and_records_decls.h */
#ifndef LOBBY_ACCOUNTS_AND_RECORDS_DECLS_H
#define LOBBY_ACCOUNTS_AND_RECORDS_DECLS_H

#include "common.h"
#include "netwk_f2.h"
#include "netwk_front.h"

s32 AccountList_ChooseCurrent(void);
void AccountPage_Run(void);
void LobbyConnect_Reset(void);
void LobbyConnect_ResetRetries(void);
s32 LobbyConnect_RunStep(void);
s32 Mailbox_StepBlockSender(NetF2Work *w, NetF2Dialog *d);
s32 WriteMail_StepConfirmRemoveRecipient(NetF2Work *w, NetF2Dialog *d);
s32 WriteMail_StepConfirmSend(NetF2Work *w, NetF2Dialog *d);
void advance_chat_window_line(void);
void advance_download_sub_step(void);
void arm_screen_state1_mode7(void);
void cycle_scenario_choices(u8 *w);
void func_005AA770(void);
void func_005AA7C0(void);
void RoomSettings_OnResult(void);
void RoomAttributes_OnResult(void);
void func_005AFC50(NetResult res);
void func_005AFCC0(NetResult res);
s32 RoomSlot_FindNextListed(s32 i, s32 dir);
void func_005B3B30(s8 *w);
void Room_TakeRulesAnswer(NetResult res);
void RoomPropertyOn_OnResult(NetResult res);
void RoomPropertyOff_OnResult(NetResult res);
void Room_TakeLeaveAnswer(NetResult res);
void func_005BC370(void);
void Match_TakeRoomMembers(u8 *w);
s8 func_005BE100(void);
s8 func_005BE130(void);
void go_to_screen_9(void);
void handle_leave_lobby_answer(NetResult r);
void handle_lobby_enter_answer(NetResult res);
void handle_logout_answer(void);
void handle_match_entry_answer(NetResult res);
void handle_room_count_answer(NetResult res);
void handle_room_enter_answer(NetResult res);
void handle_room_join_info_answer(NetResult res);
void handle_room_member_names_answer(NetResult res);
void handle_room_member_slots_answer(NetResult res);
void handle_room_members_answer(void);
void handle_room_name_answer(NetResult res);
void handle_room_property_answer(NetResult r);
void handle_room_rules_answer(NetResult res);
void handle_room_user_count_answer(NetResult res);
void handle_short_record_send_answer(NetResult res);
void handle_timing_value_answer(NetResult res);
s32 open_chat_line_on_key(void);
s32 poll_lobby_connect(void);
s32 run_account_menu_step(s8 *state);
void run_account_screens_frame(void);
void run_lobby_subscreen(u8 *w);
void save_personal_data_and_load_dictionary(NetFrontWork *w);
void show_lobby_message(s8 message);
void switch_front_subscreen(s8 *w, s32 how);
s32 is_fade_idle(void);
void FrontEnd_OnAnswerSubStep8();
int LobbyPage_RunBrowserStep();

#endif
