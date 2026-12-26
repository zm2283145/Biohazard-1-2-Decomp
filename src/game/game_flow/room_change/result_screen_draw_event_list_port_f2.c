/* FILE 2 ONLY | game > game flow > room change > result_screen_draw_event_list_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Draws a page of the events list: its panels, a heading with the completion rate, and up to eight event names
   from the first one shown. */

#include "result_screen_draw_event_list_decls.h"

/* Draws a page of the results screen's events list once a frame while you look at it (ResultScreen_RunOnline calls
   it): the panels, arrows when there are events above or below, the completion rate heading (a percentage), then up
   to eight event names from the first one shown.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void ResultScreen_DrawEventList(void) {
    char text[64];
    s32 item;
    s32 i;
#ifdef VERSION_F2
    s32 end;
    u8 *name;
    s32 page;
#endif
    s32 x;
    s32 y;
#ifndef VERSION_F2
    s32 end;
    u8 *name;
#endif
    s16 *pos;
#ifdef VERSION_F2
    char **texts;
#else
    s32 page;
#endif

    /* The shared frame and this page's panels; an arrow up when events are above, down when more are below. */
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006DA0B0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006DA0BC, 8, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006DA11C, 0x20, -1, 0);
    if (gResultWork->first > 0) {
        ScreenSprites_Draw(D_006DA29C, 1, -1, 0);
    }
    if (gResultWork->first + 8 < gResultWork->count) {
        ScreenSprites_Draw(D_006DA2A8, 1, -1, 0);
    }
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
#ifdef VERSION_F2
    texts = get_results_heading_group(0);
#endif
    set_font_square_size(0x14);
    set_active_font_packed_rgba(gResultTextColor[0]);
    pos = D_006DA2C0;
#ifdef VERSION_F2
    if (D_003065CD[0] == 0) {
        sprintf(text, D_00752640, texts[12], func_00350C40() & 0xFF);
    } else {
        sprintf(text, D_00752650, texts[12], func_00350C40() & 0xFF);
    }
    {
        s32 left = pos[0];
        s32 top = pos[1];

        pos += 2;
        set_active_font_cursor_xy(left, top);
    }
#else
    /* The heading: the completion rate in percent. */
    sprintf(text, D_0070ABD0, func_00350C40() & 0xFF);
    pos += 2;
    set_active_font_cursor_xy(D_006DA2C0[0], D_006DA2C2[0]);
#endif
    draw_text_at_cursor(text);
    set_font_square_size(0x12);
    /* Up to eight event names; -1 ends the list early. */
    i = gResultWork->first;
    page = gResultWork->page;
    end = i + 8;
    while (i < end) {
        item = gResultWork->items[i];
        if (item == -1) {
            break;
        }
        x = pos[0];
        y = pos[1];
        pos += 2;
        name = ResultScreen_DecodeLine(page, item);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((char *)name);
        i++;
    }
    flSetRenderState(0x6C, 1);
}
#ifdef VERSION_F2

/* match: without copy propagation the place of the page's name stays in a register. */
#pragma push
#pragma opt_propagation off
/* Draws the results screen: its background and border, its sprites, two lines of text, and the name of the page.
   Runs when ResultScreen_DrawEventList, ResultScreen_DrawPlayersDifficulty and ResultScreen_DrawStatsPage call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ResultScreen_DrawFrame(void) {
    s16 *at;
    s32 width;

    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_006D98A8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_006D98A8, 1, 0, 0);
    ScreenSprites_Draw(D_006D9580, 0x16, -1, 0);
    ScreenSprites_Draw(D_006D9688, 2, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D96A0, 0xA, -1, 0);
    set_active_font_draw_order(-2);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(gResultHeadingColor[0]);
    set_active_font_cursor_xy(D_0023AAA0[0], D_0023AAA0[1]);
    draw_text_at_cursor(gResultWork->lineA);
    set_active_font_cursor_xy(D_0023AAA0[2], D_0023AAA0[3]);
    draw_text_at_cursor(gResultWork->lineB);
    at = D_00249AAC;
    if (gResultWork->page >= 0 && gResultWork->page < 12) {
        set_font_square_size(0x20);
        set_active_font_packed_rgba(D_00249AB0);
        set_active_font_cursor_xy(at[0], at[1]);
        draw_text_at_cursor(func_001C1EC0(gResultWork->page));
        draw_text_at_cursor(D_007525A8);
        set_font_square_size(0x14);
        width = measure_text_width((u8 *)func_001C1EC0(gResultWork->page));
        set_active_font_cursor_xy(at[0] + width * 16 + 10, at[1] + 8);
        draw_text_at_cursor(func_001C1EF0(gResultWork->page));
    }
}
#pragma pop
#endif
