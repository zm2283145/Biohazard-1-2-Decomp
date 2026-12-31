/* FILE 2 ONLY | online > lobby > menus > menu_screens_f2.c */
/* NETWK.BIN, File 2: building the widgets of its menu screens from tables, and their captions. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_list_scroll.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "menu_screens_f2_decls.h"
#include "player_list_f2_decls.h"
#include "netwk_ext_decls.h"

/* one widget of a menu table: its picture, place and task */

/* as F2MenuDef with the widget's channel */
typedef struct {
    s32 pic;                        /* 0x00 */
    s32 unk4;                       /* 0x04 */
    s32 unk8;                       /* 0x08 */
    void *task;                     /* 0x0C */
    s32 unk10;                      /* 0x10: the widget's channel */
    s32 x;                          /* 0x14 */
    s32 y;                          /* 0x18 */
} F2MenuDef2; /* 0x1C */

extern F2MenuDef2 D_005E8610[12], D_005E8760[12];

void MemberList_DrawTexts();
void RoomSlots_DrawMark();
void Widget_PickPicture();
void draw_room_time_or_short_time_warning();
void func_005AF8F0(NetWidget *w);

F2MenuDef D_005E8520[10] = {
    { 59, 0, 1, (void *)MemberList_DrawTexts, 0, 0 },
    { 60, 0, 1, NULL, 0, 40 },
    { 55, -26, 0, (void *)Widget_PickPicture, 0, 0 },
    { 53, 0, 0, (void *)draw_room_time_or_short_time_warning, 0, 0 },
    { 260, 0, 0, (void *)func_005AF8F0, 560, 96 },
    { 261, 0, 0, (void *)func_005AF8F0, 560, 140 },
    { 262, 0, 0, (void *)func_005AF8F0, 560, 184 },
    { 264, 0, 0, (void *)func_005AF8F0, 560, 272 },
    { 263, 0, 0, (void *)func_005AF8F0, 560, 228 },
    { 265, 0, 0, (void *)func_005AF8F0, 560, 316 },
};

F2MenuDef2 D_005E8610[12] = {
    { 103, 0, 1, (void *)MemberList_DrawTexts, 1, 0, 0 },
    { 60, 0, 1, NULL, 0, 0, 40 },
    { 105, 0, 1, (void *)RoomSlots_DrawMark, 0, 0, 0 },
    { 106, 0, 1, (void *)RoomSlots_DrawMark, 1, 0, 0 },
    { 60, 0, 0, (void *)draw_room_time_or_short_time_warning, 0, 0, 0 },
    { 260, 0, 0, (void *)func_005AF8F0, 0, 560, 96 },
    { 261, 0, 0, (void *)func_005AF8F0, 0, 560, 140 },
    { 262, 0, 0, (void *)func_005AF8F0, 0, 560, 184 },
    { 264, 0, 0, (void *)func_005AF8F0, 0, 560, 272 },
    { 263, 0, 0, (void *)func_005AF8F0, 0, 560, 228 },
    { 265, 0, 0, (void *)func_005AF8F0, 0, 560, 316 },
    { 104, -26, 0, NULL, 0, 0, 0 },
};

F2MenuDef2 D_005E8760[12] = {
    { 103, 0, 1, (void *)MemberList_DrawTexts, 1, 0, 0 },
    { 60, 0, 1, NULL, 0, 0, 40 },
    { 105, 0, 1, (void *)RoomSlots_DrawMark, 0, 0, 0 },
    { 106, 0, 1, (void *)RoomSlots_DrawMark, 1, 0, 0 },
    { 86, 0, 0, NULL, 0, 0, 0 },
    { 260, 0, 0, (void *)func_005AF8F0, 1, 560, 96 },
    { 261, 0, 0, (void *)func_005AF8F0, 1, 560, 140 },
    { 262, 0, 0, (void *)func_005AF8F0, 1, 560, 184 },
    { 264, 0, 0, (void *)func_005AF8F0, 1, 560, 272 },
    { 263, 0, 0, (void *)func_005AF8F0, 1, 560, 228 },
    { 265, 0, 0, (void *)func_005AF8F0, 0, 560, 316 },
    { 104, -26, 0, NULL, 0, 0, 0 },
};

/* Builds the menu screen from D_005E8520 with its cursor (rows 0xE or 0xD when unk976).
   File 2 only. */
