#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > engine_not_sorted_yet_decls.h */
#ifndef ENGINE_NOT_SORTED_YET_DECLS_H
#define ENGINE_NOT_SORTED_YET_DECLS_H

#include "common.h"
#include "model.h"

void Actor_PlayKindSound(u8 *obj, s32 kind, s32 part);
s32 Profile_DecodeInPlace(u8 *buf, s32 len, s32 mode);
void build_update_patch_buffers_once(void);
s32 check_first_pad_ready(void);
void clear_four_option_pairs(void);
void copy_game_state_from_block(s32 arg0);
s32 count_text_cells_by_encoding(u8 *str);
void draw_brightness_overlay(void);
void draw_fullscreen_fade_rect(void);
void draw_screen_effects_f2(void);
void draw_text_list_fixed_lines(void);
void draw_transition_panel_10(void);
void encode_profile_container(u8 *buf, s32 len, s32 mode);
void RoomSounds_EndAndClearF2(void);
void CollectionSlot_Clear(char *p);
void f2_func_001B29F0(void);
void forward_analog_select_switch(s32 on);
void free_image_buffer(void);
void func_001A0990(s32 x);
s32 func_001A8A90(void);
void func_001AC0C0(void);
void func_001AC0E0(void);
s32 func_001AC9C0(void);
void func_001AEDF0(void);
void Options_SetFrameWait(s32 frames);
u8 func_001B0420(void);
void func_001B3450(void);
void func_001B3800(void);
void func_001B3810(void);
void func_001B7A80(void);
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2);
void func_001BA950(void);
void DataCheck_Reset(void);
char **QuitConfirm_GetText(void);
char **SaveConfirm_GetText(void);
void func_001C2920(void);
void TimedText_Update(void);
void Ending_Start(s32 arg0);
s32 Scenario_IsSpecial(s32 n);
void Save_GetTallyPercents(u8 player, u8 *out);
extern char gCardPathFmt[];
char **get_brightness_screen_text(void);
s32 get_character_log_achievement_text(void);
s32 get_character_log_battle_text(void);
s32 get_character_log_menu_text(void);
s32 get_character_log_scenario_text(void);
char **get_character_log_sp_item_text(void);
s32 get_hdd_settings_text(void);
char *get_message_string_second(s32 arg0);
char *get_message_table_entry_text(s32 arg0);
s32 get_options_menu_text(void);
s32 get_save_load_settings_text(void);
s32 get_screen_adjust_text(void);
char **get_sound_settings_text(void);
s32 get_stage_list_value(char *name);
char ** get_violence_warning_text(void);
void load_character_voice_bank(u8 *obj);
void load_cockpit_pictures(void);
void load_overlay_4_or_6(s32 a);
void load_select_pictures(s32 unused, s32 *entries);
void load_update_patches_from_block(char *base);
void WeaponSound_LoadBank(u8 *obj);
void merge_save_flags_into_game_state(s32 block);
s32 open_archive_member_by_name(s32 arg0, s32 arg1);
s32 play_sound_table_entry(s32 a, s32 b);
void register_lobby_texture_slots(void);
void release_all_motion_resources(void);
void release_list_channels_and_flush(void);
void release_list_screen_assets(void);
void release_room_resources(void);
void request_bank0_event_sound(s32 flag, s32 unused, u8 who);
void request_voice_member(s32 id, s32 n);
void reset_data_check_state(void);
void reset_session_state(void);
void reset_update_patch_pointers(void);
void restore_saved_options_from_block(s32 arg0);
void run_movie_step_if_mode_one(void);
s32 save_layer_pose(FlBone *n, u16 id);
void set_alpha_render_state_two(void);
void set_frame_wait(s32 x);
void set_new_game_flags(void);
void set_starting_flag_bits(void);
void set_text_no_shadow(s32 noShadow);
void signal_semaphore_from_interrupt(s32 sema);
s32 start_object_stream(u8 *o, s32 ch, s32 id);
void start_timed_text(s32 n);
void start_voice_member_5_stream(s32 a, s32 b);
s32 step_dnas_data_check(u8 *src, u8 *work, s32 desc);

