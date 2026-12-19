/* FILE 2 ONLY | online > lobby > friends and mail > message_lines_f2.c */
/* NETWK.BIN, File 2: drawing the centred lines of the lobby's message pages, with a colour for each line. A page
   is a list of lines whose last one is marked. Start at MsgPage_DrawCentred. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "options.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"

extern NetListLine *D_005DB930[];
extern char D_005F1338[], D_005F1398[], f2_D_005F13A0[], D_005F13A8[];

void set_active_font_render_flag(s32);
void set_active_font_draw_order_second_entry(s32);
void Text_WidenToDoubleByte();
void draw_tagged_text_line(s32, s32, char *, s32);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void MessageLine_SetDrawOrder(s32);
s32 measure_text_width(char *);
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
void MsgLine_SetColour(s32 kind);
void MsgLine_Draw(s16 x, s16 y, char *msg);
void MsgPage_DrawCentredShifted(s32 page, s32 dy);

/* Draws message page id moved down by dy, for the pages listed.
   File 2 only. */
void MsgPage_DrawShifted(s32 id, s32 dy) {
    switch ((u8)id) {
    case 0x31:
    case 0x32:
    case 0x1D:
    case 0x23:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x58:
    case 0x69:
    case 0x6C:
    case 0x6F:
    case 0x6E:
    case 0x70:
    case 0x6A:
    case 0x6B:
    case 0x2C:
    case 0x72:
    case 0x2D:
        MsgPage_DrawCentredShifted(id, dy);
        break;
    }
}

/* Sets the colour of a message line of kind 0 to 3. */
/* match: old-style definition, so callers pass the byte as an int */
void MsgLine_SetColour(kind)
u8 kind;
{
    /* @bug: any other kind passes an unset colour. */
    s32 color;

    switch (kind) {
    case 0:
        color = -0x22;
        break;
    case 1:
        color = -0x12;
        break;
    case 2:
        color = -2;
        break;
    case 3:
        color = -0x1E;
        break;
    }
    set_active_font_render_flag(1);
    set_active_font_draw_order_second_entry(color);
}

/* Draws a message line. A "%s" in it is replaced by a fixed text ("1" in the game's data) drawn in another colour,
   converted to full-width characters unless the "u" message files are in use.
   File 2 only. */
void MsgLine_Draw(s16 x, s16 y, char *msg) {
    char name[0x10];
    char mark[0x10];
    char out[0x80];
    char line[0x80];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005F1398)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, f2_D_005F13A0);
        rest = p + 2;
        strcpy(mark, D_005F1338);
        if (gOptions.unk3D == 0) {
            Text_WidenToDoubleByte(mark, name);
        } else {
            strcpy(name, mark);
        }
        strcat(out, name);
        strcat(out, D_005F13A8);
    }
    strcat(out, rest);
    draw_tagged_text_line(x, y, out, 0);
}

/* Draws the lines of a message page centred on the screen.
   File 2 only. */
/* match: with copy propagation on, y is read again after measure_text_width */
#pragma push
#pragma opt_propagation off
void MsgPage_DrawCentred(s32 page) {
    NetListLine *l;
    s32 w;

    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    l = D_005DB930[page];
    for (;;) {
        s32 y;
        char *text;

        MsgLine_SetColour(l->align);
        text = l->text;
        y = l->y;
        w = measure_text_width(text);
        MsgLine_Draw((0x280 - w * 0xA) / 2, y, text);
        if ((s8)l->unk0 != 0) {
            break;
        }
        l++;
    }
}
#pragma pop

/* As MsgPage_DrawCentred, moved down by dy, with MessageLine_SetDrawOrder's colours.
   File 2 only. */
/* match: with copy propagation on, y is read again after measure_text_width */
#pragma push
#pragma opt_propagation off
void MsgPage_DrawCentredShifted(s32 page, s32 dy) {
    NetListLine *l;
    s32 w;

    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    l = D_005DB930[page];
    for (;;) {
        s32 y;
        char *text;

        MessageLine_SetDrawOrder(l->align);
        y = l->y + dy;
        text = l->text;
        w = measure_text_width(text);
        MsgLine_Draw((0x280 - w * 0xA) / 2, y, text);
        if ((s8)l->unk0 != 0) {
            break;
        }
        l++;
    }
}
#pragma pop

/* Sets the second font's draw order by kind: 0 at -0x22, 1 at -0x12, 2 at -2.
   File 2 only. */
void MessageLine_SetDrawOrder(s32 kind) {
    switch ((u8)kind) {
    case 0:
        kind = -0x22;
        break;
    case 1:
        kind = -0x12;
        break;
    case 2:
        kind = -2;
        break;
    }
    set_active_font_draw_order_second_entry(kind);
}
