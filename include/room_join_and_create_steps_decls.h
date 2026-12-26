#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > room_join_and_create_steps_decls.h */
#ifndef ROOM_JOIN_AND_CREATE_STEPS_DECLS_H
#define ROOM_JOIN_AND_CREATE_STEPS_DECLS_H

#include "common.h"
#include "netwk_front.h"

#ifndef VERSION_F2
void PlazaMenu_RunSteps(NetFrontWork *w);
#endif
void handle_lobby_list_answer(NetResult res);
void handle_lobby_enter_answer(NetResult res);
void handle_plaza_list_answer(NetResult res);
extern s8 gLobbyCount[];
s32 RoomSearch_SettleCursor(u8, u8);
void RoomSearch_StepChoice(u8);
void RoomSettings_OnResult();
void RoomAttributes_OnResult();
void handle_short_record_send_answer();
s32 create_slot_sm_arm();
void Room_EnterScreen(void);
void RoomJoin_EnterText(NetFrontWork *w);
s32 cnLbc_CheckInFloorOrder(s32);
void create_overlay_layout_lists(s8);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set(s32, u8, u16, char *);
void SoftKeyboard_exit(void);
void request_modal_close_by_id_or_all_marker(s8);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void handle_room_rules_answer();
void handle_room_members_answer();
void handle_room_enter_answer();
void func_005AFCC0();
void handle_leave_lobby_answer();
s32 cnLBS_LobbyExit();
void func_005AFC50();
void switch_front_subscreen(s8 *, s32);
void build_play_statistics();
int cnLBS_Set_RoomProperty(int, int);
int cnLBS_Send_UserMiniData();
void create_predefined_modal_text_callback();
void start_music_if_idle();
#ifdef VERSION_F2
extern u8 gLobbyRowScenarios[8];
extern u8 D_0062EE36[];
extern s8 D_0062EB06[];
/* File 2's room screens use its own steps. */
void PlayerList_Leave();
void PlazaMenu_Run();
void MemberPage_Run();
s32 UserSearch_Step();
void UserSearch_Close();
s32 Mailbox_Run(u8 *w);
void Mailbox_Close();
void FriendPage_Run();
s32 PlayerList_UiDispatch(void);
#endif
#ifdef VERSION_F2
void Room_EnterScreen(void);
void RoomMake_OnRoomMadeAnswer();
void RoomMake_OnRoomSettingsAnswer();
#endif
#ifdef VERSION_F2
s32 CharChoice_AllTaken();
void CharChoice_MoveCursorF2(NetFrontWork *w);
#endif
#ifdef VERSION_F2
void Room_EnterScreen(void);
void Match_TakeEntryAnswer();
#endif

#endif

#else
/* BOTH GAMES | include > room_join_and_create_steps_decls.h */
#ifndef ROOM_JOIN_AND_CREATE_STEPS_DECLS_H
#define ROOM_JOIN_AND_CREATE_STEPS_DECLS_H

#include "common.h"
#include "netwk_front.h"

#ifndef VERSION_F2
void PlazaMenu_RunSteps(NetFrontWork *w);
#endif
void handle_lobby_list_answer(NetResult res);
void handle_lobby_enter_answer(NetResult res);
void handle_plaza_list_answer(NetResult res);
extern s8 gLobbyCount[];
s32 RoomSearch_SettleCursor(u8, u8);
void RoomSearch_StepChoice(u8);
void RoomSettings_OnResult();
void RoomAttributes_OnResult();
void handle_short_record_send_answer();
s32 create_slot_sm_arm();
void Room_EnterScreen(void);
void RoomJoin_EnterText(NetFrontWork *w);
s32 cnLbc_CheckInFloorOrder(s32);
void create_overlay_layout_lists(s8);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set(s32, u8, u16, char *);
void SoftKeyboard_exit(void);
void request_modal_close_by_id_or_all_marker(s8);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void handle_room_rules_answer();
void handle_room_members_answer();
void handle_room_enter_answer();
void func_005AFCC0();
void handle_leave_lobby_answer();
s32 cnLBS_LobbyExit();
void func_005AFC50();
void switch_front_subscreen(s8 *, s32);
void build_play_statistics();
int cnLBS_Set_RoomProperty(int, int);
int cnLBS_Send_UserMiniData();
void create_predefined_modal_text_callback();
void start_music_if_idle();
#ifdef VERSION_F2
extern u8 gLobbyRowScenarios[8];
extern u8 D_0062EE36[];
extern s8 D_0062EB06[];
/* File 2's room screens use its own steps. */
void PlayerList_Leave();
void PlazaMenu_Run();
void MemberPage_Run();
s32 UserSearch_Step();
void UserSearch_Close();
s32 Mailbox_Run(u8 *w);
void Mailbox_Close();
void FriendPage_Run();
s32 PlayerList_UiDispatch(void);
#endif
#ifdef VERSION_F2
void Room_EnterScreen(void);
void func_005AA770();
void func_005AA7C0();
#endif
#ifdef VERSION_F2
s32 CharChoice_AllTaken();
void CharChoice_MoveCursorF2(NetFrontWork *w);
#endif
#ifdef VERSION_F2
void Room_EnterScreen(void);
void Match_TakeEntryAnswer();
#endif

#endif

#endif