#endif
#else
/* BOTH GAMES | include > engine_not_sorted_yet_decls.h */
#ifndef ENGINE_NOT_SORTED_YET_DECLS_H
#define ENGINE_NOT_SORTED_YET_DECLS_H

#include "common.h"
#include "model.h"

void Actor_PlayKindSound(u8 *obj, s32 kind, s32 part);
s32 Profile_DecodeInPlace(u8 *buf, s32 len, s32 mode);
void build_update_patch_buffers_once(void);
s32 check_first_pad_ready(void);
void clear_four_option_pairs(void);
void copy_game_state_from_block(s32 arg0);
s32 count_text_cells_by_encoding(u8 *str);
void draw_brightness_overlay(void);
void draw_fullscreen_fade_rect(void);
void draw_screen_effects_f2(void);
void draw_text_list_fixed_lines(void);
void draw_transition_panel_10(void);
void encode_profile_container(u8 *buf, s32 len, s32 mode);
void end_room_sounds_and_clear_twin(void);
void f2_func_001B1E30(char *p);
void f2_func_001B29F0(void);
void forward_analog_select_switch(s32 on);
void free_image_buffer(void);
void func_001A0990(s32 x);
s32 func_001A8A90(void);
void func_001AC0C0(void);
void func_001AC0E0(void);
s32 func_001AC9C0(void);
void func_001AEDF0(void);
void Options_SetFrameWait(s32 frames);
u8 func_001B0420(void);
void func_001B3450(void);
void func_001B3800(void);
void func_001B3810(void);
void func_001B7A80(void);
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2);
void func_001BA950(void);
void DataCheck_Reset(void);
char **QuitConfirm_GetText(void);
char **SaveConfirm_GetText(void);
void func_001C2920(void);
void TimedText_Update(void);
void Ending_Start(s32 arg0);
s32 func_0034E530(s32 n);
void Save_GetTallyPercents(u8 player, u8 *out);
extern char gCardPathFmt[];
char **get_brightness_screen_text(void);
s32 get_character_log_achievement_text(void);
s32 get_character_log_battle_text(void);
s32 get_character_log_menu_text(void);
s32 get_character_log_scenario_text(void);
char **get_character_log_sp_item_text(void);
s32 get_hdd_settings_text(void);
char *get_message_string_second(s32 arg0);
char *get_message_table_entry_text(s32 arg0);
s32 get_options_menu_text(void);
s32 get_save_load_settings_text(void);
s32 get_screen_adjust_text(void);
char **get_sound_settings_text(void);
s32 get_stage_list_value(char *name);
char ** get_violence_warning_text(void);
void load_character_voice_bank(u8 *obj);
void load_cockpit_pictures(void);
void load_overlay_4_or_6(s32 a);
void load_select_pictures(s32 unused, s32 *entries);
void load_update_patches_from_block(char *base);
void load_weapon_sound_bank(u8 *obj);
void merge_save_flags_into_game_state(s32 block);
s32 open_archive_member_by_name(s32 arg0, s32 arg1);
s32 play_sound_table_entry(s32 a, s32 b);
void register_lobby_texture_slots(void);
void release_all_motion_resources(void);
void release_list_channels_and_flush(void);
void release_list_screen_assets(void);
void release_room_resources(void);
void request_bank0_event_sound(s32 flag, s32 unused, u8 who);
void request_voice_member(s32 id, s32 n);
void reset_data_check_state(void);
void reset_session_state(void);
void reset_update_patch_pointers(void);
void restore_saved_options_from_block(s32 arg0);
void run_movie_step_if_mode_one(void);
s32 save_layer_pose(FlBone *n, u16 id);
void set_alpha_render_state_two(void);
void set_frame_wait(s32 x);
void set_new_game_flags(void);
void set_starting_flag_bits(void);
void set_text_no_shadow(s32 noShadow);
void signal_semaphore_from_interrupt(s32 sema);
s32 start_object_stream(u8 *o, s32 ch, s32 id);
void start_timed_text(s32 n);
void start_voice_member_5_stream(s32 a, s32 b);
s32 step_dnas_data_check(u8 *src, u8 *work, s32 desc);

#endif
#endif
