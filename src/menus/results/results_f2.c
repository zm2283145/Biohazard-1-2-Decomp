// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > results > results_f2.c */
/* SINGLE.BIN, File 2 only: the results screen shown after an offline game. File 1's is in results_f1.c; both draw
   with the text-screen routines of sgltext.c (the work is gSglText). In the order of the file:
   - draw_single_item_list_page_f2 draws the screen: the chapter, the share of items found, the item list and the
     facts, with the facts boxes File 2 added;
   - run_results_screen_f2 runs it a frame at a time by the work's state: set up, the stats and item pages, each
     note found, then the close;
   - draw_single_stats_page_f2 draws one stats page (time, clear rank, people, points, percentages) with the
     gResults...Fmt formats. */
#include "common.h"
#include "sgltext.h"
#include "options.h"
#include "menu_ver.h"

extern SglPos D_007EEE40[];             /* text places: the item share, five items, six facts, ... */
extern SglSprite D_0083ABB8[];
extern SglSprite D_007EE830[];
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
extern char gResultsNamePercentFullWidthFmt[]; /* "%s    %3d％": full-width percent sign */
extern char gResultsSpaceStr[];

typedef struct {
    u8 unk0[0x30];
    s32 unk30;
} ResultsInfo;

void flSetRenderState(s32 state, u32 value);
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_menu_backdrop_and_border(void);
void draw_animated_cursor(void);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
s32 measure_text_width(char *s);
ResultsInfo *get_results_heading_group(s32 a);
char *get_message_table_entry_text(u16 id);
char *func_001C1EC0(s32 chapter);
char *func_001C1EF0(s32 chapter);
u8 func_00350C40(void);
char *get_results_chapter_line(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);
s32 Sprite2D_DrawRectGame();

SglSprite D_007EEBB0[2] = {
    { 101, 0, 0, 399, 69, 170, 22 },
    { 101, 0, 0, 63, 285, 66, 16 },
};

SglSprite D_007EEE20[2] = {
    { 20, 0, 0, 566, 96, 32, 24 },
    { 21, 0, 0, 566, 232, 32, 24 },
};

SglPos D_007EEE40[16] = {
    { 408, 71 },
    { 66, 103 },
    { 66, 135 },
    { 66, 167 },
    { 66, 199 },
    { 66, 231 },
    { 72, 309 },
    { 72, 327 },
    { 72, 346 },
    { 72, 364 },
    { 320, 309 },
    { 320, 327 },
    { 320, 346 },
    { 320, 364 },
    { 0, 0 },
    { 0, 0 },
};

char gResultsNamePercentFullWidthFmt[] = "%s    %3d\x81\x93";

char gResultsNamePercentFmt[] = "%s    %3d%%";

/* Six horizontal bars on the item list. */
SglSprite D_007EEBC8[6] __attribute__((aligned(4))) = {
    { 101, 0, 0, 63, 101, 506, 22 },
    { 101, 0, 0, 63, 133, 506, 22 },
    { 101, 0, 0, 63, 165, 506, 22 },
    { 101, 0, 0, 63, 197, 506, 22 },
    { 101, 0, 0, 63, 229, 506, 22 },
    { 101, 0, 0, 63, 309, 506, 71 },
};

/* Draws the results screen: as File 1's draw_single_item_list_page, with the share's line by language, boxes under the
   facts for chapters 6-11 and the chapter's two captions.
   File 2 only. */
