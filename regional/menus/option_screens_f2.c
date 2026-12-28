// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* US AND PAL FILE 2 | regional > menus > option_screens_f2.c */
/* The option screens Japan's File 2 does not have: the picture rate (US and PAL) and the language (PAL). */
#include "common.h"
#include "menu_ver.h"
#include "options.h"

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */
typedef struct {
    s16 x, y;
} LinePos;

/* The demo work as these screens use it. */
typedef struct {
    u8 unk0[2];
    u8 step;            /* 0x02 */
    u8 sub;             /* 0x03 */
    u8 unk4[2];
    u16 line;           /* 0x06: the picked language */
    u8 unk8[0x1C - 8];
    s8 rate;            /* 0x1C: the picture rate being set */
    s8 language;        /* 0x1D */
    u8 unk1E[0x16C - 0x1E];
    s32 unk16C;
    s32 timer;          /* 0x170: frames left in the step */
    u8 unk174[0x198 - 0x174];
    s32 savedLanguage;  /* 0x198 */
    u8 unk19C[0x62C - 0x19C];
    s32 cursor;         /* 0x62C: the picked line */
    s32 restart;        /* 0x630: yes is picked */
    s32 unk634;
    s32 savedRate;      /* 0x638: as it was on entry */
} RateWork;
extern RateWork *D_0023BE40;
#define W D_0023BE40

extern u8 gUnsavedChanges[];
extern u32 D_002496B4;
extern MenuText gRateBoxes[], gRateButtons[];
extern LinePos gRatePlaces[];
extern char gRateChoiceFormat[], gRateChoiceSlash[];

void func_0054BFF0(MenuText *t, s32 n, u32 color);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
s32 measure_text_width(char *s);
void draw_text_at_cursor(char *s);
s32 sprintf(char *buf, const char *fmt, ...);
void AreaFade_Start(s32 n);
void register_unique_render_callback_up(void (*f)(void));
void unregister_render_callback(void (*f)(void));
void request_bank_twelve_sound_by_event(s32 n);
void stop_three_stream_channels(void);
void func_0054A0C0(void);
void func_00549AC0(void);
void yn_scecom_reboot(void);
void func_001C2A50(s32 a, s32 b);
s32 func_001C2E20(void);
char *get_yes_no_text(s32 no);
char **get_picture_rate_text(void);
char **get_options_menu_text(void);

/* US keeps other lines before this screen's. */
#ifdef VERSION_F2_PAL
#define LINE(n) msg[n]
#else
#define LINE(n) msg[(n) + 8]
#endif

/* The picture rate screen's boxes and lines: what is being tried, the question before the restart, or the three
   choices with the picked one's lines below. */
void draw_picture_rate_screen(void) {
    char **msg;
    char **menu;
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 first;
    s32 w;
    s32 j;
    s32 k;     /* match: each part counts with its own variable, for the original registers */
    char buf[0x80];

    func_0054BFF0(gRateBoxes, 6, -1);
    msg = get_picture_rate_text();
    if (W->step == 3) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        w = measure_text_width(LINE(7));
        set_active_font_cursor_xy((0x280 - w * 10) / 2, gRatePlaces[0].y);
        draw_text_at_cursor(LINE(7));
    } else if (W->step >= 4 && W->step < 7) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        w = measure_text_width(LINE(8));
        set_active_font_cursor_xy((0x280 - w * 10) / 2, gRatePlaces[0].y);
        draw_text_at_cursor(LINE(8));
        set_font_square_size(0x14);
        w = measure_text_width(LINE(0));
        x = (0x280 - w * 10) / 2;
        y = gRatePlaces[1].y;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(LINE(0));
        set_active_font_cursor_xy(x, y + 0x14);
        draw_text_at_cursor(LINE(1));
        sprintf(buf, gRateChoiceFormat, get_yes_no_text(0), get_yes_no_text(1));
        set_active_font_cursor_xy(x + 0xA0, y + 0x28);
        if (W->restart == 0) {
            set_active_font_packed_rgba(0x80808080);
        } else {
            set_active_font_packed_rgba(0x80000080);
        }
        draw_text_at_cursor(get_yes_no_text(0));
        set_active_font_packed_rgba(0x80808080);
        draw_text_at_cursor(gRateChoiceSlash);
        if (W->restart == 0) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor(get_yes_no_text(1));
#ifdef VERSION_F2_PAL
        y = gRatePlaces[2].y + 0x8C;
        set_active_font_packed_rgba(0x80008080);
        set_font_square_size(0x14);
        for (i = 2; i < 6; i++, y += 0x14) {
            set_active_font_cursor_xy(0x78, y);
            draw_text_at_cursor(msg[i]);
        }