void func_005AF620(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < F2_WEST(10, 8); i++) {
        t = allocate_first_free_overlay_callback();
        if (t != NULL) {
#ifdef VERSION_F2_PAL
            s32 *p = &D_005E8520[i].pic;

            t->inUse = 1;
            t->drawn = 1;
            t->pic = *p++;
            if (*p != 0) {
                t->unk34 = *p;
            }
            p++;
            t->unk30 = *p++;
            t->task = (void *)*p++;
            t->x = *p++;
            t->y = *p;
#else
            F2MenuDef *d = &D_005E8520[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->x = d->x;
            t->y = d->y;
#endif
        }
    }
    if ((t = allocate_first_free_overlay_callback()) != NULL) {
        t->inUse = 1;
        t->drawn = 1;
        if (w->unk976 != 0) {
            t->pic = 0x55;
            Caption_Spawn(9, 2, &w->menuCursor);
        } else {
            t->pic = 0x56;
            Caption_Spawn(0xA, 2, &w->menuCursor);
        }
        t->unk30 = 1;
        if (w->unk976 != 0) {
            spawn_menu_widgets_from_table(0xE, 0, &w->menuCursor, 4);
        } else {
            spawn_menu_widgets_from_table(0xD, 0, &w->menuCursor, 3);
        }
        enable_special_black_overlay_pass();
    }
}

/* Builds the menu screen from D_005E8610 with its cursor (rows 0x1E or 0x1D when unk976).
   File 2 only. */
void func_005AF780(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < F2_WEST(12, 10); i++) {
        t = allocate_first_free_overlay_callback();
        if (t != NULL) {
#ifdef VERSION_F2_PAL
            s32 *p = &D_005E8610[i].pic;

            t->inUse = 1;
            t->drawn = 1;
            t->pic = *p++;
            if (*p != 0) {
                t->unk34 = *p;
            }
            p++;
            t->unk30 = *p++;
            t->task = (void *)*p++;
            t->channel = *p++;
            t->x = *p++;
            t->y = *p;
#else
            F2MenuDef2 *d = &D_005E8610[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->channel = d->unk10;
            t->x = d->x;
            t->y = d->y;
#endif
        }
    }
    if ((t = allocate_first_free_overlay_callback()) != NULL) {
        t->inUse = 1;
        t->drawn = 1;
        if (w->unk976 != 0) {
            t->pic = 0x55;
            Caption_Spawn(7, 4, &w->menuCursor);
        } else {
            t->pic = 0x56;
            Caption_Spawn(8, 4, &w->menuCursor);
        }
        t->unk30 = 1;
        if (w->unk976 != 0) {
            spawn_menu_widgets_from_table(0x1E, 0, &w->menuCursor, 4);
        } else {
            spawn_menu_widgets_from_table(0x1D, 0, &w->menuCursor, 3);
        }
        enable_special_black_overlay_pass();
    }
}

/* Widget task: greys the entry's picture, and shows picture 0x10A on the send entries while a kept line has text.
   File 2 only. */
/* match: the two ways into the line count; separate copies or early returns give other bytes */
void func_005AF8F0(NetWidget *w) {
#ifndef VERSION_F2_PAL
    s32 i;
    s32 n;
#endif

    if (gNetFrontStep4[0] != 0 || w->channel != 0) {
        w->flags |= 0x80;
        w->colour = 0xFF808080;
#ifndef VERSION_F2_PAL
        if ((u16)w->pic == 0x109 || (u16)w->pic == 0x10A) {
            goto count;
        }
#endif
    } else {
        if ((u16)w->pic != 0x107 && (u16)w->pic != 0x109 && (u16)w->pic != 0x10A) {
            w->flags |= 0x80;
            w->colour = 0xFF808080;
        }
#ifndef VERSION_F2_PAL
        if ((u16)w->pic == 0x109 || (u16)w->pic == 0x10A) {
        count:
            for (i = 0, n = 0; i < D_0062EBB0[0]; i++) {
                if ((u8)((NetF2Work *)gNetFront)->line[i].unread != 0) {
                    n++;
                }
            }
            if (n != 0) {
                w->pic = 0x10A;
            } else {
                w->pic = 0x109;
            }
        }
#endif
    }
}

/* Builds the menu screen from D_005E8760, with the cursor at the first row.
   File 2 only. */
