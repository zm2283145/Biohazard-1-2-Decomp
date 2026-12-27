// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | menus > results > results_f1.c */
/* SINGLE.BIN, File 1 only: the offline mode's stats page (the player's name, the mode, the time, the counts). */
#include "common.h"
#include "sgltext.h"
#include "options.h"
#include "menu_ver.h"

/* The seven counts the page reads by the setting (D_0023B9A8). */
typedef struct {
    s8 v[7];
} StatsCopy;

#ifdef VERSION_F1_PAL   /* the texts come from the chosen language's file */
char **get_results_page_text(s32 n);
char **get_difficulty_names(void);
s32 measure_text_width(const char *s);
#define TEXT_LENGTH(s) measure_text_width(s)
#else
#define TEXT_LENGTH(s) strlen(s)
#endif

extern StatsCopy D_0023B9A8;
extern char *D_0023B998;                /* the last line's text */
extern s32 D_0023BE14;
extern u32 D_0083A830[];
extern u32 D_0083A834[];
extern u32 D_0083A838[];
extern u32 D_0083A83C[];
extern SglSprite D_0083A840[];          /* per chapter, its title */
extern SglSprite D_0083A8B0[];
SglSprite D_0083A9C0[8] = {
    { 101, 0, 0, 71, 140, 403, 16 },
    { 101, 0, 0, 71, 164, 403, 16 },
    { 101, 0, 0, 71, 188, 403, 16 },
    { 101, 0, 0, 71, 212, 403, 16 },
    { 101, 0, 0, 71, 236, 403, 16 },
    { 101, 0, 0, 71, 260, 403, 16 },
    { 101, 0, 0, 71, 284, 403, 16 },
    { 101, 0, 0, 191, 332, 377, 24 },
};
SglSprite D_0083AA20[24] = {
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
extern SglSprite D_0083AB40[];
extern SglSprite D_0083AB4C[];
extern SglSprite D_0083AB58[];
extern SglSprite D_0083AB9C[];
extern SglSprite D_0083ABA8[];
extern SglSprite D_0083ABB8[];
SglPos D_0083ABD0[12] = {
    { 80, 138 }, { 80, 162 }, { 80, 186 }, { 80, 210 }, { 80, 234 }, { 80, 258 },
    { 86, 282 }, { 288, 282 }, { 200, 332 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};             /* the headings' places */
SglPos D_0083AC00[12] = {
    { 464, 138 }, { 464, 162 }, { 464, 186 }, { 464, 210 }, { 474, 234 }, { 424, 235 },
    { 464, 234 }, { 464, 258 }, { 348, 332 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};             /* the values' places */
extern const char D_0083B6B8[];
extern char D_0083B6C0[];
char D_0083B6D0[] = "RANK %c  %02d:%02d:%02d";
char D_0083B6E8[] = "%1d       ";
extern char D_0083B6F8[];
char D_0083B700[] = "    %1d\220l";
extern char D_0083B710[];
char D_0083B718[] = "%8d pts.";
extern s8 D_0048C007[];
extern u8 gGameDifficulty[];
extern u8 D_0048AEA9[];
extern u8 D_00477968[];
extern u16 D_00477984[];
extern u8 D_00389694[];
extern u8 D_00389695[];
extern u8 D_003896A5[];
extern u8 D_003896A6[];
extern u8 D_003896A7[];
extern s32 D_00389654[];
extern s32 gMenuPad[];                /* the pad's buttons pressed */
extern s32 D_003063F8[];                /* and repeating */
extern s32 D_00306500[];
extern u16 gOptionsScenario[];                /* the stage's number */
s32 D_0083B030[20] = {
    1, 35, 28, 2, 41, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};                /* the chapters' stage numbers */
extern u32 gScoreRecords[];
extern s32 D_0048BF78[];                /* the play time in frames */
extern u16 D_0048AC10[];

u32 strlen(const char *s);
s32 sprintf(char *s, const char *fmt, ...);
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
char **get_results_heading_group(s32 a);
char *get_scenario_name(u8 a);
char *get_alternate_character_name(u16 a);
char *get_mode_and_difficulty_label(s32 a);
u16 find_single_picture_index(u16 a);
u8 func_0034D570(void);
s8 func_0034CF90(void);
void start_ADXT_archive_member(s32 ch, s32 member, s32 c);
void request_bank_twelve_sound_by_event(s32 event);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 lo, s32 n);
void draw_single_item_list_page(void);
void draw_results_note(void);

/* Draws the stats page: its pictures, the six headings and two more by whether they are on, and nine values.
   File 1 only. */
void draw_single_stats_page(void) {
    /* match: the declaration order sets the stack layout and the registers. */
    s32 i;
    SglPos *pos;
    char *text;
#ifdef VERSION_F1_PAL        /* match: the lines reuse the headings' counter and place */
#define j i
#define at pos
#else
    SglPos *at;
    s32 j;
#endif
    u16 id;
    StatsCopy copy;
    s32 y;
    char buf[0x40];
    char **head;
    s32 x;

    copy = D_0023B9A8;                  /* the 7-byte copy is made through the register that holds copy's address */
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[gSglText->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083A9C0, 8, 0xFF2006C0, 0);
    draw_single_sprites(D_0083AA20, 0x18, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    if (D_0048C007[0] != 0) {
        draw_single_sprites(D_0083AB4C, 1, 0xFFFFFFFF, 0);
    } else {
        draw_single_sprites(D_0083AB40, 1, 0xFFFFFFFF, 0);
    }
    draw_single_sprites(D_0083AB58, 4, 0xFFFFFFFF, 0);
    if (D_003896A6[0] != 0) {
        draw_single_sprites(D_0083AB9C, 1, 0xFFFFFFFF, 0);
    }
    if (D_003896A5[0] != 0) {
        draw_single_sprites(D_0083ABA8, 1, 0xFFFFFFFF, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_0083A834[0]);
    head = get_results_heading_group(0);
    pos = D_0083ABD0;
    for (i = 0; i < 6; i++) {
        x = pos->x;
        y = pos->y;
        pos++;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*head);
        head++;
    }
    if (D_00389694[0] == 0) {
        set_active_font_packed_rgba(D_0083A834[0]);
    } else {
        set_active_font_packed_rgba(D_0083A83C[0]);
    }
    set_active_font_cursor_xy(pos[0].x, pos[0].y);
    draw_text_at_cursor(head[0]);
    if (D_00389695[0] == 0) {
        set_active_font_packed_rgba(D_0083A834[0]);
    } else {
        set_active_font_packed_rgba(D_0083A83C[0]);
    }
    set_active_font_cursor_xy(pos[1].x, pos[1].y);
    draw_text_at_cursor(head[1]);
    set_font_square_size(0x18);
    set_active_font_packed_rgba(D_0083A830[0]);
#ifdef VERSION_F1_PAL
    text = get_results_page_text(0)[9];
#else
    text = D_0023B998;
#endif
    set_active_font_cursor_xy(pos[2].x, pos[2].y);
    draw_text_at_cursor(text);
    at = D_0083AC00;
    for (j = 0; j < 9; j++) {
#ifndef VERSION_F1_PAL
        s32 x;
        s32 y;
#endif
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(0x14);
        set_active_font_packed_rgba(D_0083A830[0]);
        switch (j) {
        case 0:
            if (D_00477984[0] != 0) {
                id = find_single_picture_index((u16)((D_00477984[0] & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    /* match: text is set in the call, as the original sets it in the branch's delay slot. */
                    sprintf(text = buf, D_0083B6B8);
                }
            } else {
                text = get_scenario_name(D_00477968[0]);
            }
            break;
        case 1:
#ifdef VERSION_F1_PAL
            text = get_difficulty_names()[gGameDifficulty[0]];
#else
            text = get_mode_and_difficulty_label(gGameDifficulty[0] + 0xA);
#endif
            break;
        case 2:
            text = buf;
            sprintf(text, D_0083B6C0, func_0034D570());
            break;
        case 3:
            text = buf;
#ifdef VERSION_F1_PAL
            sprintf(text, D_0083B6D0, get_results_page_text(0)[8], copy.v[D_003896A7[0]], gSglText->hours,
                    gSglText->minutes, gSglText->seconds);
#else
            sprintf(text, D_0083B6D0, copy.v[D_003896A7[0]], gSglText->hours, gSglText->minutes,
                    gSglText->seconds);
#endif
            if (D_003896A6[0] != 0) {
                set_active_font_packed_rgba(D_0083A838[0]);
            }
            break;
        case 4:
            text = buf;
            sprintf(text, D_0083B6E8, func_0034CF90());
            break;
        case 5:
            set_font_square_size(0x12);
            text = buf;
            sprintf(text, D_0083B6F8);
            break;
        case 6:
            text = buf;
            sprintf(text, D_0083B700, D_0023BE14);
            break;
        case 7:
            text = buf;
            sprintf(text, D_0083B710, D_0048AEA9[0]);
            break;
        case 8:
            set_font_square_size(0x18);
            text = buf;
#ifdef VERSION_F1_PAL
            sprintf(text, D_0083B718, D_00389654[0], get_results_page_text(0)[11]);
#else
            sprintf(text, D_0083B718, D_00389654[0]);
#endif
            if (D_003896A5[0] != 0) {
                set_active_font_packed_rgba(D_0083A838[0]);
            }
            break;
        }
        if (j != 8) {
            x -= TEXT_LENGTH(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    flSetRenderState(0x6C, 1);
}
#undef j
#undef at

#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)   /* the pages are drawn by callbacks run each frame */
#define PAGES_AS_CALLBACKS
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void clear_frame_callbacks(void);
#define SHOW_PAGE(draw) register_unique_render_callback_up(draw);
#define HIDE_PAGE(draw) unregister_render_callback(draw);
#define DRAW_PAGE(draw)
#else
#define SHOW_PAGE(draw)
#define HIDE_PAGE(draw)
#define DRAW_PAGE(draw) draw();
#endif

/* One step of the results screen after a game: the stats and item pages (scrolled with up and down), then each note
   found, then the close (1 when it is done).
   File 1 only. */
/* match: only -O4 allocates the CSE'd work pointer's register as the original does. */
#pragma push
#pragma optimization_level 4
s32 run_results_screen(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 t;
    u32 bits;

#ifdef VERSION_F1_US
    set_active_font_no_shadow(1);
#endif
    gSglText->pressed = gMenuPad[0];
    gSglText->repeat = D_003063F8[0];
    if (D_00306500[0] & 0x100) {
        for (i = 0; i < 27; i++) {
            gSglText->items[i] = i;
        }
        gSglText->nitems = 0x1B;
        gSglText->top = 0;
        gSglText->nfound = 0xF;
        gSglText->note = 0;
        for (i = 0; i < 15; i++) {
            gSglText->found[i] = 1;
        }
        D_0048AEA9[0] = 8;
        for (i = 7; i >= 0; i--) {
            D_0048AC10[0x11F2 / 2 + i] = i;
        }
    }
    switch (gSglText->state) {
    case 0:
        for (i = 0; i < 5; i++) {
            if (gOptionsScenario[0] == D_0083B030[i]) {
                break;
            }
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
        t = D_0048BF78[0];
        gSglText->hours = t / 108000;
        if (gSglText->hours > 0x3E7) {
            gSglText->hours = 0x3E7;
            gSglText->minutes = 0x3B;
            gSglText->seconds = 0x3B;
        } else {
            t = t - gSglText->hours * 108000;
            gSglText->minutes = t / 1800;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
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
        for (i = 0; i < 15; i++) {
            /* match: the notes found (D_003896A8), read through gScoreRecords; read by its own name it leaves the
               loop. */
            if (((u16 *)(gScoreRecords + 0x16))[0] & (1 << i)) {
                gSglText->found[i] = 1;
                gSglText->nfound++;
            }
        }
        if (gOptions.scenario == 0x29) {
            start_ADXT_archive_member(0, 0x3B, 0);
        } else {
            start_ADXT_archive_member(0, 0x3A, 0);
        }
        gSglText->state++;
        gSglText->step = 0;
        gSglText->sub = 0;
        gSglText->wait = 0x1E;
        SHOW_PAGE(draw_single_stats_page)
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
                    gSglText->timer = 10;
                    stop_three_stream_channels();
                } else {
                    for (i = 0; i < 16; i++) {
                        if (gSglText->found[i] != -1) {
                            gSglText->note = i;
                            break;
                        }
                    }
                    gSglText->sub++;
                    gSglText->timer = 10;
                }
            }
            switch (gSglText->step) {
            case 0:
                if (gSglText->pressed == 0x200) {
                    gSglText->step++;
                    gSglText->unk4 = 0;
                    request_bank_twelve_sound_by_event(4);
                    HIDE_PAGE(draw_single_stats_page)
                    SHOW_PAGE(draw_single_item_list_page)
                }
                DRAW_PAGE(draw_single_stats_page)
                break;
            case 1:
                if (gSglText->pressed == 0x200) {
                    gSglText->step--;
                    request_bank_twelve_sound_by_event(4);
#ifdef PAGES_AS_CALLBACKS
                    HIDE_PAGE(draw_single_item_list_page)
                    SHOW_PAGE(draw_single_stats_page)
                    break;
                }
                if (gSglText->top + 5 < gSglText->nitems && (gSglText->repeat & 2)) {
                    gSglText->top++;
                    request_bank_twelve_sound_by_event(2);
                }
                if (gSglText->top != 0 && (gSglText->repeat & 1)) {
                    gSglText->top--;
                    request_bank_twelve_sound_by_event(2);
                }
#else
                }
                if (gSglText->top + 5 < gSglText->nitems && (gSglText->repeat & 2)) {
                    gSglText->top++;
                    request_bank_twelve_sound_by_event(2);
                } else if (gSglText->top != 0 && (gSglText->repeat & 1)) {
                    gSglText->top--;
                    request_bank_twelve_sound_by_event(2);
                }
                DRAW_PAGE(draw_single_item_list_page)
#endif
                break;
            }
            break;
        case 1:
#ifndef PAGES_AS_CALLBACKS
            switch (gSglText->step) {
            case 0:
                draw_single_stats_page();
                break;
            case 1:
                draw_single_item_list_page();
                break;
            }
#endif
            if (--gSglText->timer <= 0) {
                gSglText->state++;
                gSglText->step = 0;
                HIDE_PAGE(draw_single_stats_page)
                HIDE_PAGE(draw_single_item_list_page)
                SHOW_PAGE(draw_results_note)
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
                    HIDE_PAGE(draw_results_note)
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
        DRAW_PAGE(draw_results_note)
        break;
    case 3:
        if (--gSglText->timer == 0) {
#ifdef PAGES_AS_CALLBACKS
            clear_frame_callbacks();
            Frame_RunSystemFrames(3);
#endif
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
            set_active_font_no_shadow(0);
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

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u32 D_0083A830[4] = {
    0x80FFFFFFU, 0x80FFCAB3U, 0x8000FF1EU, 0x80444444U,
};

SglSprite D_0083AB40[12] = {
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

const char D_0083B6B8[] = "";

char D_0083B6C0[16] = "\045\144\201\223";

char D_0083B6F8[] = "/";

char D_0083B710[] = "%d";