#else
        y = gRatePlaces[2].y + 0x8C;
        w = measure_text_width(LINE(0));
        x = (0x280 - w * 10) / 2;
        set_active_font_packed_rgba(0x80008080);
        set_font_square_size(0x12);
        for (i = 10; i < 14; i++, y += 0x12) {
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(msg[i]);
        }
#endif
    } else {
        menu = get_options_menu_text();
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        w = measure_text_width(menu[JP_US_PAL_F2(6, 6, 7)]);
        set_active_font_cursor_xy((0x280 - w * 10) / 2, gRatePlaces[0].y);
        draw_text_at_cursor(menu[JP_US_PAL_F2(6, 6, 7)]);
        func_0054BFF0(gRateButtons, 10, -1);
        set_active_font_cursor_xy(0x136, 0x19E);
        draw_text_at_cursor(msg[JP_US_PAL_F2(3, 3, 0x1A)]);
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        w = measure_text_width(LINE(0));
        set_active_font_cursor_xy((0x280 - w * 10) / 2, gRatePlaces[0].y);
        set_font_square_size(0x14);
        for (y = 0x64, k = 0; k < 3; k++) {
            if (k == W->cursor) {
                set_active_font_packed_rgba(0x80008080);
            } else {
                set_active_font_packed_rgba(0x80808080);
            }
            set_active_font_cursor_xy(0x40, y);
            draw_text_at_cursor(LINE(k + 6));
            if (k == 0) {
#ifdef VERSION_F2_PAL
                set_active_font_cursor_xy(0xB8, y + 0x1A);
                draw_text_at_cursor(LINE((W->rate ^ 1) + 9));
                y += 0x38;
            } else {
                y += 0x1E;
            }
#else
                set_active_font_cursor_xy(0x158, y);
                draw_text_at_cursor(LINE((W->rate ^ 1) + 9));
            }
            y += 0x1E;
#endif
        }
        y = JP_US_PAL_F2(0x140, 0x140, 0x12C);
        n = W->cursor == 0 ? JP_US_PAL_F2(4, 4, 5) : 2;
        first = W->cursor * JP_US_PAL_F2(4, 4, 5) + JP_US_PAL_F2(0x13, 0x13, 0xB);
        set_active_font_packed_rgba(0x80808080);
        msg += first;
        for (j = 0; j < n; y += 0x14, j++) {
            set_active_font_cursor_xy(0x40, y);
            draw_text_at_cursor(msg[j]);
        }
    }
}

