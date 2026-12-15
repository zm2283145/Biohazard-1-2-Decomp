/* BOTH GAMES | game > game flow > room change > room_change_3.c */
/* Changing rooms, and the results screen. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"

extern u8 *D_00306608[];
extern u8 *D_00306648[];
s32 load_item_message_event_list(u32 addr);
s32 load_item_message_text_table(u8 *buf);
s32 Map_LoadFile(u8 *buf);

/* The work of the results screen (0x540 bytes). */
typedef struct {
    u8 unk0[0xC];
    s32 tex[6];         /* 0x00C: resources 0x2600 to 0x2605 */
    u8 unk24[0x4C - 0x24];
    u8 *unk4C;          /* 0x04C: evelist.dat, */
    u8 unk50[0x90 - 0x50];
    u8 *unk90;          /* 0x090: spitem.dat */
    u8 unk94[0xB4 - 0x94];
    u8 *unkB4;          /* 0x0B4: and newfact.dat, one after the other */
    u8 unkB8[0x1CC - 0xB8];
    s32 unk1CC;         /* 0x1CC: a D_006D9540 row */
    u8 unk1D0[0x320 - 0x1D0];
    char unk320[0x40];  /* 0x320: two lines of text */
    char unk360[0x540 - 0x360];
} ResultWork;
extern s8 D_008B90A3[];
extern u8 D_006DA330[];
extern char *D_0023AAC8;
extern char *D_0023AACC;
extern ResultWork *D_0023BEA4;
extern s16 D_0023AAA0[4];
extern u8 D_006D98A8[];
extern u8 D_006D9580[];
extern u8 D_006D9688[];
extern u8 D_006D96A0[];
extern u8 D_006D9540[][12];
extern u32 D_006D9524[];
extern GameState *D_0023AAD0;
extern const char D_0070AA00[];
extern const char D_0070AA30[];
extern const char D_0070AA60[];
extern const char D_0070AA90[];
extern s32 D_006DA2F0[];
void clear_session_byte_3243CD(void);
void clear_float_overlay_state_and_status(void);
void cancel_profile_fade_clear_fullscreen(void);
void init_cutscene_fullscreen_color(s32 a);
void start_letterbox_alpha_ramp(s32 a, s32 b);
void func_005CD880(void);
void load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate(void);
void release_scene_caches_variant(void);
void replace_slot4_5BA1F0_request_modes(void);
void clr_shell_work(void);
void clr_item_work(void);
void *memset(void *p, s32 c, u32 n);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 rescache_lookup_current(s32 id);
void set_palette_entry_opaque(s32 i);
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(int state, u32 value);
void admit_texture_palette_residency(s32 n, u32 *tex);
void publish_combined_render_mode(s32 a, s32 b);
void emit_textured_sprite_from_desc(void *d);
s32 get_session_mode_byte(void);
void set_font_line_and_advance_size(s32 a);
s32 set_active_font_palette_index_word(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_packed_rgba(u32 a);
void draw_text_at_cursor(char *s);
void func_005D1B20(void *s, s32 n, u32 color, s32 opaque);
void draw_ui_background_then_fixed_border_candidate(void);
void set_active_font_draw_order_word78(s32 a);
void func_1CFC50(void);
void func_005CFA30(void);
s32 func_005CFB00(void);
void func_005D21E0(void);
void func_1BA7A0(s32 a);
void func_1C0940(s32 a, s32 b);
void func_005D2270(void);
s32 func_1C0C20(void);
void func_005D2240(void);
void set_current_asset_registry_key(s32 base);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *buf);
void func_006AB4E0(s32 a);
void func_1D6CF0(void);
void func_34BBC0(s32 a);
extern u8 D_0048BF89[];
extern u8 D_0048BF8B[];
void release_assets_by_key_range(s32 first, s32 n);
void flCompact(void);
void route_session_op_810AC0_or_812B80(void);

/* Loads the item message lists and the scenario's map into the buffer, one after the other, each aligned to 64
   bytes. */
void load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate(void) {
    u8 *buf = D_00306608[0];

    buf = (u8 *)(((s32)buf + load_item_message_event_list((u32)buf) + 0x3F) & -0x40);
    buf = (u8 *)(((s32)buf + load_item_message_text_table(buf) + 0x3F) & -0x40);
    D_00306648[0] = buf;
    Map_LoadFile(buf);
}

/* Clears the screen after a scenario and loads the messages and map online, or releases the menu's work offline. */
void teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate(void) {
    clear_session_byte_3243CD();
    clear_float_overlay_state_and_status();
    cancel_profile_fade_clear_fullscreen();
    init_cutscene_fullscreen_color(0);
    start_letterbox_alpha_ramp(1, 1);
    func_005CD880();
    if (D_00306590.online == 1) {
        load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate();
        release_scene_caches_variant();
        replace_slot4_5BA1F0_request_modes();
    } else {
        clr_shell_work();
        clr_item_work();
    }
}

/* When D_0048BF89 is set, ends the session's turn and sends the scenario to state 0xC. */
void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void) {
    if ((s8)D_0048BF89[0] != 0) {
        D_0048BF8B[0] = 1;
        route_session_op_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
    }
}

/* Releases asset 0x4000 and compacts memory. */
void func_005CEBC0(void) {
    release_assets_by_key_range(0x4000, 1);
    flCompact();
}

