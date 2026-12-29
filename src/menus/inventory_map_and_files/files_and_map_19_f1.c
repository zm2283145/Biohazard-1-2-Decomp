/* FILE 1 ONLY | menus > inventory map and files > files_and_map_19_f1.c */
/* GAME.BIN (File 1 only): the file reader page of the in-game menu and the virus percentage counter. File 2's
   versions have another layout. */

#include "common.h"
#include "ver.h"
#include "uiscreen.h"
#include "options.h"
#include "enemy.h"

/* SLES_515.89 measures these texts with the text drawer's own count (measure_text_width in main) where the other
   discs call strlen. */
#ifdef VERSION_F1_PAL
s32 measure_text_width();
#define TEXT_LENGTH(s) measure_text_width(s)
#else
#define TEXT_LENGTH(s) strlen(s)
#endif

/* A 12-byte entry of the UI atlas tables (draw_ui_sprites). */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

/* The menu page state at D_00720BE0: the step number, the button words and the page turn request. */
typedef struct {
    u8 step;            /* 0x000 */
    u8 pad1[MENU_AT(0x32C0) - 1];
    u16 pressed;        /* 0x32C0: buttons pressed this frame */
    u16 held;           /* 0x32C2 */
    u16 repeat;         /* 0x32C4: buttons pressed or auto-repeating */
    u8 pad32C6[0x33C0 - 0x32C6];
    s8 turn;            /* 0x33C0: 1 or 2 after a shoulder button */
} MenuState;

/* The list state of the menu that the file pages read (see UiScreen). */
typedef struct {
    u8 pad0[MENU_AT(0x3074)];
    s8 unk3074;
    s8 unk3075;
    u8 row;             /* 0x3076: the selected row of the visible window */
    u8 pad3077[3];
    s16 count;          /* 0x307A: the number of entries */
    s16 scroll;         /* 0x307C: the first entry of the visible window */
    u8 page_count;      /* 0x307E: the pages of the open file */
    u8 page;            /* 0x307F: the page being read */
    u8 title[0x3100 - 0x3080]; /* 0x3080: the open file's title */
    s32 *pages;         /* 0x3100: start offsets of the file's pages in the text bank */
    u8 *bank_end;       /* 0x3104: end of the text bank */
    u8 unk3108;
} ListView;

#define LIST ((ListView *)D_0023BFBC)

/* The game's saved state, as far as the list of files found. */
typedef struct {
    u8 pad0[0x11F2];
    u16 files[1];       /* 0x11F2 (D_0048BE02) */
} GameFlags;

/* One player's record (stride 0x10E0), seen at its flags word. */
typedef struct {
    u32 flags;
    u8 pad4[CHARACTER_SIZE - 4];
} FlagsView;