/* Runs the picture test; 0 when it has ended. */
s32 step_picture_rate_test(void) {
    switch (W->sub) {
    case 0:
        func_001C2A50(6, 4);
        W->sub++;
        break;
    case 1:
        if (func_001C2E20() == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

/* The picture rate screen: up and down pick a line; left and right change the rate, the others try it or ask
   whether to restart the game with it. */
void step_picture_rate_screen(void *unused, u16 pressed) {
    switch (W->step) {
    case 0:
        stop_three_stream_channels();
        W->unk16C = 0;
        W->timer = 10;
        AreaFade_Start(10);
        W->step++;
        W->sub = 0;
        W->cursor = 0;
        W->restart = 0;
        W->savedRate = W->rate;
        register_unique_render_callback_up(draw_picture_rate_screen);
        break;
    case 1:
        if (--W->timer == 0) {
            W->step++;
        }
        break;
    case 2:
        if ((pressed & 1) && W->cursor != 0) {
            request_bank_twelve_sound_by_event(2);
            W->cursor--;
        } else if ((pressed & 2) && W->cursor < 2) {
            request_bank_twelve_sound_by_event(2);
            W->cursor++;
        } else if (pressed & 0x200) {
            if (W->savedRate != W->rate) {
                gUnsavedChanges[0] = 1;
            }
            request_bank_twelve_sound_by_event(1);
            W->step = 7;
            func_0054A0C0();
        } else {
            switch (W->cursor) {
            case 0:
                if ((pressed & 8) || (pressed & 4)) {
                    W->rate ^= 1;
                    request_bank_twelve_sound_by_event(2);
                }
                break;
            case 1:
                if (pressed & 0x10) {
                    request_bank_twelve_sound_by_event(4);
                    W->step = 3;
                    W->sub = 0;
                }
                break;
            case 2:
                if (pressed & 0x10) {
                    request_bank_twelve_sound_by_event(4);
                    W->step = 4;
                    W->sub = 0;
                }
                break;
            }
        }
        break;
    case 3:
        if (step_picture_rate_test() == 0) {
            W->step = 2;
        }
        break;
    case 4:
        if ((pressed & 8) || (pressed & 4)) {
            W->restart ^= 1;
            request_bank_twelve_sound_by_event(2);
        } else if (pressed & 0x10) {
            if (W->restart == 0) {
                request_bank_twelve_sound_by_event(1);
                W->step = 2;
            } else {
                request_bank_twelve_sound_by_event(4);
                W->step = 5;
            }
        }
        break;
    case 5:
        W->timer = 10;
        AreaFade_Start(9);
        W->step++;
        break;
    case 6:
        if (--W->timer == 0) {
            unregister_render_callback(draw_picture_rate_screen);
            yn_scecom_reboot();
        }
        break;
    case 7:
        W->timer = 10;
        AreaFade_Start(9);
        W->step++;
        break;
    case 8:
        if (--W->timer == 0) {
            unregister_render_callback(draw_picture_rate_screen);
            func_00549AC0();
            return;     /* match: leaves the delay slots before the switch empty */
        }
        break;
    }
}

#ifdef VERSION_F2_PAL
extern MenuText gLanguageBoxes[], gLanguageChoiceBox[], gLanguageLeftArrow[], gLanguageRightArrow[], gLanguageButtons[];
extern LinePos gLanguagePlaces[];
extern u8 D_00343349[];
extern s8 gSetupLanguages[];
char **get_language_screen_text(void);
char **get_language_screen_hint(void);
void load_overlay(s32 n);

/* The language screen: its boxes, the title in the middle, the language picked and the lines about the buttons. */
void draw_language_option_screen(void) {
    char **msg;

    func_0054BFF0(gLanguageBoxes, 5, -1);
    func_0054BFF0(gLanguageChoiceBox, 1, D_002496B4);
    func_0054BFF0(gLanguageLeftArrow, 1, -1);
    func_0054BFF0(gLanguageRightArrow, 1, -1);
    func_0054BFF0(gLanguageButtons, 10, -1);
    msg = get_language_screen_text();
    set_font_square_size(0x18);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_palette_index(0);
    set_active_font_cursor_xy((0x280 - measure_text_width(msg[0]) * 12) / 2, gLanguagePlaces[0].y);
    draw_text_at_cursor(msg[0]);
    set_active_font_cursor_xy(gLanguagePlaces[1].x, gLanguagePlaces[1].y);
    draw_text_at_cursor(msg[W->line + 1]);
    set_active_font_cursor_xy(gLanguagePlaces[2].x, gLanguagePlaces[2].y);
    draw_text_at_cursor(msg[6]);
    set_active_font_cursor_xy(gLanguagePlaces[3].x, gLanguagePlaces[3].y);
    draw_text_at_cursor(get_language_screen_hint()[0]);
}

/* The language screen: left and right go through the five languages, whose texts are loaded as they are picked;
   the back button keeps the language and leaves. */
void step_language_option_screen(void *unused, u16 pressed, u16 held) {
    Options *o = &gOptions;
    s32 pick;

    switch (W->step) {
    case 0:
        W->line = o->language - 1;
        W->unk16C = 0;
        W->timer = 10;
        AreaFade_Start(10);
        W->step++;
        register_unique_render_callback_up(draw_language_option_screen);
        break;
    case 1:
        if (--W->timer == 0) {
            W->step++;
        }
        break;
    case 2:
        if (pressed & 0x200) {
            s8 *shown = &W->language;

            if (*shown != o->language && W->savedLanguage != o->language) {
                gUnsavedChanges[0] = 1;
            }
            D_00343349[0] = o->language;
            *shown = o->language;
            load_overlay(o->language + 9);
            W->step++;
            request_bank_twelve_sound_by_event(4);
        } else {
            pick = W->line;
            if (held & 8) {
                pick++;
                if (pick > 4) {
                    pick = 0;
                }
            }
            if (held & 4) {
                pick--;
                if (pick < 0) {
                    pick = 4;
                }
            }
            if (pick != W->line) {
                W->line = pick;
                request_bank_twelve_sound_by_event(2);
            }
            o->language = gSetupLanguages[pick];
            load_overlay(o->language + 9);
        }
        break;
    case 3:
        W->timer = 10;
        AreaFade_Start(9);
        W->step++;
        break;
    case 4:
        if (--W->timer == 0) {
            unregister_render_callback(draw_language_option_screen);
            func_00549AC0();
            return;     /* match: leaves the delay slots before the switch empty */
        }
        break;
    }
}
#endif