/* Loads the results screen's six pictures (result.tex) and clears the game state bytes that say what is loaded. */
void func_005CF940(void) {
    u8 *buf;
    u8 *end;
    s32 *slot;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = (u8 *)D_00306590.unk4C;
    end = (u8 *)((u32)buf + 0x100000);
    if (gfx_decode_image_dispatch(D_0070AA00, buf, 1, 0)) {
        lz_decompress_halfwords(buf, end);
        slot = D_0023BEA4->tex;
        for (i = 0; i < 6; i++, slot++) {
            rescache_alloc_load_variantA(0x2600 + i, end + D_006DA2F0[i]);
            *slot = rescache_lookup_current(0x2600 + i);
        }
        D_0048BF60.unkAE = 0;
        D_0048BF60.unkAC = 0;
        D_0048BF60.unkAD = 0;
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
        func_006AB4E0(0);
    }
}

/* Sets up the results screen's work: its pictures, then the event list, special item and new fact files one after
   the other. */
void func_005CFA30(void) {
    s32 n;

    D_0023BEA4 = (ResultWork *)D_00306590.script;
    memset(D_0023BEA4, 0, 0x540);
    func_005CF940();
    D_0023BEA4->unk4C = D_00306590.unk6C;
    n = gfx_decode_image_dispatch(D_0070AA30, D_0023BEA4->unk4C, 1, 0);
    D_0023BEA4->unk90 = D_0023BEA4->unk4C + n;
    n = gfx_decode_image_dispatch(D_0070AA60, D_0023BEA4->unk90, 1, 0);
    D_0023BEA4->unkB4 = D_0023BEA4->unk90 + n;
    gfx_decode_image_dispatch(D_0070AA90, D_0023BEA4->unkB4, 1, 0);
    func_1D6CF0();
    func_34BBC0(0);
}

/* Draws the results screen: background and border, its sprites, the chosen mark and two lines of text. */
void func_005D0370(void) {
    flSetRenderState(0x6C, 0);
    func_005D1B20(D_006D98A8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    func_005D1B20(D_006D98A8, 1, 0, 0);
    func_005D1B20(D_006D9580, 0x16, -1, 0);
    func_005D1B20(D_006D9688, 2, 0xFFB712FF, 0);
    func_005D1B20(D_006D96A0, 0xA, -1, 0);
    func_005D1B20(D_006D9540[D_0023BEA4->unk1CC], 1, -1, 1);
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x12);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(D_006D9524[0]);
    set_active_font_cursor_xy(D_0023AAA0[0], D_0023AAA0[1]);
    draw_text_at_cursor(D_0023BEA4->unk320);
    set_active_font_cursor_xy(D_0023AAA0[2], D_0023AAA0[3]);
    draw_text_at_cursor(D_0023BEA4->unk360);
}

/* Releases asset 0x2600 and compacts memory. */
void func_005D2240(void) {
    release_assets_by_key_range(0x2600, 1);
    flCompact();
}

/* Draws the save picture and, in session mode 1 while the save is offered, the two lines that say the game can be
   continued from LOAD GAME. */
void func_005D2270(void) {
    u32 tex;

    tex = rescache_lookup_current(0x2600);
    if (tex != 0) {
        set_palette_entry_opaque(0);
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(D_006DA330);
        if (get_session_mode_byte() == 1) {
            if (D_0048BF60.unkA6 == 0 || D_0048BF60.unkA7 == 0) {
                if (D_008B90A3[0] == 0) {
                    set_font_line_and_advance_size(0x14);
                    set_active_font_palette_index_word(0);
                    set_active_font_cursor_xy(0x46, 0x168);
                    set_active_font_packed_rgba(0x80008000);
                    draw_text_at_cursor(D_0023AAC8);
                    draw_text_at_cursor(D_0023AACC);
                }
            }
        }
    }
}

/* Session mode 1's step after a scenario: loads the results screen's files, fades the save picture in and out and
   goes on to game state 0xF. */
void func_005D2390(void) {
    switch (D_0023AAD0->step) {
    case 0:
        clear_float_overlay_state_and_status();
        cancel_profile_fade_clear_fullscreen();
        init_cutscene_fullscreen_color(0);
        start_letterbox_alpha_ramp(1, 1);
        func_1CFC50();
        D_0023AAD0->step++;
        break;
    case 1:
        func_005CFA30();
        D_0023AAD0->step++;
    case 2:
        if (func_005CFB00() != 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 3:
        if (--D_0023AAD0->step2 == 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 4:
        if (--D_0023AAD0->step2 == 0) {
            func_005D21E0();
            func_1BA7A0(0xA);
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step++;
        }
        break;
    case 5:
        if (--D_0023AAD0->step2 == 0) {
            func_1C0940(2, 1);
            D_0023AAD0->step++;
        }
        func_005D2270();
        break;
    case 6:
        if (func_1C0C20() == 0) {
            D_0023AAD0->step++;
            func_1BA7A0(9);
            D_0023AAD0->step2 = 0xA;
        }
        func_005D2270();
        break;
    case 7:
        if (--D_0023AAD0->step2 == 0) {
            cancel_profile_fade_clear_fullscreen();
            func_005D2240();
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step++;
        } else {
            func_005D2270();
        }
        break;
    case 8:
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xF);
        break;
    }
}
