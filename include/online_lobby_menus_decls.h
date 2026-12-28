/* BOTH GAMES | include > online_lobby_menus_decls.h */
#ifndef ONLINE_LOBBY_MENUS_DECLS_H
#define ONLINE_LOBBY_MENUS_DECLS_H

#include "common.h"
#include "netwk_ver.h"
#include "netwk_list_scroll.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "sprite2d.h"

extern char D_0062E124[];
extern u8 D_0062E66E[], D_0062E66F[];
extern s8 D_0062E67A[];
s32 DownloadDialog_Run(NetF2Work *w);
void Lobby_ClearFrameCallbacksF2(void);
void FriendData_CopyToTemp(void);
void FrontEnd_ClearFlags(void);
void FrontEnd_LoadAssets(void);
void FrontEnd_OpenGameStart(void);
void FrontEnd_Restart(void);
void FrontEnd_Setup(void);
void Lb_eat_to_eat(void);
void LobbyPage_RequestReload(void);
void Lobby_DrawTextAlignedPlain(s32 x, s32 y, u8 align, char *s);
void Lobby_InitKeyboard(void);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
void Lobby_RunFrontEnd(void);
#else
s32 Lobby_RunFrontEnd(void);
#endif
void MenuScreen_Open(NetF2Work *work);
void Message_StripTags(char *src, char *dst);
void NetScreens_LoadTextures(s32 *a, s32 *b);
s32 NoticeDialog_Run(NetF2Work *w);
void Lobby_RunTaskFrame(void);
void Screen_BuildWidgets(void *unused, s32 kind);
void ServerMessageBox_Run(u8 *w);
void TextLine_Draw(NetWidget *widget);
void activate_lobby_avatar_slot(s32 slot, s32 id, u8 state);
s32 add_name_to_first_free_slot(char (*tbl)[NET_FRIEND_SIZE], const char *name);
void apply_option_flags(void);
void change_avatar_anim_default(u8 *o, s32 mot);
s8 classify_member_field(u8 *w, u8 *limits, s8 n, s8 mode);
void Lobby_ClearFrameCallbacks(void);
void clear_lobby_avatar(s32 which, s32 kind);
void clear_lobby_avatar_slots(void);
void copy_temp_friends_to_cnfile(void);
void create_avatar_hold_task(void);
void create_modal_with_payload(s32 kind, void *arg, void *obj);
void create_overlay_draw_item_26(); /* match: no prototype: MatchStart_Run passes an argument it ignores */
void create_overlay_layout_lists(s8 id);
void create_progress_overlay(s32 total);
void do_nothing_a(void);
void draw_caption_text(u8 table, u8 place, u8 index);
void draw_two_overlay_chains(void);
void eft26_e(void);
void enter_lobby_screen_mode_4(void);
void LobbyServer_ConnectStep(void);
void FrontEnd_Reset(void);
void Lobby_LoadFontAndDictionary(void);
void FrontEnd_RunFrameTask(void);
void FrontEnd_RunFrame(void);
void FrontEnd_RunFirstStep(u8 *o);
int LobbyPage_RunBrowserStep(u8 *o);
void FriendBuffer_Clear(void);
s32 Cursor_NavRepeat(s8 *cursor, s8 max, s32 which);
s32 Cursor_NavRepeatKeyboard(s8 *cursor, s8 max, s32 which);
void func_00546CA0(NetWidget *w);
void Backdrop_Scroll(NetWidget *w);
void LobbyAvatars_ReleaseMotions(void);
void func_00548CD0(void);   /* the same function as main calls it: main's symbol list cannot name a NETWK.BIN address */
void Menu_SetUpBackdropWidgets(void);
void LobbyCamera_LoadSpot(); /* match: no prototype: MatchStart_Run passes an argument it ignores */
void Widget_ScrollTexture(NetWidget *w);
void Lobby_PlayMusic(void);
void func_005AF620(NetF2Work *w);
void func_005AF780(NetF2Work *w);
s32 FrontMenu_NextState(s32 a0, u8 *o);
void Screen_MakeKindWidgets(s32 unused, s32 kind);
void FrontEnd_GoToScreen10(u8 *o);
void QuickEntry_Enter(u8 *b);
void MatchStart_Run(NetFrontWork *w);
void PlazaList_OnResult(NetResult res);
void PlazaListShort_OnResult(NetResult res);
void RoomLeave_OnResult(NetResult res);
void RoomMembers_TakeAllRooms(NetResult res);
void RoomMembers_TakeAnswer(NetResult res);
void MatchEntry_TakeJoinAnswer(NetResult res);
void func_005D3450(NetResult res);
void DemoWork_Setup(s32 v);
s32 func_005D4A70(void);
void Account_SaveChanged(void);
void gs_free_texture_handle(s32 handle);
void init_auto_frontend_mode12(void);
void init_auto_frontend_mode13(void);
void init_auto_room_exit(s8 *w, s32 reopen);
void init_lobby_avatar_workspace(void);
void PlazaList_Request(s8 *w);
s32 is_typing_key_pressed(void);
void latch_anim_target_frame_cross(u8 *o, f32 a);
void leave_joined_room_after_fade(NetFrontWork *w);
void load_avatar_model_resources(u8 *w);
s32 load_lobby_dictionary_into_workspace(void);
void load_mp80_motion_table(u8 *w);
void load_single_resource(void);
void Menu_State3Step(void);
void on_match_entry_answer(NetResult res);
void on_room_entry_answer(NetResult res);
void on_user_mini_data_answer(NetResult res);
void play_actor_sound_unless_dialog(s32 a0, u8 *a1);
void populate_lobby_keyboard_snapshot_adapter(void);
s32 FriendList_SaveStep(s32 unused, s8 *state);
void progress_gauge_advance(void);
void progress_gauge_dismiss(void);
s32 read_boot_state_byte(void);
s8 read_profile_record_byte_two_when_valid(s8 i);
void LobbyList_Step(s8 *w);
void request_net_menu_sound_0a(void);
void request_net_menu_sound_2a(void);
void request_net_menu_sound_2b(void);
void request_network_menu_sound_event_one(void);
void request_network_menu_sound_event_three(void);
void reset_screen_object_and_close_keyboard(u8 *o);
s32 resolve_session_profile_blob_workspace(void);
void restore_friends_from_temp(void);
void Screen_GfxReset(void);
void set_avatar_action(s8 *w, s32 kind);
void set_lobby_text_colour(s32 kind);
void set_text_cell_20(void);
s32 show_notice_one_second(s32 unused, s8 *state);
void skip_net_frontend_audio_init(void);
void spawn_clock_widget(void);
void start_music_if_idle(s32 a0);
void tick_minute_flag(NetF2Work *w);
void ui_alloc_render_record(s32 target, s8 channel);
void ui_task_anim_reset(NetWidget *widget);
void update_lobby_avatars(void);
void Widget_CbRowHighlight(NetWidget *w);
s32 Widget_ChannelMatches(u8 *o);
void Caption_Spawn(s32, s32, void *);
s32 show_notice_then_finish();
s32 FriendList_ScanPlayers();
s32 FriendList_MergeFound();
void load_named_assets_pair(void);
void clear_frame_callbacks(void);
extern s8 gLobbyScreenStep[];
extern s32 gNetPadPressed[];
s32 cnLBS_Get_FileDownloadInfo();
void flSetRenderState(s32 cmd, u32 arg);
void clear_overlay_callback_pool(void);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
s32 input_pressed(s32);
void Caption_Spawn(s32, s32, void *);
void clear_overlay_callback_pool(void);
void release_selection_textures(s32 n);
extern s8 D_0062E238[];
void Room_RequestLists(void);
s32 is_fade_idle(void);
void clear_task_busy_flag(u8 *);
void set_blend_mode(s32 a, s32 b);
void begin_render_pass_once(void);
void flSetRenderState(s32 cmd, u32 arg);
extern u8 D_002F88B8[];
extern u8 D_002F88B3[];
void AreaFade_Start(s32);
void release_common_ui_keys_1_to_6(void);
void Fade_ResetAll(void);
extern const char D_005FEBF8[];
s32 SaveNetFileBr(void);
extern u8 gFoundFriends[];
extern char D_008B9120[];
void Loading_DrawPicture(void);

void Sprite_DrawScaledAlt(Sprite2D *s, s32 z); /* countdown_and_sprites.c */

#endif
