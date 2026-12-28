/* FILE 2 ONLY | game > game flow > room change > result_screen_draw_stats_page_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Draws the stats page: its panels, fourteen headings (the fifth and sixth only while their flag is clear), twelve
   values (five counts func_34CE90 fills in, the virus percent and six totals) and the names of the special items
   found. */

#include "result_screen_draw_stats_page_decls.h"

const char D_0070AB88[] = "%3d";

/* Draws the results screen's stats page once a frame while you look at it (ResultScreen_RunOnline calls it): the
   panels, fourteen headings, twelve numbers and the names of the special items you found. Headings 5 and 6 show only
   while their mark in the score records (D_00389694) is clear. The first six numbers are percentages (five worked
   out by func_34CE90, not named yet, and the virus percent); the last six are counts ("times", from the score
   records' counts, D_00389688).
   Name: worked out from what it does.
   Code note: match: each loop has its own pointer and counter, as in the original.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void ResultScreen_DrawStatsPage(void) {
    char text[64];
#ifdef VERSION_F2
    Rect2D box;
    s16 *py0;
    s16 *px1;
    s16 *py1;
    u32 *color;
#endif
    s16 *q;
    char **name;
    s16 *pos;
    s32 i;
    s32 x;
    s32 y;
    s32 v;
#ifdef VERSION_F2
    char **words;
#endif
    s32 k;
    s16 *p;

    /* The shared frame, then this page's panels and the cursor. */
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006D9C50, 4, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D9C80, 8, -1, 0);
    ScreenSprites_Draw(D_006D9CE0, 10, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006D9D58, 0x35, -1, 0);
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
#ifdef VERSION_F2
    name = get_result_page_words(0);
#endif
    pos = D_006D9FE0;
#ifndef VERSION_F2
    name = D_006DA020;
#endif
    /* The fourteen headings, 18 pixels high (the last seven 16). */
    for (i = 0; i < 14; i++, name++) {
        set_active_font_packed_rgba(D_006D9530[0]);
        x = pos[0];
        y = pos[1];
        pos += 2;
        if (i == 5) {
            set_active_font_packed_rgba(gResultTextColor[0]);
            if (D_00389694[1] == 0) {
                set_font_square_size(0x12);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(*name);
            }
        } else if (i == 6) {
            set_active_font_packed_rgba(gResultTextColor[0]);
            if (D_00389694[0] == 0) {
                set_font_square_size(0x12);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(*name);
            }
        } else {
            if (i < 7) {
                set_font_square_size(0x12);
            } else {
                set_font_square_size(0x10);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(*name);
        }
    }
#ifdef VERSION_F2
    words = get_result_page_words(0);
#endif
    set_active_font_packed_rgba(gResultTextColor[0]);
    q = D_006DA060;
    v = 0;
    /* The twelve numbers: "%3d" then "%" for the first six, "times" for the rest. */
    VER_LABEL(func_34CE90, func_3504D0)(D_0023BEA8);
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 0:
            v = D_0023BEA8[0];
            break;
        case 1:
            v = D_0023BEA8[1];
            break;
        case 2:
            v = D_0023BEA8[2];
            break;
        case 3:
            v = D_0023BEA8[3];
            break;
        case 4:
            v = D_0023BEA8[4];
            break;
        case 5:
            v = Player_GetVirusPercent();
            break;
        case 6:
            v = D_00389688[0];
            break;
        case 7:
            v = D_00389688[1];
            break;
        case 8:
            v = D_00389688[2];
            break;
        case 9:
            v = D_00389688[3];
            break;
        case 10:
            v = D_00389688[4];
            break;
        case 11:
            v = D_00389688[5];
            break;
        }
        sprintf(text, D_0070AB88, v);
#ifdef VERSION_F2
        if (D_003065CD[0] == 0) {
            if (i >= 6) {
                strcat(text, words[25]);
            } else {
                strcat(text, words[26]);
            }
        } else if (i < 6) {
            strcat(text, words[26]);
        }
#else
        if (i >= 6) {
            strcat(text, D_0070AB90);
        } else {
            strcat(text, D_0070AB98);
        }
#endif
        x = q[0];
        y = q[1];
        q += 2;
        set_font_square_size(0x10);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_font_square_size(0x10);
    /* The names of the special items you found. */
    p = D_006DA090;
#ifdef VERSION_F2
    if (gResultWork->page >= 6 && gResultWork->page < 12) {
        /* match: the box written through pointers taken in the loop's start */
        for (k = 0, py0 = &box.y0, px1 = &box.x1, py1 = &box.y1, color = &box.color; k < 8; k++) {
            x = p[0];
            y = p[1];
            p += 2;
            if (x == 0x140) {
                x = 0x113;
            }
            y += 8;
            box.x0 = x;
            *py0 = y;
            *px1 = x + 0xA0;
            *py1 = y;
            *color = -1;
            Sprite2D_DrawRectGame(&box);
        }
    } else
#endif
    for (k = 0; k < D_0048AC10.fileCount; k++) {
        x = p[0];
        y = p[1];
        p += 2;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((char *)VER_LABEL(SpecialItem_CopyName, get_message_table_entry_text)(D_0048AC10.files[k]));
    }
    flSetRenderState(0x6C, 1);
}
