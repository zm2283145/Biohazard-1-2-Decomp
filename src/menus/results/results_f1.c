// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | menus > results > results_f1.c */
/* SINGLE.BIN, File 1 only: the offline mode's stats page (the player's name, the mode, the time, the counts). */
#include "common.h"
#include "sgltext.h"
#include "options.h"

/* The seven counts the page reads by the setting (D_0023B9A8). */
typedef struct {
    s8 v[7];
} StatsCopy;

extern StatsCopy D_0023B9A8;
extern SglText *D_0023C268;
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
};
SglPos D_0083AC00[12] = {
    { 464, 138 }, { 464, 162 }, { 464, 186 }, { 464, 210 }, { 474, 234 }, { 424, 235 },
    { 464, 234 }, { 464, 258 }, { 348, 332 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
extern char D_0083B6B8[];
extern char D_0083B6C0[];
char D_0083B6D0[] = "RANK %c  %02d:%02d:%02d";
char D_0083B6E8[] = "%1d       ";
extern char D_0083B6F8[];
char D_0083B700[] = "    %1d\220l";
extern char D_0083B710[];
char D_0083B718[] = "%8d pts.";
extern s8 D_0048C007[];
extern u8 D_0048C01A[];
extern u8 D_0048AEA9[];
extern u8 D_00477968[];
extern u16 D_00477984[];
extern u8 D_00389694[];
extern u8 D_00389695[];
extern u8 D_003896A5[];
extern u8 D_003896A6[];
extern u8 D_003896A7[];
extern s32 D_00389654[];
extern s32 D_003063E0[];                /* the pad's buttons pressed */
extern s32 D_003063F8[];                /* and repeating */
extern s32 D_00306500[];
extern u16 D_003065AA[];                /* the stage's number */
s32 D_0083B030[20] = {
    1, 35, 28, 2, 41, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
extern u32 D_00389650[];
extern s32 D_0048BF78[];                /* the play time in frames */
extern u16 D_0048AC10[];

u32 strlen(const char *s);
s32 sprintf(char *s, const char *fmt, ...);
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
char **get_results_heading_group(s32 a);
char *get_default_char_name_table_2(u8 a);
char *get_alternate_character_name(u16 a);
char *get_mode_and_difficulty_label(s32 a);
u16 find_single_picture_index(u16 a);
u8 func_0034D570(void);
s8 func_0034CF90(void);
void start_ADXT_archive_member(s32 ch, s32 member, s32 c);
void request_bank_twelve_sound_by_event(s32 event);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 lo, s32 n);
void draw_single_results_screen(void);
void draw_results_note(void);

/* Draws the stats page: its pictures, the six headings and two more by whether they are on, and nine values. */
void draw_single_stats_page(void) {
    /* match: the declaration order sets the stack layout and the registers. */
    s32 i;
    SglPos *pos;
    char *text;
    SglPos *at;
    s32 j;
    u16 id;
    StatsCopy copy;
    s32 y;
    char buf[0x40];
    char **head;
    s32 x;

    copy = D_0023B9A8;                  /* the 7-byte copy is made through the register that holds copy's address */
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[D_0023C268->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083A9C0, 8, 0xFF2006C0, 0);
    draw_single_sprites(D_0083AA20, 0x18, 0xFFFFFFFF, 0);
    get_single_cursor_frame();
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
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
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
    set_font_line_and_advance_size(0x18);
    set_active_font_packed_rgba(D_0083A830[0]);
    text = D_0023B998;
    set_active_font_cursor_xy(pos[2].x, pos[2].y);
    draw_text_at_cursor(text);
    at = D_0083AC00;
    for (j = 0; j < 9; j++) {
        s32 x;
        s32 y;
        x = at->x;
        y = at->y;
        at++;
        set_font_line_and_advance_size(0x14);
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
                text = get_default_char_name_table_2(D_00477968[0]);
            }
            break;
        case 1:
            text = get_mode_and_difficulty_label(D_0048C01A[0] + 0xA);
            break;
        case 2:
            text = buf;
            sprintf(text, D_0083B6C0, func_0034D570());
            break;
        case 3:
            text = buf;
            sprintf(text, D_0083B6D0, copy.v[D_003896A7[0]], D_0023C268->hours, D_0023C268->minutes,
                    D_0023C268->seconds);
            if (D_003896A6[0] != 0) {
                set_active_font_packed_rgba(D_0083A838[0]);
            }
            break;
        case 4:
            text = buf;
            sprintf(text, D_0083B6E8, func_0034CF90());
            break;
        case 5:
            set_font_line_and_advance_size(0x12);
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
            set_font_line_and_advance_size(0x18);
            text = buf;
            sprintf(text, D_0083B718, D_00389654[0]);
            if (D_003896A5[0] != 0) {
                set_active_font_packed_rgba(D_0083A838[0]);
            }
            break;
        }
        if (j != 8) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    flSetRenderState(0x6C, 1);
}

/* One step of the results screen after a game: the stats and item pages (scrolled with up and down), then each note
   found, then the close (1 when it is done). */
/* match: only -O4 allocates the CSE'd work pointer's register as the original does. */
#pragma push
#pragma optimization_level 4
s32 run_results_screen(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 t;
    u32 bits;

    D_0023C268->pressed = D_003063E0[0];
    D_0023C268->repeat = D_003063F8[0];
    if (D_00306500[0] & 0x100) {
        for (i = 0; i < 27; i++) {
            D_0023C268->items[i] = i;
        }
        D_0023C268->nitems = 0x1B;
        D_0023C268->top = 0;
        D_0023C268->nfound = 0xF;
        D_0023C268->note = 0;
        for (i = 0; i < 15; i++) {
            D_0023C268->found[i] = 1;
        }
        D_0048AEA9[0] = 8;
        for (i = 7; i >= 0; i--) {
            D_0048AC10[0x11F2 / 2 + i] = i;
        }
    }
    switch (D_0023C268->state) {
    case 0:
        for (i = 0; i < 5; i++) {
            if (D_003065AA[0] == D_0083B030[i]) {
                break;
            }
        }
        D_0023C268->chapter = i;
        n = 0;
        for (k = 0; k < 64; k++) {
            D_0023C268->items[k] = -1;
        }
        for (k = 0; k < 64; k++) {
            bits = D_00389650[0x12 + (k >> 5)];
            if (bits & (1 << (k & 0x1F))) {
                D_0023C268->items[n] = k;
                n++;
            }
        }
        D_0023C268->nitems = n;
        D_0023C268->top = 0;
        t = D_0048BF78[0];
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
        for (i = 0; i < 15; i++) {
            /* match: the notes found (D_003896A8), read through D_00389650; read by its own name it leaves the loop. */
            if (((u16 *)(D_00389650 + 0x16))[0] & (1 << i)) {
                D_0023C268->found[i] = 1;
                D_0023C268->nfound++;
            }
        }
        if (D_00306590.scenario == 0x29) {
            start_ADXT_archive_member(0, 0x3B, 0);
        } else {
            start_ADXT_archive_member(0, 0x3A, 0);
        }
        D_0023C268->state++;
        D_0023C268->step = 0;
        D_0023C268->sub = 0;
        D_0023C268->wait = 0x1E;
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
                    D_0023C268->timer = 10;
                    stop_three_stream_channels();
                } else {
                    for (i = 0; i < 16; i++) {
                        if (D_0023C268->found[i] != -1) {
                            D_0023C268->note = i;
                            break;
                        }
                    }
                    D_0023C268->sub++;
                    D_0023C268->timer = 10;
                }
            }
            switch (D_0023C268->step) {
            case 0:
                if (D_0023C268->pressed == 0x200) {
                    D_0023C268->step++;
                    D_0023C268->unk4 = 0;
                    request_bank_twelve_sound_by_event(4);
                }
                draw_single_stats_page();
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
                draw_single_results_screen();
                break;
            }
            break;
        case 1:
            switch (D_0023C268->step) {
            case 0:
                draw_single_stats_page();
                break;
            case 1:
                draw_single_results_screen();
                break;
            }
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
        draw_results_note();
        break;
    case 3:
        if (--D_0023C268->timer == 0) {
            release_assets_by_key_range(0x2600, 5);
            D_0023C268 = NULL;
            return 1;
        }
        break;
    }
    return 0;
}
#pragma pop
