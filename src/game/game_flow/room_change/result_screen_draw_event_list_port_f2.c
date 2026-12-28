/* FILE 2 ONLY | game > game flow > room change > result_screen_draw_event_list_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Draws a page of the events list: its panels, a heading with the completion rate, and up to eight event names
   from the first one shown. */

#include "result_screen_draw_event_list_decls.h"

/* Frame, border and title strip. Flip the right edge's three tiles. */
ScreenSprite D_006D9580[22] = {
    {57, 0, 0, 32, 46, 32, 32},    {58, 0, 0, 32, 369, 32, 32},  {59, 0, 0, 576, 46, 32, 32},
    {60, 0, 0, 576, 369, 32, 32},  {61, 0, 0, 64, 46, 512, 32},  {62, 0, 0, 64, 369, 512, 32},
    {63, 0, 0, 32, 78, 576, 291},  {49, 0, 0, 32, 46, 32, 32},   {50, 0, 0, 32, 369, 32, 32},
    {51, 0, 0, 576, 46, 32, 32},   {52, 0, 0, 576, 369, 32, 32}, {53, 0, 0, 32, 78, 32, 97},
    {53, 0, 0, 32, 175, 32, 97},   {53, 0, 0, 32, 272, 32, 97},  {53, 0, 1, 576, 78, 32, 97},
    {53, 0, 1, 576, 175, 32, 97},  {53, 0, 1, 576, 272, 32, 97}, {55, 0, 0, 64, 46, 512, 32},
    {56, 0, 0, 64, 369, 512, 32},  {106, 0, 0, 24, 21, 80, 32},  {107, 0, 0, 536, 21, 80, 32},
    {108, 0, 0, 104, 21, 432, 32},
};

ScreenSprite D_006D96A0[10] = {
    {26, 0, 0, 94, 60, 88, 24},  {26, 0, 0, 354, 60, 88, 24}, {70, 0, 0, 107, 64, 61, 16},  {64, 0, 0, 368, 64, 61, 16},
    {27, 0, 0, 174, 60, 16, 24}, {28, 0, 0, 322, 60, 16, 24}, {29, 0, 0, 190, 60, 132, 24}, {27, 0, 0, 434, 60, 16, 24},
    {28, 0, 0, 530, 60, 16, 24}, {29, 0, 0, 450, 60, 80, 24},
};

char D_00752650[16] = "%s    %3d%%";

/* The two tinted strips behind the labels. */
ScreenSprite D_006D9688[2] __attribute__((aligned(8))) = {
    { 118, 0, 0, 101, 64, 78, 16 },
    { 118, 0, 0, 361, 64, 78, 16 },
};

ScreenSprite D_006DA0B0[44] = {
    { 118, 0, 0, 399, 93, 170, 22 },
    { 101, 0, 0, 63, 133, 506, 22 },
    { 101, 0, 0, 63, 165, 506, 22 },
    { 101, 0, 0, 63, 197, 506, 22 },
    { 101, 0, 0, 63, 229, 506, 22 },
    { 101, 0, 0, 63, 261, 506, 22 },
    { 101, 0, 0, 63, 293, 506, 22 },
    { 101, 0, 0, 63, 325, 506, 22 },
    { 101, 0, 0, 63, 357, 506, 22 },
    { 23, 0, 0, 392, 88, 16, 32 },
    { 24, 0, 0, 560, 88, 16, 32 },
    { 25, 0, 0, 408, 88, 152, 32 },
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
    { 23, 0, 0, 56, 256, 16, 32 },
    { 24, 0, 0, 560, 256, 16, 32 },
    { 25, 0, 0, 72, 256, 488, 32 },
    { 23, 0, 0, 56, 288, 16, 32 },
    { 24, 0, 0, 560, 288, 16, 32 },
    { 25, 0, 0, 72, 288, 488, 32 },
    { 23, 0, 0, 56, 320, 16, 32 },
    { 24, 0, 0, 560, 320, 16, 32 },
    { 25, 0, 0, 72, 320, 488, 32 },
    { 23, 0, 0, 56, 352, 16, 32 },
    { 24, 0, 0, 560, 352, 16, 32 },
    { 25, 0, 0, 72, 352, 488, 32 },
    { 9, 0, 0, 48, 400, 123, 16 },
    { 8, 0, 0, 192, 400, 70, 16 },
    { 6, 0, 0, 356, 27, 144, 24 },
    { 13, 0, 0, 516, 26, 17, 24 },
    { 15, 0, 0, 516, 26, 35, 24 },
    { 20, 0, 0, 568, 128, 32, 24 },
    { 21, 0, 0, 568, 360, 32, 24 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

s16 D_006DA2C0[24] = {
    408, 95, 66, 135, 66, 167, 66, 199, 66, 231, 66, 263, 66, 295, 66, 327, 66, 359, 0, 0, 0, 0, 0, 0,
};

char D_0070ABD0[16] = "%s    %3d\201\223";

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
