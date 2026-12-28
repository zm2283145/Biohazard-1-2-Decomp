// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* US FILE 1 V2.00 AND PAL FILE 1 | regional > menus > option_screens_f1.c */
#include "common.h"
#include "menu_ver.h"
#include "demopages.h"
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
typedef struct {
    s16 x, y, w;
} PadPos;
typedef struct {
    struct {
        s16 a, b;
    } p[3];
} BoxPairs;
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
} DemoTask;
extern void *D_0023BE40;
extern u8 gUnsavedChanges[], gAutosaveOn[];
extern u32 D_0023A448, D_0023A44C;
extern MenuText D_00559950[], D_00559998[], D_00559AE0[], D_00559D70[], D_00559E80[], D_00559FA0[], D_0055A0E0[], D_0055A128[], D_0055A14C[], D_0055A158[], D_0055A164[], D_0055A170[];
extern s16 D_005599B0[][4], D_00559A00[][4], D_005599E0[][2], D_00559A40[][2];
extern PadPos D_00559A60[];
extern u32 D_00559D50[];
extern LinePos D_00559E60[], D_00559F88[], D_0055A0B0[], D_0055A230[];
extern char *D_0055B050[], *D_0055B070[], *D_0055B090[], *D_0055B160[], *D_0055B178[], *D_0055B190[], *D_0055B1C0[], **D_0055B140[];
extern f32 D_00239CC4;
extern char D_00560E88[], D_00560E90[], D_00560E98[], D_00560ED8[], D_00560EE0[], D_00560EE8[], D_00560EF0[], D_00560EF8[], D_00560F00[];
s32 strlen(const char *s);
s32 strcmp(const char *a, const char *b);
s32 measure_text_width(char *s);
void Movie_StartOptionsLoop(void);
void Movie_StopAndDestroy(void);
void PatchLoadinDNAS_Init(void);
s32 func_001D99C0(void);

char *strcpy(char *d, const char *s);
s32 sprintf(char *buf, const char *fmt, ...);
void func_0054BFF0(MenuText *t, s32 n, u32 color);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
void AreaFade_Start(s32 n);
void AreaFade_ResetAndClearPause(void);
void Frame_RunSystemFrames(s32 n);
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 id);
void register_unique_render_callback_up(void (*f)(void));
void unregister_render_callback(void (*f)(void));
void draw_scrolling_menu_background_part(void);
s32 func_0054A610(u16 pad, s32 cur, s32 n, s32 step);
s32 func_0054A680(u16 pad, s32 cur, s32 n, s32 step);
s32 func_0054A700(u16 pad, s32 cur, s32 n, s32 step);
void func_0054A0C0(void);
void func_005498E0(void);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
void start_vibration_pattern_ungated(s32 a, s32 b);
s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void start_voice_member_5_stream(s32 a, s32 b);
void apply_stereo_mono_option(s32 sound);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void set_screen_adjust(s32 x, s32 y);
void func_0054C240(void);
void Brightness_DrawTint(void);
void reset_data_check_state(void);
void reset_update_patch_pointers(void);
s32 step_dnas_data_check(s32 a, s32 b, s32 c);
extern s32 gCurrentUpdatePatch[], gCurrentUpdatePatchWork[], gCurrentUpdatePatchInfo[];
void step_quit_confirm_screen(void *w, u16 pressed);
void step_disc_source_screen(void *w, u16 pressed);
void draw_options_menu(void);
void draw_pad_settings_screen(void);
void draw_sound_settings_screen(void);
void draw_brightness_screen(void);
void draw_position_screen(void);
void draw_save_data_screen(void);
void step_pad_settings_screen(void *w, u16 pressed, u16 held);
void step_sound_settings_screen(void *w, u16 pressed, u16 held);
void step_brightness_screen(void *w, u16 pressed, u16 held);
void step_position_screen(void *w, u16 pressed, u16 held);
void step_save_data_screen(void *w, u16 pressed, u16 held);

static inline s32 MarkerTravel(s32 v) {
    return D_00239CC4 * v;
}
static inline void LowerBrightness(u8 *v, s32 off) {
    if (off == 0) {
        *v -= 2;
    } else if (off > 0) {
        if (*v - 1 > 0x38) {
            *v -= 1;
        }
    } else {
        if (*v - 2 > 0x38) {
            *v -= 2;
        }
    }
}
static inline void RaiseBrightness(u8 *v, s32 off) {
    if (off == 0) {
        *v += 1;
    } else if (off > 0) {
        if (*v + 1 < 0xA4) {
            *v += 1;
        }
    } else {
        if (*v + 2 < 0xA4) {
            *v += 2;
        }
    }
}
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 unk3;
    u8 unk4[2];
    u16 line;               /* 0x6: the picked line */
    u16 unk8;
    u16 unkA;
    u8 sound;               /* 0xC: mono or stereo */
    u8 bgmVol;              /* 0xD */
    u8 seVol;               /* 0xE */
    u8 padType;             /* 0xF: controller layout A to F */
    u8 vibration;           /* 0x10 */
    u8 brightness;          /* 0x11: being set */
    s8 adjustX;             /* 0x12: the screen position being set */
    s8 adjustY;             /* 0x13 */
