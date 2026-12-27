/* The PAL games' two setup screens, shown before the notices: the choice of the language (five of them) and the choice
   between 50 and 60 Hz, with a 15 second test of 60 Hz and the screen's position. Both are drawn straight with the engine's
   font and coloured rectangles, since no pictures are loaded yet. The screens' step, page and cursor are in gOptions. */
#include "common.h"
#include "options.h"
#include "system.h"
#include "task.h"

/* gOptions' setup state (the step of the screen that is on). */
enum { SETUP_BEGIN, SETUP_PAGE_1, SETUP_PAGE_2, SETUP_APPLY, SETUP_END = 10, SETUP_END_2, SETUP_CLOSE };

/* The lines of the menu that chooses the refresh rate. */
enum { RATE_TEST_60HZ, RATE_50HZ, RATE_60HZ, RATE_SCREEN_POSITION };

/* The buttons these screens use. */
#define SETUP_OK 0x10
#define SETUP_BACK 0x200
#define SETUP_RESET 0x100
#define PAD_UP 1
#define PAD_DOWN 2
#define PAD_LEFT 4
#define PAD_RIGHT 8

#ifdef VERSION_F2_PAL
#define SAVED_LANGUAGE gSavedOptions[9]
#else
#define SAVED_LANGUAGE gSavedOptions[8]
#endif

#define WHITE 0x80808080

extern s32 gCtrl[];
extern u8 gSavedOptions[];
extern s32 flWidth;
extern s32 flHeight;
extern s8 gSetupLanguages[5];       /* the language of each line */
extern char gSetupCursor[];         /* the character that points at a line */
extern s32 gSetupLineCounts[2];     /* the lines of the refresh rate screen's two pages */
extern f32 gSetupTextScale;
extern const f32 gSetupTitleScale;   /* 1.6 */
extern const f32 gSetupLargeScale;   /* 1.4 */
extern const f32 gSetupHintScale;    /* 1.2 */
extern s16 gOldAdjustX;             /* the screen's position before it is moved */
extern s16 gOldAdjustY;

