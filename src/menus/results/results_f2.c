// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > results > results_f2.c */
/* SINGLE.BIN, File 2 only: its results screen. */
#include "common.h"
#include "sgltext.h"
#include "options.h"

extern SglText *D_0023C268;
extern SglPos D_007EEE40[];             /* text places: the item share, five items, six facts, ... */
extern SglSprite D_0083ABB8[];
extern SglSprite D_007EE830[];
extern SglSprite D_007EEBB0[];
extern SglSprite D_007EEBC8[];
SglSprite D_007EEC10[44] = {
    { 23, 0, 0, 392, 64, 16, 32 },
    { 24, 0, 0, 560, 64, 16, 32 },
    { 25, 0, 0, 408, 64, 152, 32 },
    { 23, 0, 0, 56, 96, 16, 32 },
    { 24, 0, 0, 560, 96, 16, 32 },
    { 25, 0, 0, 72, 96, 488, 32 },
    { 23, 0, 0, 56, 128, 16, 32 },
    { 24, 0, 0, 560, 128, 16, 32 },
    { 25, 0, 0, 72, 128, 488, 32 },
    { 23, 0, 0, 56, 160, 16, 32 },
    { 24, 0, 0, 560, 160, 16, 32 },
    { 25, 0, 0, 72, 160, 488, 32 },
    { 23, 0, 0, 56, 192, 16, 32 },
    { 24, 0, 0, 560, 192, 16, 32 },
    { 25, 0, 0, 72, 192, 488, 32 },
    { 23, 0, 0, 56, 224, 16, 32 },
    { 24, 0, 0, 560, 224, 16, 32 },
    { 25, 0, 0, 72, 224, 488, 32 },
    { 26, 0, 0, 56, 281, 88, 24 },
    { 73, 0, 0, 70, 286, 59, 16 },
    { 35, 0, 0, 56, 307, 16, 20 },
    { 37, 0, 0, 72, 307, 232, 20 },
    { 39, 0, 0, 56, 326, 16, 19 },
    { 41, 0, 0, 72, 326, 232, 19 },
    { 39, 0, 0, 56, 345, 16, 19 },
    { 41, 0, 0, 72, 345, 232, 19 },
    { 43, 0, 0, 56, 364, 16, 19 },
    { 45, 0, 0, 72, 364, 232, 19 },
    { 46, 0, 0, 304, 307, 24, 20 },
    { 47, 0, 0, 304, 326, 24, 19 },
    { 47, 0, 0, 304, 345, 24, 19 },
    { 48, 0, 0, 304, 364, 24, 19 },
    { 37, 0, 0, 328, 307, 232, 20 },
    { 36, 0, 0, 560, 307, 16, 20 },
    { 41, 0, 0, 328, 326, 232, 19 },
    { 40, 0, 0, 560, 326, 16, 19 },
    { 41, 0, 0, 328, 345, 232, 19 },
    { 40, 0, 0, 560, 345, 16, 19 },
    { 45, 0, 0, 328, 364, 232, 19 },
    { 44, 0, 0, 560, 364, 16, 19 },
    { 9, 0, 0, 48, 400, 123, 16 },
    { 8, 0, 0, 192, 400, 70, 16 },
    { 12, 0, 0, 516, 24, 16, 24 },
    { 14, 0, 0, 516, 24, 32, 24 },
};
extern SglSprite D_007EEE20[];          /* the arrow up */
extern SglSprite D_007EEE2C[];          /* and down */
extern u32 D_0024AB30;
extern u32 D_0024AB34;
extern SglPos D_0024AB38;
extern u32 D_0024AB3C;
extern u8 D_003137DD[];
extern u8 D_00490109[];                 /* facts collected */
extern u16 D_0048AC10[];
extern char D_007F2788[];
extern char D_007F2798[];
extern char D_007F2750[];

typedef struct {
    u8 unk0[0x30];
    s32 unk30;
} ResultsInfo;