#ifdef VERSION_F1_PAL
    u8 language;            /* 0x14: the text language being set */
#endif
    u8 savedBrightness;     /* 0x14, on PAL 0x15: as it was on entry */
    u8 unk15;
#ifdef VERSION_F1_PAL
    u8 unk17[0x15C - 0x17];
#else
    u8 unk16[0x15C - 0x16];
#endif
    s32 unk15C;             /* 0x15C */
    s32 timer;              /* 0x160: frames left in the step */
} SettingsScreenWork;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x18 - 6];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x154 - 0x24];
    s32 timer;          /* 0x154: frames left in the step */
    u8 unk158[4];
    s32 unk15C;
    u8 unk160[0x168 - 0x160];
    s32 itemCount;      /* 0x168: lines to pick from */
    s32 extended;       /* 0x16C: set when the longer list is shown */
    u8 unk170[0x17C - 0x170];
    s32 unk17C;         /* 0x17C: frames counted while unk15C is set (and flag 0x52 clear) */
    s32 unk180;
    u8 unk184[4];
    s32 unk188;
} OptionWork;
#define SUB ((SettingsScreenWork *)D_0023BE40)
#ifdef VERSION_F1_PAL
void func_1B5090(char *s);
#define DRAW_TEXT(s) func_1B5090(s)
char **get_options_menu_text(void);
char **get_button_action_names(void);
char ***get_button_layout_lists(void);
char **get_brightness_screen_text(void);
char **get_screen_adjust_text(void);
char **get_sound_settings_text(void);
char **get_save_load_settings_text(void);
void step_language_screen(void *w, u16 pressed, u16 held);
extern char D_0054F150[];
extern s8 gSetupLanguages[];    /* the languages in the order they are offered */
extern u8 D_0032D7E8[];
extern MenuText D_00543820[], D_00543868[], D_00543874[], D_00543880[], D_0054388C[];
extern LinePos D_00543810[];
char **get_language_screen_text(void);
char **get_language_screen_hint(void);
void draw_language_screen(void);
extern char **D_0054D560[], **D_0054D580[], **D_0054D5A0[], **D_0054D5C0[], **D_0054D5E0[], **D_0054D600[], **D_0054D620[], **D_0054D640[], **D_0054D660[];
extern u8 *D_0054D680[];
#else
#define DRAW_TEXT(s) draw_text_at_cursor(s)
#endif
#define OPT ((OptionWork *)D_0023BE40)

static void func_00549AC0(void) {
    SUB->unk3 = 0;
    SUB->step = 0;
    SUB->unk1 = 0;
    SUB->unkA = 0;
    SUB->unk8 = 0;
    SUB->line = 0;
}

#pragma push
#pragma optimization_level 4
void step_options_menu(DemoTask *w, u16 pressed, u16 held) {
    switch (OPT->step) {
    case 0:
        if (OPT->unk15C == 0) {
            Movie_StartOptionsLoop();
            OPT->unk15C = 1;
            AreaFade_Start(8);
            OPT->timer = 16;
            OPT->step++;
        } else {
            AreaFade_Start(10);
            OPT->timer = 10;
            OPT->step += 2;
        }
        register_unique_render_callback_up(draw_options_menu);
        return;
    case 1:
        if (--OPT->timer == 0) {
            OPT->timer = 20;
            OPT->step++;
        }
        AreaFade_Start(8);
        return;
    case 2:
        if (--OPT->timer == 0) {
            OPT->step++;
            return;
        }
        break;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
#ifdef VERSION_F1_PAL
            OPT->cursor = OPT->itemCount - 1;
            OPT->timer = 20;
            AreaFade_Start(7);
            OPT->step++;
            OPT->unk2 = 0;
            return;
#else
            if (OPT->cursor != OPT->itemCount - 1) {
                OPT->cursor = OPT->itemCount - 1;
            } else {
                OPT->timer = 20;
                AreaFade_Start(7);
                OPT->step++;
                OPT->unk2 = 0;
                return;
            }
#endif
        }
        if (pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            OPT->timer = 10;
            AreaFade_Start(9);
            OPT->step++;
            OPT->unk2 = 0;
            return;
        } else {
            s32 keys = pressed | held;
            if ((keys & 1) && OPT->cursor != 0) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor--;
                return;
            } else if ((keys & 2) && OPT->cursor != OPT->itemCount - 1) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor++;
                return;
            }
        }
        break;
    case 4:
        if (--OPT->timer == 0) {
            unregister_render_callback(draw_options_menu);
            if (OPT->cursor == OPT->itemCount - 1) {
                Movie_StopAndDestroy();
                OPT->unk15C = 0;
                Frame_RunSystemFrames(3);
                AreaFade_ResetAndClearPause();
                w->sub++;
                return;
            }
            OPT->step++;
            return;
        }
        break;
    case 5:
#ifdef VERSION_F1_PAL
        switch (OPT->cursor) {
        case 0:
            step_pad_settings_screen(w, pressed, held);
            break;
        case 1:
            step_sound_settings_screen(w, pressed, held);
            break;
        case 2:
            step_brightness_screen(w, pressed, held);
            break;
        case 3:
            step_position_screen(w, pressed, held);
            break;
        case 4:
            step_language_screen(w, pressed, held);
            break;
        case 5:
            step_save_data_screen(w, pressed, held);
            break;
        case 6:
            break;
        }