void play_bank_sound_default(s32 sound, s32 bank);
void register_unique_render_callback_up(void (*draw)(void));
void unregister_render_callback(void (*draw)(void));
void store_screen_adjust(s32 x, s32 y);
void restart_display(s32 mode, s32 depth, s32 field, s32 videoMode, s32 blend);
void alloc_font_texture_resource(void);
void set_active_font_packed_rgba(s32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_width_and_height(s32 width, s32 height);
void draw_text_at_cursor(char *text);
s32 measure_text_width(char *text);
s32 sprintf(char *text, const char *format, ...);
char **get_language_screen_text(void);
char **get_language_screen_hint(void);
char **get_refresh_rate_text(void);
s32 setup_screen_ok(void);
s32 setup_screen_back(void);
void draw_language_screen(void);
void draw_refresh_rate_screen(void);
void test_60hz(void);
void choose_50hz(void);
void choose_60hz(void);
void move_screen(u16 pressed, u16 held);
void set_refresh_rate(s32 is50hz);
void set_setup_text_scale(f32 scale);
void set_setup_text_color(u32 color);
void draw_setup_text(s32 x, s32 y, char *text);
void draw_setup_text_centered(s32 y, char *text);
void draw_gradient_rect(s32 id, s32 x0, s32 y0, s32 x1, s32 y1, s32 r0, s32 g0, s32 b0, s32 r1, s32 g1, s32 b1);
#ifdef VERSION_F2_PAL
s32 get_boot_language(void);
s32 get_boot_refresh_rate(void);
s32 flFlip(s32 wait);
void release_font_texture(void);
void load_eighth_font_into_own_block(s32 a);
void func_001B28B0(s32 a);
void set_display_restart_done(s32 value);
#endif

/* Whether the button that accepts is pressed; plays its sound. */
s32 setup_screen_ok(void) {
    if (gCtrl[0] & SETUP_OK) {
        play_bank_sound_default(0, 0);
        return 1;
    }
    return 0;
}

/* Whether the button that goes back is pressed; plays its sound. */
s32 setup_screen_back(void) {
    if (gCtrl[0] & SETUP_BACK) {
        play_bank_sound_default(1, 0);
        return 1;
    }
    return 0;
}

/* One frame of the language screen. Returns 0 once it has ended. */
s32 run_language_screen(void) {
    s32 i;
#ifdef VERSION_F2_PAL
    s32 language;
#endif
    s32 line;
    u16 held;
    u16 pressed;
    Options *o;

    o = &gOptions;
    pressed = gCtrl[0];
    held = gCtrl[6] | pressed;
    switch (gOptions.setupState) {
    case 0:
        if (o->unk3 != 2) {
            return 0;
        }
#ifdef VERSION_F2_PAL
        language = get_boot_language();
        if (language > 0) {
            o->language = language;
            SAVED_LANGUAGE = o->language;
            o->setupState = 3;
            break;
        }
#endif
        register_unique_render_callback_up(draw_language_screen);
        o->setupState++;
        o->setupPage = 0;
        /* fallthrough */
    case 1:
        o->setupState++;
        for (i = 0; i < 5; i++) {
            if (o->language == gSetupLanguages[i]) {
                break;
            }
        }
        i = i <= 4 ? i : 0;
        o->setupPage = i;
        return 1;
    case 2:
        if (setup_screen_ok()) {
            SAVED_LANGUAGE = o->language;
            o->setupState++;
        } else {
            line = o->setupPage;
            if (held & PAD_DOWN) {
                line++;
                if (line > 4) {
                    line = 0;
                }
            }
            if (held & PAD_UP) {
                line--;
                if (line < 0) {
                    line = 4;
                }
            }
            if (line != o->setupPage) {
                o->setupPage = line;
                o->setupStep = 0;
                o->setupLine = 0;
                play_bank_sound_default(2, 0);
            } else if (o->setupStep == 0) {     /* the cursor moves down and up again */
                o->setupLine++;
                if (o->setupLine == 4) {
                    o->setupStep = 1;
                }
            } else {
                o->setupLine--;
                if (o->setupLine == 0) {
                    o->setupStep = 0;
                }
            }
            o->language = gSetupLanguages[line];
        }
        break;
    case 3:
        o->setupState++;
        /* fallthrough */
    case 4:
        o->setupState++;
        unregister_render_callback(draw_language_screen);
        return 1;
    case 5:
        return 0;
    }
    return 1;
}

/* Draws the language screen: its title, the five languages and the line below them in the chosen language. */
void draw_language_screen(void) {
    char **text;
    s32 i;
    s32 row = 0;
    Options *o = &gOptions;

    text = get_language_screen_text();
    set_setup_text_scale(2.0f);
    set_setup_text_color(WHITE);
    draw_setup_text(50, 100, text[0]);
    set_setup_text_scale(1.5f);
    row += 2;
    for (i = 1; i < 6; i++) {
        if (i - 1 == o->setupPage) {
            set_setup_text_scale(gSetupHintScale);
            set_setup_text_color(WHITE);
            draw_setup_text(50, o->setupLine + (row * 30 + 100), gSetupCursor);
            set_setup_text_scale(1.5f);
        }
        set_setup_text_color(i - 1 == o->setupPage ? WHITE : 0x22808080);
        draw_setup_text(82, row * 30 + 100, text[i]);
        row++;
    }
    text = get_language_screen_hint();
    set_setup_text_scale(1.0f);
    set_setup_text_color(WHITE);
    draw_setup_text(82, 340, text[0]);
}

/* One frame of the refresh rate screen. Returns 1 while it is on, 0 once a rate is chosen and -1 when the player goes
   back to the language. */
s32 run_refresh_rate_screen(void) {
    Options *o = &gOptions;
    u16 pressed = gCtrl[0];
    u16 held = gCtrl[6] | pressed;
#ifdef VERSION_F2_PAL
    s32 rate;
#endif

    switch (gOptions.setupState) {
    case SETUP_BEGIN:
        if (o->unk3 != 2) {
            return 0;
        }
#ifdef VERSION_F2_PAL
        rate = get_boot_refresh_rate();
        if (rate >= 0) {
            set_refresh_rate(rate);
            o->setupState = SETUP_END;
            o->setupPage = 0;
            o->setupLine = 0;
            o->setupTimer = 0;
            break;
        }
#endif
        o->setupState++;
        o->setupPage = 0;
        o->setupLine = 0;
        register_unique_render_callback_up(draw_refresh_rate_screen);
        break;
    case SETUP_PAGE_1:
        if (setup_screen_ok()) {
            if (o->setupLine == 0) {
                o->setupState = SETUP_END;
                o->setupTimer = 0;
            } else {
                o->setupState++;
                o->setupPage = 1;
                o->setupLine = 0;
            }
        } else if (setup_screen_back()) {
            o->setupState = SETUP_END;
            o->setupTimer = -1;
        } else {
            s32 line;
            s16 old = o->setupLine;
            s32 count = gSetupLineCounts[o->setupPage];

            line = old;

            if (pressed & PAD_DOWN) {
                line++;
                if (line > count - 1) {
                    line = count - 1;
                }
            }
            if (pressed & PAD_UP) {
                line--;
                if (line < 0) {
                    line = 0;
                }
            }
            if (line != old) {
                o->setupLine = line;
                play_bank_sound_default(2, 0);
            }
        }
        break;
    case SETUP_PAGE_2:
        if (setup_screen_ok()) {
            o->setupState++;
            o->setupStep = 0;
        } else if (setup_screen_back()) {
            o->setupState--;
            o->setupPage = 0;
            o->setupLine = 1;
        } else {
            s16 old = o->setupLine;
            s32 count = gSetupLineCounts[o->setupPage];
            s32 line = old;

            if (pressed & PAD_DOWN) {
                line++;
                if (line > count - 1) {
                    line = count - 1;
                }
            }
            if (pressed & PAD_UP) {
                line--;
                if (line < 0) {
                    line = 0;
                }
            }
            if (line != old) {
                o->setupLine = line;
                play_bank_sound_default(2, 0);
            }
        }
        break;
    case SETUP_APPLY:
        switch (o->setupLine) {
        case RATE_TEST_60HZ:
            test_60hz();
            break;
        case RATE_50HZ:
            choose_50hz();
            break;
        case RATE_60HZ:
            choose_60hz();
            break;
        case RATE_SCREEN_POSITION:
            move_screen(pressed, held);
            break;
        }
        break;
    case SETUP_END:
        o->setupState++;
        /* fallthrough */
    case SETUP_END_2:
        o->setupState++;
        break;
    case SETUP_CLOSE:
#ifdef VERSION_F2_PAL
        set_display_restart_done(1);
#endif
        unregister_render_callback(draw_refresh_rate_screen);
        return o->setupTimer;
    }
    return 1;
}

/* Shows the picture at 60 Hz for 15 seconds, or until a button is pressed: the accepting one keeps it. */
void test_60hz(void) {
    Options *o = &gOptions;

    switch (gOptions.setupStep) {
    case 0:
        o->setupStep++;
        o->setupPage = 2;
        o->setupTimer = 900;
        if (o->unkCE != 0) {
            set_refresh_rate(0);
        }
        /* fallthrough */
    case 1:
        if (setup_screen_ok()) {
            o->setupState = SETUP_PAGE_2;
            o->setupPage = 1;
        } else if (setup_screen_back()) {
        end_test:
            o->setupStep++;
        } else if (--o->setupTimer <= 0) {
            goto end_test;
        }
        break;
    case 2:
        o->setupState = SETUP_PAGE_2;
        o->setupPage = 1;
        set_refresh_rate(1);
        break;
    }
}

/* Goes to 50 Hz, unless it is on already. */
void choose_50hz(void) {
    gOptions.setupState = SETUP_PAGE_2;
    if (gOptions.unkCE == 0) {
        set_refresh_rate(1);
    }
}

/* Goes to 60 Hz, unless it is on already. */
void choose_60hz(void) {
    gOptions.setupState = SETUP_PAGE_2;
    if (gOptions.unkCE != 0) {
        set_refresh_rate(0);
    }
}

/* Moves the picture with the direction buttons. The button that goes back puts it where it was. */
void move_screen(u16 pressed, u16 held) {
    Options *o = &gOptions;

    switch (gOptions.setupStep) {
    case 0:
        o->setupStep++;
        o->setupPage = 3;
        gOldAdjustX = o->adjustX;
        gOldAdjustY = o->adjustY;
        /* fallthrough */
    case 1:
        if (setup_screen_ok()) {
            o->setupState = SETUP_PAGE_2;
            o->setupPage = 1;
            gSavedOptions[6] = o->adjustX;
            gSavedOptions[7] = o->adjustY;
        } else if (setup_screen_back()) {
            o->setupState = SETUP_PAGE_2;
            o->setupPage = 1;
            o->adjustX = gOldAdjustX;
            o->adjustY = gOldAdjustY;
            gSavedOptions[6] = o->adjustX;
            gSavedOptions[7] = o->adjustY;
            store_screen_adjust(gOldAdjustX, gOldAdjustY);
        } else if ((pressed & SETUP_RESET) && (o->adjustX != 0 || o->adjustY != 0)) {
            play_bank_sound_default(0, 0);
            o->adjustX = 0;
            o->adjustY = 0;
            store_screen_adjust(0, 0);
        } else {
            s32 x = o->adjustX;
            s32 y = o->adjustY;

            if (held & PAD_RIGHT) {
                if (x < 16) {
                    x += 2;
                }
            }
            if (held & PAD_LEFT) {
                if (x > -16) {
                    x -= 2;
                }
            }
            if (held & PAD_DOWN) {
                if (y < 16) {
                    y += 2;
                }
            }
            if (held & PAD_UP) {
                if (y > -16) {
                    y -= 2;
                }
            }
            if (x != o->adjustX || y != o->adjustY) {
                o->adjustX = x;
                o->adjustY = y;
                store_screen_adjust(x, y);
                play_bank_sound_default(2, 0);
            }
        }
        break;
    }
}

/* Restarts the display at 50 Hz (1) or 60 Hz (0). The font's texture is lost with the rest of the GS memory, so it is made
   again. */
void set_refresh_rate(s32 is50hz) {
    Options *o = &gOptions;
#ifdef VERSION_F2_PAL
    s32 i;

    for (i = 0; i < 20; i++) {
        flFlip(1);
    }
    release_font_texture();
#endif
    o->unkCE = is50hz;
    if (is50hz == 0) {
        restart_display(4, 4, 1, 0, 1);
    } else {
        restart_display(4, 4, 1, 1, 1);
    }
#ifdef VERSION_F2_PAL
    store_screen_adjust(o->adjustX, o->adjustY);
    alloc_font_texture_resource();
    load_eighth_font_into_own_block(0);
    func_001B28B0(0);
#else
    if (o->fontTbp != 0) {
        alloc_font_texture_resource();
    }
    store_screen_adjust(o->adjustX, o->adjustY);
#endif
}

/* Sets the size of the text, 1 being 16 pixels. */
void set_setup_text_scale(f32 scale) {
    s32 size = 16.0f * scale;

    set_font_width_and_height(size, size);
    gSetupTextScale = scale;
}

/* Sets the colour of the text. */
void set_setup_text_color(u32 color) {
    set_active_font_packed_rgba(color);
}

/* Draws a line of text at x, y. */
void draw_setup_text(s32 x, s32 y, char *text) {
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
}

/* Draws a line of text at y, in the middle of the screen. */
void draw_setup_text_centered(s32 y, char *text) {
    s32 half = (s32)(16.0f * gSetupTextScale) / 2;

    set_active_font_cursor_xy((640 - half * measure_text_width(text)) / 2, y);
    draw_text_at_cursor(text);
}

/* Draws the refresh rate screen's page: 0 the first question, 1 the menu, 2 the 60 Hz test and 3 the screen's
   position, with its frame. */
void draw_refresh_rate_screen(void) {
    char count[32];
    s32 i;
    char **text;
    char **lines;
    Options *o = &gOptions;

    text = get_refresh_rate_text();

    switch (gOptions.setupPage) {
    case 0:
        draw_gradient_rect(0, 0, 0, 640, 512, 64, 0, 0, 104, 82, 62);
        set_setup_text_scale(1.5f);
        for (i = 0; i < 2; i++) {
            set_setup_text_color(i == o->setupLine ? WHITE : 0x22808080);
            draw_setup_text_centered(i * 32 + 204, text[i]);
        }
        set_setup_text_scale(1.0f);
        draw_setup_text_centered(360, text[2]);
        draw_setup_text_centered(380, text[3]);
        draw_setup_text_centered(400, text[4]);
        break;
    case 1:
        draw_gradient_rect(0, 0, 0, 640, 512, 0, 0, 64, 62, 82, 104);
        draw_gradient_rect(1, 0, 66, 540, 68, 150, 150, 250, 20, 20, 64);
        draw_gradient_rect(2, 25, 36, 28, 88, 150, 150, 250, 0, 0, 34);
        lines = text + 5;
        set_setup_text_scale(gSetupHintScale);
        for (i = 0; i < 4; i++) {
            set_setup_text_color(i == o->setupLine ? 0x80008080 : 0x80803209);
            draw_setup_text(50, i * 30 + 136, lines[i]);
        }
        set_setup_text_scale(1.0f);
        set_setup_text_color(0x80005500);
        switch (o->setupLine) {
        case RATE_TEST_60HZ:
            draw_setup_text_centered(384, lines[4]);
            draw_setup_text_centered(402, lines[5]);
            break;
        case RATE_50HZ:
            draw_setup_text_centered(384, lines[1]);
            break;
        case RATE_60HZ:
            draw_setup_text_centered(384, lines[2]);
            break;
        case RATE_SCREEN_POSITION:
            draw_setup_text_centered(384, lines[6]);
            draw_setup_text_centered(402, lines[7]);
            break;
        }
        set_setup_text_scale(gSetupLargeScale);
        set_setup_text_color(WHITE);
        draw_setup_text(40, 24, lines[o->unkCE + 8]);
        break;
    case 2:
        draw_gradient_rect(0, 0, 0, 640, 512, 0, 64, 0, 62, 104, 64);
        lines = text + 15;
        set_setup_text_color(WHITE);
        set_setup_text_scale(gSetupHintScale);
        draw_setup_text_centered(160, lines[0]);
        set_setup_text_scale(1.0f);
        draw_setup_text_centered(190, lines[1]);
        draw_setup_text_centered(210, lines[2]);
        draw_setup_text_centered(230, lines[3]);
        set_setup_text_scale(gSetupTitleScale);
        sprintf(count, "%d", o->setupTimer / 60);
        draw_setup_text_centered(260, count);
        break;
    case 3:
        draw_gradient_rect(0, 0, 0, 640, 512, 128, 128, 128, 128, 128, 128);
        draw_gradient_rect(1, 2, 2, 638, 510, 64, 64, 0, 104, 104, 64);
        draw_gradient_rect(2, 20, 20, 22, 40, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(3, 20, 20, 40, 22, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(4, 620, 20, 618, 40, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(5, 600, 20, 620, 22, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(6, 20, 492, 22, 472, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(7, 20, 20, 40, 22, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(8, 20, 492, 40, 490, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(9, 20, 492, 22, 472, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(10, 620, 492, 600, 490, 128, 0, 0, 128, 0, 0);
        draw_gradient_rect(11, 620, 492, 618, 472, 128, 0, 0, 128, 0, 0);
        lines = text + 19;
        set_setup_text_color(WHITE);
        set_setup_text_scale(gSetupHintScale);
        draw_setup_text_centered(160, lines[0]);
        draw_setup_text_centered(184, lines[1]);
        set_setup_text_scale(1.0f);
        draw_setup_text_centered(214, lines[2]);
        draw_setup_text_centered(234, lines[3]);
        break;
    }
}
