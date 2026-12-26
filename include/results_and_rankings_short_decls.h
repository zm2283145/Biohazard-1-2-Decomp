#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > results_and_rankings_short_decls.h */
#ifndef RESULTS_AND_RANKINGS_SHORT_DECLS_H
#define RESULTS_AND_RANKINGS_SHORT_DECLS_H

#include "common.h"
#include "netwk_arealist.h"
#include "netwk_widget.h"
#include "netwk_front.h"
#include "syssave.h"

extern u8 gNetPasswordBoxOn[], gNetAreaCount[];
extern s8 D_0062E243[];
extern s8 D_0062E244[];
extern s8 D_0062E659[];
extern s8 gNetFrontStep[];
extern s8 gLobbyMessage[];
int is_typing_key_pressed();
void AccountPage_Start(void);
extern char D_0062E778[];
void cnLBS_Send_ChatMessage();
extern u8 D_0023C1BC;
extern u8 D_0062E677[];
extern NetListLine *D_005DDFC4[];
extern s16 D_005E97C8[];
extern s8 D_0062E676[];
extern char D_005FA390[];
void select_room_status_route();
void dispatch_room_join_frontend_seven_phases();
void dispatch_room_leave_modal();
void run_member_page(u8 *);
void service_member_lookup_modal(u8 *);
void RoomEntry_ReadRules();
void RoomEntryScreen_Run();
void RoomSearch_EditText();
void Room_Make();
s32 cnLBS_RoomCreate();
extern char D_00631CF4[];
void complete_handoff_exit();
s32 Annex_RequestExit();
extern u8 D_006294B8[][0x15C];
void alloc_room_browser_rows(void);
void consume_room_browse_results();
extern u8 gPlazaList[];
extern s32 gRoomRestTime[];
extern u8 gNetFrontAwaitedRequest[];
extern s8 gNetFrontStep3[];
extern s8 gNetFront[];
extern u8 D_0023BD3C;
extern u32 D_003065F4[];
extern s8 gChatFocus[];
extern u8 D_00306645[];
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 Chat_CanSend(char *);
void SoftKeyboard_exit(void);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s8);
u8 *allocate_first_free_overlay_callback();
extern s8 gLobbyCount[];
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32, s32, s8, void *);
void release_overlay_callback_record();
extern NetPlazaInfo PlazaInfo[];
void Lb_mix_init_member(void);
extern u8 gLobbyFloor[];
void NetFront_ResetBackground(u8 *);
s32 FrontEnd_HandleRequests(u8 *);
extern u8 gNetFrontServerMessage[];
extern u8 D_0062EB7E[];
void start_request_timeout();
s32 wait_request_or_leave(void);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_Read_RoomRuleAllocation(u16, void (*)());
void snapshot_area_data_block(u16, void *);
void enter_screen_mode(s32);
void FrontEnd_ResetToSecondScreen(void);
s32 cnetGet_Room_LastRecvNumber(u16 *);
extern NetPlazaMark D_006294A6[];
void reset_screen_object_and_close_keyboard(u8 *);
void create_modal_for_tagged_text();
int cnLBS_Read_RoomAllocation();
s32 Cnet_GetPlazaCount(u16 *);
s32 Room_GetRestTime(u16, u16 *);
extern s8 gChatFocus[], D_0062E243[], D_0062E244[];
extern s8 gNetFront[], D_0062E231[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u16 D_0062E682[], D_0062E684[];
extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];
#ifdef VERSION_F2
void RoomList_Enter(s32 n);
#endif
#ifdef VERSION_F2
void MemberPage_Run();
s32 UserSearch_Step();
void UserSearch_Close();
s32 Mailbox_Run(u8 *w);
void Mailbox_Close();
void FriendPage_Run();
#endif
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetFloorCount;
typedef struct { u8 unk0; u8 unk1[0x15B]; } NetPlazaFlag;
extern NetFloorCount D_0062BED2[];
extern NetPlazaFlag D_00629618[];

void RoomDetail_Build();
void MatchDetails_Build();
s32 func_00822DD0();                /* netaq's count_result_record_lines, called by File 1's address name */
s32 cursor_nav_short();
s32 MemberView_Step();
s32 MemberList_ShiftShown();
s32 softkbd_try_open(void);
void PlayRecord_FillPage();
void func_005B00C0();    /* File 2: what its hand-over screen builds in place of MatchDetails_Build */
extern s16 D_0023C1C4;              /* the lines of the shown member's record */
extern s16 D_0023C1C8;              /* the first of them shown */
extern s8 gMemberLineCount[];

