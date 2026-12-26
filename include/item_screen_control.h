#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > item_screen_control.h */
#ifndef ITEM_SCREEN_CONTROL_H
#define ITEM_SCREEN_CONTROL_H

#include "common.h"
#include "object.h"
#include "inventory_ui_screen.h"
#include "menus_inventory_map_and_files_types.h"

/* Where the item screen's cursors are. */
typedef struct {
    u8 item;            /* 0x00: the item */
    u8 action;          /* 0x01: what is done with it */
    u8 target;          /* 0x02: the other item */
    u8 unk3;
    u8 depth;           /* 0x04: how many lists are open: 0 closed, 1 the items, 2 an action's own */
    u8 unk5;            /* 0x05 */
    u8 unk6[2];
    u8 kinds[8];        /* 0x08: of each action in the list, what kind it is */
} ItemCursor;

extern ItemCursor D_00389740;

extern u8 D_00720B82[];
extern u8 D_00720BA3[];
extern u8 D_00723F94[];
extern InvCell *D_00720B88[];
extern DrawObjFull gPlayers[8];

s32 run_item_confirm_screen_a(Menu *menu, Choice *c);
s32 run_item_confirm_screen_b(Menu *menu, Choice *c);
s32 run_room_item_take_request(Menu *menu, Choice *c);
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(DrawObjFull *c, s32 which);
u8 dispatch_selected_inventory_command(DrawObjFull *c);
void move_item_cursor(Menu *menu, s32 count, u8 *cursor);
s32 move_bounded_byte_cursor(Menu *menu, u8 *cur, s32 limit);
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second);
u8 run_item_action_handler(s32 i, DrawObjFull *o, u8 *a);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void Char_TidyItems(DrawObjFull *o);
void mark_own_items_changed(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void clear_item_message(void);
char *get_inventory_action_help_text_unchecked(s32 id);
void set_font_square_size(s32 n);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

#endif

#else
/* BOTH GAMES | include > item_screen_control.h */
#ifndef ITEM_SCREEN_CONTROL_H
#define ITEM_SCREEN_CONTROL_H

#include "common.h"
#include "object.h"
#include "inventory_ui_screen.h"
#include "menus_inventory_map_and_files_types.h"

/* Where the item screen's cursors are. */
typedef struct {
    u8 item;            /* 0x00: the item */
    u8 action;          /* 0x01: what is done with it */
    u8 target;          /* 0x02: the other item */
    u8 unk3;
    u8 depth;           /* 0x04: how many lists are open: 0 closed, 1 the items, 2 an action's own */
    u8 unk5;            /* 0x05 */
    u8 unk6[2];
    u8 kinds[8];        /* 0x08: of each action in the list, what kind it is */
} ItemCursor;

extern ItemCursor D_00389740;

extern u8 D_00720B82[];
extern u8 D_00720BA3[];
extern u8 D_00723F94[];
extern InvCell *D_00720B88[];
extern UiScreen D_00720BE0;
extern DrawObjFull gPlayers[8];

s32 run_item_confirm_screen_a(UiScreen *scr, Choice *c);
s32 run_item_confirm_screen_b(UiScreen *scr, Choice *c);
s32 run_room_item_take_request(UiScreen *scr, Choice *c);
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(DrawObjFull *c, s32 which);
u8 dispatch_selected_inventory_command(DrawObjFull *c);
void move_item_cursor(UiScreen *input, s32 count, u8 *cursor);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second);
u8 run_item_action_handler(s32 i, DrawObjFull *o, u8 *a);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void Char_TidyItems(DrawObjFull *o);
void mark_own_items_changed(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void clear_item_message(void);
char *get_inventory_action_help_text_unchecked(s32 id);
void set_font_square_size(s32 n);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

s32 SdrAllMute(s32 mute);
s32 SdrAllStop(void);
s32 SdrChkSendReq(s32 nowait);
s32 SdrDmaLoadReq(u32 bank, u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2);
s32 SdrGetState(u32 cmd, s32 arg);
s32 SdrMasterVol(u8 ch, u16 vol);
s32 SdrPortClr(s32 port);
s32 SdrSeCancel(u32 key);
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch);
s32 SdrSeMasterVol(u16 vol);
s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag);
s32 SdrSendReq(s32 nowait);
s32 SdrSetOutputMode(s32 stereo);
s32 SdrSetRev(u32 core, u32 mode, s16 depth, u8 delay, u8 feedback);
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
void clear_enemy_sound_state(void);
s32 enqueue_sound_bank_load(char *name, s32 slot);
s32 find_archive_name_in_table(char **table, s32 n, const char *name);
s32 flSndControll(s32 nowait);
void flSndJointInit(u8 *seqs, u8 *waves);
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback);
void func_001D6CF0(void);
void init_engine_audio_and_banks(void);
s32 install_merged_sound_bank_and_wait(u8 *data, u8 *work, u32 slot);
void load_common_sound_bank(void);
void load_download_sound_bank(void);
s32 load_enemy_sounds_step(u8 *types);
void load_s01_npc00_sound_bank_slot13(s32 unused);
void load_shop_sound_bank(void);
void load_start_sound_bank(void);
s32 lookup_sound_archive_name(const char *name);
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
void play_bank_sound_default(s32 id, s32 bank);
s32 play_collection_picture_sound(s32 i);
s32 query_sound_bank_request_state(s32 i);
void request_bank2_sound_unremapped(f32 *pos, s32 id, s32 flag);
void request_bank_twelve_sound_by_event(s32 id);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_zero(void);
void service_sound_bank_load_phases(void);
void stage_enemy_sound_bank_data(u8 *src, s32 size, s32 size2);
void wake_thread_on_alarm(s32 id, u16 time, void *thread);
void cScriptBase_sm_printf(const char *fmt, ...);
f32 func_634380(DrawObjFull *p, f32 *pos);
void service_room_sound_spatial();
void adxm_lock_counted(void);
void play_footstep_sound(DrawObjFull *o, s8 kind);
void clear_one_room_sound_work_record(void *s);
#endif

#endif
