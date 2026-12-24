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
#include "netwk_ranking.h"
#include "open_source_newlib_f2_decls.h"
#include "message_lines_f2_decls.h"

void MessageLine_SetDrawOrder(s32);
s32 measure_text_width(char *);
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

/* Sets the colour of a message line of kind 0 to 3.
   File 2 only. */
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
    char name[16];
    char mark[16];
    char out[128];
    char line[128];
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

#pragma push
#pragma opt_propagation off
/* Draws the lines of a message page centred on the screen.
   File 2 only. */
/* match: with copy propagation on, y is read again after measure_text_width */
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

#pragma push
#pragma opt_propagation off
/* As MsgPage_DrawCentred, moved down by dy, with MessageLine_SetDrawOrder's colours.
   File 2 only. */
/* match: with copy propagation on, y is read again after measure_text_width */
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

/* Widget task: a message box's text. Step 0 arms the blink counter; step 1 draws the box's page: the centred
   pages through MsgPage_DrawCentred, the others line by line from the page's list and then what the box adds (the
   sender's id and handle with a closing word, a blinking line, a name inside a sentence, or a room's name and
   password). It ends when the box's channel is closed (the answer then counts as given), and step 2 frees the
   widget.
   File 2 only. */
void func_005511B0(NetWidget *w) {
    char buf[80];
    NetListLine *e;
    char *nm;
    s8 n;
    s16 x;
    s32 len;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        D_0062E760[0] = 0x3F;
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        }
        break;
    case 1:
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
            break;
        }
        switch (w->channel) {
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
            MsgPage_DrawCentred(w->channel);
            break;
        default:
            e = D_005DB930[w->channel];
            if (w->channel != 0x18 && w->channel != 0x51) {
                while (1) {
                    ui_draw_set_color((s8)e->unk2);
                    ui_draw_set_size(e->size);
                    draw_lobby_text(e->x, e->y, e->align, e->text);
                    if ((s8)e->unk0 != 0) {
                        break;
                    }
                    e++;
                }
            }
            switch (w->channel) {
            case 0x3C:
                nm = w->unk10;
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, nm);
                ui_draw_set_color(0xD);
                memset(buf, 0, sizeof(buf));
                memcpy(buf, nm + 8, 0x10);
                n = strlen(buf);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, buf);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x20:
            case 0x16:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                n = strlen(D_0062ECAB);
                ui_draw_set_color(0x11);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x15:
            case 0x5:
            case 0x83:
            case 0xB0:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                n = strlen(D_0062ECAB);
                if (D_0062ECAB[0] != 0) {
                    ui_draw_set_color(0x11);
                    draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                }
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x5D:
            case 0x60:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                n = strlen(D_0062ECAB);
                ui_draw_set_color(0x11);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x5E:
            case 0x61:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                ui_draw_set_color(0x11);
                n = strlen(D_0062ECAB);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x9E:
                e++;
            case 0x51:
                ui_draw_set_size(e->size);
                if (D_0062E760[0]-- == 0) {
                    D_0062E760[0] = 0x3F;
                }
                if (D_0062E760[0] & 0x20) {
                    /* match: the test is made as a value and flipped; `!(s8)e->unk0` branches on the byte itself */
                    while (((s8)e->unk0 != 0) ^ 1) {
                        ui_draw_set_color((s8)e->unk2);
                        draw_lobby_text(e->x, e->y, 2, e->text);
                        e++;
                    }
                    ui_draw_set_color((s8)e->unk2);
                    draw_lobby_text(e->x, e->y, 2, e->text);
                }
                break;
            case 0x18:
                if (D_0062E760[0]-- == 0) {
                    D_0062E760[0] = 0xFF;
                }
                if (!(D_0062E760[0] & 0x80)) {
                    while (1) {
                        ui_draw_set_color((s8)e->unk2);
                        draw_lobby_text(e->x, e->y, 2, e->text);
                        if ((s8)e->unk0 != 0) {
                            break;
                        }
                        e++;
                    }
                } else {
                    e++;
                    while (1) {
                        ui_draw_set_color((s8)e->unk2);
                        draw_lobby_text(e->x, e->y, 2, e->text);
                        if ((s8)e->unk0 != 0) {
                            break;
                        }
                        e++;
                    }
                }
                break;
            case 0x77:
            case 0x78:
            case 0x7B:
            case 0x1F:
                break;
            case 0xA0:
                nm = unused_return_zero(D_0062E2A0[0]);
                sprintf(buf, D_005F1340, nm, e[1].text);
                ui_draw_set_size(e[1].size);
                len = strlen(buf);
                x = 320 - e[1].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[1].y, 2, nm);
                x += (s16)(e[1].size / 2 * (s32)strlen(nm));
                ui_draw_set_color((s8)e[1].unk2);
                draw_lobby_text(x, e[1].y, 2, e[1].text);
                sprintf(buf, D_005F1340, nm, e[2].text);
                len = strlen(buf);
                x = 320 - e[2].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[2].y, 2, nm);
                x += (s16)(e[2].size / 2 * (s32)strlen(nm));
                ui_draw_set_color((s8)e[2].unk2);
                draw_lobby_text(x, e[2].y, 2, e[2].text);
                break;
            case 0xA5:
                ui_draw_set_size(e[1].size);
                if (D_0062ED48[0] != 0) {
                    sprintf(buf, D_005F1348, *D_005DCDE8[0], D_0062ED40, *D_005DCDEC[0], D_0062ED48);
                } else {
                    sprintf(buf, f2_D_005F1358, *D_005DCDE8[0], D_0062ED40);
                }
                len = strlen(buf);
                x = 320 - e[1].size / 2 * len / 2;
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DCDE8[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDE8[0]));
                ui_draw_set_color(0x10);
                draw_lobby_text(x, e[1].y, 2, D_0062ED40);
                len = e[1].size / 2;
                x += (s16)(len * (s32)strlen(D_0062ED40) + 18);
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DCDEC[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDEC[0]));
                ui_draw_set_color(0x11);
                draw_lobby_text(x, e[1].y, 2, D_0062ED48);
                x += (s16)(e[1].size / 2 * (s32)strlen(D_0062ED48));
                ui_draw_set_color(0);
                nm = unused_return_zero(D_0062E2A0[0]);
                sprintf(buf, f2_D_005F1358, nm, e[2].text);
                len = strlen(buf);
                x = 320 - e[2].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[2].y, 2, nm);
                ui_draw_set_color(0);
                x += (s16)(e[2].size / 2 * (s32)strlen(nm));
                draw_lobby_text(x, e[2].y, 2, e[2].text);
                sprintf(buf, f2_D_005F1358, nm, e[3].text);
                x = 320 - e[3].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[3].y, 2, nm);
                ui_draw_set_color(0);
                x += (s16)(e[3].size / 2 * (s32)strlen(nm));
                draw_lobby_text(x, e[3].y, 2, e[3].text);
                break;
            case 0xA6:
            case 0xA7:
            case 0xA8:
            case 0xA9:
            case 0xAA:
                ui_draw_set_size(e[1].size);
                if (D_0062ED48[0] != 0) {
                    sprintf(buf, D_005F1348, *D_005DCDE8[0], D_0062ED40, *D_005DCDEC[0], D_0062ED48);
                } else {
                    sprintf(buf, f2_D_005F1358, *D_005DCDE8[0], D_0062ED40);
                }
                len = strlen(buf);
                x = 320 - e[1].size / 2 * len / 2;
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DCDE8[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDE8[0]));
                ui_draw_set_color(0x10);
                draw_lobby_text(x, e[1].y, 2, D_0062ED40);
                len = e[1].size / 2;
                x += (s16)(len * (s32)strlen(D_0062ED40) + 18);
                if (D_0062ED48[0] != 0) {
                    ui_draw_set_color(0x12);
                    draw_lobby_text(x, e[1].y, 2, *D_005DCDEC[0]);
                    x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDEC[0]));
                    ui_draw_set_color(0x11);
                    draw_lobby_text(x, e[1].y, 2, D_0062ED48);
                }
                break;
            }
            break;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}
