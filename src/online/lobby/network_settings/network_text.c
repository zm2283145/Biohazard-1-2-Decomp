/* BOTH GAMES | online > lobby > network settings > network_text.c */
/* NETWK.BIN: text on the network screens (Monster Hunter's ncm/ncm01.c): measuring and centring
   Shift-JIS strings, the help pages, and starting and running the screens. */
#include "common.h"
#include "netwk_ver.h"
#include "online_lobby_network_settings_decls.h"
#include "network_text_decls.h"

s32 func_001B5ED0(s32);
void *memset(void *, int, int);

/* Where a page's text goes. */

/* The bytes of the first character of s: 2 for a double-byte one, 1 for others, 0 at the end.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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

/* Draws str at x, y in text colour col. Each two-character code that starts with % is drawn in colour col2 instead:
   %s the chosen slot's name, %y a number from net_common_w, %1 and %2 slot 1's and slot 2's names (File 2 adds %v);
   any other code draws a full-width %. A two-byte character is size dots wide and a one-byte one half of that.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 ncm_str_disp_sub (mh1-xbox src/main/ncm/ncm_nm.c, MIT)
void ncm_str_disp_sub(u8 *str, s32 x, s32 y, s32 col, s32 col2, s32 size) {
    u8 buf[128];
    u8 text[128];
    u8 wide[128];
    s32 w;
    u8 *p;
    u8 *s = str;
    s32 len;
    s32 half;
    s32 guard = 0;

    if (func_001B5ED0(0) != 0) {
        half = size / 2;
    } else {
        half = (size * 2) / 3;
    }
    for (;;) {
        guard++;
        if (guard >= 200) {
            return;
        }
        p = (u8 *)strchr((char *)s, '%');
        if (p == NULL) {
            break;
        }
        memset(buf, 0, sizeof(buf));
        w = 0;
        while (p > s) {
            len = ncm_char_length(s);
            if (len == 0) {
                break;
            }
            strncat((char *)buf, (char *)s, len);
            s += len;
            if (len == 2) {
                w += size;
            } else {
                w += half;
            }
        }
#ifdef VERSION_F2
        if (strstr((char *)str, D_005F6BB8) != NULL) {
            x -= half * 4;
        }
#endif
        set_active_font_cursor_xy_second_entry((s16)x, (s16)y);
        set_second_font_clut(0);
        if (col > 4) {
            col = 4;
        }
        set_second_font_color(D_005E6AA0[col]);
        draw_formatted_default_font_text((char *)buf);
        x += w;
        set_active_font_cursor_xy_second_entry((s16)x, (s16)y);
        if (col2 > 4) {
            col2 = 4;
        }
        set_second_font_color(D_005E6AA0[col2]);
        switch ((s8)p[1]) {
        case 's':
            strcpy((char *)text, D_005E6A88[(s8)net_common_w.unk79 + 1]);
            Text_WidenToDoubleByte(text, wide);
            draw_formatted_default_font_text((char *)wide);
            x += half * 2;
            break;
#ifdef VERSION_F2
        case 'v':
            sprintf((char *)text, f2_D_005F6BC0, D_006357DC[0], D_006357DD);
            Text_WidenToDoubleByte(text, wide);
            draw_formatted_default_font_text((char *)wide);
            x += half * measure_text_width(wide);
            break;
#endif
        case 'y':
            sprintf((char *)text, D_005F7F88, BY_GAME(net_common_w.unk7A, net_common_w.unk17C));
            Text_WidenToDoubleByte(text, wide);
            draw_formatted_default_font_text((char *)wide);
            x += half * 6;
            break;
        case '1':
            strcpy((char *)text, D_005E6A88[1]);
            Text_WidenToDoubleByte(text, wide);
            draw_formatted_default_font_text((char *)wide);
            x += half * 2;
            break;
        case '2':
            strcpy((char *)text, D_005E6A88[2]);
            Text_WidenToDoubleByte(text, wide);
            draw_formatted_default_font_text((char *)wide);
            x += half * 2;
            break;
        default:
            if (col > 4) {
                col = 4;
            }
            set_second_font_color(D_005E6AA0[col]);
            draw_formatted_default_font_text(D_005F7F90);
            x += half * 2;
            p--;
            break;
        }
        s = p + 2;
    }
    set_active_font_cursor_xy_second_entry((s16)x, (s16)y);
    if (col > 4) {
        col = 4;
    }
    set_second_font_color(D_005E6AA0[col]);
    draw_formatted_default_font_text((char *)s);
}

#ifdef VERSION_F1   /* File 2's is in network_screens.c */
/* Clears the network screens' work and loads their pictures.
   File 1 JP/US only.
   File 1 only. */
void start_net_screens(void) {
    memset(&net_common_w, 0, US_F1(0x160, sizeof(NetCommonWork)));
    load_net_pictures(D_0068C704, D_0068C740);
}
#else
void start_net_screens(void);
#endif

/* One frame of the network screens: the first call sets them up for task a, the next ones run the network menus
   (ms_network_sub) until they end or are left, and after that each frame loads the text font's page.
   File 1 JP/US only.
   File 1 only. */
void run_net_screens(void *a) {
    switch (gNetScreensStep[0]) {
    case 0:
        D_0023C0E0 = a;
        start_net_screens();
        gNetScreensStep[0]++;
        break;
    case 1:
        if (ms_network_sub() != 0) {
            gNetScreensStep[0]++;
        }
        break;
    case 2:
    case 3:
        Net_ReturnToFrontEnd();
        break;
    }
}

/* Draws help page n's lines.
   File 1 JP/US + File 2 only.
   Both games. */
void draw_help_page(s32 n) {
    s16 at;
    s16 y;
    s16 spacing;
    u8 **line;
    s16 col;
    s16 col2;
    s16 x;
    s32 font;

    if (n == 0 || n >= BY_GAME(0x99, F2_WEST(0x9A, 0xAC))) {
        return;
    }
    at = D_005E5E90[n].x;
    y = D_005E5E90[n].y;
    font = D_005E5E90[n].font;
    col = D_005E5E90[n].col;
    col2 = D_005E5E90[n].col2;
    spacing = D_005E5E90[n].spacing;
    line = D_005E5C20[n];
    set_font_glyph_sizes(font, font - 2);
    x = (s16)at;
    for (; *line != 0; line++) {
        if (x == -1) {
            at = (s16)ncm_center_x(*line, font);
        }
        ncm_str_disp_sub(*line, at, y, col, col2, font);
        y += spacing;
    }
}

/* Draws the lines of short help page n (1 to 13), each at the page's x, or centred when the page gives no x.
   File 1 JP/US + File 2 only.
   Both games. */
void draw_short_help_page(s32 n) {
    s16 at;
    s16 y;
    s16 spacing;
    u8 **line;
    s16 col;
    s16 col2;
    s16 x;
    s32 font;

    if (n == 0 || n >= F2_WEST(0xE, 0x10)) {
        return;
    }
    at = D_005E69E0[n].x;
    y = D_005E69E0[n].y;
    col = D_005E69E0[n].col;
    col2 = D_005E69E0[n].col2;
    spacing = D_005E69E0[n].spacing;
    line = D_005E69A0[n];
    font = D_005E69E0[n].font;
    set_font_glyph_sizes(font, font);
    x = (s16)at;
    for (; *line != 0; line++) {
        if (x == -1) {
            at = (s16)ncm_center_x(*line, font);
        }
        ncm_str_disp_sub(*line, at, y, col, col2, font);
        y += spacing;
    }
}