#endif

#else
/* BOTH GAMES | include > results_and_rankings_short_decls.h */
#ifndef RESULTS_AND_RANKINGS_SHORT_DECLS_H
#define RESULTS_AND_RANKINGS_SHORT_DECLS_H

#include "common.h"
#include "netwk_arealist.h"
#include "netwk_widget.h"
#include "netwk_front.h"
#include "syssave.h"

extern u8 D_005FFF41[], D_005FFF94[];
extern s8 D_0062E243[];
extern s8 D_0062E244[];
extern s8 D_0062E659[];
extern s8 gNetFrontStep[];
extern s8 gLobbyMessage[];
int is_typing_key_pressed();
void AccountPage_Start(void);
extern char D_0062E778[];
void cnLBS_Send_ChatMessage();
extern u8 D_0023C1BC;
extern u8 D_0062E677[];
extern NetListLine *D_005DDFC4[];
extern s16 D_005E97C8[];
extern s8 D_0062E676[];
extern char D_005FA390[];
void select_room_status_route();
void dispatch_room_join_frontend_seven_phases();
void dispatch_room_leave_modal();
void run_member_page(u8 *);
void service_member_lookup_modal(u8 *);
void RoomEntry_ReadRules();
void RoomEntryScreen_Run();
void RoomSearch_EditText();
void Room_Make();
s32 cnLBS_RoomCreate();
extern char D_00631CF4[];
void complete_handoff_exit();
s32 Annex_RequestExit();
extern u8 D_006294B8[][0x15C];
void alloc_room_browser_rows(void);
void consume_room_browse_results();
extern u8 gPlazaList[];
extern s32 gRoomRestTime[];
extern u8 gNetFrontAwaitedRequest[];
extern s8 gNetFrontStep3[];
extern s8 gNetFront[];
extern u8 gBrowserKeepAccount;
extern u32 gScreenWorkMem[];
extern s8 gChatFocus[];
extern u8 D_00306645[];
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 Chat_CanSend(char *);
void SoftKeyboard_exit(void);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s8);
u8 *allocate_first_free_overlay_callback();
extern s8 gLobbyCount[];
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32, s32, s8, void *);
void release_overlay_callback_record();
extern NetPlazaInfo PlazaInfo[];
void Lb_mix_init_member(void);
extern u8 gLobbyFloor[];
void NetFront_ResetBackground(u8 *);
s32 FrontEnd_HandleRequests(u8 *);
extern u8 gNetFrontServerMessage[];
extern u8 D_0062EB7E[];
void start_request_timeout();
s32 wait_request_or_leave(void);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_Read_RoomRuleAllocation(u16, void (*)());
void snapshot_area_data_block(u16, void *);
void enter_screen_mode(s32);
void FrontEnd_ResetToSecondScreen(void);
s32 cnetGet_Room_LastRecvNumber(u16 *);
extern NetPlazaMark D_006294A6[];
void reset_screen_object_and_close_keyboard(u8 *);
void create_modal_for_tagged_text();
int cnLBS_Read_RoomAllocation();
s32 Cnet_GetPlazaCount(u16 *);
s32 Room_GetRestTime(u16, u16 *);
extern s8 gChatFocus[], D_0062E243[], D_0062E244[];
extern s8 gNetFront[], D_0062E231[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u16 D_0062E682[], D_0062E684[];
extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];
#ifdef VERSION_F2
void RoomList_Enter(s32 n);
#endif
#ifdef VERSION_F2
void MemberPage_Run();
s32 UserSearch_Step();
void UserSearch_Close();
s32 Mailbox_Run(u8 *w);
void Mailbox_Close();
void FriendPage_Run();
#endif
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetFloorCount;
typedef struct { u8 unk0; u8 unk1[0x15B]; } NetPlazaFlag;
extern NetFloorCount D_0062BED2[];
extern NetPlazaFlag D_00629618[];

void RoomDetail_Build();
void MatchDetails_Build();
s32 func_00822DD0();                /* netaq's count_result_record_lines, called by File 1's address name */
s32 cursor_nav_short();
s32 MemberView_Step();
s32 MemberList_ShiftShown();
s32 softkbd_try_open(void);
void PlayRecord_FillPage();
void func_005B00C0();    /* File 2: what its hand-over screen builds in place of MatchDetails_Build */
extern s16 D_0023C1C4;              /* the lines of the shown member's record */
extern s16 D_0023C1C8;              /* the first of them shown */
extern s8 gMemberLineCount[];

#endif

#endif
