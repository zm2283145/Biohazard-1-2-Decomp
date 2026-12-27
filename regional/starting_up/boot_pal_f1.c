/* PAL FILE 1 | engine > starting up > boot_pal_f1.c */
/* PAL File 1's boot sequence: it waits for a DualShock 2, asks for the language and the refresh rate, starts the memory
   card, then shows two notices and starts the title. The other File 1 builds use run_boot_sequence in boottask.c. */
#include "options.h"
#include "task.h"

/* What the pad library reports for the first port. */
typedef struct {
    u8 unk0;
    u8 kind;            /* 0x1: 0x73 for a DualShock 2 */
    u16 status;         /* 0x2: 1 when it answers */
} PadReport;

extern PadReport *gFirstPad;
extern s32 gPadPressed[];
extern s32 gNoticeRects[2][5];          /* sprite descriptions */

s32 poll_pad_identify(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void run_vibration_task(Task *t);
s32 run_language_screen(void);
s32 run_refresh_rate_screen(void);
void open_save_screen(s32 a, s32 b);
s32 run_save_screen(void);
void AreaFade_Start(s32 id);
void AreaFade_ResetAndClearPause(void);
void init_transition_frontend(void);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void Backdrop_DrawBarsAndFade(void);
void start_session_options(void);
void start_front_end_task(void);
void remove_resident_callback_slot(s16 slot);
void draw_controller_notice(void);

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

/* Draws the boot notice gOptions.setupPage names: its picture and, for notice 3, its lines of text centred on the
   screen. */
void draw_boot_notice(void) {
    s32 tex;
    s32 screen = gOptions.setupPage;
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
    Sprite2D_DrawTexRectScreen(gNoticeRects[second]);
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

/* Clears the setup screens' step and timers. */
static void clear_four_option_pairs(void) {
    Options *o = &gOptions;
    s32 i;

    for (i = 0; i < 4; i++) {
        o->unkD0[i] = 0;
        (&o->setupPage)[i] = 0;
    }
}

/* Steps the boot sequence. */
void run_boot_sequence(Task *t) {
    switch (t->sub) {
    case 0: {
        s8 r;

        r = poll_pad_identify();
        if (r != -1) {
            if (r == -2) {
                t->sub = 9;
                t->count = 0;
            } else {
                Tsk_Execute(run_vibration_task, 14);
                t->sub++;
                clear_four_option_pairs();
            }
        }
        break;
    }
    case 1:
        if (run_language_screen() == 0) {
            t->sub++;
            clear_four_option_pairs();
        }
        break;
    case 2:
        switch (run_refresh_rate_screen()) {
        case 0:
            open_save_screen(0, 0);
            t->sub++;
            clear_four_option_pairs();
            break;
        case -1:
            t->sub--;
            clear_four_option_pairs();
            break;
        }
        break;
    case 3:
        t->sub++;
        /* fallthrough */
    case 4:
        if (run_save_screen() == 0) {
            t->count = 0x80;
            AreaFade_Start(8);
            t->sub++;
        }
        break;
    case 5:
        init_transition_frontend();
        t->sub++;
        AreaFade_Start(8);
        gOptions.setupPage = 1;
        register_unique_render_callback_up(draw_boot_notice);
        register_unique_render_callback_up(Backdrop_DrawBarsAndFade);
        break;
    case 6:
        gOptions.setupPage = 1;
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            gOptions.setupPage = 3;
            AreaFade_Start(8);
        }
        break;
    case 7:
        gOptions.setupPage = 3;
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            gOptions.setupPage = 0;
            t->sub++;
        }
        break;
    case 8:
        unregister_render_callback(draw_boot_notice);
        unregister_render_callback(Backdrop_DrawBarsAndFade);
        start_session_options();
        AreaFade_ResetAndClearPause();
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    case 9:
        if (t->count == 0) {
            if (gFirstPad->status == 1 && gFirstPad->kind == 0x73) {
                t->count = 1;
            }
        } else if (gPadPressed[0] & 0x10) {
            Tsk_Execute(run_vibration_task, 14);
            t->sub = 1;
            t->count = 0;
            clear_four_option_pairs();
            break;
        } else if (gFirstPad->status != 1 || gFirstPad->kind != 0x73) {
            t->count = 0;
        }
        draw_controller_notice();
        break;
    }
}

/* Runs the boot sequence for the task. */
void run_boot_step(Task *t) {
    run_boot_sequence(t);
}
