/* FILE 1 ONLY | game > game flow > room change > room_change_f1.c */
/* Changing rooms, and the results screen. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "enemy.h"

extern u8 D_0048AEB0[];

void AdxDelete__Fv(void);
void clear_resident_text_queue_work_only(void);
void configure_stream_channel_level_ramp(s32 stream, s32 a, s32 frames);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void flCompact(void);
void flSndAllStop(void);
void func_00345480(void);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 d);
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void);
void pause_ADXT_channel(s32 n);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void request_room_sound_variants_clear_pool(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void select_bank1_sound_by_health(s32 n);
void select_font6_reset_text_workspace(void);
void set_palette_entry_opaque(s32 i);
s32 start_float_overlay_fall(s16 frames, u32 color);
s32 start_float_overlay_rise(s16 frames, u32 color);
s32 test_float_overlay_status_equals_63(void);
void zero_scene_auxiliary_sixteen_record_pool(void);
extern u32 D_006D9520[];
extern u8 D_006DA0B0[];
extern u8 D_006DA0BC[];
extern u8 D_006DA11C[];
extern u8 D_006DA29C[];
extern u8 D_006DA2A8[];
extern s16 D_006DA2C0[];
extern s16 D_006DA2C2[];
extern char D_0070ABD0[];
typedef struct {
    u8 pad0[0xB8];
    s32 count;              /* 0xB8 */
    s32 first;              /* 0xBC: the first item shown */
    s32 items[67];          /* 0xC0 */
    s32 page;               /* 0x1CC */
} MenuList;
extern MenuList *D_0023BEA4;
void flSetRenderState(int state, u32 value);
void draw_text_at_cursor(char *s);
s32 func_0034D570(void);
void func_005D0370(void);
void func_005D1B20(void *s, s32 n, u32 color, s32 opaque);
u8 *func_005D1F70(s32 page, s32 line);
void func_005D2050(void);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 a);
void set_font_line_and_advance_size(s32 a);
void set_active_font_packed_rgba(u32 a);
s32 set_active_font_palette_index_word(s32 a);
s32 sprintf(char *dst, const char *fmt, ...);

/* Runs one step of the room-change transition between two scenario rooms: fades out, stops sound, tears down and reloads the room and its actors, then fades back in and returns to scenario state 2. */
void run_room_transition_step(void) {
    GameState *game = &D_0048BF60;

    switch (D_0048BF60.step) {
    case 0:
        clear_resident_text_queue_work_only();
        zero_scene_auxiliary_sixteen_record_pool();
        start_float_overlay_rise(0x20, 0xFF000000);
        game->step++;
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
    case 1:
        switch (test_float_overlay_status_equals_63()) {
        case 0:
            break;
        default:
            set_palette_entry_opaque(0);
            game->step++;
            D_00306590.unk10[2] = 1;
        }
        break;
    case 2:
        pause_ADXT_channel(0);
        pause_ADXT_channel(1);
        flSndAllStop();
        request_room_sound_variants_clear_pool();
        select_bank1_sound_by_health(0);
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        D_00306590.scenario = D_00306590.unk20;
        D_00306590.unk1C = D_00306590.unk22;
        D_00306590.unk1E = D_0048AEB0[D_00306590.unk22];
        game->step++;
        break;
    case 3:
        func_006ABD70(D_00306590.unk1C, 0, 0, 1);
        reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
        reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
        game->step++;
        break;
    case 4:
        finalize_room_loading_and_recreate_actor_resource_instances_candidate();
        func_00345480();
        flCompact();
        game->step++;
        D_00306590.unk10[2] = 0;
        break;
    case 5:
        game->step++;
    case 6:
        game->step++;
        break;
    case 7:
        select_bank1_sound_by_health(1);
        start_float_overlay_fall(0x78, 0xFF000000);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
        D_00306590.unk18 = 0;
        AdxDelete__Fv();
        func_006ABBA0();
        select_font6_reset_text_workspace();
        break;
    }
}

/* Draws a paged list: its panels, a heading with a counter, then up to eight item names from the first shown item, each at the next position of the layout table. */
void draw_item_list(void) {
    char text[64];
    s32 item;
    s32 i;
    s32 x;
    s32 y;
    s32 end;
    u8 *name;
    s16 *pos;
    s32 page;

    func_005D0370();
    func_005D1B20(D_006DA0B0, 1, 0xFFB712FF, 0);
    func_005D1B20(D_006DA0BC, 8, 0xFF2006C0, 0);
    func_005D1B20(D_006DA11C, 0x20, -1, 0);
    if (D_0023BEA4->first > 0) {
        func_005D1B20(D_006DA29C, 1, -1, 0);
    }
    if (D_0023BEA4->first + 8 < D_0023BEA4->count) {
        func_005D1B20(D_006DA2A8, 1, -1, 0);
    }
    func_005D2050();
    set_active_font_draw_order_word78(-2);
    set_active_font_palette_index_word(0);
    set_font_line_and_advance_size(0x14);
    set_active_font_packed_rgba(D_006D9520[0]);
    pos = D_006DA2C0;
    sprintf(text, D_0070ABD0, func_0034D570() & 0xFF);
    pos += 2;
    set_active_font_cursor_xy(D_006DA2C0[0], D_006DA2C2[0]);
    draw_text_at_cursor(text);
    set_font_line_and_advance_size(0x12);
    i = D_0023BEA4->first;
    page = D_0023BEA4->page;
    end = i + 8;
    while (i < end) {
        item = D_0023BEA4->items[i];
        if (item == -1) {
            break;
        }
        x = pos[0];
        y = pos[1];
        pos += 2;
        name = func_005D1F70(page, item);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((char *)name);
        i++;
    }
    flSetRenderState(0x6C, 1);
}