void draw_single_item_list_page_f2(void) {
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
#ifdef NETFRONT_REGIONAL
    u32 *color;
    s32 factPlace;
#else
    s32 factPlace;
    u32 *color;
#endif
    char *text;

    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_007EE830, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(D_007EEBB0, 2, D_0024AB30, 0);
    draw_single_sprites(D_007EEBC8, 6, D_0024AB34, 0);
    draw_single_sprites(D_007EEC10, 0x2C, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    info = get_results_heading_group(0);
    text = buf;   /* match: the pointer is its own variable, as the matching code has it; not retried plain */
    if (D_003137DD[0] == 0) {
        sprintf(text, gResultsNamePercentFullWidthFmt, info->unk30, func_00350C40());
    } else {
        sprintf(text, gResultsNamePercentFmt, info->unk30, func_00350C40());
    }
    set_active_font_cursor_xy(D_007EEE40[0].x, D_007EEE40[0].y);
    draw_text_at_cursor(text);
    if (gSglText->chapter >= 0) {
        set_font_square_size(0x12);
        i = gSglText->top;
        chapter = gSglText->chapter;
        for (place = 1, end = i + 5; i < end; place++, i++) {
            k = gSglText->items[i];
            if (k == -1) {
                break;
            }
            x = D_007EEE40[place].x;
            y = D_007EEE40[place].y;
            line = get_results_chapter_line(chapter, k);
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(line);
        }
        if (gSglText->top != 0) {
            draw_single_sprites(D_007EEE20, 1, 0xFFFFFFFF, 0);
        }
        if (gSglText->top + 5 < gSglText->nitems) {
            draw_single_sprites(D_007EEE2C, 1, 0xFFFFFFFF, 0);
        }
    }
    set_font_square_size(0x10);
    factPlace = 6;
    if (gSglText->chapter >= 6 && gSglText->chapter < 12) {
        /* match: the box written through pointers taken in the loop's start, which leaves factPlace in s1. */
#ifdef VERSION_F2_PAL
        for (k = 0; k < 8; k++, factPlace++) {
            x = D_007EEE40[factPlace].x;
            y = D_007EEE40[factPlace].y;
            if (x == 0x140) {
                x = 0x113;
            }
            y += 8;
            box.x0 = x;
            box.y0 = y;
            box.x1 = x + 0xA0;
            box.y1 = y;
            box.color = 0xFFFFFFFF;
            Sprite2D_DrawRectGame(&box);
        }
#else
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
            Sprite2D_DrawRectGame(&box);
        }
#endif
    } else {
        for (k = 0; k < D_00490109[0]; factPlace++, k++) {
            set_active_font_cursor_xy(D_007EEE40[factPlace].x, D_007EEE40[factPlace].y);
            draw_text_at_cursor(get_message_table_entry_text(D_0048AC10[0x12F6 / 2 + k]));
        }
    }
    pos = &D_0024AB38;
    if (gSglText->chapter >= 0 && gSglText->chapter < 12) {
        set_font_square_size(0x20);
        set_active_font_packed_rgba(D_0024AB3C);
        set_active_font_cursor_xy(pos->x, pos->y);
        draw_text_at_cursor(func_001C1EC0(gSglText->chapter));
#ifndef NETFRONT_REGIONAL    /* the chapter's second name */
        draw_text_at_cursor(gResultsSpaceStr);
        set_font_square_size(0x14);
        w = measure_text_width(func_001C1EC0(gSglText->chapter));
        set_active_font_cursor_xy(pos->x + w * 16 + 0xA, pos->y + 8);
        draw_text_at_cursor(func_001C1EF0(gSglText->chapter));
#endif
    }
    flSetRenderState(0x6C, 1);
}

#ifdef NETFRONT_REGIONAL
#define PAGE_BUTTON 0x20
void set_text_no_shadow(s32 on);
void Frame_RunSystemFrames(s32 n);
#else
#define PAGE_BUTTON 0x200
#endif
extern s32 gMenuPad[];                /* the pad's buttons pressed */
extern s32 D_003063F8[];                /* and repeating */
extern u32 gScoreRecords[];                  /* the notes and items found (File 1: the same table at 0x00389650) */
extern s32 D_004912B8[];                /* the play time in frames */
s32 func_34E4B0(u16 stage);
void request_stream_or_prior_transition(s32 ch, s32 member, s32 c);
void register_unique_render_callback_up(void (*cb)(void));
void unregister_render_callback(void (*cb)(void));
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
void request_bank_twelve_sound_by_event(s32 event);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 lo, s32 n);
void ResultsScreen_Draw(void);

/* match: only -O4 allocates the CSE'd work pointer's register as the original does. */
#pragma push
#pragma optimization_level 4
/* Runs one frame of the results screen after a game (File 2's run_results_screen; the render callback
   ResultsScreen_Draw draws it). By the state in the work gSglText: set up, the stats and item pages, each note
   found, the close. Returns 1 when the screen is done.
   File 2 only. */
