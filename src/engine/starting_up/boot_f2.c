/* FILE 2 ONLY | engine > starting up > boot_f2.c */
/* The main program, File 2: the boot sequence's step. File 1's run_boot_sequence (boottask.c) has other states; File 2
   first asks check_first_pad_ready for the first screen and waits in state 11 when no DualShock 2 is in the first port.
   File 2's run_boot_step reaches this through func_001BC6C0 (not_sorted_yet/stubs_f2.c). */
#include "task.h"

void Tsk_Execute(void (*fn)(Task *), s16 slot);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void init_transition_frontend(void);
void Backdrop_DrawBarsAndFade(void);
void AreaFade_ResetAndClearPause(void);
void start_front_end_task(void);
void remove_resident_callback_slot(s16 slot);
void run_vibration_task(Task *t);
void clear_four_option_pairs(void);
void func_001BBFB0(void);
void draw_text_list_fixed_lines(void);
void start_session_options(void);
void AreaFade_Start(s32 id);
void func_001BC1A0(void);
void build_update_patch_buffers_once(void);
s32 pad0_is_dualshock2(void);
s32 run_hdd_check_screen(Task *t);
#ifdef VERSION_F2_PAL
s32 check_first_pad_ready(void);
s32 func_001C2E20(void);
s32 func_001DBDC0(void);
#else
s32 check_first_pad_ready(Task *t);
s32 func_001C2E20(Task *t);
s32 func_001DBDC0(Task *t);
#endif
void func_001C2A50(s32 a, s32 b);
extern s32 D_0024ADC0;
extern s16 D_00313884[];
extern s32 gCtrl[];

extern s32 D_0021CC10[2][5];    /* two sprite descriptions */
void draw_transition_panel_10(void);
s32 rescache_lookup_current(s32 id);
void begin_render_pass_once(void);
void flSetRenderState(s32 cmd, u32 arg);
s32 flReloadTexture(s32 n, s32 *handles);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawTexRectScreen();
char **get_violence_warning_text(void);
void set_font_square_size(s32 size);
void set_active_font_palette_index(s32 index);
void set_active_font_packed_rgba(s32 rgba);
s32 measure_text_width(char *text);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

s32 D_0021CC10[2][5] = {
    { 64, 0x1C00200, -1, 0, 0x1C00200 },
    { 0, 0x1C00280, -1, 0, 0x1C00200 },
};

/* Draws the boot notice of the screen D_00313884 names: its picture and, for screen 3, its lines of text centred
   on the screen.
   File 2 only. */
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
    begin_render_pass_once();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 0);
    flReloadTexture(1, &tex);
    flSetRenderState(4, tex);
    set_blend_mode(4, 5);
    Sprite2D_DrawTexRectScreen(D_0021CC10[second]);
    if (screen == 3) {
        n = 0;
        for (line = get_violence_warning_text(); *line != NULL; line++) {
            n++;
        }
        n += n - 1;
        set_font_square_size(0x20);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        y = (0x1C0 - n * 0x20) / 2;
        y += 0x10;
        line = get_violence_warning_text();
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

/* The notices shown one after another, by their picture's number, and the state of the last one. US File 2 has two more. */
#ifdef VERSION_F2_US
#define FIRST_NOTICE 1
#define SECOND_NOTICE 2
#define THIRD_NOTICE 5
#define LAST_NOTICE 11
#define BOOT_CONTINUE 0x10
#else
#define FIRST_NOTICE 3
#define SECOND_NOTICE 1
#define THIRD_NOTICE 2
#define LAST_NOTICE 9
#define BOOT_CONTINUE 0x20
#endif

#ifdef VERSION_F2_PAL
#include "options.h"
s32 run_language_screen(Task *t);
s32 run_refresh_rate_screen(void);
s32 get_boot_language(void);
void clear_boot_arguments(void);
void load_overlay(s32 id);
void release_assets_by_key_range(s32 first, s32 last);
void load_demo_common_texture(void);
#endif

#ifdef VERSION_F2_PAL
/* Clears the setup screens' step and timers: this file's own copy of clear_four_option_pairs. */
static void clear_setup_steps(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        (&gOptions.setupState)[i - 2] = 0;
        (&gOptions.setupPage)[i] = 0;
    }
}
#endif
/* Steps the boot sequence through its screens and fades.
   File 2 only. */
