/* FILE 2 ONLY | engine > starting up > boot_f2.c */
/* The main program, File 2: the boot sequence's step. File 1's run_boot_sequence (boottask.c) has other states; File 2
   first asks check_first_pad_ready for the first screen and waits in state 11 when no DualShock 2 is in the first port.
   File 2's forward_frontend_transition_task reaches this through func_001BC6C0 (not_sorted_yet/stubs_f2.c). */
#include "task.h"

void Tsk_Execute(void (*fn)(Task *), s16 slot);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void init_transition_frontend(void);
void draw_gated_ui_overlay_blocks(void);
void cancel_profile_fade_clear_fullscreen(void);
void init_slot4_and_request_primary(void);
void remove_resident_callback_slot(s16 slot);
void run_vibration_task(Task *t);
void clear_four_option_pairs(void);
void func_001BBFB0(void);
void draw_text_list_fixed_lines(void);
void start_session_options(void);
void func_001BA7A0(s16 id);
void func_001BC1A0(void);
void build_snapshot_buffers_once(void);
s32 check_first_pad_ready(Task *t);
s32 pad0_is_dualshock2(void);
s32 run_hdd_check_screen(Task *t);
s32 func_001C2E20(Task *t);
s32 func_001DBDC0(Task *t);
void func_001C2A50(s32 a, s32 b);
extern s32 D_0024ADC0;
extern s16 D_00313884[];
extern s32 D_003064D0[];

extern s32 D_0021CC10[2][5];    /* two sprite descriptions */
void draw_transition_panel_10(void);
s32 rescache_lookup_current(s32 id);
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(s32 state, s32 value);
void admit_texture_palette_residency(s32 a, s32 *tex);
void publish_combined_render_mode(s32 a, s32 b);
void emit_textured_sprite_from_desc(s32 *desc);
char **func_001C1F20(void);
void set_font_line_and_advance_size(s32 size);
void set_active_font_palette_index_word(s32 index);
void set_active_font_packed_rgba(s32 rgba);
s32 measure_text_width(char *text);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

/* Draws the boot notice of the screen D_00313884 names: its picture and, for screen 3, its lines of text centred
   on the screen. */
void func_001BBFB0(void) {
    s32 tex;
    s32 screen = D_00313884[0];
    s32 second;
    char **line;
    s32 n;
    s32 y;
    s32 step;
    s32 width;
    f32 height;

    if (screen == 0) {
        return;
    }
    if (screen == 4) {
        draw_transition_panel_10();
        return;
    }
    second = screen >= 2;
    tex = rescache_lookup_current(screen);
    if (tex == 0) {
        return;
    }
    initialize_render_state_if_flag_clear();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 0);
    admit_texture_palette_residency(1, &tex);
    flSetRenderState(4, tex);
    publish_combined_render_mode(4, 5);
    emit_textured_sprite_from_desc(D_0021CC10[second]);
    if (screen == 3) {
        n = 0;
        for (line = func_001C1F20(); *line != NULL; line++) {
            n++;
        }
        n += n - 1;
        set_font_line_and_advance_size(0x20);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        y = (0x1C0 - n * 0x20) / 2;
        y += 0x10;
        line = func_001C1F20();
        /* match: the line step goes through a float, converted at run time as in the original. */
        height = 48.0f;
        step = height;
        for (; *line != NULL; line++, y += step) {
            width = measure_text_width(*line);
            width <<= 4;
            set_active_font_cursor_xy((0x280 - width) / 2, y);
            draw_text_at_cursor(*line);
        }
    }
}

/* Steps the boot sequence through its screens and fades. */
void boot_sequence_step(Task *t) {
    s8 r;

    switch (t->sub) {
    case 0:
        r = (s8)check_first_pad_ready(t);
        if (r != -1) {
            if (r == -2) {
                t->sub = 0xB;
                t->count = 0;
                register_unique_render_callback_up(draw_text_list_fixed_lines);
            } else {
                Tsk_Execute(run_vibration_task, 0xE);
                t->sub++;
                init_transition_frontend();
                clear_four_option_pairs();
                register_unique_render_callback_up(func_001BBFB0);
                register_unique_render_callback_up(draw_gated_ui_overlay_blocks);
            }
        }
        break;
    case 1:
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
            t->count = 0x14;
            func_001BA7A0(8);
            D_00313884[0] = 4;
        }
        break;
    case 2:
        if (t->count != 0) {
            t->count--;
        } else {
            func_001C2A50(0, 0);
            t->sub = 3;
        }
        break;
    case 3:
        if (func_001C2E20(t) == 0) {
            t->count = 0x14;
            func_001BA7A0(7);
            t->sub++;
        }
        break;
    case 4:
        if (t->count != 0) {
            t->count--;
        } else {
            t->sub++;
        }
        break;
    case 5:
        func_001BC1A0();
        D_0024ADC0 = 0;
        t->sub++;
        D_00313884[0] = 3;
        func_001BA7A0(8);
        break;
    case 6:
        if (func_001DBDC0(t) == 0) {
            t->sub++;
        }
        func_001BA7A0(8);
        t->count = 0x80;
        break;
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
            D_00313884[0] = 1;
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
            D_00313884[0] = 2;
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            D_00313884[0] = 0;
        }
        break;
    case 10:
        if (D_0024ADC0 == 0) {
            build_snapshot_buffers_once();
            return;
        }
        unregister_render_callback(func_001BBFB0);
        unregister_render_callback(draw_gated_ui_overlay_blocks);
        start_session_options();
        cancel_profile_fade_clear_fullscreen();
        init_slot4_and_request_primary();
        remove_resident_callback_slot(0);
        break;
    case 11:
        if (t->count == 0) {
            if (pad0_is_dualshock2() != 0) {
                t->count = 1;
            }
        } else if (D_003064D0[0] & 0x20) {
            Tsk_Execute(run_vibration_task, 0xE);
            t->sub = 1;
            t->count = 0;
            clear_four_option_pairs();
            init_transition_frontend();
            unregister_render_callback(draw_text_list_fixed_lines);
            register_unique_render_callback_up(func_001BBFB0);
            register_unique_render_callback_up(draw_gated_ui_overlay_blocks);
        } else if (pad0_is_dualshock2() == 0) {
            t->count = 0;
        }
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        build_snapshot_buffers_once();
    }
}