s32 run_results_screen_f2(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 t;
    u32 bits;

#ifdef NETFRONT_REGIONAL
    set_text_no_shadow(1);
#endif
    gSglText->pressed = gMenuPad[0];
    gSglText->repeat = D_003063F8[0];
    switch (gSglText->state) {
    case 0:
        i = func_34E4B0(gOptions.scenario);
        if (i == -1) {
            i = 0;
        }
        gSglText->chapter = i;
        n = 0;
        for (k = 0; k < 64; k++) {
            gSglText->items[k] = -1;
        }
        for (k = 0; k < 64; k++) {
            bits = gScoreRecords[0x12 + (k >> 5)];
            if (bits & (1 << (k & 0x1F))) {
                gSglText->items[n] = k;
                n++;
            }
        }
        gSglText->nitems = n;
        gSglText->top = 0;
        t = D_004912B8[0];
        gSglText->hours = t / 108000;
        if (gSglText->hours > 0x3E7) {
            gSglText->hours = 0x3E7;
            gSglText->minutes = 0x3B;
            gSglText->seconds = 0x3B;
        } else {
            t = t - gSglText->hours * 108000;
            gSglText->minutes = t / 1800;
#ifdef NETFRONT_REGIONAL
            t -= gSglText->minutes * 1800;
            gSglText->seconds = t / 30;
#else
            gSglText->seconds = (t - gSglText->minutes * 1800) / 30;
#endif
        }
        gSglText->nfound = 0;
        gSglText->note = 0;
        for (i = 0; i < 16; i++) {
            gSglText->found[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            if (((u16 *)(gScoreRecords + 0x16))[0] & (1 << i)) {
                gSglText->found[i] = 1;
                gSglText->nfound++;
            }
        }
        if (gOptions.scenario == 6) {
            request_stream_or_prior_transition(0, 0xA, 0);
        } else {
            request_stream_or_prior_transition(0, 9, 0);
        }
        gSglText->state++;
        gSglText->step = 0;
        gSglText->sub = 0;
        gSglText->wait = 0x1E;
        register_unique_render_callback_up(ResultsScreen_Draw);
        break;
    case 1:
        if (gSglText->wait > 0) {
            gSglText->wait--;
        }
        switch (gSglText->sub) {
        case 0:
            if (gSglText->wait <= 0 && gSglText->pressed == PAD_OK) {
                request_bank_twelve_sound_by_event(3);
                if (gSglText->nfound == 0) {
                    gSglText->state = 3;
                } else {
                    for (i = 0; i < 16; i++) {
                        if (gSglText->found[i] != -1) {
                            gSglText->note = i;
                            break;
                        }
                    }
                    gSglText->sub++;
                }
                gSglText->timer = 10;
                configure_stream_channel_level_ramp(0, 0, 10);
            } else {
                switch (gSglText->step) {
                case 0:
                    if (gSglText->pressed == PAGE_BUTTON) {
                        gSglText->step++;
                        gSglText->unk4 = 0;
                        request_bank_twelve_sound_by_event(4);
                    }
                    break;
                case 1:
                    if (gSglText->pressed == PAGE_BUTTON) {
                        gSglText->step--;
                        request_bank_twelve_sound_by_event(4);
                    }
                    if (gSglText->top + 5 < gSglText->nitems && (gSglText->repeat & 2)) {
                        gSglText->top++;
                        request_bank_twelve_sound_by_event(2);
                    } else if (gSglText->top != 0 && (gSglText->repeat & 1)) {
                        gSglText->top--;
                        request_bank_twelve_sound_by_event(2);
                    }
                    break;
                }
            }
            break;
        case 1:
            if (--gSglText->timer <= 0) {
                gSglText->state++;
                gSglText->step = 0;
            }
            break;
        }
        break;
    case 2:
        switch (gSglText->step) {
        case 0:
            if (--gSglText->timer <= 0) {
                gSglText->step++;
                if (gSglText->nfound > 1) {
                    request_bank_twelve_sound_by_event(1);
                } else {
                    request_bank_twelve_sound_by_event(0);
                }
            }
            break;
        case 1:
            if (gSglText->pressed == PAD_OK) {
                gSglText->step++;
                gSglText->timer = 10;
                request_bank_twelve_sound_by_event(3);
            }
            break;
        case 2:
            if (--gSglText->timer <= 0) {
                gSglText->found[gSglText->note] = -1;
                for (i = 0; i < 16; i++) {
                    if (gSglText->found[i] != -1) {
                        gSglText->note = i;
                        break;
                    }
                }
                gSglText->nfound--;
                if (gSglText->nfound == 0) {
                    gSglText->state = 3;
                    gSglText->timer = 10;
                    stop_three_stream_channels();
                } else {
                    gSglText->step = 0;
                    gSglText->timer = 0;
                }
            }
            break;
        }
        break;
    case 3:
        if (--gSglText->timer == 0) {
#ifdef VERSION_F2_PAL
            Frame_RunSystemFrames(3);
#endif
            unregister_render_callback(ResultsScreen_Draw);
#ifdef NETFRONT_REGIONAL
            set_text_no_shadow(0);
#endif
            release_assets_by_key_range(0x2600, 5);
            gSglText = NULL;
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
};             /* the headings' places */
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
};             /* the values' places */
extern u32 D_007EE7F0[];
extern u32 D_007EE7F4[];
extern u32 D_007EE7F8[];
extern u32 D_007EE7FC[];
extern const char D_007F26D8[];
extern char gResultsPercentFullWidthFmt[];     /* "%d％": the percent sign is the full-width Japanese one */
extern char gResultsPercentFmt[];
extern char gResultsTimeFmt[];
extern char gResultsNumberSpaceFmt[];
extern char gResultsNumberPaddedFmt[];
extern char gResultsSlashStr[];
extern char gResultsPeopleFmt[];               /* "    %1d人": the kanji means "people" */
extern char gResultsNumberFmt[];
extern char gResultsPointsFmt[];
extern u8 D_0038AE14[];                 /* the page's flags and counts: File 1's D_00389694 on */
extern u8 D_0038AE15[];
extern u8 D_0038AE25[];
extern u8 D_0038AE26[];
extern u8 D_0038AE27[];
extern s32 D_0038ADD4[];
extern s8 D_00491347[];
extern u8 gGameDifficulty[];
extern u16 D_0047C8F8[];
extern u8 D_0047C8E0[];
extern u8 gGamePlayerNo[];
extern s32 D_0024AFCC;
char *get_scenario_name(u8 a);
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
   match: the order the locals are declared in decides which registers they get.
   File 2 only. */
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
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_007EE830, 0x16, 0xFFFFFFFF, 0);
    for (i = 0; i < 8; i++) {
        if (i == 5 && gSglText->chapter >= 6 && gSglText->chapter <= 8) {
            continue;
        }
        draw_single_sprites(&D_007EE940[i], 1, 0xFF2006C0, 0);
    }
    for (i = 8; i < 32; i++) {
        if (i >= 0x17 && i < 0x1A && gSglText->chapter >= 6 && gSglText->chapter <= 8) {
            continue;
        }
        draw_single_sprites(&D_007EE940[i], 1, 0xFFFFFFFF, 0);
    }
    draw_animated_cursor();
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
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_007EE7F4[0]);
    head = (char **)get_results_heading_group(0);
    pos = D_007EEB50;
    for (i = 0; i < 6; i++) {
        if (i == 4 && gSglText->chapter >= 6 && gSglText->chapter <= 8) {
            k = 0xD;
        } else {
            if (i == 5 && gSglText->chapter >= 6 && gSglText->chapter <= 11) {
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
#ifdef VERSION_F2_PAL
    set_active_font_cursor_xy(pos->x, pos++->y);
    head += 6;
    draw_text_at_cursor(*head);
    head++;
#else
    set_active_font_cursor_xy(pos[0].x, pos[0].y);
    draw_text_at_cursor(head[6]);
#endif
    if (D_0038AE15[0] == 0) {
        set_active_font_packed_rgba(D_007EE7F4[0]);
    } else {
        set_active_font_packed_rgba(D_007EE7FC[0]);
    }
#ifdef VERSION_F2_PAL
    set_active_font_cursor_xy(pos->x, pos++->y);
    draw_text_at_cursor(*head);
    head++;
    p8 = head;
    head++;
#else
    set_active_font_cursor_xy(pos[1].x, pos[1].y);
    draw_text_at_cursor(head[7]);
    p8 = head + 8;
#endif
    set_font_square_size(0x18);
    set_active_font_packed_rgba(D_007EE7F0[0]);
#ifdef VERSION_F2_PAL
    set_active_font_cursor_xy(pos->x, pos->y);
    draw_text_at_cursor(*head);
#else
    set_active_font_cursor_xy(pos[2].x, pos[2].y);
    draw_text_at_cursor(head[9]);
#endif
    for (j = 0, at = D_007EEB80; j < 9; j++) {
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(0x14);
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
                text = get_scenario_name(D_0047C8E0[0]);
            }
            break;
        case 1:
            text = get_mode_and_difficulty_label(gGameDifficulty[0] + 0xA);
            break;
        case 2:
            text = buf;
            if (D_003137DD[0] == 0) {
                sprintf(text, gResultsPercentFullWidthFmt, func_00350C40());
            } else {
                sprintf(text, gResultsPercentFmt, func_00350C40());
            }
            break;
        case 3:
            text = buf;
            sprintf(text, gResultsTimeFmt, p8[0], copy.v[D_0038AE27[0]], gSglText->hours, gSglText->minutes,
                    gSglText->seconds);
            if (D_0038AE26[0] != 0) {
                set_active_font_packed_rgba(D_007EE7F8[0]);
            }
            break;
        case 4:
            if (gSglText->chapter >= 6 && gSglText->chapter <= 8) {
                text = buf;
                sprintf(text, gResultsNumberSpaceFmt, ((u8 *)D_0048AC10)[gGamePlayerNo[0] + 0x29C]);
            } else {
                text = buf;
                sprintf(text, gResultsNumberPaddedFmt, func_003505D0());
            }
            break;
        case 5:
            if (gSglText->chapter >= 6 && gSglText->chapter <= 8) {
                buf[0] = 0;
                text = buf;
            } else {
                set_font_square_size(0x12);
                text = buf;
                sprintf(text, gResultsSlashStr);
            }
            break;
        case 6:
            if (gSglText->chapter >= 6 && gSglText->chapter <= 8) {
                buf[0] = 0;
                text = buf;
            } else {
                text = buf;
                sprintf(text, gResultsPeopleFmt, D_0024AFCC);
            }
            break;
        case 7:
            if (gSglText->chapter >= 6 && gSglText->chapter <= 11) {
                buf[0] = 0;
                text = buf;
            } else {
                text = buf;
                sprintf(text, gResultsNumberFmt, D_00490109[0]);
            }
            break;
        case 8:
            set_font_square_size(0x18);
            text = buf;
#ifdef VERSION_F2_PAL
            sprintf(text, gResultsPointsFmt, D_0038ADD4[0], ((char **)get_results_heading_group(0))[11]);
#else
            sprintf(text, gResultsPointsFmt, D_0038ADD4[0]);
#endif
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
    if (gSglText->chapter >= 0 && gSglText->chapter <= 11) {
        s32 w;

        set_font_square_size(0x20);
        set_active_font_packed_rgba(D_0024AB3C);
        set_active_font_cursor_xy(pos->x, pos->y);
        draw_text_at_cursor(func_001C1EC0(gSglText->chapter));
#ifndef NETFRONT_REGIONAL    /* the chapter's second name */
        draw_text_at_cursor(gResultsSpaceStr);
        set_font_square_size(0x14);
        w = measure_text_width(func_001C1EC0(gSglText->chapter));
        set_active_font_cursor_xy(pos->x + w * 16 + 0xA, pos->y + 8);
        draw_text_at_cursor(func_001C1EF0(gSglText->chapter));
#endif
    }
    flSetRenderState(0x6C, 1);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u32 D_007EE7F0[4] = {
    0x80FFFFFFU, 0x80FFCAB3U, 0x8000FF1EU, 0x80444444U,
};

SglSprite D_007EE830[22] = {
    { 57, 0, 0, 32, 46, 32, 32 },
    { 58, 0, 0, 32, 369, 32, 32 },
    { 59, 0, 0, 576, 46, 32, 32 },
    { 60, 0, 0, 576, 369, 32, 32 },
    { 61, 0, 0, 64, 46, 512, 32 },
    { 62, 0, 0, 64, 369, 512, 32 },
    { 63, 0, 0, 32, 78, 576, 291 },
    { 49, 0, 0, 32, 46, 32, 32 },
    { 50, 0, 0, 32, 369, 32, 32 },
    { 51, 0, 0, 576, 46, 32, 32 },
    { 52, 0, 0, 576, 369, 32, 32 },
    { 53, 0, 0, 32, 78, 32, 97 },
    { 53, 0, 0, 32, 175, 32, 97 },
    { 53, 0, 0, 32, 272, 32, 97 },
    { 53, 0, 1, 576, 78, 32, 97 },
    { 53, 0, 1, 576, 175, 32, 97 },
    { 53, 0, 1, 576, 272, 32, 97 },
    { 55, 0, 0, 64, 46, 512, 32 },
    { 56, 0, 0, 64, 369, 512, 32 },
    { 106, 0, 0, 24, 21, 80, 32 },
    { 107, 0, 0, 536, 21, 80, 32 },
    { 108, 0, 0, 104, 21, 432, 32 },
};

SglSprite D_007EE940[32] = {
    { 101, 0, 0, 71, 140, 403, 16 },
    { 101, 0, 0, 71, 164, 403, 16 },
    { 101, 0, 0, 71, 188, 403, 16 },
    { 101, 0, 0, 71, 212, 403, 16 },
    { 101, 0, 0, 71, 236, 403, 16 },
    { 101, 0, 0, 71, 260, 403, 16 },
    { 101, 0, 0, 71, 284, 403, 16 },
    { 101, 0, 0, 191, 332, 377, 24 },
    { 27, 0, 0, 64, 136, 16, 24 },
    { 29, 0, 0, 80, 136, 384, 24 },
    { 28, 0, 0, 464, 136, 16, 24 },
    { 27, 0, 0, 64, 160, 16, 24 },
    { 29, 0, 0, 80, 160, 384, 24 },
    { 28, 0, 0, 464, 160, 16, 24 },
    { 27, 0, 0, 64, 184, 16, 24 },
    { 29, 0, 0, 80, 184, 384, 24 },
    { 28, 0, 0, 464, 184, 16, 24 },
    { 27, 0, 0, 64, 208, 16, 24 },
    { 29, 0, 0, 80, 208, 384, 24 },
    { 28, 0, 0, 464, 208, 16, 24 },
    { 27, 0, 0, 64, 232, 16, 24 },
    { 29, 0, 0, 80, 232, 384, 24 },
    { 28, 0, 0, 464, 232, 16, 24 },
    { 27, 0, 0, 64, 256, 16, 24 },
    { 29, 0, 0, 80, 256, 384, 24 },
    { 28, 0, 0, 464, 256, 16, 24 },
    { 27, 0, 0, 64, 280, 16, 24 },
    { 29, 0, 0, 80, 280, 384, 24 },
    { 28, 0, 0, 464, 280, 16, 24 },
    { 23, 0, 0, 184, 328, 16, 32 },
    { 25, 0, 0, 200, 328, 360, 32 },
    { 24, 0, 0, 560, 328, 16, 32 },
};

SglSprite D_007EEAC0[12] = {
    { 99, 0, 0, 128, 72, 384, 48 },
    { 100, 0, 0, 212, 72, 216, 48 },
    { 7, 0, 0, 48, 400, 191, 16 },
    { 8, 0, 0, 256, 400, 70, 16 },
    { 11, 0, 0, 516, 24, 16, 24 },
    { 14, 0, 0, 516, 24, 32, 24 },
    { 0, 0, 0, 0, 0, 86, 0 },
    { 482, -69, 0, 44, 16, 86, 0 },
    { 482, -45, 0, 44, 16, 86, 0 },
    { 520, 80, 1, 44, 16, 0, 0 },
    { 0, 1, 0, 0, 0, 640, 448 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

const char D_007F26D8[] = "";

char gResultsNumberSpaceFmt[] = "%d ";

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gResultsPercentFmt[] = "%d%%";

char gResultsNumberFmt[] = "%d";

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gResultsPercentFullWidthFmt[] = "%d\201\223";

char gResultsTimeFmt[24] = "%s %c  %02d:%02d:%02d";

char gResultsNumberPaddedFmt[16] = "%1d       ";

char gResultsSlashStr[24] = {
    47, 0, 0, 0, 0, 0, 0, 0, 32, 32, 32, 32, 37, 49, 100, -112, 108, 0, 0, 0, 0, 0, 0, 0,
};

char gResultsPointsFmt[16] = "%8d pts.";

char gResultsSpaceStr[16] = " ";