extern UiSprite D_006FEAD0[];
extern UiSprite D_006FF17C[];
extern UiSprite D_006FEDEC[];
extern s16 D_0023B20A;
extern s16 D_0023B20C;
extern u16 D_0048BE02[];
extern u8 D_0070DDF8[];
extern u8 D_0070DE00[];
extern UiSprite D_006FF188[];
extern UiSprite D_006FF194[];
extern MenuState D_00720BE0;
extern s8 D_00720BA4[];
extern u8 *D_0023BFB4;
extern u8 D_0048C024[];
extern u8 gGamePlayerNo[];
extern FlagsView D_00477974[];
extern u8 D_00723F95[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern u8 D_0070DE08[];

s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void set_font_square_size(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void append_file_icon_sprite(s32 n);
void enqueue_file_icon_packet(void);
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
void draw_text_at_cursor(char *s);
s32 disabled_feature_query_zero(s32 id);
s32 FlagBank_Test(u32 n);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
void queue_menu_background(s32 n);
s32 rescache_lookup_current(s32 id);
f32 Player_GetVirusPercent(void);
s32 fptodp(f32 v);
s32 sprintf(void *buf, void *fmt, ...);
s32 strlen(void *s);
void *memcpy(void *dst, void *src, u32 n);
void draw_menu_border(void);
u8 *func_006AB9D0(s32 id);
u8 *copy_special_item_description(s32 id);
void String_CopyInverted();
void set_active_font_draw_order(s32 n);
void set_active_font_palette_index(s32 n);
s32 close_menu_if_not_usable(void);
void close_status_menu(void);
s32 count_found_files(void);
void open_found_file(s32 n);
void play_bank_sound_default(s32 id, s32 bank);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);

UiSprite D_006FF060[20] = {
    {126, 0, 0, 120, 112, 24, 24},  {126, 0, 1, 496, 112, 24, 24},   {127, 0, 0, 120, 328, 24, 24},
    {127, 0, 1, 496, 328, 24, 24},  {128, 0, 0, 144, 115, 352, 234}, {128, 0, 0, 125, 136, 19, 192},
    {128, 0, 0, 496, 136, 19, 192}, {121, 0, 0, 120, 112, 24, 24},   {121, 0, 1, 496, 112, 24, 24},
    {122, 0, 0, 120, 328, 24, 24},  {122, 0, 1, 496, 328, 24, 24},   {124, 0, 0, 144, 112, 352, 8},
    {123, 0, 0, 120, 136, 8, 64},   {123, 0, 0, 120, 200, 8, 64},    {123, 0, 0, 120, 264, 8, 64},
    {123, 0, 1, 512, 136, 8, 64},   {123, 0, 1, 512, 200, 8, 64},    {123, 0, 1, 512, 264, 8, 64},
    {125, 0, 0, 144, 344, 352, 8},  {-1, 0, 0, 0, 0, 0, 0},
};

u32 D_006FF150[4] = {
    0x023101FFU,
    0x0051001FU,
    0x00C90097U,
    0x0141010FU,
};

s16 D_006FF160[8] = {
    160, 184, 208, 232, 256, 280, 0, 0,
};

UiSprite D_006FF170[5] = {
    {52, 0, 0, 144, 128, 16, 16}, {53, 0, 0, 144, 320, 16, 16}, {54, 0, 0, 96, 216, 16, 16},
    {54, 0, 1, 528, 216, 16, 16}, {-1, 0, 0, 0, 0, 0, 0},
};

UiSprite D_006FF1B0[4] = {
    {114, 0, 0, 132, 156, 16, 32},
    {115, 0, 0, 148, 156, 344, 32},
    {116, 0, 0, 492, 156, 16, 32},
    {-1, 0, 0, 0, 0, 0, 0},
};

s16 D_006FF1E0[8] = {
    156, 180, 204, 228, 252, 276, 0, 0,
};

s16 D_007001F0[120][3][2] = {
    {{100, 0}, {70, 0}, {50, 0}},   {{100, 0}, {80, 0}, {60, 0}},   {{100, 2}, {90, 2}, {80, 1}},
    {{100, 0}, {80, 0}, {60, 0}},   {{150, 2}, {40, 1}, {10, 0}},   {{0, 0}, {0, 0}, {0, 0}},
    {{100, 2}, {100, 1}, {100, 1}}, {{100, 1}, {80, 1}, {70, 1}},   {{0, 0}, {0, 0}, {0, 0}},
    {{0, 0}, {0, 0}, {0, 0}},       {{0, 0}, {0, 0}, {0, 0}},       {{100, 0}, {80, 0}, {70, 0}},
    {{100, 2}, {100, 2}, {100, 2}}, {{0, 0}, {0, 0}, {0, 0}},       {{100, 2}, {100, 2}, {100, 2}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 2}, {100, 2}, {100, 2}}, {{100, 2}, {100, 2}, {100, 2}},
    {{100, 2}, {100, 2}, {100, 2}}, {{1, 0}, {1, 0}, {1, 0}},       {{100, 1}, {100, 1}, {100, 1}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 0}, {50, 0}, {30, 0}},   {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 1}, {100, 1}, {100, 1}},
    {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}},
    {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}},
    {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}},
    {{100, 2}, {100, 2}, {100, 2}}, {{0, 0}, {0, 0}, {0, 0}},       {{0, 0}, {0, 0}, {0, 0}},
    {{0, 0}, {0, 0}, {0, 0}},       {{0, 0}, {0, 0}, {0, 0}},       {{0, 0}, {0, 0}, {0, 0}},
    {{100, 1}, {100, 1}, {100, 1}}, {{100, 0}, {90, 0}, {90, 0}},   {{0, 0}, {0, 0}, {0, 0}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 1}, {100, 1}, {100, 1}}, {{100, 2}, {100, 2}, {100, 2}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}},
    {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}}, {{100, 1}, {100, 1}, {100, 1}},
    {{100, 1}, {100, 1}, {100, 1}}, {{100, 2}, {100, 2}, {100, 2}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 2}, {100, 2}, {100, 2}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 2}, {100, 2}, {100, 2}}, {{100, 2}, {100, 2}, {100, 2}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 2}, {100, 2}, {100, 2}}, {{100, 2}, {100, 2}, {100, 2}},
    {{100, 2}, {100, 2}, {100, 2}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
    {{0, 0}, {0, 0}, {0, 0}},       {{0, 0}, {0, 0}, {0, 0}},       {{0, 0}, {0, 0}, {0, 0}},
    {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}}, {{100, 0}, {100, 0}, {100, 0}},
};

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the
   <c0> and <c1> colour tags, and the arrows for the neighbouring pages.
   SLES_515.89 and the US discs: the letters are one size in every language, and the body is walked to its end
   mark. */