#else
        if (OPT->extended == 0) {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_settings_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_position_screen(w, pressed, held);
                break;
            case 4:
                step_save_data_screen(w, pressed, held);
                break;
            case 5:
                break;
            }
        } else {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_settings_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_position_screen(w, pressed, held);
                break;
            case 4:
                step_save_data_screen(w, pressed, held);
                break;
            case 5:
                step_disc_source_screen(w, pressed);
                break;
            case 6:
                break;
            }
        }
#endif
        break;
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4
#ifdef VERSION_F1_PAL
void draw_options_menu(void) {
    s16 *at;
    BoxPairs box;
    s32 i;
    char **msg;
    s32 w;

    func_0054BFF0(D_00559950, 6, -1);
    box = *(BoxPairs *)D_00559998;
    at = D_00559A00[0];
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    msg = get_options_menu_text();
    for (i = 0; i < OPT->itemCount + 1; i++) {
        w = measure_text_width(*msg) * 12;
        if (i != 0) {
            at++;
            box.p[1].b = *at++;
            at++;
            box.p[2].b = *at++;
            box.p[1].a = (0x280 - (w + 0x28)) / 2;
            box.p[2].a = w + 0x28;
            if (i - 1 == OPT->cursor && OPT->step != 0) {
                func_0054BFF0((MenuText *)&box, 1, D_0023A44C);
            } else {
                func_0054BFF0((MenuText *)&box, 1, D_0023A448);
            }
        }
        set_active_font_cursor_xy((0x280 - w) / 2, D_00559A40[i][1]);
        DRAW_TEXT(*msg++);
    }
}
#else
void draw_options_menu(void) {
    MenuText label;
    s16 *box;
    s32 i;

    func_0054BFF0(D_00559950, 6, -1);
    label = *(MenuText *)D_00559998;
    box = OPT->extended == 0 ? D_005599B0[0] : D_00559A00[0];
    for (i = 0; i < OPT->itemCount; i++) {
        label.x = box[0];
        label.y = box[1];
        label.w = box[2];
        label.h = box[3];
        box += 4;
        if (i == OPT->cursor && OPT->step != 0) {
            func_0054BFF0(&label, 1, D_0023A44C);
        } else {
            func_0054BFF0(&label, 1, D_0023A448);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    if (OPT->extended == 0) {
        for (i = 0; i < OPT->itemCount + 1; i++) {
            set_active_font_cursor_xy(D_005599E0[i][0], D_005599E0[i][1]);
            draw_text_at_cursor(D_0055B070[i]);
        }
        return;
    } else {
        for (i = 0; i < OPT->itemCount + 1; i++) {
            set_active_font_cursor_xy(D_00559A40[i][0], D_00559A40[i][1]);
            draw_text_at_cursor(D_0055B050[i]);
        }
        return;
    }
}
#endif
#pragma pop

void step_brightness_screen(void *unused, u16 pressed, u16 held) {
    switch (SUB->step) {
    case 0:
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        register_unique_render_callback_up(draw_brightness_screen);
        return;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        SUB->unk15 = 0;
        SUB->savedBrightness = gOptions.brightness;
        SUB->step++;
        break;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->brightness = 0x80;
        } else {
            s32 pad = held | pressed;

            if (pad & 4) {
                s32 off = SUB->brightness - 0x80;

                LowerBrightness(&SUB->brightness, off);
                if (off != SUB->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            } else if (pad & 8) {
                u8 *value = &SUB->brightness;    /* match: held before the side is read */
                s32 off = *value - 0x80;

                RaiseBrightness(value, off);
                if (off != SUB->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 4:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 5:
        if (--SUB->timer == 0) {
            u8 previous;
            SettingsScreenWork *w;

            unregister_render_callback(draw_brightness_screen);
            w = SUB;
            previous = w->savedBrightness;
            if (previous != gOptions.brightness) {
                gOptions.brightness = w->brightness;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
            } else {
                gOptions.brightness = previous;
                func_00549AC0();
            }
        }
        break;
    default:
        return;
    }
}

#ifdef VERSION_F1_PAL
void draw_brightness_screen(void) {
    s32 i;
    BoxPairs box;
    s32 v;
    MenuText *t;
    char buf[0x10];
    char **msg;
    s32 x;
    s32 y;

    msg = get_brightness_screen_text();
    gOptions.brightness = SUB->brightness;
    func_0054C240();
    for (t = D_00559D70, i = 0; i < 17; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (i == 5) {
            func_0054BFF0(t, 1, D_0023A44C);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    box = *(BoxPairs *)t;
    t++;
    v = SUB->brightness - 0x80;
    if (v != 0) {
        if (v > 0) {
            s32 d = MarkerTravel(v);

            box.p[1].a += d;
        } else {
            s32 d = MarkerTravel(-v / 2);

            box.p[1].a -= d;
        }
    }
    func_0054BFF0((MenuText *)&box, 1, -1);
    for (i = 0; i < 2; i++, t++) {
        func_0054BFF0(t, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 7; i++) {
        if (gOptions.language == 3) {
            if (i > 0 && i < 5) {
                set_font_square_size(0x12);
            } else {
                set_font_square_size(0x18);
            }
        }
        x = D_00559E60[i].x;
        y = D_00559E60[i].y;
        if (i == 0) {
            s32 chars = measure_text_width(msg[i]);

            chars *= 12;
            x = (0x280 - chars) / 2;
        }
        set_active_font_cursor_xy(x, y);
        DRAW_TEXT(msg[i]);
    }
    if (v == 0) {
        sprintf(buf, D_00560E88, v);
    } else if (v > 0) {
        sprintf(buf, D_00560E90, v);
    } else {
        sprintf(buf, D_00560E98, v / 2);
    }
    set_active_font_cursor_xy(0x20C, 0x158);
    DRAW_TEXT(buf);
    Brightness_DrawTint();
}
#else
void draw_brightness_screen(void) {
    s32 i;
    BoxPairs box;
    s32 v;
    MenuText *t;
    char buf[0x10];

    gOptions.brightness = SUB->brightness;
    func_0054C240();
    for (t = D_00559D70, i = 0; i < 17; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (i == 5) {
            func_0054BFF0(t, 1, D_0023A44C);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    box = *(BoxPairs *)t;
    t++;
    v = SUB->brightness - 0x80;
    if (v != 0) {
        if (v > 0) {
            s32 d = MarkerTravel(v);

            box.p[1].a += d;
        } else {
            s32 d = MarkerTravel(-v / 2);

            box.p[1].a -= d;
        }
    }
    func_0054BFF0((MenuText *)&box, 1, -1);
    for (i = 0; i < 2; i++, t++) {
        func_0054BFF0(t, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 7; i++) {
        set_active_font_cursor_xy(D_00559E60[i].x, D_00559E60[i].y);
        draw_text_at_cursor(D_0055B160[i]);
    }
    if (v == 0) {
        sprintf(buf, D_00560E88, v);
    } else if (v > 0) {
        sprintf(buf, D_00560E90, v);
    } else {
        sprintf(buf, D_00560E98, v / 2);
    }
    set_active_font_cursor_xy(0x20C, 0x158);
    draw_text_at_cursor(buf);
    Brightness_DrawTint();
}
#endif

void step_pad_settings_screen(void *unused, u16 pressed, u16 held) {
    switch (SUB->step) {
    default:
        return;
    case 0:
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        register_unique_render_callback_up(draw_pad_settings_screen);
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->padType = 0;
            SUB->vibration = 1;
        } else {
            s32 pad = held | pressed;
            s32 v = func_0054A610(pad, SUB->line, 2, 1);

            if (v != SUB->line) {
                SUB->line = v;
            } else {
                switch (SUB->line) {
                case 0:
                    v = func_0054A680(pad, SUB->padType, 6, 1);
                    if (v != SUB->padType) {
                        SUB->padType = v;
                    }
                    break;
                case 1:
                    v = func_0054A700(pad, SUB->vibration, 2, 1);
                    if (v != SUB->vibration) {
                        SUB->vibration = v;
                        if (SUB->vibration == 1) {
                            start_vibration_pattern_ungated(0, 2);
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        if (--SUB->timer == 0) {
            u8 x;
            SettingsScreenWork *w;

            unregister_render_callback(draw_pad_settings_screen);
            w = SUB;
            x = w->padType;
            if (gOptions.buttonType != x || gOptions.vibration != w->vibration) {
                gOptions.buttonType = x;
                gOptions.vibration = w->vibration;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
            } else {
                func_00549AC0();
            }
        }
        break;
    }
}

#ifdef VERSION_F1_PAL
void draw_pad_settings_screen(void) {
    s32 x;
    s32 y;
    s32 width;
    char letter[8];
    s32 size;
    char **names;
    char *s;
    s32 i;
    s32 off;
    char **buttons;
    s32 k;
    char ***layouts;
    MenuText *t;
    char **line;

    for (k = 0, t = D_00559AE0; k < 52; k++, t++) {
        if (k == 0x2C || k == 0x2E || (k == 0xD && SUB->vibration == 0) || (k == 0xE && SUB->vibration == 1)) {
            continue;
        }
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (k >= 7 && k < 9) {
            if (k - 7 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        } else if (k >= 0x11 && k < 0x1E) {
            func_0054BFF0(t, 1, D_00559D50[SUB->padType]);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    names = get_button_action_names();
    layouts = get_button_layout_lists();
    size = 0x12;
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(size);
    for (i = 0; i < 8; i++) {
        s = names[i];
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        off = (width - measure_text_width(s) * (size / 2)) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        DRAW_TEXT(s);
    }
    buttons = layouts[SUB->padType];
    for (; i < 11; i++) {
        s32 chars;

        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        if (gOptions.language == 3) {
            if (strcmp(*(&buttons[i] - 8), D_0054F150) == 0) {
                y++;
                size = 0x11;
            } else {
                size = 0x12;
            }
            set_font_square_size(size);
        }
        line = &buttons[i] - 8;
        chars = measure_text_width(*line);
        chars *= size / 2;
        off = (width - chars) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        DRAW_TEXT(*line);
    }
    if (gOptions.language == 3) {
        size = 0x12;
        set_font_square_size(size);
    }
    for (; i < 13; i++) {
        s32 chars;

        s = names[i - 3];
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        chars = measure_text_width(s);
        chars *= size / 2;
        off = (width - chars) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        DRAW_TEXT(s);
    }
    set_font_square_size(0x18);
    for (; i < 21; i++) {
        s = names[i - 3];
        if (i == 0x11 && SUB->vibration == 0) {
            continue;
        }
        if (i == 0x12 && SUB->vibration == 1) {
            continue;
        }
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        if (i - 3 == 10) {
            s32 chars = measure_text_width(s);

            chars *= 12;
            x = (0x280 - chars) / 2;
        }
        set_active_font_cursor_xy(x, y);
        if (i == 0xF) {
            letter[0] = (s8)SUB->padType + 'A';
            letter[1] = '\0';
            DRAW_TEXT(letter);
        } else {
            DRAW_TEXT(s);
        }
    }
}
#else
void draw_pad_settings_screen(void) {
    char **line;
    s32 off;
    s32 x;
    s32 y;
    s32 width;
    char *s;
    s32 i;
    s32 k;
    MenuText *t;

    for (k = 0, t = D_00559AE0; k < 52; k++, t++) {
        if (k == 0x2C || k == 0x2E || (k == 0xD && SUB->vibration == 0) || (k == 0xE && SUB->vibration == 1)) {
            continue;
        }
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (k >= 7 && k < 9) {
            if (k - 7 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        } else if (k >= 0x11 && k < 0x1E) {
            func_0054BFF0(t, 1, D_00559D50[SUB->padType]);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 8; i++) {
        s = D_0055B090[i];
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        off = (width - strlen(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    {
        char **buttons = D_0055B140[SUB->padType];

        for (; i < 11; i++) {
            x = D_00559A60[i].x;
            y = D_00559A60[i].y;
            width = D_00559A60[i].w;
            line = &buttons[i] - 8;   /* match: entry i - 8, with the offset applied after the index */
            off = (width - strlen(*line) * 10) / 2;
            set_active_font_cursor_xy(x + off, y + 2);
            draw_text_at_cursor(*line);
        }
    }
    for (; i < 13; i++) {
        s = D_0055B090[i - 3];
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        off = (width - strlen(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    set_font_square_size(0x18);
    for (; i < 21; i++) {
        char letter[8];

        s = D_0055B090[i - 3];
        if (i == 0x11 && SUB->vibration == 0) {
            continue;
        }
        if (i == 0x12 && SUB->vibration == 1) {
            continue;
        }
        set_active_font_cursor_xy(D_00559A60[i].x, D_00559A60[i].y);
        if (i == 0xF) {
            letter[0] = (s8)SUB->padType + 'A';
            letter[1] = '\0';
            draw_text_at_cursor(letter);
        } else {
            draw_text_at_cursor(s);
        }
    }
}
#endif

void step_sound_settings_screen(void *w, u16 pressed, u16 held) {
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        SUB->timer = 0x14;
        AreaFade_Start(8);
        request_stream_or_prior_transition(0, 0x3C, 0);
        SUB->step++;
        register_unique_render_callback_up(draw_sound_settings_screen);
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        (*step)++;
        /* falls through */
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            stop_three_stream_channels();
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->sound = 0;
            SUB->seVol = 7;
            SUB->bgmVol = 7;
            apply_stereo_mono_option(SUB->sound);
            apply_bgm_volume(SUB->bgmVol);
            apply_se_volume(SUB->seVol);
        } else {
            s32 pad = held | pressed;
            s32 v = func_0054A610(pad, SUB->line, 3, 1);

            if (v != SUB->line) {
                SUB->line = v;
            } else {
                switch (SUB->line) {
                case 0:
                    v = func_0054A680(pad, SUB->sound, 2, 1);
                    if (v != SUB->sound) {
                        SUB->sound = v;
                        apply_stereo_mono_option(SUB->sound);
                    }
                    break;
                case 1:
                    v = func_0054A700(pad, SUB->bgmVol, 8, 1);
                    if (SUB->bgmVol != v) {
                        SUB->bgmVol = v;
                        apply_bgm_volume(SUB->bgmVol);
                    }
                    break;
                case 2:
                    v = func_0054A700(pad, SUB->seVol, 8, 1);
                    if (SUB->seVol != v) {
                        SUB->seVol = v;
                        apply_se_volume(SUB->seVol);
                    }
                    break;
                case 3:
                    break;
                }
            }
        }
        break;
    case 4:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 5:
        if (--SUB->timer == 0) {
            u8 x;
            SettingsScreenWork *cur;

            unregister_render_callback(draw_sound_settings_screen);
            stop_three_stream_channels();
            cur = SUB;
            x = cur->sound;
            if (gOptions.sound != x || gOptions.seVol != cur->seVol || gOptions.bgmVol != cur->bgmVol) {
                gOptions.sound = x;
                gOptions.seVol = SUB->seVol;
                gOptions.bgmVol = SUB->bgmVol;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
                return;
            }
            func_00549AC0();
            return;
        }
        break;
    }
}

#ifdef VERSION_F1_PAL
void draw_sound_settings_screen(void) {
    s32 x;
    s32 y;
    s32 i;
    char **msg;
    MenuText *t;
    s16 *boxY;
    BoxPairs box;
    s32 w;

    msg = get_sound_settings_text();
    for (t = D_00559FA0, i = 0; i < 13; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (i >= 8 && i < 11) {
            if (i - 8 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    for (boxY = &box.p[1].b; i < 20; i++, t++) {
        box = *(BoxPairs *)t;
        if (i - 13 < SUB->bgmVol) {
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        }
        *boxY += 0x30;
        func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        if (i - 13 < SUB->seVol) {
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        }
    }
    for (; i < 22; i++, t++) {
        box = *(BoxPairs *)t;
        func_0054BFF0((MenuText *)&box, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 12; i++) {
        if (i == 2 && SUB->sound != 0) {
            continue;
        }
        if (i == 3 && SUB->sound == 0) {
            continue;
        }
        x = D_0055A0B0[i].x;
        y = D_0055A0B0[i].y;
        w = measure_text_width(msg[i]);
        switch (i) {
        case 0:
            x = (0x280 - w * 12) / 2;
            break;
        case 1:
        case 2:
        case 3:
            x += (0x68 - w * 12) / 2;
            break;
        case 4:
        case 5:
            x += (0xD0 - w * 12) / 2;
            break;
        }
        set_active_font_cursor_xy(x, y);
        DRAW_TEXT(msg[i]);
    }
}
#else
void draw_sound_settings_screen(void) {
    s32 i;
    MenuText *t;
    s16 *boxY;
    BoxPairs box;

    for (i = 0, t = D_00559FA0; i < 13; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (i >= 8 && i < 11) {
            if (i - 8 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    for (boxY = &box.p[1].b; i < 20; i++, t++) {
        box = *(BoxPairs *)t;
        if (i - 13 < SUB->bgmVol) {
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        }
        *boxY += 0x30;
        func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        if (i - 13 < SUB->seVol) {
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        }
    }
    for (; i < 22; i++, t++) {
        box = *(BoxPairs *)t;
        func_0054BFF0((MenuText *)&box, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 12; i++) {
        if (i == 2 && SUB->sound != 0) {
            continue;
        }
        if (i == 3 && SUB->sound == 0) {
            continue;
        }
        set_active_font_cursor_xy(D_0055A0B0[i].x, D_0055A0B0[i].y);
        draw_text_at_cursor(D_0055B190[i]);
    }
}
#endif

/* How far the picture moves, and in what steps across. */
#ifdef VERSION_F1_PAL
#define ADJUST_MAX 16
#define ADJUST_X_STEP 2
#else
#define ADJUST_MAX 10
#define ADJUST_X_STEP 1
#endif

void step_position_screen(void *unused, u16 pressed, u16 held) {
    switch (SUB->step) {
    default:
        return;
    case 0:
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        register_unique_render_callback_up(draw_position_screen);
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else {
            if (pressed & 0x4000) {
                request_bank_twelve_sound_by_event(4);
                SUB->adjustX = 0;
                SUB->adjustY = 0;
            }
            if (held & 8) {
                if (SUB->adjustX < ADJUST_MAX) {
                    SUB->adjustX += ADJUST_X_STEP;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 4) {
                if (SUB->adjustX > -ADJUST_MAX) {
                    SUB->adjustX -= ADJUST_X_STEP;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 2) {
                if (SUB->adjustY < ADJUST_MAX) {
                    SUB->adjustY += 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 1) {
                if (SUB->adjustY > -ADJUST_MAX) {
                    SUB->adjustY -= 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            set_screen_adjust(SUB->adjustX, SUB->adjustY);
        }
        break;
    case 3:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        if (--SUB->timer == 0) {
            s8 x;
            SettingsScreenWork *w;

            unregister_render_callback(draw_position_screen);
            w = SUB;
            x = w->adjustX;
            if (x != gOptions.adjustX || w->adjustY != gOptions.adjustY) {
                gOptions.adjustX = x;
                gOptions.adjustY = w->adjustY;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
            } else {
                func_00549AC0();
            }
        }
        break;
    }
}

#ifdef VERSION_F1_PAL
void draw_position_screen(void) {
    s32 i;
    MenuText *t;
    char buf[0x10];
    s32 v;
    char **msg;
    s32 x;
    s32 y;

    msg = get_screen_adjust_text();
    for (t = D_00559E80, i = 0; i < 22; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 3; i++) {
        x = D_00559F88[i].x;
        y = D_00559F88[i].y;
        if (i == 0) {
            s32 chars = measure_text_width(msg[i]);

            chars *= 12;
            x = (0x280 - chars) / 2;
        }
        set_active_font_cursor_xy(x, y);
        DRAW_TEXT(msg[i]);
    }
    set_active_font_cursor_xy(0x120, 0xE8);
    v = SUB->adjustX;
    if (v == 0) {
        strcpy(buf, D_00560ED8);
    } else if (v > 0) {
        sprintf(buf, D_00560EE0, -(v / 2));
    } else {
        sprintf(buf, D_00560EE8, -(v / 2));
    }
    DRAW_TEXT(buf);
    set_active_font_cursor_xy(0x120, 0x108);
    v = SUB->adjustY;
    if (v == 0) {
        strcpy(buf, D_00560EF0);
    } else if (v > 0) {
        sprintf(buf, D_00560EF8, -(v / 2));
    } else {
        sprintf(buf, D_00560F00, -(v / 2));
    }
    DRAW_TEXT(buf);
}
#else
void draw_position_screen(void) {
    s32 i;
    MenuText *t;
    char buf[0x10];
    s32 v;

    for (i = 0, t = D_00559E80; i < 22; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 3; i++) {
        set_active_font_cursor_xy(D_00559F88[i].x, D_00559F88[i].y);
        draw_text_at_cursor(D_0055B178[i]);
    }
    set_active_font_cursor_xy(0x120, 0xE8);
    v = SUB->adjustX;
    if (v == 0) {
        strcpy(buf, D_00560ED8);
    } else if (v > 0) {
        sprintf(buf, D_00560EE0, v);
    } else {
        sprintf(buf, D_00560EE8, v);
    }
    draw_text_at_cursor(buf);
    set_active_font_cursor_xy(0x120, 0x108);
    v = SUB->adjustY;
    if (v == 0) {
        strcpy(buf, D_00560EF0);
    } else if (v > 0) {
        sprintf(buf, D_00560EF8, v / 2);
    } else {
        sprintf(buf, D_00560F00, v / 2);
    }
    draw_text_at_cursor(buf);
}
#endif

void step_save_data_screen(void *unused, u16 pressed, u16 held) {
    switch (SUB->step) {
    case 0:
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        register_unique_render_callback_up(draw_save_data_screen);
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step = 8;
        } else if (pressed & PAD_OK) {
            switch (SUB->line) {
            case 0:
                request_bank_twelve_sound_by_event(4);
                SUB->step = 3;
                SUB->unk3 = 0;
                break;
            case 1:
                request_bank_twelve_sound_by_event(4);
                SUB->step = 4;
                SUB->unk3 = 1;
                break;
            case 2:
                break;
            }
        } else if (held & 1) {
            SettingsScreenWork *w = SUB;

            if (w->line != 0) {
                w->line--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (held & 2) {
            if (SUB->line <= 1) {
                request_bank_twelve_sound_by_event(2);
                SUB->line++;
            }
        } else if (SUB->line == 2) {
            if (pressed & 8) {
                if (gAutosaveOn[0] == 0) {
                    gAutosaveOn[0] = 1;
                    request_bank_twelve_sound_by_event(2);
                    SUB->step = 6;
                }
            } else if (pressed & 4) {
                if (gAutosaveOn[0] == 1) {
                    gUnsavedChanges[0] = 1;
                    gAutosaveOn[0] = 0;
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 3:
        func_001C0940(1, 1);
        SUB->step = 5;
        break;
    case 4:
        func_001C0940(1, 2);
        SUB->step = 7;
        break;
    case 5:
        if (func_001C0C20() == 0) {
            func_005498E0();
            SUB->step = 2;
        }
        break;
    case 6:
        func_001C0940(1, 3);
        SUB->step = 5;
        break;
    case 7:
        if (func_001C0C20() == 0) {
            func_005498E0();
#ifdef VERSION_F1_PAL
            SUB->step = 2;
            OPT->unk188 = gOptions.language;
#else
            SUB->step = 10;
            PatchLoadinDNAS_Init();
#endif
        }
        break;
    case 8:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 9:
        if (--SUB->timer == 0) {
            unregister_render_callback(draw_save_data_screen);
            func_00549AC0();
            return;
        }
        break;
#ifndef VERSION_F1_PAL
    case 10:
        if (func_001D99C0() != 0) {
            SUB->step = 2;
        }
        break;
#endif
    }
}

#ifdef VERSION_F1_PAL
void draw_save_data_screen(void) {
    s32 x;
    s32 y;
    s32 i;
    MenuText *p;
    char **msg;
    s32 right;
    BoxPairs box;
    s32 w;

    msg = get_save_load_settings_text();
    switch (SUB->step) {
    case 0:
    case 1:
    case 2:
    case 8:
    case 9:
        func_0054BFF0(D_0055A0E0, 6, -1);
        for (i = 6, p = D_0055A128; i < 9; i++) {
            box = *(BoxPairs *)p++;
            w = measure_text_width(msg[i - 5]);
            if (i == 8) {
                right = w;
                w += 6;
            }
            w = w * 12 + 0x28;
            box.p[2].a = w;
            box.p[1].a = (0x280 - w) / 2;
            if (i == 8) {
                right = box.p[1].a + ((right + 2) * 12 + 0xC);
            }
            if (i - 6 == SUB->line) {
                func_0054BFF0((MenuText *)&box, 1, D_0023A44C);
            } else {
                func_0054BFF0((MenuText *)&box, 1, D_0023A448);
            }
        }
        if (gAutosaveOn[0] == 1) {
            box = *(BoxPairs *)D_0055A14C;
            box.p[1].a = right;
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            box = *(BoxPairs *)D_0055A158;
            box.p[1].a = right + 0x30;
            func_0054BFF0((MenuText *)&box, 1, -1);
        }
        func_0054BFF0(D_0055A164, 1, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0; i < 7; i++) {
            if (gAutosaveOn[0] == 1) {
                if (i == 4) {
                    continue;
                }
            } else if (i == 5) {
                continue;
            }
            x = D_0055A230[i].x;
            y = D_0055A230[i].y;
            w = measure_text_width(msg[i]);
            switch (i) {
            case 0:
            case 1:
            case 2:
                x = (0x280 - w * 12) / 2;
                break;
            case 3:
                x = (0x280 - (w + 6) * 12) / 2;
                right = x + (w + 2) * 12;
                break;
            case 4:
            case 5:
                x = right;
                x += (0x30 - w * 12) / 2;
                break;
            case 6:
                break;
            }
            set_active_font_cursor_xy(x, y);
            DRAW_TEXT(msg[i]);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        func_0054BFF0(D_0055A170, 0xF, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        y = D_0055A230[0].y;
        x = (0x280 - measure_text_width(msg[SUB->line + 1]) * 0x18 / 2) / 2;
        set_active_font_cursor_xy(x, y);
        DRAW_TEXT(msg[SUB->line + 1]);
        break;
    }
}
#else
void draw_save_data_screen(void) {
    s32 i;
    MenuText *t;

    switch (SUB->step) {
    case 0:
    case 1:
    case 2:
    case 8:
    case 9:
        func_0054BFF0(D_0055A0E0, 6, -1);
        for (i = 6, t = D_0055A128; i < 9; i++, t++) {
            if (i - 6 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        }
        if (gAutosaveOn[0] == 1) {
            func_0054BFF0(D_0055A14C, 1, -1);
        } else {
            func_0054BFF0(D_0055A158, 1, -1);
        }
        func_0054BFF0(D_0055A164, 1, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0; i < 7; i++) {
            if (gAutosaveOn[0] == 1) {
                if (i == 4) {
                    continue;
                }
            } else if (i == 5) {
                continue;
            }
            set_active_font_cursor_xy(D_0055A230[i].x, D_0055A230[i].y);
            draw_text_at_cursor(D_0055B1C0[i]);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        func_0054BFF0(D_0055A170, 0xF, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(D_0055A230[0].x, D_0055A230[0].y);
        draw_text_at_cursor(D_0055B1C0[SUB->line + 1]);
        break;
    }
}
#endif


#ifdef VERSION_F1_PAL

/* The language screen: left and right (4, 8) go through the five languages, shown as they are picked; the back
   button keeps the language and leaves.
   PAL File 1 only. */
void step_language_screen(void *w, u16 pressed, u16 held) {
    Options *o = &gOptions;
    s32 pick;

    switch (SUB->step) {
    case 0:
        Movie_StopAndDestroy();
        SUB->line = o->language - 1;
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        register_unique_render_callback_up(draw_language_screen);
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            D_0032D7E8[0] = o->language;
            SUB->language = o->language;
            SUB->step++;
            request_bank_twelve_sound_by_event(4);
        } else {
            pick = SUB->line;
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
            if (pick != SUB->line) {
                SUB->line = pick;
                request_bank_twelve_sound_by_event(2);
            }
            o->language = gSetupLanguages[pick];
        }
        break;
    case 3:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        if (--SUB->timer == 0) {
            unregister_render_callback(draw_language_screen);
            func_00549AC0();
            return;
        }
        break;
    }
}
/* The language screen: its boxes, the title in the middle, the language picked and the lines about the buttons.
   PAL File 1 only. */
void draw_language_screen(void) {
    char **msg;

    func_0054BFF0(D_00543820, 6, -1);
    func_0054BFF0(D_00543868, 1, D_0023A44C);
    func_0054BFF0(D_00543874, 1, -1);
    func_0054BFF0(D_00543880, 1, -1);
    func_0054BFF0(D_0054388C, 0xA, -1);
    msg = get_language_screen_text();
    set_font_square_size(0x18);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_palette_index(0);
    set_active_font_cursor_xy((0x280 - measure_text_width(msg[0]) * 12) / 2, D_00543810[0].y);
    DRAW_TEXT(msg[0]);
    set_active_font_cursor_xy(D_00543810[1].x, D_00543810[1].y);
    DRAW_TEXT(msg[SUB->line + 1]);
    set_active_font_cursor_xy(D_00543810[2].x, D_00543810[2].y);
    DRAW_TEXT(msg[6]);
    set_active_font_cursor_xy(D_00543810[3].x, D_00543810[3].y);
    DRAW_TEXT(get_language_screen_hint()[0]);
}

char *func_00533260(s32 n) {
    return D_0054D560[gOptions.language][n];
}

char *func_00533290(s32 n) {
    return D_0054D580[gOptions.language][n];
}

char *func_005332C0(s32 n) {
    return D_0054D5A0[gOptions.language][n];
}

char **func_005332F0(void) {
    return D_0054D5C0[gOptions.language];
}

char **func_00533310(void) {
    return D_0054D5E0[gOptions.language];
}

char **func_00533330(void) {
    return D_0054D600[gOptions.language];
}

char **func_00533350(void) {
    return D_0054D620[gOptions.language];
}

char **func_00533370(void) {
    return D_0054D640[gOptions.language];
}

char **func_00533390(void) {
    return D_0054D660[gOptions.language];
}

typedef struct {
    u8 unk0[12];
} Text12;
Text12 *func_005333B0(s32 n) {
    return (Text12 *)D_0054D680[gOptions.language] + n;
}

/* Copies the options into the screen's work, putting any that is out of range back to its default.
   PAL File 1 only. */
#endif
