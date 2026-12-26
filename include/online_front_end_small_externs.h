#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > online_front_end_small_externs.h */
#ifndef ONLINE_FRONT_END_SMALL_EXTERNS_H
#define ONLINE_FRONT_END_SMALL_EXTERNS_H

#include "common.h"
#include "netwk_arealist.h"
#include "model.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_config_list.h"

void clear_fade_work(void);
extern s32 D_0062EB74[];
extern s8 gNetBlackOverlay[];
extern u8 gLobbyRecord[];
extern s32 D_005D6080[];
void hk_get_key_state(u8 *);
s32 stop_stream_channel(s32);
extern u8 gNetUsbKey[];
void cnLBS_Init_LobbyBgProcess(void);
void cnLBS_Init_LobbyBgBurstProcess(void);
void flCalcTransSI();
extern u8 D_005D62E8[];
void Avatar_HoldAction();
s32 query_stream_channel(s32, s32);
s32 start_ADXT_archive_member(s32, s32, s32);
void LobbyConnect_Reset(void);
s32 poll_lobby_connect(void);
void arm_screen_state1_mode7(void);
s32 reset_net_session_state(void);
s32 cnLBS_RecvData(s32);
void FrontEnd_RunSecondScreen();
void run_lobby_subscreen();
void dispatch_joined_room_modes();
void FrontMenu_Run();
void run_game_start_screen();
void dispatch_handoff_frontend();
void route_connection_ended_steps();
void run_member_notice();
void enter_lobby_levels();
void service_auto_room_flow();
void init_auto_frontend_mode12(void);
void FrontEnd_RestartSecondScreen(void);
void CharList_RunTask();
void init_auto_frontend_mode13();
void FrontEnd_GoToScreen10(u8 *w);
s32 CharSelect_Step(void);
void CharSelect_Init(void);
void DemoWork_Setup(s32);
s32 func_005D4A70(void);
extern WidgetDef D_005D60F0[];
extern s8 D_23B3F8[4];
extern s16 D_23B400[4];
extern s16 D_0023B3F0[4];
/* The front end's overlay dialog, while one is queued at 0xB57C and the screen allows it: runs it by its state
0xB88E; 1 while it is up. */
extern s8 D_0062E6CE[][2];
extern char D_005ED620[];
extern char D_005ED638[];
extern char **D_005DE2D8[];
extern char **D_005DE1F4[];
/* The overlay dialog's confirm step: on button 0x20 (sound 1) waits six frames, then calls cnLBS_AnswerAdminMessage and
moves the dialog on. */
extern char D_005ED640[];
void start_game_start_screen();
void open_member_notice_screen();
extern u16 D_0023C038;
extern u16 D_0023C03A;
extern u16 D_0023C03C;
extern u16 D_0023C03E;
extern u16 gListCursorDelay;
extern char D_005ED6F0[];
void copy_mapped_input_to_actor();
void Avatar_StickToButtons();
void AvatarGrid_SlideStep(f32 *, f32 *, f32 *, s32);
void Avatar_UpdateHangingBones();
extern f32 D_005D6180[];
void Avatar_ShowTextLines();
void Avatar_WalkToPlace();
void Avatar_RunMotionEvents(u8 *);
s32 resolve_current_selection_entry(s8 i);
void SubMenu_BuildWidgets(u8 *w);
u8 read_session_selection_count(s32 i);
void latch_anim_target_frame_cross(u8 *o, f32 a);
void play_random_sound_at_frame(s32 n, u8 *o);
void Mtx_RotAngles();
s32 Anim_PoseLayer(FlBone *root, f32 frame, u16 id); /* match: frame before layer, as the original's callers saw it */
u8 blend_actor_animation_track(DrawObjFull *o, u16 layer);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 flBlendMotionEx(FlBone *anim, FlBone *other, u16 layer, f32 w, f32 inv);
s32 flSetMotionEx(FlBone *anim, s32 id, u16 layer);
s32 find_and_clear_animation_track_links(FlBone *anim, u16 layer);
f32 flGetMotionSetTime(s32 motion);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flArcTan2(f32 y, f32 x);
extern s16 D_005D6300[];
extern char **D_005DE244[];
void LobbyLights_PickTwo(u8 *, u32);
extern s8 D_0062E67A[];
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
s32 Sprite2D_DrawTexRectGame();
s32 flExecuteClay(u32 n, s32 unused);
void replace_lobby_room_texture_key(s32, s32, s32);
void AvatarScene_LoadLights();
void AvatarScene_LoadFog();
void initialize_model_part_record_arena(s32);
void reset_packet_groups_in_use(void);
void reset_memory_handles_in_use(void);
void zero_motion_stores_reset_id_map(void);
void func_001B0230(void);
void func_001B02B0(void);
void Camera_SetDefaults(void);
extern f32 D_00306380[];
extern char D_005ED8C0[];
void load_texture_list_file(u32 arg, s32 id);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);
void Loading_Request(void);
void Avatar_LoadModelFile();
extern char D_005ED8F0[];
extern char D_005ED910[];
extern char D_005ED930[];
extern char D_005ED950[];
void AvatarScene_MoveDebugCamera(void);
void Camera_MoveAndAim(void);
void Camera_SendToRenderer(void);
f32 flCos(f32 x);
void LobbyLogin_RunStep();
void LoginWarning_RunStep();
void LobbyPatch_RunStep();
void AccountChoice_RunStep();
void TopInfo_StepNotice();
void LoginFinish_RunStep();
void save_personal_data_and_load_dictionary();
void cnLbc_Init_NgServerId(void);
extern char D_0062E124[];
extern NetMenuPos D_005DE4F0[];
extern f32 D_005DE510[][2];
extern f32 D_005DE514[][2];
extern u8 D_0062E66F[];
extern char D_005F2AF0[];
extern u8 gNetAreaCount[];
extern u8 D_00639AC7[];
extern u16 D_005DF1B0[];
extern s16 D_0023B58C[2];
extern f32 D_00239EB4;
void Han2zen(char *, char *);
void sk_yn_kigou_func();
void hk_kbd_input_sub(u8 *);
void cmd_kakutei_all(void);
extern f32 D_005D61A0[];
void set_screen_page_1();
void reset_frontend_phases_and_set_mode_two();
void FrontEnd_SetMode3();
void set_screen_page_6();
void set_screen_page_7();
extern s32 D_005DF1A0[][2];
extern s8 D_0062E670[];
extern s8 D_0062E65F[];
extern s16 D_005D6320[];
extern u8 D_005DE560[];
extern f32 D_005DE570[];
extern u8 D_0064AA00[];
extern s32 D_003065F4[];
extern s8 gLobbyScreenStep[];
extern s32 gNetPad[];
extern s32 D_0062EB70[];
void *memcpy(void *, const void *, u32);
extern s8 D_0023C290;
extern s8 D_0023C0BC;
void SoftKeyboard_exit(void);
void set_second_font_color(u32);
void set_font_glyph_sizes(u32 size, u32 height);
extern u8 *D_0062EAFC[];
extern u8 D_005DB040[][24];
void FlushCache(s32);
extern u8 gNetFrontServerMessage[];
extern s8 gBrowserTopMode;
void Movie_EndAndLoadFont(void);
void Browser_SetWorkArea();
s32 AskRom_SetDictionary(s32, s32);
s32 rescache_lookup_current(s32);
s32 flReloadTexture(s32 n, s32 *handles);
extern u8 gAvatarMotions[][0x1F44];
s32 cnetGet_Room_LastRecvNumber(u16 *);
s32 cnLBS_Get_RoomPasswordInfo(s32, u8*);
void enter_screen_mode(s32);
void create_predefined_modal_text_callback();
extern s8 gNetFront[];
void Loading_DrawPictureThrice(void);
void Lobby_LoadFontAndDictionary(void);
void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*)(void));
void reset_typing_engine(void);
void cpn_GetCNData(void);
void AccountScreens_Restart(void);
extern s8 gNetFrontStep3[];
extern u8 gNetFrontAwaitedRequest[];
extern u8 gNetFrontServerMessage[];
s32 Cnet_GetPlazaCount(u16 *count);
void Movie_PlaySmallLoop(void);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_PlazaEntry(u16 id, void (*done)());
void configure_stream_channel_level_ramp(s32, s32, s32);
void set_active_font_render_flag(s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_three_stream_channels(void);
void load_named_assets_pair(void);
void Movie_PlaySmallLoop(void);
void Movie_EndAndLoadFont(void);
void request_bank12_sound_by_event(s32);
void stop_three_stream_channels(void);
void load_named_assets_pair(void);
void Movie_PlaySmallLoop(void);
void Movie_EndAndLoadFont(void);
extern u8 *D_005D60E0[];
extern char D_005ED630[];
void cnLBS_AnswerAdminMessage(void);
void Lobby_GetTimeLimit(s32 *);
void set_active_font_draw_order_second_entry(s32);
void set_active_font_cursor_xy_second_entry(s32, s32);
void draw_text_no_shadow(char *);
extern u8 D_0062DCE8[];
extern u8 gNetUsbMods[];
void request_bank12_sound_by_event(s32);
void request_bank12_sound_by_event(s32);
extern s32 gNetPadPressed[];
void request_bank12_sound_by_event(s32);
void request_bank12_sound_by_event(s32);
void enter_screen_mode(s32);
void DispSoftkeyboard(s32 mode);
extern u8 gMaterials[][0x4C];
extern int gOptionsWorkMemory[];
extern u8 gLobbyEntryKind[];
void request_bank12_sound_by_event(s32);
void request_bank12_sound_by_event(s32);
void enter_screen_mode(s32 mode);
extern u8 gAccountList[];
extern u8 D_0062E680[];
extern s32 *D_005DE180[];
extern s8 gNetMenuPartsClose[];
extern NetListLine *D_005DDBD0[];
extern s8 gLobbyCount[];
extern s8 gNetMenuPartsClose[];
extern s8 gNetMenuPartsClose[];
extern u8 D_008B90AC[];
extern u8 D_00306645[];
s32 get_selected_room_field(s32 field);
extern s8 gNetMenuPartsClose[];
extern s8 gLobbyCount[];
extern void *D_005DDFF0[];
extern void *D_005DE030[][2];
extern u8 CNFile[], tmp_friend_data[], Friend_data[];
extern s8 gNetBlackOverlay[];
/* the message box's answer and its flag: volatile, as File 1's lobby_events_f1_decls.h has them (the box's own
   step writes them while the caller waits on them) */
extern volatile s8 gModalCloseId[], D_0062E66E[];
extern u8 D_0062DCE8[], gAnnexPlayerCount[], softkeyboard[];
extern s8 gNetFront[], gNetFrontStep[];
extern s32 gOptionsWorkMemory[], D_003065F4[];
extern s32 gNetPadPressed[], gNetPadRepeat[];
extern s8 gNetFront[], gServerMessageBlocked[], gServerNoticeFlag[];
extern u8 D_006397AC[], D_006397AD[], D_006397BE[];
extern s8 gNetFront[], gServerNoticeFlag[], D_0062E688[];
extern u8 gPlazaList[], gLobbyList[], PlazaInfo[];
extern s8 gNetFront[], gServerMessageBlocked[], D_0062E689[], gNetFrontStep2[], D_0062EBA9[];
extern u8 D_0062E682[], D_0062E684[];
extern s32 D_0062EB70[], D_0062EB74[];
extern s8 gLobbyScreenStep[], gNetFront[];
/* The plaza list's reply: on success reads the count and each plaza's status and name into gPlazaList (0x15C bytes
each); on failure keeps the server's message. */
extern u8 ClassInfo_by39[], gLobbyArea[], gLobbyFloor[];
extern char gBrowserStartUrl[], D_005ED4F0[];
extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern char D_005ED648[], D_005ED658[], D_005ED660[], D_005ED670[], D_005ED678[], D_005ED688[], D_005ED690[],
D_005ED6B0[], D_005ED6D0[];
extern s32 gNetPadPressed[], gNetPadRepeat[];
extern char D_005ED820[], D_005ED828[], D_005ED830[];
extern char D_005F2818[], D_005F2820[];
extern WidgetDef *D_005DE3F0[], *D_005DE4C0[];
extern s8 gNetFrontStep3[], gNetFrontStep2[];
extern u8 gNetFrontServerMessage[], D_00633E24[];
extern WidgetDef *D_005DE9C0[], *D_005DF000[];
extern s8 D_0062E677[], D_0062E676[];
extern s8 D_0062E674[];
extern u8 D_0062DCC2[], D_0062EB05[], D_0062EB07[], D_0062EB08[];
extern f32 kTwoPi;
f32 flSin(f32 x);
extern NetMenuPos D_0023B590[2], D_0023B598[2];
extern char D_005F2B30[], D_005F2B38[];
#ifdef VERSION_F2
void Lobby_StepEnterLevels(NetF2Work *w);
#endif
#ifdef VERSION_F2
extern s8 D_0062E237[];
#endif
#ifdef VERSION_F2
void PlazaList_RunStep(s32 w);
void RoomScreen_Run(u8 *w);
s32 DownloadDialog_Run();
s32 NoticeDialog_Run();
void tick_minute_flag(u8 *w);
void FriendTimers_CountDown(void);
#endif
#ifdef VERSION_F2
void PlazaScreen_Open(void);
#endif
#ifdef VERSION_F2
int sceUsbKbSetRepeat();
int sceUsbKbClearRbuf();
#endif
typedef struct { f32 x, y, z; } NetCamVec;
typedef struct NetCamSpot {
NetCamVec unk0;
NetCamVec unkC;
s16 unk18;
s16 unk1A;
s16 unk1C;
s16 unk1E;
f32 unk20;
} NetCamSpot;
typedef struct { s16 unk0; u8 unk2[2]; f32 unk4[3]; f32 unk10; } NetArea;
typedef struct { f32 x, y, z; } NetScale;
typedef struct {
u8 more;
u8 tex;
u16 flags;
s16 x;
s16 y;
s16 w;
s16 h;
s16 u;
s16 v;
s16 uw;
s16 vh;
} NetOverlayEntry;
typedef struct {
f32 x;
f32 y;
f32 unk8;
f32 curX;
f32 curY;
s32 unk14;
s32 unk18;
u8 *text;
u8 unk20;
u8 end;
u8 unk22[2];
u16 count;
u8 unk26;
} NetTextDraw;
extern NetScale D_005D6120[];
extern NetOverlayEntry *D_005D9FC0[];
extern NetTextDraw gNetTextDraw;
#ifdef VERSION_F2
void LobbyPage_RequestReload(void);
void Screen_GfxReset(void); /* File 2's own routine here, not close_browser_and_restore_font */
#endif
#ifdef VERSION_F2
/* File 2 has a screen more (2) and screen 14 for File 1's 13. */
void start_game_start_screen();
void open_member_notice_screen();
void PlazaMenu_Return();
#endif
#ifdef VERSION_F2
/* File 2 has a fourth alignment. */
void draw_text_no_shadow(char *s);
#endif
#ifdef VERSION_F2
void draw_two_overlay_chains(void);
void Loading_DrawPicture(void);
#endif
#ifdef VERSION_F2
extern s8 D_0062E762[];
void ServerNotice_GetFirst(s32 *out);
#endif
#ifndef VERSION_F2
extern s8 D_0062EB7A[];
#endif
#ifdef VERSION_F2
extern char D_00636F70[];
extern char f2_D_005F1390[];
#endif
#ifdef VERSION_F2
char *func_001C1EF0(s32);
#endif
#ifdef VERSION_F2
void MemberPage_Open();
void UserSearch_OpenFromMenu();
void Mailbox_Open();
#endif
extern NetCamVec gCameraPos[], gCameraTarget[];

/* the lobby server's result record, passed by value to its callbacks (as lobby_b.h and lbnet.h have it) */
typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;

extern u8 *D_0023C050;          /* the soft keyboard (keyboard.h's SoftKeyboard; this file cannot include it) */
int cnLBS_Read_TopInformation();
void FrontEnd_OnAnswerSubStepOr7(CNET_RES res);   /* the answer to cnLBS_Read_TopInformation */
extern char D_002F87F0[];    /* the game's build date string */
extern char gAccountTexts[], D_008B5BC1[];
#ifdef VERSION_F2
extern u8 D_00672AB0[];
#endif


/* The start-up's login steps (LobbyLogin_RunStep, AccountChoice_RunStep, LoginFinish_RunStep) */
void CallBack_Event_Login(CNET_RES res);
void CallBack_Event_RoomCapacity(void);
void CallBack_Event_RoomProperty(void);
void flag_server_notice_1(CNET_RES res);
void flag_server_notice_2(CNET_RES res);
void capture_session_text_notice(CNET_RES res);
void mark_mode_five_session_notice_state_one(void);
void mark_mode5_notice_state2(CNET_RES res);
void latch_mode3_event(CNET_RES res);
void latch_mode_3_4_13_event(CNET_RES res);
void Annex_AddArrivingMember(NetResult r);
void RoomMember_Leave(NetResult res);
void ChatBinary_OnReceive(CNET_RES res);
void FrontEnd_OnAnswerSubStepOn(NetResult res);
void PersonalRecord_OnAnswer(NetResult res);
s32 dispatch_config_selection_modes(u8 *w);
u8 cnetGet_Login_NoOfUserAccount();
int cnetGet_Login_UserID(u8 i, char *d);
int cnetGet_Login_UserHandle(u8 i, char *d);
int cnetGet_Login_UserMiniData(u8 i, char *d);
void DeviceGetOptionalStatus(s16 *outVendor, s16 *outProduct, s16 *outKbReady, s16 *outSpeed);
s32 dispatch_contact_reconcile(void);
void init_handoff_frontend_14(void);
char *resolve_profile_record_name(s8 n);
s32 cnLBS_Read_PersonalRecord(u8 n, u8 *numbers, void (*cb)());
s32 async_request_begin(s32 base, void (*cb)());
void build_play_statistics();
s32 AvatarScene_StepStart();
extern u8 gMatchEntrySub[], D_008B9120[], D_008B9128[];
extern s16 gMatchEntryId[];
extern s8 gMatchEntryKind[];
#ifdef VERSION_F2
void RoomScreen_NoteUpdate(void);
void Chat_ShowPushedLine(NetResult res);
void func_0054CAC0(NetResult res);
void PlazaRecord_ReadPlayerCount(void);
void LobbyRecord_ReadPlayerCount(void);
void RoomRecord_ReadName(void);
void RoomRecord_ReadStatus(void);
void RoomRecord_ReadPlayerCount(void);
void RoomRecord_ReadPasswordInfo(void);
void PlazaScreen_TakeNotice(CNET_RES res);
void RoomMembers_TakeJoiner();
void RoomMembers_DropLeaver(NetResult res);
void RoomScreen_ReadJoinCount(void);
void copy_lobby_halfword(void);
void PlazaSettings_TakeChanged(NetResult res);
void BattleResult_RecordF2(void *arg);
extern s32 gMcsPeakQueueSize;
extern s32 gMcsSendPeaks[];
extern u8 D_0086BDF0[], D_0086BDF1[];   /* two bytes of the match information's answer (TakeMatchInfo) */
void Download_TakeFiles(NetResult res);
s32 read_boot_state_byte(void);
#include "net_level1_settings_f2_decls.h"
extern u8 D_0062FA30[];
#else
void ServerMessage_BlockOnScreens(void);
void Chat_FetchMessage(CNET_RES res);
void func_0054DA20(NetResult res);
void store_plaza_joined_users(void);
void store_lobby_joined_users(void);
void store_room_name(void);
void CallBack_Event_RoomStatus(void);
void store_room_joined_users(void);
void store_lobby_status(void);
void empty_registered_session_callback(void);
void Room_TakeJoiner();
void Room_RemoveLeaver(void);
void MatchEntry_ReadJoin(CNET_RES res);
void Annex_ReadPlayerCount(void);
void Download_TakeList(NetResult res);
void record_battle_result();
extern u8 D_0062FC28[];
#endif
extern s8 D_0062EB7E[];
int LobbyReq_ChatData(void *to, void *data, int n, void (*done)());
int cnLBS_Set_RoomProperty(int property, int cb);

#ifdef VERSION_F2
extern void *D_005DBD90[];             /* the ID and handle windows' text items, by window kind */
extern char **D_005DCDE8[], **D_005DCD80[], **D_005DCDEC[];
extern char f2_D_005F1268[];
#endif
extern char D_005FFF42[];

#endif

#else
/* BOTH GAMES | include > online_front_end_small_externs.h */
#ifndef ONLINE_FRONT_END_SMALL_EXTERNS_H
#define ONLINE_FRONT_END_SMALL_EXTERNS_H

#include "common.h"
#include "netwk_arealist.h"
#include "model.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_config_list.h"

void clear_fade_work(void);
extern s32 D_0062EB74[];
extern s8 gNetBlackOverlay[];
extern u8 gLobbyRecord[];
extern s32 D_005D6080[];
void hk_get_key_state(u8 *);
s32 stop_stream_channel(s32);
extern u8 gNetUsbKey[];
void cnLBS_Init_LobbyBgProcess(void);
void cnLBS_Init_LobbyBgBurstProcess(void);
void flCalcTransSI();
extern u8 D_005D62E8[];
void Avatar_HoldAction();
s32 query_stream_channel(s32, s32);
s32 start_ADXT_archive_member(s32, s32, s32);
void LobbyConnect_Reset(void);
s32 poll_lobby_connect(void);
void arm_screen_state1_mode7(void);
s32 reset_net_session_state(void);
s32 cnLBS_RecvData(s32);
void FrontEnd_RunSecondScreen();
void run_lobby_subscreen();
void dispatch_joined_room_modes();
void FrontMenu_Run();
void run_game_start_screen();
void dispatch_handoff_frontend();
void route_connection_ended_steps();
void run_member_notice();
void enter_lobby_levels();
void service_auto_room_flow();
void init_auto_frontend_mode12(void);
void FrontEnd_RestartSecondScreen(void);
void CharList_RunTask();
void init_auto_frontend_mode13();
void FrontEnd_GoToScreen10(u8 *w);
s32 CharSelect_Step(void);
void CharSelect_Init(void);
void DemoWork_Setup(s32);
s32 func_005D4A70(void);
extern WidgetDef D_005D60F0[];
extern s8 D_23B3F8[4];
extern s16 D_23B400[4];
extern s16 D_0023B3F0[4];
/* The front end's overlay dialog, while one is queued at 0xB57C and the screen allows it: runs it by its state
0xB88E; 1 while it is up. */
extern s8 D_0062E6CE[][2];
extern char D_005ED620[];
extern char D_005ED638[];
extern char **D_005DE2D8[];
extern char **D_005DE1F4[];
/* The overlay dialog's confirm step: on button 0x20 (sound 1) waits six frames, then calls cnLBS_AnswerAdminMessage and
moves the dialog on. */
extern char D_005ED640[];
void start_game_start_screen();
void open_member_notice_screen();
extern u16 D_0023C038;
extern u16 D_0023C03A;
extern u16 D_0023C03C;
extern u16 D_0023C03E;
extern u16 gListCursorDelay;
extern char D_005ED6F0[];
void copy_mapped_input_to_actor();
void Avatar_StickToButtons();
void AvatarGrid_SlideStep(f32 *, f32 *, f32 *, s32);
void Avatar_UpdateHangingBones();
extern f32 D_005D6180[];
void Avatar_ShowTextLines();
void Avatar_WalkToPlace();
void Avatar_RunMotionEvents(u8 *);
s32 resolve_current_selection_entry(s8 i);
void SubMenu_BuildWidgets(u8 *w);
u8 read_session_selection_count(s32 i);
void latch_anim_target_frame_cross(u8 *o, f32 a);
void play_random_sound_at_frame(s32 n, u8 *o);
void Mtx_RotAngles();
s32 Anim_PoseLayer(FlBone *root, f32 frame, u16 id); /* match: frame before layer, as the original's callers saw it */
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 flBlendMotionEx(FlBone *anim, FlBone *other, u16 layer, f32 w, f32 inv);
s32 flSetMotionEx(FlBone *anim, s32 id, u16 layer);
s32 find_and_clear_animation_track_links(FlBone *anim, u16 layer);
f32 flGetMotionSetTime(s32 motion);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flArcTan2(f32 y, f32 x);
extern s16 D_005D6300[];
extern char **D_005DE244[];
void LobbyLights_PickTwo(u8 *, u32);
extern s8 D_0062E67A[];
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
s32 Sprite2D_DrawTexRectGame();
s32 flExecuteClay(u32 n, s32 unused);
void replace_lobby_room_texture_key(s32, s32, s32);
void AvatarScene_LoadLights();
void AvatarScene_LoadFog();
void initialize_model_part_record_arena(s32);
void reset_packet_groups_in_use(void);
void reset_memory_handles_in_use(void);
void zero_motion_stores_reset_id_map(void);
void NodeBlocks_Reset(void);
void Materials_Clear(void);
void Camera_SetDefaults(void);
extern f32 D_00306380[];
extern char D_005ED8C0[];
void load_texture_list_file(u32 arg, s32 id);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);
void Loading_Request(void);
void Avatar_LoadModelFile();
extern char D_005ED8F0[];
extern char D_005ED910[];
extern char D_005ED930[];
extern char D_005ED950[];
void AvatarScene_MoveDebugCamera(void);
void Camera_MoveAndAim(void);
void Camera_SendToRenderer(void);
f32 flCos(f32 x);
void LobbyLogin_RunStep();
void LoginWarning_RunStep();
void LobbyPatch_RunStep();
void AccountChoice_RunStep();
void TopInfo_StepNotice();
void LoginFinish_RunStep();
void save_personal_data_and_load_dictionary();
void cnLbc_Init_NgServerId(void);
extern char D_0062E124[];
extern NetMenuPos D_005DE4F0[];
extern f32 D_005DE510[][2];
extern f32 D_005DE514[][2];
extern u8 D_0062E66F[];
extern char D_005F2AF0[];
extern u8 D_005FFF94[];
extern u8 D_00639AC7[];
extern u16 D_005DF1B0[];
extern s16 D_0023B58C[2];
extern f32 D_00239EB4;
void Han2zen(char *, char *);
void sk_yn_kigou_func();
void hk_kbd_input_sub(u8 *);
void cmd_kakutei_all(void);
extern f32 D_005D61A0[];
void set_screen_page_1();
void reset_frontend_phases_and_set_mode_two();
void FrontEnd_SetMode3();
void set_screen_page_6();
void set_screen_page_7();
extern s32 D_005DF1A0[][2];
extern s8 D_0062E670[];
extern s8 D_0062E65F[];
extern s16 D_005D6320[];
extern u8 D_005DE560[];
extern f32 D_005DE570[];
extern u8 D_0064AA00[];
extern s32 gScreenWorkMem[];
extern s8 gLobbyScreenStep[];
extern s32 gNetPad[];
extern s32 D_0062EB70[];
void *memcpy(void *, const void *, u32);
extern s8 D_0023C290;
extern s8 gBrowserLeaving;
void SoftKeyboard_exit(void);
void set_second_font_color(u32);
void set_font_glyph_sizes(u32 size, u32 height);
extern u8 *D_0062EAFC[];
extern u8 D_005DB040[][24];
void FlushCache(s32);
extern u8 gNetFrontServerMessage[];
extern s8 gBrowserTopMode;
void Movie_EndAndLoadFont(void);
void Browser_SetWorkArea();
s32 AskRom_SetDictionary(s32, s32);
s32 rescache_lookup_current(s32);
s32 flReloadTexture(s32 n, s32 *handles);
extern u8 gAvatarMotions[][0x1F44];
s32 cnetGet_Room_LastRecvNumber(u16 *);
s32 cnLBS_Get_RoomPasswordInfo(s32, u8*);
void enter_screen_mode(s32);
void create_predefined_modal_text_callback();
extern s8 gNetFront[];
void Loading_DrawPictureThrice(void);
void Lobby_LoadFontAndDictionary(void);
void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*)(void));
void func_0059A980(void);
void cpn_GetCNData(void);
void AccountScreens_Restart(void);
extern s8 gNetFrontStep3[];
extern u8 gNetFrontAwaitedRequest[];
extern u8 gNetFrontServerMessage[];
s32 Cnet_GetPlazaCount(u16 *count);
void Movie_PlaySmallLoop(void);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_PlazaEntry(u16 id, void (*done)());
void configure_stream_channel_level_ramp(s32, s32, s32);
void set_active_font_render_flag(s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_three_stream_channels(void);
void load_named_assets_pair(void);
void Movie_PlaySmallLoop(void);
void Movie_EndAndLoadFont(void);
void request_bank12_sound_by_event(s32);
void stop_three_stream_channels(void);
void load_named_assets_pair(void);
void Movie_PlaySmallLoop(void);
void Movie_EndAndLoadFont(void);
extern u8 *D_005D60E0[];
extern char D_005ED630[];
void cnLBS_AnswerAdminMessage(void);
void Lobby_GetTimeLimit(s32 *);
void set_active_font_draw_order_second_entry(s32);
void set_active_font_cursor_xy_second_entry(s32, s32);
void draw_text_no_shadow(char *);
extern u8 D_0062DCE8[];
extern u8 gNetUsbMods[];
void request_bank12_sound_by_event(s32);
void request_bank12_sound_by_event(s32);
extern s32 gNetPadPressed[];
void request_bank12_sound_by_event(s32);
void request_bank12_sound_by_event(s32);
void enter_screen_mode(s32);
void DispSoftkeyboard(s32 mode);
extern u8 gMaterials[][0x4C];
extern int gOptionsWorkMemory[];
extern u8 gLobbyEntryKind[];
void request_bank12_sound_by_event(s32);
void request_bank12_sound_by_event(s32);
void enter_screen_mode(s32 mode);
extern u8 gAccountList[];
extern u8 D_0062E680[];
extern s32 *D_005DE180[];
extern s8 D_0062E673[];
extern NetListLine *D_005DDBD0[];
extern s8 gLobbyCount[];
extern s8 D_0062E673[];
extern s8 D_0062E673[];
extern u8 D_008B90AC[];
extern u8 D_00306645[];
s32 get_selected_room_field(s32 field);
extern s8 D_0062E673[];
extern s8 gLobbyCount[];
extern void *D_005DDFF0[];
extern void *D_005DE030[][2];
extern u8 CNFile[], tmp_friend_data[], Friend_data[];
extern s8 gNetBlackOverlay[];
/* the message box's answer and its flag: volatile, as File 1's lobby_events_f1_decls.h has them (the box's own
   step writes them while the caller waits on them) */
extern volatile s8 gModalCloseId[], D_0062E66E[];
extern u8 D_0062DCE8[], gAnnexPlayerCount[], softkeyboard[];
extern s8 gNetFront[], gNetFrontStep[];
extern s32 gOptionsWorkMemory[], gScreenWorkMem[];
extern s32 gNetPadPressed[], gNetPadRepeat[];
extern s8 gNetFront[], gServerMessageBlocked[], gServerNoticeFlag[];
extern u8 D_006397AC[], D_006397AD[], D_006397BE[];
extern s8 gNetFront[], gServerNoticeFlag[], D_0062E688[];
extern u8 gPlazaList[], gLobbyList[], PlazaInfo[];
extern s8 gNetFront[], gServerMessageBlocked[], D_0062E689[], gNetFrontStep2[], D_0062EBA9[];
extern u8 D_0062E682[], D_0062E684[];
extern s32 D_0062EB70[], D_0062EB74[];
extern s8 gLobbyScreenStep[], gNetFront[];
/* The plaza list's reply: on success reads the count and each plaza's status and name into gPlazaList (0x15C bytes
each); on failure keeps the server's message. */
extern u8 ClassInfo_by39[], gLobbyArea[], gLobbyFloor[];
extern char gBrowserStartUrl[], D_005ED4F0[];
extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern char D_005ED648[], D_005ED658[], D_005ED660[], D_005ED670[], D_005ED678[], D_005ED688[], D_005ED690[],
D_005ED6B0[], D_005ED6D0[];
extern s32 gNetPadPressed[], gNetPadRepeat[];
extern char D_005ED820[], D_005ED828[], D_005ED830[];
extern char D_005F2818[], D_005F2820[];
extern WidgetDef *D_005DE3F0[], *D_005DE4C0[];
extern s8 gNetFrontStep3[], gNetFrontStep2[];
extern u8 gNetFrontServerMessage[], D_00633E24[];
extern WidgetDef *D_005DE9C0[], *D_005DF000[];
extern s8 D_0062E677[], D_0062E676[];
extern s8 D_0062E674[];
extern u8 D_0062DCC2[], D_0062EB05[], D_0062EB07[], D_0062EB08[];
extern f32 kTwoPi;
f32 flSin(f32 x);
extern NetMenuPos D_0023B590[2], D_0023B598[2];
extern char D_005F2B30[], D_005F2B38[];
#ifdef VERSION_F2
void Lobby_StepEnterLevels(NetF2Work *w);
#endif
#ifdef VERSION_F2
extern s8 D_0062E237[];
#endif
#ifdef VERSION_F2
void PlazaList_RunStep(s32 w);
void RoomScreen_Run(u8 *w);
s32 DownloadDialog_Run();
s32 NoticeDialog_Run();
void tick_minute_flag(u8 *w);
void FriendTimers_CountDown(void);
#endif
#ifdef VERSION_F2
void PlazaScreen_Open(void);
#endif
#ifdef VERSION_F2
int sceUsbKbSetRepeat();
int sceUsbKbClearRbuf();
#endif
typedef struct { f32 x, y, z; } NetCamVec;
typedef struct NetCamSpot {
NetCamVec unk0;
NetCamVec unkC;
s16 unk18;
s16 unk1A;
s16 unk1C;
s16 unk1E;
f32 unk20;
} NetCamSpot;
typedef struct { s16 unk0; u8 unk2[2]; f32 unk4[3]; f32 unk10; } NetArea;
typedef struct { f32 x, y, z; } NetScale;
typedef struct {
u8 more;
u8 tex;
u16 flags;
s16 x;
s16 y;
s16 w;
s16 h;
s16 u;
s16 v;
s16 uw;
s16 vh;
} NetOverlayEntry;
typedef struct {
f32 x;
f32 y;
f32 unk8;
f32 curX;
f32 curY;
s32 unk14;
s32 unk18;
u8 *text;
u8 unk20;
u8 end;
u8 unk22[2];
u16 count;
u8 unk26;
} NetTextDraw;
extern NetScale D_005D6120[];
extern NetOverlayEntry *D_005D9FC0[];
extern NetTextDraw gNetTextDraw;
#ifdef VERSION_F2
void LobbyPage_RequestReload(void);
void Screen_GfxReset(void); /* File 2's own routine here, not close_browser_and_restore_font */
#endif
#ifdef VERSION_F2
/* File 2 has a screen more (2) and screen 14 for File 1's 13. */
void start_game_start_screen();
void open_member_notice_screen();
void PlazaMenu_Return();
#endif
#ifdef VERSION_F2
/* File 2 has a fourth alignment. */
void draw_text_no_shadow(char *s);
#endif
#ifdef VERSION_F2
void draw_two_overlay_chains(void);
void Loading_DrawPicture(void);
#endif
#ifdef VERSION_F2
extern s8 D_0062E762[];
void ServerNotice_GetFirst(s32 *out);
#endif
#ifndef VERSION_F2
extern s8 D_0062EB7A[];
#endif
#ifdef VERSION_F2
extern char D_00636F70[];
extern char f2_D_005F1390[];
#endif
#ifdef VERSION_F2
char *func_001C1EF0(s32);
#endif
#ifdef VERSION_F2
void MemberPage_Open();
void UserSearch_OpenFromMenu();
void Mailbox_Open();
#endif
extern NetCamVec gCameraPos[], gCameraTarget[];

/* the lobby server's result record, passed by value to its callbacks (as lobby_b.h and lbnet.h have it) */
typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;

extern u8 *lpSKey;          /* the soft keyboard (keyboard.h's SoftKeyboard; this file cannot include it) */
int cnLBS_Read_TopInformation();
void FrontEnd_OnAnswerSubStepOr7(CNET_RES res);   /* the answer to cnLBS_Read_TopInformation */
extern char D_002F87F0[];    /* the game's build date string */
extern char gAccountTexts[], D_008B5BC1[];
#ifdef VERSION_F2
extern u8 D_00672AB0[];
#endif


/* The start-up's login steps (LobbyLogin_RunStep, AccountChoice_RunStep, LoginFinish_RunStep) */
void CallBack_Event_Login(CNET_RES res);
void CallBack_Event_RoomCapacity(void);
void CallBack_Event_RoomProperty(void);
void flag_server_notice_1(CNET_RES res);
void flag_server_notice_2(CNET_RES res);
void capture_session_text_notice(CNET_RES res);
void mark_mode_five_session_notice_state_one(void);
void mark_mode5_notice_state2(CNET_RES res);
void latch_mode3_event(CNET_RES res);
void latch_mode_3_4_13_event(CNET_RES res);
void Room_OtherLeftCallback(NetResult r);
void RoomMember_Leave(NetResult res);
void ChatBinary_OnReceive(CNET_RES res);
void FrontEnd_OnAnswerSubStepOn(NetResult res);
void PersonalRecord_OnAnswer(NetResult res);
s32 dispatch_config_selection_modes(u8 *w);
u8 cnetGet_Login_NoOfUserAccount();
int cnetGet_Login_UserID(u8 i, char *d);
int cnetGet_Login_UserHandle(u8 i, char *d);
int cnetGet_Login_UserMiniData(u8 i, char *d);
void DeviceGetOptionalStatus(s16 *outVendor, s16 *outProduct, s16 *outKbReady, s16 *outSpeed);
s32 dispatch_contact_reconcile(void);
void init_handoff_frontend_14(void);
char *resolve_profile_record_name(s8 n);
s32 cnLBS_Read_PersonalRecord(u8 n, u8 *numbers, void (*cb)());
s32 async_request_begin(s32 base, void (*cb)());
void build_play_statistics();
s32 AvatarScene_StepStart();
extern u8 D_008B90A7[], D_008B9120[], D_008B9128[];
extern s16 D_008B90A8[];
extern s8 D_008B90AA[];
#ifdef VERSION_F2
void RoomScreen_NoteUpdate(void);
void Chat_ShowPushedLine(NetResult res);
void func_0054CAC0(NetResult res);
void PlazaRecord_ReadPlayerCount(void);
void LobbyRecord_ReadPlayerCount(void);
void RoomRecord_ReadName(void);
void RoomRecord_ReadStatus(void);
void RoomRecord_ReadPlayerCount(void);
void RoomRecord_ReadPasswordInfo(void);
void PlazaScreen_TakeNotice(CNET_RES res);
void RoomMembers_TakeJoiner();
void RoomMembers_DropLeaver(NetResult res);
void RoomScreen_ReadJoinCount(void);
void copy_lobby_halfword(void);
void PlazaSettings_TakeChanged(NetResult res);
void BattleResult_RecordF2(void *arg);
extern s32 gMcsPeakQueueSize;
extern s32 gMcsSendPeaks[];
extern u8 D_0086BDF0[], D_0086BDF1[];   /* two bytes of the match information's answer (TakeMatchInfo) */
void Download_TakeFiles(NetResult res);
s32 read_boot_state_byte(void);
#include "net_level1_settings_f2_decls.h"
extern u8 D_0062FA30[];
#else
void ServerMessage_BlockOnScreens(void);
void Chat_FetchMessage(CNET_RES res);
void func_0054DA20(NetResult res);
void store_plaza_joined_users(void);
void store_lobby_joined_users(void);
void store_room_name(void);
void CallBack_Event_RoomStatus(void);
void store_room_joined_users(void);
void store_lobby_status(void);
void empty_registered_session_callback(void);
void Room_TakeJoiner();
void Room_RemoveLeaver(void);
void MatchEntry_ReadJoin(CNET_RES res);
void Annex_ReadPlayerCount(void);
void Download_TakeList(NetResult res);
void record_battle_result();
extern u8 D_0062FC28[];
#endif
extern s8 D_0062EB7E[];
int LobbyReq_ChatData(void *to, void *data, int n, void (*done)());
int cnLBS_Set_RoomProperty(int property, int cb);

#ifdef VERSION_F2
extern void *D_005DBD90[];             /* the ID and handle windows' text items, by window kind */
extern char **D_005DCDE8[], **D_005DCD80[], **D_005DCDEC[];
extern char f2_D_005F1268[];
#endif
extern char D_005FFF42[];

#endif

#endif