void flSetRenderState(s32 state, u32 value);
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_ui_background_then_fixed_border_candidate(void);
void get_single_cursor_frame(void);
void set_font_line_and_advance_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 z);
void set_active_font_palette_index_word(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
s32 measure_text_width(char *s);
ResultsInfo *func_001C1A70(s32 a);
char *get_message_table_entry_text(u16 id);
char *func_001C1EC0(s32 chapter);
char *func_001C1EF0(s32 chapter);
u8 func_00350C40(void);
char *get_results_chapter_line(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);
void emit_colored_two_vertex_packet(SglBox *b);

/* Draws the results screen: as File 1's draw_single_results_screen, with the share's line by language, boxes under the
   facts for chapters 6-11 and the chapter's two captions. */
void draw_single_results_screen_f2(void) {
    s32 i;
    s32 place;
    s32 x;
    s32 y;
    s32 end;
    s32 chapter;
    char buf[0x100];
    SglBox box;
    s32 k;
    char *line;
    ResultsInfo *info;
    SglPos *pos;
    s32 w;
    s16 *py0;
    s16 *px1;
    s16 *py1;
    s32 factPlace;
    u32 *color;
    char *text;

    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_007EE830, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(D_007EEBB0, 2, D_0024AB30, 0);
    draw_single_sprites(D_007EEBC8, 6, D_0024AB34, 0);
    draw_single_sprites(D_007EEC10, 0x2C, 0xFFFFFFFF, 0);
    get_single_cursor_frame();
    set_active_font_draw_order_word78(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    info = func_001C1A70(0);
    text = buf;
    if (D_003137DD[0] == 0) {
        sprintf(text, D_007F2788, info->unk30, func_00350C40());
    } else {
        sprintf(text, D_007F2798, info->unk30, func_00350C40());
    }
    set_active_font_cursor_xy(D_007EEE40[0].x, D_007EEE40[0].y);
    draw_text_at_cursor(text);
    if (D_0023C268->chapter >= 0) {
        set_font_line_and_advance_size(0x12);
        i = D_0023C268->top;
        chapter = D_0023C268->chapter;
        for (place = 1, end = i + 5; i < end; place++, i++) {
            k = D_0023C268->items[i];
            if (k == -1) {
                break;
            }
            x = D_007EEE40[place].x;
            y = D_007EEE40[place].y;
            line = get_results_chapter_line(chapter, k);
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(line);
        }
        if (D_0023C268->top != 0) {
            draw_single_sprites(D_007EEE20, 1, 0xFFFFFFFF, 0);
        }
        if (D_0023C268->top + 5 < D_0023C268->nitems) {
            draw_single_sprites(D_007EEE2C, 1, 0xFFFFFFFF, 0);
        }
    }
    set_font_line_and_advance_size(0x10);
    factPlace = 6;
    if (D_0023C268->chapter >= 6 && D_0023C268->chapter < 12) {
        /* match: the box written through pointers taken in the loop's start, which leaves factPlace in s1. */
        for (k = 0, py0 = &box.y0, px1 = &box.x1, py1 = &box.y1, color = &box.color; k < 8; k++, factPlace++) {
            x = D_007EEE40[factPlace].x;
            y = D_007EEE40[factPlace].y;
            if (x == 0x140) {
                x = 0x113;
            }
            y += 8;
            box.x0 = x;
            *py0 = y;
            *px1 = x + 0xA0;
            *py1 = y;
            *color = 0xFFFFFFFF;
            emit_colored_two_vertex_packet(&box);
        }
    } else {
        for (k = 0; k < D_00490109[0]; factPlace++, k++) {
            set_active_font_cursor_xy(D_007EEE40[factPlace].x, D_007EEE40[factPlace].y);
            draw_text_at_cursor(get_message_table_entry_text(D_0048AC10[0x12F6 / 2 + k]));
        }
    }
    pos = &D_0024AB38;
    if (D_0023C268->chapter >= 0 && D_0023C268->chapter < 12) {
        set_font_line_and_advance_size(0x20);
        set_active_font_packed_rgba(D_0024AB3C);
        set_active_font_cursor_xy(pos->x, pos->y);
        draw_text_at_cursor(func_001C1EC0(D_0023C268->chapter));
        draw_text_at_cursor(D_007F2750);
        set_font_line_and_advance_size(0x14);
        w = measure_text_width(func_001C1EC0(D_0023C268->chapter));
        set_active_font_cursor_xy(pos->x + w * 16 + 0xA, pos->y + 8);
        draw_text_at_cursor(func_001C1EF0(D_0023C268->chapter));
    }
    flSetRenderState(0x6C, 1);
}

extern s32 D_003063E0[];                /* the pad's buttons pressed */
extern s32 D_003063F8[];                /* and repeating */
extern u32 D_38ADD0[];                  /* File 1's D_00389650: the notes and items found */
extern s32 D_004912B8[];                /* the play time in frames */
s32 func_34E4B0(u16 stage);
void request_stream_or_prior_transition(s32 ch, s32 member, s32 c);
void register_unique_render_callback_up(void (*cb)(void));
void unregister_render_callback(void (*cb)(void));
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
void request_bank_twelve_sound_by_event(s32 event);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 lo, s32 n);
void run_single_screen_step(void);

/* One frame of the results screen after a game (File 2's run_results_screen; the render callback run_single_screen_step
   draws it). By the state in the work D_0023C268: set up, the stats and item pages, each note found, the close (1 when
   it is done).
   match: only -O4 allocates the CSE'd work pointer's register as the original does. */
#pragma push
#pragma optimization_level 4
s32 run_results_screen_f2(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 t;
    u32 bits;

    D_0023C268->pressed = D_003063E0[0];
    D_0023C268->repeat = D_003063F8[0];
    switch (D_0023C268->state) {
    case 0:
        i = func_34E4B0(D_00306590.scenario);
        if (i == -1) {
            i = 0;
        }
        D_0023C268->chapter = i;
        n = 0;
        for (k = 0; k < 64; k++) {
            D_0023C268->items[k] = -1;
        }
        for (k = 0; k < 64; k++) {
            bits = D_38ADD0[0x12 + (k >> 5)];
            if (bits & (1 << (k & 0x1F))) {
                D_0023C268->items[n] = k;
                n++;
            }
        }
        D_0023C268->nitems = n;
        D_0023C268->top = 0;
        t = D_004912B8[0];
        D_0023C268->hours = t / 108000;
        if (D_0023C268->hours > 0x3E7) {
            D_0023C268->hours = 0x3E7;
            D_0023C268->minutes = 0x3B;
            D_0023C268->seconds = 0x3B;
        } else {
            t = t - D_0023C268->hours * 108000;
            D_0023C268->minutes = t / 1800;
            D_0023C268->seconds = (t - D_0023C268->minutes * 1800) / 30;
        }
        D_0023C268->nfound = 0;
        D_0023C268->note = 0;
        for (i = 0; i < 16; i++) {
            D_0023C268->found[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            if (((u16 *)(D_38ADD0 + 0x16))[0] & (1 << i)) {
                D_0023C268->found[i] = 1;
                D_0023C268->nfound++;
            }
        }
        if (D_00306590.scenario == 6) {
            request_stream_or_prior_transition(0, 0xA, 0);
        } else {
            request_stream_or_prior_transition(0, 9, 0);
        }
        D_0023C268->state++;
        D_0023C268->step = 0;
        D_0023C268->sub = 0;
        D_0023C268->wait = 0x1E;
        register_unique_render_callback_up(run_single_screen_step);
        break;
    case 1:
        if (D_0023C268->wait > 0) {
            D_0023C268->wait--;
        }
        switch (D_0023C268->sub) {
        case 0:
            if (D_0023C268->wait <= 0 && D_0023C268->pressed == 0x20) {
                request_bank_twelve_sound_by_event(3);
                if (D_0023C268->nfound == 0) {
                    D_0023C268->state = 3;
                } else {
                    for (i = 0; i < 16; i++) {
                        if (D_0023C268->found[i] != -1) {
                            D_0023C268->note = i;
                            break;
                        }
                    }
                    D_0023C268->sub++;
                }
                D_0023C268->timer = 10;
                configure_stream_channel_level_ramp(0, 0, 10);
            } else {
                switch (D_0023C268->step) {
                case 0:
                    if (D_0023C268->pressed == 0x200) {
                        D_0023C268->step++;
                        D_0023C268->unk4 = 0;
                        request_bank_twelve_sound_by_event(4);
                    }
                    break;
                case 1:
                    if (D_0023C268->pressed == 0x200) {
                        D_0023C268->step--;
                        request_bank_twelve_sound_by_event(4);
                    }
                    if (D_0023C268->top + 5 < D_0023C268->nitems && (D_0023C268->repeat & 2)) {
                        D_0023C268->top++;
                        request_bank_twelve_sound_by_event(2);
                    } else if (D_0023C268->top != 0 && (D_0023C268->repeat & 1)) {
                        D_0023C268->top--;
                        request_bank_twelve_sound_by_event(2);
                    }
                    break;
                }
            }
            break;
        case 1:
            if (--D_0023C268->timer <= 0) {
                D_0023C268->state++;
                D_0023C268->step = 0;
            }
            break;
        }
        break;
    case 2:
        switch (D_0023C268->step) {
        case 0:
            if (--D_0023C268->timer <= 0) {
                D_0023C268->step++;
                if (D_0023C268->nfound > 1) {
                    request_bank_twelve_sound_by_event(1);
                } else {
                    request_bank_twelve_sound_by_event(0);
                }
            }
            break;
        case 1:
            if (D_0023C268->pressed == 0x20) {
                D_0023C268->step++;
                D_0023C268->timer = 10;
                request_bank_twelve_sound_by_event(3);
            }
            break;
        case 2:
            if (--D_0023C268->timer <= 0) {
                D_0023C268->found[D_0023C268->note] = -1;
                for (i = 0; i < 16; i++) {
                    if (D_0023C268->found[i] != -1) {
                        D_0023C268->note = i;
                        break;
                    }
                }
                D_0023C268->nfound--;
                if (D_0023C268->nfound == 0) {
                    D_0023C268->state = 3;
                    D_0023C268->timer = 10;
                    stop_three_stream_channels();
                } else {
                    D_0023C268->step = 0;
                    D_0023C268->timer = 0;
                }
            }
            break;
        }
        break;
    case 3:
        if (--D_0023C268->timer == 0) {
            unregister_render_callback(run_single_screen_step);
            release_assets_by_key_range(0x2600, 5);
            D_0023C268 = NULL;
            return 1;
        }
        break;
    }
    return 0;
}
#pragma pop

extern SglSprite D_007EE940[];          /* the stats page's pictures, one at a time */
extern SglSprite D_007EEAC0[];
extern SglSprite D_007EEACC[];
extern SglSprite D_007EEAD8[];
extern SglSprite D_007EEB1C[];
extern SglSprite D_007EEB28[];
SglPos D_007EEB50[12] = {
    { 80, 138 },
    { 80, 162 },
    { 80, 186 },
    { 80, 210 },
    { 80, 234 },
    { 80, 258 },
    { 86, 282 },
    { 288, 282 },
    { 200, 332 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};
SglPos D_007EEB80[12] = {
    { 464, 138 },
    { 464, 162 },
    { 464, 186 },
    { 464, 210 },
    { 474, 234 },
    { 424, 235 },
    { 464, 234 },
    { 464, 258 },
    { 348, 332 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};
extern u32 D_007EE7F0[];
extern u32 D_007EE7F4[];
extern u32 D_007EE7F8[];
extern u32 D_007EE7FC[];
extern char D_007F26D8[];
extern char D_007F26E0[];
extern char D_007F26E8[];
extern char D_007F26F0[];
extern char D_007F2708[];
extern char D_007F2710[];
extern char D_007F2720[];
extern char D_007F2728[];
extern char D_007F2738[];
extern char D_007F2740[];
extern u8 D_0038AE14[];                 /* the page's flags and counts: File 1's D_00389694 on */
extern u8 D_0038AE15[];
extern u8 D_0038AE25[];
extern u8 D_0038AE26[];
extern u8 D_0038AE27[];
extern s32 D_0038ADD4[];
extern s8 D_00491347[];
extern u8 D_0049135A[];
extern u16 D_0047C8F8[];
extern u8 D_0047C8E0[];
extern u8 D_004912BD[];
extern s32 D_0024AFCC;
char *get_default_char_name_table_2(u8 a);
char *get_alternate_character_name(u16 a);
char *get_mode_and_difficulty_label(s32 a);
u16 find_single_picture_index(u16 a);
s8 func_003505D0(void);
u32 strlen(const char *s);

typedef struct {
    s8 v[7];
} StatsCopy;

extern StatsCopy D_0024AB40;

/* Draws the stats page (File 2's draw_single_stats_page): as File 1's, with the pictures one at a time, the headings
   and values by chapter, and the chapter's two captions.
   match: the order the locals are declared in decides which registers they get. */
void draw_single_stats_page_f2(void) {
    char **head;
    char **p8;
    SglPos *pos;
    StatsCopy copy;
    char *text;
    s32 x;
    s32 k;
    s32 i;
    s32 j;
    s32 y;
    SglPos *at;
    char buf[0x40];
    u16 id;

    copy = D_0024AB40;
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_007EE830, 0x16, 0xFFFFFFFF, 0);
    for (i = 0; i < 8; i++) {
        if (i == 5 && D_0023C268->chapter >= 6 && D_0023C268->chapter <= 8) {
            continue;
        }
        draw_single_sprites(&D_007EE940[i], 1, 0xFF2006C0, 0);
    }
    for (i = 8; i < 32; i++) {
        if (i >= 0x17 && i < 0x1A && D_0023C268->chapter >= 6 && D_0023C268->chapter <= 8) {
            continue;
        }
        draw_single_sprites(&D_007EE940[i], 1, 0xFFFFFFFF, 0);
    }
    get_single_cursor_frame();
    if (D_00491347[0] != 0) {
        draw_single_sprites(D_007EEACC, 1, 0xFFFFFFFF, 0);
    } else {
        draw_single_sprites(D_007EEAC0, 1, 0xFFFFFFFF, 0);
    }
    draw_single_sprites(D_007EEAD8, 4, 0xFFFFFFFF, 0);
    if (D_0038AE26[0] != 0) {
        draw_single_sprites(D_007EEB1C, 1, 0xFFFFFFFF, 0);
    }
    if (D_0038AE25[0] != 0) {
        draw_single_sprites(D_007EEB28, 1, 0xFFFFFFFF, 0);
    }
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(D_007EE7F4[0]);
    head = (char **)func_001C1A70(0);
    pos = D_007EEB50;
    for (i = 0; i < 6; i++) {
        if (i == 4 && D_0023C268->chapter >= 6 && D_0023C268->chapter <= 8) {
            k = 0xD;
        } else {
            if (i == 5 && D_0023C268->chapter >= 6 && D_0023C268->chapter <= 11) {
                pos++;
                continue;
            }
            k = i;
        }
        x = pos->x;
        y = pos->y;
        pos++;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(head[k]);
    }
    if (D_0038AE14[0] == 0) {
        set_active_font_packed_rgba(D_007EE7F4[0]);
    } else {
        set_active_font_packed_rgba(D_007EE7FC[0]);
    }
    set_active_font_cursor_xy(pos[0].x, pos[0].y);
    draw_text_at_cursor(head[6]);
    if (D_0038AE15[0] == 0) {
        set_active_font_packed_rgba(D_007EE7F4[0]);
    } else {
        set_active_font_packed_rgba(D_007EE7FC[0]);
    }
    set_active_font_cursor_xy(pos[1].x, pos[1].y);
    draw_text_at_cursor(head[7]);
    p8 = head + 8;
    set_font_line_and_advance_size(0x18);
    set_active_font_packed_rgba(D_007EE7F0[0]);
    set_active_font_cursor_xy(pos[2].x, pos[2].y);
    draw_text_at_cursor(head[9]);
    for (j = 0, at = D_007EEB80; j < 9; j++) {
        x = at->x;
        y = at->y;
        at++;
        set_font_line_and_advance_size(0x14);
        set_active_font_packed_rgba(D_007EE7F0[0]);
        switch (j) {
        case 0:
            if (D_0047C8F8[0] != 0) {
                id = find_single_picture_index((u16)((D_0047C8F8[0] & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    sprintf(text = buf, D_007F26D8);
                }
            } else {
                text = get_default_char_name_table_2(D_0047C8E0[0]);
            }
            break;
        case 1:
            text = get_mode_and_difficulty_label(D_0049135A[0] + 0xA);
            break;
        case 2:
            text = buf;
            if (D_003137DD[0] == 0) {
                sprintf(text, D_007F26E0, func_00350C40());
            } else {
                sprintf(text, D_007F26E8, func_00350C40());
            }
            break;
        case 3:
            text = buf;
            sprintf(text, D_007F26F0, p8[0], copy.v[D_0038AE27[0]], D_0023C268->hours, D_0023C268->minutes,
                    D_0023C268->seconds);
            if (D_0038AE26[0] != 0) {
                set_active_font_packed_rgba(D_007EE7F8[0]);
            }
            break;
        case 4:
            if (D_0023C268->chapter >= 6 && D_0023C268->chapter <= 8) {
                text = buf;
                sprintf(text, D_007F2708, ((u8 *)D_0048AC10)[D_004912BD[0] + 0x29C]);
            } else {
                text = buf;
                sprintf(text, D_007F2710, func_003505D0());
            }
            break;
        case 5:
            if (D_0023C268->chapter >= 6 && D_0023C268->chapter <= 8) {
                buf[0] = 0;
                text = buf;
            } else {
                set_font_line_and_advance_size(0x12);
                text = buf;
                sprintf(text, D_007F2720);
            }
            break;
        case 6:
            if (D_0023C268->chapter >= 6 && D_0023C268->chapter <= 8) {
                buf[0] = 0;
                text = buf;
            } else {
                text = buf;
                sprintf(text, D_007F2728, D_0024AFCC);
            }
            break;
        case 7:
            if (D_0023C268->chapter >= 6 && D_0023C268->chapter <= 11) {
                buf[0] = 0;
                text = buf;
            } else {
                text = buf;
                sprintf(text, D_007F2738, D_00490109[0]);
            }
            break;
        case 8:
            set_font_line_and_advance_size(0x18);
            text = buf;
            sprintf(text, D_007F2740, D_0038ADD4[0]);
            if (D_0038AE25[0] != 0) {
                set_active_font_packed_rgba(D_007EE7F8[0]);
            }
            break;
        }
        if (j != 8) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    pos = &D_0024AB38;
    if (D_0023C268->chapter >= 0 && D_0023C268->chapter <= 11) {
        s32 w;

        set_font_line_and_advance_size(0x20);
        set_active_font_packed_rgba(D_0024AB3C);
        set_active_font_cursor_xy(pos->x, pos->y);
        draw_text_at_cursor(func_001C1EC0(D_0023C268->chapter));
        draw_text_at_cursor(D_007F2750);
        set_font_line_and_advance_size(0x14);
        w = measure_text_width(func_001C1EC0(D_0023C268->chapter));
        set_active_font_cursor_xy(pos->x + w * 16 + 0xA, pos->y + 8);
        draw_text_at_cursor(func_001C1EF0(D_0023C268->chapter));
    }
    flSetRenderState(0x6C, 1);
}