void draw_file_text_page(void) {
    /* match: the disc's code needs this order of the locals */
#ifdef VERSION_F1_US
    s32 chars;      /* the US discs count the letters, as the Japanese disc does */
#endif
    char line[0x100];
    s32 ty;
    char *dst;
    s32 start;
    u32 len;
    s32 *entry;
    s32 i;
    s32 end;
    u8 *base;
    s32 x;
    s32 n;
    char *src;
    char text[0x100];
#ifdef VERSION_F1_US
    s32 pos;
#endif

    base = D_0023BFB4;
    entry = LIST->pages;
    for (i = 0; i < LIST->page; i++) {
        entry++;
    }
    if (i == LIST->page_count - 1) {
        end = (s32)LIST->bank_end - (s32)base;
    } else {
        end = entry[1];
    }
    start = entry[0];
    len = end - start;
    if (len < 0x100) {
        set_active_font_draw_order(-2);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_palette_index(0);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x8C, 0x9C);
        sprintf(line, D_0070DDF8, LIST->title);
        draw_text_at_cursor(line);
        set_font_square_size(0x14);
        x = 0x1D8;
        sprintf(line, D_0070DE00, LIST->page + 1, LIST->page_count);
        n = TEXT_LENGTH(line) - 3;
        if (n > 0) {
            x -= n * 10;
        }
        set_active_font_cursor_xy(x, 0x80);
        draw_text_at_cursor(line);
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the offset is added first */
        line[len] = 0;
        set_font_square_size(0x14);
        x = 0x82;
        if (gOptions.unk3D == 0) {
            x = 0x8C;
            ty = 0xB8;
        } else {
            ty = 0xB8;
        }
        String_CopyInverted(line, text);
        set_active_font_cursor_xy(x, ty);
        set_active_font_packed_rgba(0x80808080);
#ifdef VERSION_F1_US
        src = text;
        line[0] = 0;
        dst = line;
        chars = strlen(src);
        for (pos = 0; pos < chars; pos++) {
#else
        line[0] = 0;
        dst = line;
        src = text;
        while (*src != 0) {
#endif
            if (*src == '\n') {
                *dst = 0;
                draw_text_at_cursor(line);
                ty += 0x14;
                set_active_font_cursor_xy(x, ty);
                line[0] = 0;
                dst = line;
                src++;
            } else if (*src == '<') {
                if (src[1] == 'c' && src[3] == '>') {
                    *dst = 0;
                    draw_text_at_cursor(line);
                    line[0] = 0;
                    dst = line;
                    if (src[2] == '0') {
                        set_active_font_packed_rgba(0x80808080);
                    } else {
                        set_active_font_packed_rgba(0x80008000);
                    }
                    src += 4;
                } else {
                    *dst = *src;
                    src++;
                    dst++;
                }
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
        *dst = 0;
        draw_text_at_cursor(line);
        if (LIST->page != 0) {
            draw_ui_sprites(D_006FF188, 1, -1);
        }
        if (LIST->page != LIST->page_count - 1) {
            draw_ui_sprites(D_006FF194, 1, -1);
        }
    }
}
#else
/* Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the
   <c0> and <c1> colour tags, and the arrows for the neighbouring pages.
   File 1 only. */
void draw_file_text_page(void) {
    char line[0x100];
    char text[0x100];
    char *dst;
    s32 start;
    u32 len;
    s32 *entry;
    s32 i;
    s32 end;
    u8 *base;
    s32 x;
    s32 y;
    s32 n;
    char *src;
    s32 height;
    s32 pos;
    s32 chars;
    s32 tx;
    s32 ty;

    if (gOptions.unk3D == 0) {
        height = 0x14;
    } else {
        height = 0x12;
    }
    base = D_0023BFB4;
    entry = LIST->pages;
    for (i = 0; i < LIST->page; i++) {
        entry++;
    }
    if (i == LIST->page_count - 1) {
        end = (s32)LIST->bank_end - (s32)base;
    } else {
        end = entry[1];
    }
    start = entry[0];
    len = end - start;
    if (len < 0x100) {
        set_active_font_draw_order(-2);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_palette_index(0);
        set_font_square_size(height);
        set_active_font_cursor_xy(0x90, 0x88);
        sprintf(line, D_0070DDF8, LIST->title);
        draw_text_at_cursor(line);
        if (gOptions.unk3D == 0) {
            set_font_square_size(height);
            x = 0x1D8;
            y = 0x80;
        } else {
            set_font_square_size(height - 2);
            x = 0x1D8;
            y = 0x78;
        }
        sprintf(line, D_0070DE00, LIST->page + 1, LIST->page_count);
        n = strlen(line) - 3;
        if (n > 0) {
            x -= n * (height / 2);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the offset is added first */
        line[len] = 0;
        set_font_square_size(height);
        tx = 0x80;
        if (gOptions.unk3D == 0) {
            tx = 0x8C;
            ty = 0xB8;
        } else {
            ty = 0xB8;
        }
        String_CopyInverted(line, text);
        set_active_font_cursor_xy(tx, ty);
        set_active_font_packed_rgba(0x80808080);
        src = text;
        line[0] = 0;
        dst = line;
        chars = strlen(src);
        for (pos = 0; pos < chars; pos++) {
            if (*src == '\n') {
                *dst = 0;
                draw_text_at_cursor(line);
                ty += height;
                set_active_font_cursor_xy(tx, ty);
                line[0] = 0;
                dst = line;
                src++;
            } else if (*src == '<') {
                if (src[1] == 'c' && src[3] == '>') {
                    *dst = 0;
                    draw_text_at_cursor(line);
                    line[0] = 0;
                    dst = line;
                    if (src[2] == '0') {
                        set_active_font_packed_rgba(0x80808080);
                    } else {
                        set_active_font_packed_rgba(0x80008000);
                    }
                    src += 4;
                } else {
                    *dst = *src;
                    src++;
                    dst++;
                }
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
        *dst = 0;
        draw_text_at_cursor(line);
        if (LIST->page != 0) {
            draw_ui_sprites(D_006FF188, 1, -1);
        }
        if (LIST->page != LIST->page_count - 1) {
            draw_ui_sprites(D_006FF194, 1, -1);
        }
    }
}
#endif

/* Draws the file reader page: the frame, then the open file's icon and text, or else up to six names from the
   text bank at D_0023BFB4 with the selection bars on the chosen row and the scroll arrows.
   File 1 only. */
void draw_file_reader_page(void) {
    s32 *p;
    UiSprite *q;
    UiSprite s;
    s16 *py;
    s32 i;
    s32 shown;
    u8 *base;
    s32 size;
    s32 j;
    s32 count;
    s16 *ys;
    u8 text[0x100];

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    i = count_sprites(q) - 1;
    draw_ui_sprites(q, i, -1);
    q += i;
    s = *q;
    s.x = D_0023B20C;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_006FF060, count_sprites(D_006FF060), -1);
    if (D_00720BE0.step == 3) {
        append_file_icon_sprite(LIST->unk3108);
        enqueue_file_icon_packet();
        draw_file_text_page();
        return;
    }
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p != NULL) {
        set_font_square_size(0x14);
        count = p[0];
        ys = D_006FF160;
        shown = 0;
        i = 0;
        py = &s.y;
        p++;
        for (; i < count; i++) {
            size = *p;
            if (disabled_feature_query_zero(0x5B) != 0 || FlagBank_Test(i) != 0) {
                if (shown >= LIST->scroll) {
                    if (shown > LIST->scroll + 5) {
                        break;
                    }
                    decode_message_text_range(text, base, p[2], p[3]);
                    set_active_font_cursor_xy(0x90, *ys++);
                    draw_text_at_cursor((char *)text);
                    if (shown == LIST->row + LIST->scroll) {
                        for (j = 0; j < 3; j++) {
                            s = D_006FF1B0[j];
                            *py = D_006FF1E0[LIST->row];
                            draw_ui_sprites(&s, 1, -1);
                        }
                    }
                }
                shown++;
            }
            p = (s32 *)(base + size);
        }
        if (LIST->scroll != 0) {
            draw_ui_sprites(D_006FF170, 1, -1);
        }
        if (shown < LIST->count && shown != 0) {
            draw_ui_sprites(D_006FF17C, 1, -1);
        }
    }
}

/* Draws the selected player's virus percentage as sprite digits, unless the player's flag 0x1000 is set or the
   item message textures are missing.
   File 1 only. */
void Inventory_DrawVirusPercent(void) {
    UiSprite s;
    u8 text[0x20];
    s32 len;
    s32 i;
    s32 x;
    s32 dot;
    s16 *px;
    s16 *pw;
    s16 *ph;
    s16 *py;
    s32 d;
    s32 pad;
    s8 c;

    if (D_0048C024[0] == 0 && !(D_00477974[gGamePlayerNo[0]].flags & 0x1000)) {
        flSetRenderState(0x6C, 1);
        if (D_00723F95[0] == 0) {
            queue_menu_background(1);
        }
        flSetRenderState(0x6C, 0);
        set_blend_mode(4, 5);
        D_00723EB4[0] = rescache_lookup_current(0x2600);
        D_00723EB8[0] = rescache_lookup_current(0x2601);
        D_00723EBC[0] = rescache_lookup_current(0x2602);
        D_00723EC0[0] = rescache_lookup_current(0x2603);
        if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
            return;
        }
        draw_ui_sprites(D_006FEDEC, 1, -1);
        sprintf(text, D_0070DE08, fptodp(Player_GetVirusPercent()));
        len = TEXT_LENGTH(text);
        x = 0x214;
        pad = 6 - len;
        if (pad > 0) {
            x += pad * 0xE;
        }
        s.kind = 0;
        dot = 0;
        s.flip = 0;
        i = 0;
        px = &s.x;
        pw = &s.w;
        ph = &s.h;
        py = &s.y;
        /* match: the sprite's members are written through pointers set before the loop. */
        for (; i < len; i++) {
            c = text[i];
            if (c == '.') {
                d = 0xA;
                dot = 1;
            } else {
                d = c - '0';
            }
            s.id = d + 0x26;
            *px = x;
            if (dot == 0) {
                *pw = 0xE;
                *ph = 0x18;
                *py = 0x190;
            } else {
                *pw = 0xA;
                *ph = 0x10;
                *py = 0x198;
            }
            draw_ui_sprites(&s, 1, -1);
            if (dot == 0) {
                x += 0xE;
            } else {
                x += 0xA;
            }
        }
        s.id = 0x31;
        *px = x;
        draw_ui_sprites(&s, 1, -1);
        flSetRenderState(0x6C, 1);
    }
}

/* Runs one step of the file reader page: sets the list up (step 0), waits for its entries (1), moves the selection
   and scrolls after row 5 and opens the chosen file (2), and turns the pages of the open file (3).
   File 1 only. */
void update_file_reader_page(void) {
    u8 *row_ptr;
    s16 *scroll_ptr;
    u32 repeat;
    s16 *scroll_ptr2;
    ListView *list2;
    u8 *row_ptr2;
    ListView *list;
    s32 step;
    MenuState *menu = &D_00720BE0;

    if (close_menu_if_not_usable() != 1) {
        step = menu->step;
        if (step == 1 || step == 2) {
            if (menu->pressed & 0x400) {
                menu->turn = 1;
                return;
            }
            if (menu->pressed & 0x800) {
                menu->turn = 2;
                return;
            }
        }
        switch (step) {
        default:
            return;
        case 0:
            D_00720BA4[0] = 1;
            LIST->unk3074 = 0;
            LIST->unk3075 = 0;
            LIST->row = 0;
#ifdef VERSION_F1_PAL
            *((u8 *)D_0023BFBC + MENU_AT(0x3077)) = 0xFF;    /* SLES_515.89: no file open yet */
#endif
            LIST->count = (u8)count_found_files();
            LIST->scroll = 0;
            menu->step++;
            return;
        case 1:
            if (LIST->count != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
            }
            break;
        case 2:
            repeat = menu->repeat;
            if (repeat & 1) {
                list = LIST;
                row_ptr = &list->row;
                if (list->row != 0) {
                    *row_ptr = list->row - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scroll_ptr = &list->scroll;
                if (list->scroll != 0) {
                    *scroll_ptr = list->scroll - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeat & 2) {
                list2 = LIST;
                row_ptr2 = &list2->row;
                if (list2->row != 5) {
                    if (list2->row != list2->count - 1) {
                        *row_ptr2 = list2->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scroll_ptr2 = &list2->scroll;
                    if (list2->scroll + 5 != list2->count - 1) {
                        *scroll_ptr2 = list2->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x20) {
                LIST->page = 0;
                menu->step++;
                open_found_file(LIST->row + LIST->scroll);
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case 3:
            if (menu->pressed & 0x8000) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x10) {
                menu->step--;
                request_bank_zero_sound_event_one();
                return;
            }
            if (menu->repeat & 8) {
                if (LIST->page != LIST->page_count - 1) {
                    LIST->page++;
                    play_bank_sound_default(0xA, 0);
                    return;
                }
            }
            if (menu->repeat & 4) {
                if (LIST->page != 0) {
                    LIST->page--;
                    play_bank_sound_default(0xA, 0);
                }
            }
            break;
        }
    }
}

#ifdef VERSION_F1_PAL
extern s16 gListTabPlaces[];            /* 0x6F2AA0: the three tabs' x, then their widths */
extern s16 gListTabLabelWidths[];       /* 0x6F2AB0: each tab's label width in each of the six languages */
#endif

/* Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of
   the list from the scroll position with the selection bars and the scroll arrows.
   File 1 only. */
void draw_special_item_list_page(void) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    /* match: the disc's code needs this order of the locals */
    UiSprite s;
    UiSprite *q;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;
    s16 *py;
#else
    UiSprite s;
    UiSprite *q;
    s16 *py;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;
#endif
#ifdef VERSION_F1_PAL
    s16 *pw;
    s16 *px;
    s32 x;
    s32 lang;
    s16 *place;
#endif

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    count = count_sprites(q) - 1;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 draws the frame piece by piece: every second piece is a tab's label, which it centres in the
       tab for the chosen language. */
    i = 0;
    pw = &s.w;
    px = &s.x;
    for (; i < count; i++) {
        s = *q;
        q++;
        if (i % 2 != 0) {
            k = i / 2;
            lang = gOptions.unk3D;
            place = &gListTabPlaces[k];
            x = place[0];
            x += (0x50 - gListTabLabelWidths[lang + k * 6]) / 2;
            *pw = place[3];
            *px = x;
        }
        draw_ui_sprites(&s, 1, -1);
    }
    s = *q;
    *px = D_0023B20A;
#else
    draw_ui_sprites(q, count, -1);
    q += count;
    s = *q;
    s.x = D_0023B20A;
#endif
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_006FF060, count_sprites(D_006FF060), -1);
    if (D_00720BE0.step == 3) {
        id = LIST->row + LIST->scroll;
        if (disabled_feature_query_zero(0x5B) == 0) {
            id = D_0048BE02[id];
        }
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x8C, 0x8C);
        draw_text_at_cursor((char *)func_006AB9D0(id));
        set_active_font_cursor_xy(0x8C, 0xB4);
        draw_text_at_cursor((char *)copy_special_item_description(id));
    } else {
        if (LIST->count == 0) {
            return;
        }
        set_font_square_size(0x14);
        ys = D_006FF160;
        k = 0;
        count = LIST->count;
        i = LIST->scroll;
        py = &s.y;
        for (; i < count; k++, i++) {
            if (k < 6 && i < count) {
                set_active_font_cursor_xy(0x90, *ys++);
                if (disabled_feature_query_zero(0x5B) != 0) {
                    draw_text_at_cursor((char *)func_006AB9D0(i));
                } else {
                    draw_text_at_cursor((char *)func_006AB9D0(((GameFlags *)&D_0048AC10)->files[i]));
                }
                if (k == LIST->row) {
                    for (j = 0; j < 3; j++) {
                        s = D_006FF1B0[j];
                        *py = D_006FF1E0[LIST->row];
                        draw_ui_sprites(&s, 1, -1);
                    }
                }
            }
        }
        if (LIST->scroll != 0) {
            draw_ui_sprites(D_006FF170, 1, -1);
        }
        if (k > 6) {
            draw_ui_sprites(D_006FF17C, 1, -1);
        }
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u8 D_0070DDF8[7] = {
    0x81, 0x75, 0x25, 0x73, 0x81, 0x76, 0,
};

u8 D_0070DE00[16] = {
    0x25, 0x64, 0x2F, 0x25, 0x64, 0, 0, 0, 0x25, 0x33, 0x2E, 0x30, 0x32, 0x66, 0, 0,
};
