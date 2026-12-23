/* BOTH GAMES | online > lobby > network settings > network_text.c */
/* NETWK.BIN: text on the network screens (Monster Hunter's ncm/ncm01.c): measuring and centring
   Shift-JIS strings, the help pages, and starting and running the screens. */
#include "common.h"
#include "netwk_ver.h"

s32 func_001B5ED0(s32);
extern u8 net_common_w[];
extern u8 D_0068C704[], D_0068C740[];
void *memset(void *, int, int);
void load_net_pictures(s32 *a, s32 *b);
extern s32 D_0068C6F8[];            /* the step of run_net_screens */
extern void *D_0023C0E0;
s32 NetScreens_RunFrame(void);
void load_text_page(void);

/* Where a page's text goes. */
typedef struct NcmPage {
    s16 x;                          /* -1 centres each line */
    s16 y;
    s16 font;
    s16 width;
    s16 height;
    s16 spacing;
} NcmPage;

extern NcmPage D_005E5E90[];        /* the help pages and their lines, each list ended by a null pointer */
extern u8 **D_005E5C20[];
void func_00596360();               /* (line, x, y, width, height, font) */
void set_font_glyph_sizes();
extern NcmPage D_005E69E0[];        /* the same for the short pages */
extern u8 **D_005E69A0[];

/* The bytes of the first character of s: 2 for a double-byte one, 1 for others, 0 at the end.
   Both games. */
// src: MH1 0x002702D0
u8 ncm_char_length(u8 *s) {
    u8 c = *s;
    u8 r = 0;

    if (c != 0) {
        if (c >= 0x80) {
            r = 2;
        } else {
            r = 1;
        }
    }
    return r;
}

/* Counts the two-byte and the one-byte characters of s, looking at no more than 128 characters.
   Both games. */
void ncm_get_char_size_num(u8 *s, s32 *wide, s32 *single) {
    s32 i;

    *single = 0;
    *wide = 0;
    for (i = 0; i < 128; i++) {
        if (*s == 0) {
            break;
        }
        if (*s >= 0x80) {
            s++;
            (*wide)++;
        } else {
            (*single)++;
        }
        s++;
    }
}

/* The x that centres s on the 640-dot screen, where a two-byte character is `width` dots wide and a one-byte one
   half of that. The two-thirds branch never runs: the font test it asks always answers 1.
   Both games. */
s32 ncm_center_x(u8 *s, s32 width) {
    s32 wide = 0;
    s32 single = 0;
    s32 half;

    ncm_get_char_size_num(s, &wide, &single);
    if (func_001B5ED0(0) != 0) {
        half = width / 2;
    } else {
        half = (width * 2) / 3;
    }
    return (s16)((0x280 - width * wide - single * half) / 2);
}

#ifdef VERSION_F1   /* File 2's is in network_screens.c */
/* Clears the network screens' work and loads their pictures.
   File 1 only. */
void start_net_screens(void) {
    memset(net_common_w, 0, US_F1(0x160, 0x15C));
    load_net_pictures((s32 *)D_0068C704, (s32 *)D_0068C740);
}
#else
void start_net_screens(void);
#endif

/* One frame of the network screens: the first call sets them up for task a, the next ones run NetScreens_RunFrame
   until it returns non-zero (the screens are done or left), and after that each frame loads the text font's page.
   File 1 only. */
void run_net_screens(void *a) {
    switch (D_0068C6F8[0]) {
    case 0:
        D_0023C0E0 = a;
        start_net_screens();
        D_0068C6F8[0]++;
        break;
    case 1:
        if (NetScreens_RunFrame() != 0) {
            D_0068C6F8[0]++;
        }
        break;
    case 2:
    case 3:
        load_text_page();
        break;
    }
}

/* Draws help page n's lines.
   Both games. */
void draw_help_page(s32 n) {
    s16 at;
    s16 y;
    s16 spacing;
    u8 **line;
    s16 width;
    s16 height;
    s16 x;
    s32 font;

    if (n == 0 || n >= BY_GAME(0x99, 0x9A)) {
        return;
    }
    at = D_005E5E90[n].x;
    y = D_005E5E90[n].y;
    font = D_005E5E90[n].font;
    width = D_005E5E90[n].width;
    height = D_005E5E90[n].height;
    spacing = D_005E5E90[n].spacing;
    line = D_005E5C20[n];
    set_font_glyph_sizes(font, font - 2);
    x = (s16)at;
    for (; *line != 0; line++) {
        if (x == -1) {
            at = (s16)ncm_center_x(*line, font);
        }
        func_00596360(*line, at, y, width, height, font);
        y += spacing;
    }
}

/* Draws the lines of short help page n (1 to 13), each at the page's x, or centred when the page gives no x.
   Both games. */
void draw_short_help_page(s32 n) {
    s16 at;
    s16 y;
    s16 spacing;
    u8 **line;
    s16 width;
    s16 height;
    s16 x;
    s32 font;

    if (n == 0 || n >= 0xE) {
        return;
    }
    at = D_005E69E0[n].x;
    y = D_005E69E0[n].y;
    width = D_005E69E0[n].width;
    height = D_005E69E0[n].height;
    spacing = D_005E69E0[n].spacing;
    line = D_005E69A0[n];
    font = D_005E69E0[n].font;
    set_font_glyph_sizes(font, font);
    x = (s16)at;
    for (; *line != 0; line++) {
        if (x == -1) {
            at = (s16)ncm_center_x(*line, font);
        }
        func_00596360(*line, at, y, width, height, font);
        y += spacing;
    }
}