void func_005B00C0(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < F2_WEST(12, 10); i++) {
        t = allocate_first_free_overlay_callback();
        if (t != NULL) {
#ifdef VERSION_F2_PAL
            s32 *p = &D_005E8760[i].pic;

            t->inUse = 1;
            t->drawn = 1;
            t->pic = *p++;
            if ((u16)t->pic == 0x67) {
                t->unk3 = 1;
            }
            if (*p != 0) {
                t->unk34 = *p;
            }
            p++;
            t->unk30 = *p++;
            t->task = (void *)*p++;
            t->channel = *p++;
            t->x = *p++;
            t->y = *p;
#else
            F2MenuDef2 *d = &D_005E8760[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if ((u16)t->pic == 0x67) {
                t->unk3 = 1;
            }
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->channel = d->unk10;
            t->x = d->x;
            t->y = d->y;
#endif
        }
    }
    Caption_Spawn(0xD, 4, &w->menuCursor);
    w->menuCursor = 0;
    spawn_menu_widgets_from_table(0x1C, 0, &w->menuCursor, 3);
    enable_special_black_overlay_pass();
}

/* The room detail page's text: the page title with the room's number, the heading, the two name lines with the
   names beside them, the entry line with the scenario and level (or the character's other name), and up to five
   lines of the shown member's results.
   File 2 only. */
void RoomDetail_DrawText(NetWidget *w) {
    char buf[128];
    NetListLine *line;
    NetMiniData *info;
    s32 n;
    s32 i;
    NetPlayerRec *p;
    char *s;
    s32 k;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 0;
    case 1:
        line = D_005DC728[1];
        ui_draw_set_size(line[0].size);
        ui_draw_set_color((s8)line[0].unk2);
        sprintf(buf, f2_D_005F9088, (u16)gAnnexPlayerCount[0], line[0].text);
        draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
        ui_draw_set_size(line[1].size);
        ui_draw_set_color((s8)line[1].unk2);
        draw_lobby_text(line[1].x, line[1].y + 1, line[1].align, *D_005DE2D0[3]);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        draw_lobby_text(line[2].x, line[2].y, 0, line[2].text);
        ui_draw_set_color(0x10);
        draw_lobby_text(line[2].x + 0x24, line[2].y, 0, D_00631CF4);
        ui_draw_set_color(0);
        draw_lobby_text(line[3].x, line[3].y, 0, line[3].text);
        ui_draw_set_color(0x11);
        draw_lobby_text(line[3].x + 0x1E, line[3].y, 0, D_00631B04);
        info = (NetMiniData *)(D_00313814[0] + NET_MEM_SHOWN_INFO);
        ui_draw_set_color(0);
        sprintf(buf, f2_D_005F9080, line[4].text);
        draw_lobby_text(line[4].x, line[4].y, 0, buf);
        ui_draw_set_color(0x15);
        n = strlen(buf);
        if (info->kind == 0) {
            sprintf(buf, f2_D_005F9098, get_scenario_name(info->id), D_005DE358[info->sub]);
            draw_lobby_text(line[4].x + line[4].size / 2 * n, line[4].y, 0, buf);
        } else {
            if ((k = lookup_id_to_index(info->id)) >= 0) {
                if ((s = get_alternate_character_name(k)) != NULL) {
                    draw_lobby_text(line[4].x + line[4].size / 2 * n, line[4].y, 0, s);
                }
            }
        }
        ui_draw_set_size(0x10);
        p = (NetPlayerRec *)(D_00313814[0] + NET_MEM_SHOWN_REC);
        if (p->unk3 != 0) {
            for (i = 0; i < 5; i++) {
                get_result_text_line((AQRESULT *)p->unk20, D_0023C1C8 + i, buf);
                if (buf[0] != 0) {
                    draw_lobby_text(0xE8, i * 0x14 + 0xE8, 0, buf);
                }
            }
        }
        ChatWindow_DrawRowsF2(1);
        break;
    case 2:
        release_overlay_callback_record();
        break;
    }
}

/* Starts a list screen: sets its list widget up and makes the widgets of its first list.
   File 2 only. */
s32 FrontMenu_FirstStep(void *work, s8 *step) {
    step[0]++;
    step[4] = 0;
    ListWidget_Setup((s32)work, (ListScroll *)step);
    Screen_BuildWidgets(work, 0);
    return 1;
}

/* Goes to screen 10, at its first step.
   File 2 only. */
void MenuScreen_Open(NetF2Work *work) {
    work->unk0 = 0xA;
    work->unk1 = 0;
    work->step4 = 0;
    work->step3 = 0;
    work->step2 = 0;
    work->step = 0;
}