#ifdef VERSION_F2_PAL   /* the language and the refresh rate are asked for first, and a button skips a notice */
void boot_sequence_step(Task *t) {
    s8 r;

    flSetRenderState(0x14, 0xFF000000);
    switch (t->sub) {
    case 0:
        r = (s8)check_first_pad_ready();
        if (r != -1) {
            if (r == -2) {
                t->sub = 0xD;
                t->count = 0;
                register_unique_render_callback_up(draw_text_list_fixed_lines);
            } else {
                Tsk_Execute(run_vibration_task, 0xE);
                t->sub++;
                clear_setup_steps();
            }
        }
        break;
    case 1:
        if (run_language_screen(t) == 0) {
            t->sub++;
            clear_setup_steps();
            load_overlay(gOptions.language + 9);
        }
        break;
    case 2:
        switch (run_refresh_rate_screen()) {
        case 0:
            func_001C2A50(0, 0);
            t->sub++;
            clear_setup_steps();
            init_transition_frontend();
            register_unique_render_callback_up(Backdrop_DrawBarsAndFade);
            register_unique_render_callback_up(func_001BBFB0);
            AreaFade_Start(8);
            D_00313884[0] = 4;
            break;
        case -1:
            t->sub--;
            clear_setup_steps();
            break;
        }
        break;
    case 3:
        if (t->count != 0) {
            t->count--;
        } else {
            func_001C2A50(0, 0);
            t->sub = 4;
        }
        break;
    case 4:
        if (func_001C2E20() == 0) {
            t->count = 0x14;
            AreaFade_Start(7);
            t->sub++;
        }
        break;
    case 5:
        if (t->count != 0) {
            t->count--;
        } else {
            t->sub++;
        }
        break;
    case 6:
        func_001BC1A0();
        D_0024ADC0 = 0;
        t->sub++;
        D_00313884[0] = 0;
        AreaFade_Start(8);
        break;
    case 7:
        if (func_001DBDC0() == 0) {
            t->sub++;
        }
        AreaFade_Start(8);
        if (t->sub == 8) {
            if (get_boot_language() > 0) {
                D_00313884[0] = 0;
                t->sub = 0xC;
            } else {
                D_00313884[0] = 1;
                t->count = 0x80;
            }
        }
        break;
    case 8:
        if (!(gCtrl[0] & 0x8000) && --t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = 2;
        }
        break;
    case 9:
        if (!(gCtrl[0] & 0x8000) && --t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = 5;
        }
        break;
    case 10:
        if (!(gCtrl[0] & 0x8000) && --t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = 3;
        }
        break;
    case 11:
        if (!(gCtrl[0] & 0x8000) && --t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 4;
            D_00313884[0] = 0;
        }
        break;
    case 12:
        if (t->count != 0) {
            t->count--;
            return;
        }
        if (D_0024ADC0 == 0) {
            build_update_patch_buffers_once();
            return;
        }
        unregister_render_callback(func_001BBFB0);
        unregister_render_callback(Backdrop_DrawBarsAndFade);
        start_session_options();
        AreaFade_ResetAndClearPause();
        release_assets_by_key_range(0, 1);
        load_demo_common_texture();
        if (get_boot_language() >= 0) {
            clear_boot_arguments();
            gOptions.unkC9 = 1;
        }
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    case 13:
        if (t->count == 0) {
            if (pad0_is_dualshock2() != 0) {
                t->count = 1;
            }
        } else if (gCtrl[0] & 0x10) {
            Tsk_Execute(run_vibration_task, 0xE);
            t->sub = 1;
            t->count = 0;
            clear_setup_steps();
            init_transition_frontend();
            unregister_render_callback(draw_text_list_fixed_lines);
        } else if (pad0_is_dualshock2() == 0) {
            t->count = 0;
        }
        break;
    }
    if (t->sub >= 8 && t->sub < 12) {
        build_update_patch_buffers_once();
    }
}
#else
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
                register_unique_render_callback_up(Backdrop_DrawBarsAndFade);
            }
        }
        break;
    case 1:
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
            t->count = 0x14;
            AreaFade_Start(8);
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
            AreaFade_Start(7);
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
        D_00313884[0] = FIRST_NOTICE;
        AreaFade_Start(8);
        break;
    case 6:
        if (func_001DBDC0(t) == 0) {
            t->sub++;
        }
        AreaFade_Start(8);
        t->count = 0x80;
        break;
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = SECOND_NOTICE;
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = THIRD_NOTICE;
        }
        break;
#ifdef VERSION_F2_US
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = 6;
        }
        break;
    case 10:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            D_00313884[0] = 3;
        }
        break;
#endif
    case LAST_NOTICE:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            D_00313884[0] = 0;
        }
        break;
    case LAST_NOTICE + 1:
        if (D_0024ADC0 == 0) {
            build_update_patch_buffers_once();
            return;
        }
        unregister_render_callback(func_001BBFB0);
        unregister_render_callback(Backdrop_DrawBarsAndFade);
        start_session_options();
        AreaFade_ResetAndClearPause();
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    case LAST_NOTICE + 2:
        if (t->count == 0) {
            if (pad0_is_dualshock2() != 0) {
                t->count = 1;
            }
        } else if (gCtrl[0] & BOOT_CONTINUE) {
            Tsk_Execute(run_vibration_task, 0xE);
            t->sub = 1;
            t->count = 0;
            clear_four_option_pairs();
            init_transition_frontend();
            unregister_render_callback(draw_text_list_fixed_lines);
            register_unique_render_callback_up(func_001BBFB0);
            register_unique_render_callback_up(Backdrop_DrawBarsAndFade);
        } else if (pad0_is_dualshock2() == 0) {
            t->count = 0;
        }
        break;
    }
    if (t->sub >= 7 && t->sub <= LAST_NOTICE) {
        build_update_patch_buffers_once();
    }
}
#endif
