/* BOTH GAMES | online > lobby > rooms and floors > room_list_and_entry_widgets.c */
#include "netwk_arealist.h"
/* NETWK.BIN: the widgets of the room list and of the room entry dialog. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "room_list_and_entry_widgets_decls.h"
#include "netwk_ext_decls.h"

void update_room_scenario_icon();
void RoomList_RowMarkerWidgetCb();

#ifndef VERSION_F2
extern u8 D_005E9848[];
void func_005B0E70();
void func_005B0EF0();
#endif
void draw_room_entry_page(s8 *w);
void place_scenario_icon_in_summary(u8 *w);
void show_widget_and_reset_slide(u8 *o);
#ifdef VERSION_F2
extern u8 D_005E9848[];
void MemberIcon_Show(u8 *o);
void RoomSummary_DrawTexts(s8 *w);
#endif

#ifndef VERSION_F2
char **D_005DE2F0[4] = {
    (char **)0x23b550, (char **)0x23b554, (char **)0x23b558, (char **)0x23b55c,
};
#endif

NetRowPos D_005E9800[8] = {
    { 52, 118 },
    { 52, 174 },
    { 52, 230 },
    { 52, 286 },
    { 52, 342 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

#ifdef VERSION_F2
WidgetDef D_005E9820[5] = {
    { 82, 0, 0, -1, { 0, 0 }, (void *)0x5abc60 },
    { 100, 0, 0, 0, { 0, 0 }, (void *)0x5aae80 },
    { 83, 0, 0, 0, { 0, 0 }, NULL },
    { 0, 0, 0xFF, -1, { 0, 0 }, NULL },
    { 0, 0, 0, 0, { 0, 0 }, NULL },
};

u32 D_005E9860[40] = {
    0x0000004AU, 0x0000FF00U, (u32)RoomSummary_DrawTexts, 0x0001004DU, 0x00000000U, (u32)RoomSummary_DrawTexts,
    0x0002004DU, 0x00000100U, (u32)RoomSummary_DrawTexts, 0x0003004DU, 0x00000200U, (u32)RoomSummary_DrawTexts,
    0x0004004DU, 0x00000300U, (u32)RoomSummary_DrawTexts, 0x0005004DU, 0x00000400U, (u32)RoomSummary_DrawTexts,
    0x0006004DU, 0x00000500U, (u32)RoomSummary_DrawTexts, 0x0007004DU, 0x00000600U, (u32)RoomSummary_DrawTexts,
    0x0008004DU, 0x00000700U, (u32)RoomSummary_DrawTexts, 0x0009004DU, 0x00000800U, (u32)RoomSummary_DrawTexts,
    0x000E009FU, 0x00000000U, (u32)show_widget_and_reset_slide, 0x00000064U, 0x00000000U,
    (u32)place_scenario_icon_in_summary, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005E9900[28] = {
    0x0000004AU, 0x0000FF00U, (u32)RoomSummary_DrawTexts, 0x0001004DU, 0x00000000U, (u32)RoomSummary_DrawTexts,
    0x0002004DU, 0x00000100U, (u32)RoomSummary_DrawTexts, 0x0003004DU, 0x00000200U, (u32)RoomSummary_DrawTexts,
    0x0004004DU, 0x00000300U, (u32)RoomSummary_DrawTexts, 0x000B00CEU, 0x00000000U, (u32)MemberIcon_Show, 0x000C00CEU,
    0x00000100U, (u32)MemberIcon_Show, 0x000D00CEU, 0x00000200U, (u32)MemberIcon_Show, 0x0000FFFFU, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_005E9970[36] = {
    0x0000004AU, 0x0000FF00U, (u32)draw_room_entry_page,
    0x0001004DU, 0x00000000U, (u32)draw_room_entry_page,
    0x0002004DU, 0x00000100U, (u32)draw_room_entry_page,
    0x0003004DU, 0x00000200U, (u32)draw_room_entry_page,
    0x0004004DU, 0x00000300U, (u32)draw_room_entry_page,
    0x0005004DU, 0x00000400U, (u32)draw_room_entry_page,
    0x0006004DU, 0x00000500U, (u32)draw_room_entry_page,
    0x0007004DU, 0x00000600U, (u32)draw_room_entry_page,
    0x0008004DU, 0x00000700U, (u32)draw_room_entry_page,
    0x00000064U, 0x00000000U, (u32)place_scenario_icon_in_summary, 0x0000FFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};
#else
WidgetDef D_005E9820[5] = {
    { 78, 0, 0, -1, { 0, 0 }, (void *)0x5b0ef0 },
    { 96, 0, 0, 0, { 0, 0 }, (void *)0x5b0110 },
    { 79, 0, 0, 0, { 0, 0 }, NULL },
    { 0, 0, 0xFF, -1, { 0, 0 }, NULL },
    { 0, 0, 0, 0, { 0, 0 }, NULL },
};

u32 D_005E9860[40] = {
    0x00000046U, 0x0000FF00U, (u32)func_005B0EF0, 0x00010049U, 0x00000000U, (u32)func_005B0EF0, 0x00020049U,
    0x00000100U, (u32)func_005B0EF0, 0x00030049U, 0x00000200U, (u32)func_005B0EF0, 0x00040049U, 0x00000300U,
    (u32)func_005B0EF0, 0x00050049U, 0x00000400U, (u32)func_005B0EF0, 0x00060049U, 0x00000500U,
    (u32)func_005B0EF0, 0x00070049U, 0x00000600U, (u32)func_005B0EF0, 0x00080049U, 0x00000700U,
    (u32)func_005B0EF0, 0x00090049U, 0x00000800U, (u32)func_005B0EF0, 0x000E0095U, 0x00000000U,
    (u32)show_widget_and_reset_slide, 0x00000060U, 0x00000000U, (u32)place_scenario_icon_in_summary, 0x0000FFFFU,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005E9900[28] = {
    0x00000046U, 0x0000FF00U, (u32)func_005B0EF0, 0x00010049U, 0x00000000U, (u32)func_005B0EF0, 0x00020049U,
    0x00000100U, (u32)func_005B0EF0, 0x00030049U, 0x00000200U, (u32)func_005B0EF0, 0x00040049U, 0x00000300U,
    (u32)func_005B0EF0, 0x000B00B9U, 0x00000000U, (u32)func_005B0E70, 0x000C00B9U, 0x00000100U,
    (u32)func_005B0E70, 0x000D00B9U, 0x00000200U, (u32)func_005B0E70, 0x0000FFFFU, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_005E9970[36] = {
    0x00000046U, 0x0000FF00U, (u32)draw_room_entry_page,
    0x00010049U, 0x00000000U, (u32)draw_room_entry_page,
    0x00020049U, 0x00000100U, (u32)draw_room_entry_page,
    0x00030049U, 0x00000200U, (u32)draw_room_entry_page,
    0x00040049U, 0x00000300U, (u32)draw_room_entry_page,
    0x00050049U, 0x00000400U, (u32)draw_room_entry_page,
    0x00060049U, 0x00000500U, (u32)draw_room_entry_page,
    0x00070049U, 0x00000600U, (u32)draw_room_entry_page,
    0x00080049U, 0x00000700U, (u32)draw_room_entry_page,
    0x00000060U, 0x00000000U, (u32)place_scenario_icon_in_summary, 0x0000FFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

WidgetDef *D_005E9A00[4] = {
    (WidgetDef *)D_005E9860, (WidgetDef *)D_005E9900, (WidgetDef *)D_005E9970, (WidgetDef *)D_005E9848,
};

NetMenuPos D_005E9A10[16] = {
    { 0, 0 },
    { 40, 80 },
    { 40, 108 },
    { 40, 136 },
    { 40, 164 },
    { 40, 192 },
    { 40, 220 },
    { 40, 248 },
    { 40, 276 },
    { 40, 304 },
    { 352, 408 },
    { 472, 86 },
    { 472, 114 },
    { 472, 142 },
    { 344, 404 },
    { 0, 0 },
};

#ifdef VERSION_F2
NetDlgFrame D_005E9A50[12] = {
    { 40, 80, 78, 79 },
    { 40, 108, 78, 79 },
    { 40, 136, 78, 79 },
    { 40, 164, 78, 79 },
    { 40, 192, 78, 79 },
    { 40, 220, 78, 79 },
    { 40, 248, 78, 79 },
    { 40, 276, 78, 79 },
    { 40, 304, 78, 79 },
    { 40, 332, 78, 79 },
    { 184, 360, 80, 81 },
    { 0, 0, 0, 0 },
};
#else
NetDlgFrame D_005E9A50[12] = {
    { 40, 80, 74, 75 },
    { 40, 108, 74, 75 },
    { 40, 136, 74, 75 },
    { 40, 164, 74, 75 },
    { 40, 192, 74, 75 },
    { 40, 220, 74, 75 },
    { 40, 248, 74, 75 },
    { 40, 276, 74, 75 },
    { 40, 304, 74, 75 },
    { 40, 332, 74, 75 },
    { 184, 360, 76, 77 },
    { 0, 0, 0, 0 },
};
#endif

s16 D_005E9AB0[16] = {
    0x53, 0x6F, 0x8B, 0xA7, 0xC3, 0xDF, 0xFB, 0x117, 0x133, 0x14F, 0x16B, 0, 0, 0, 0, 0,
};

#ifdef VERSION_F2
char **D_005DCE90[4] = {
    (char **)0x24a770, (char **)0x24a774, (char **)0x24a778, (char **)0x24a77c,
};

char f2_D_005F8F40[16] =
    "%d/%d%s\0"
    "-/-%s";

char f2_D_005F8F50[16] = {
    37, 50, 100, 0, 0, 0, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};
#else
char D_005FA4A0[16] =
    "%d/%d%s\0"
    "-/-%s";

char D_005FA4B0[16] = {
    37, 50, 100, 0, 0, 0, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};

char D_005FA4C0[16] = "AREA %02d";
#endif

#ifdef VERSION_F2
char **D_005DE250[4] = {
    (char **)0x24a6d0, (char **)0x24a6d4, (char **)0x24a6d8, (char **)0x24a6dc,
};
#endif

#ifdef VERSION_F2
u32 D_005DCDA0[20] = {
    0x0024A680U, 0x0024A684U, 0x0024A688U, 0x0024A68CU, 0x0024A690U, 0x0024A694U, 0x0024A698U, 0x0024A69CU,
    0x0024A6A0U, 0x0024A6A4U, 0x0024A6A8U, 0x0024A6ACU, 0x0024A6B0U, 0x0024A6B4U, 0x0024A6B8U, 0x0024A6BCU,
    0x0024A6C0U, 0x0024A6C4U, 0x0024A6C8U, 0x0024A6CCU,
};
#endif

#ifndef VERSION_F2
char **D_005DE250[4] = {
    (char **)0x23b4b0, (char **)0x23b4b4, (char **)0x23b4b8, (char **)0x23b4bc,
};
#endif

/* The five-row room list's widgets: the frame, then for each row its three texts, its marker and its cursor
   (update_room_scenario_icon); the page's table widgets last. Gives up when the widgets run out.
   File 1 JP/US + File 2 only.
   Both games. */
void alloc_room_browser_rows(void) {
    NetWidget *o;
    s32 i;

    clear_overlay_callback_pool();
    gModalCloseId[0] = -1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = BY_GAME(0x3E, 0x42);
    o->unk30 = 1;
    for (i = 0; i < 5; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 0;
        o->pic = BY_GAME(0x45, 0x49);
        o->task = (void *)RoomList_DrawRow;
        o->unk3 = i;
        o->channel = 2;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 0;
        o->pic = BY_GAME(0x43, 0x47);
        o->task = (void *)RoomList_DrawRow;
        o->unk3 = i;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 0;
        o->pic = BY_GAME(0x44, 0x48);
        o->task = (void *)RoomList_DrawRow;
        o->unk3 = i;
        o->channel = 1;
        o->colour = 0xFF804000;
        o->fadeSpeed = 1;
        o->flags |= 0x400;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x5F, 0x63);
        o->task = (void *)RoomList_RowMarkerWidgetCb;
        o->unk3 = i;
        o->unk30 = 1;
#ifndef VERSION_F2_PAL
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x60, 0x64);
        o->task = (void *)update_room_scenario_icon;
        o->unk3 = i;
        o->unk30 = 1;
#endif
    }
    spawn_menu_widgets_from_table(8, 0, D_0062DCC2, 0);
    spawn_room_header_widget(6);
    enable_special_black_overlay_pass();
}

#pragma push
#pragma optimization_level 4 /* match: File 2 reads each member of the row's entry at the table's own address */
/* One row of the area list (channel 0), or its highlight (channel 1). The row shows the area's state, its players
   ("%d/%d" from state 3 up, else "-/-"), its number, a mark for attribute bit 16 or 17 and its name; from state 3
   up (File 1: at state 3) and with a mark, also the name of the profile record in the attribute's low byte. Row 0
   draws the page's heading lines as well, and File 1 writes "AREA nn" after the last of them. The widget shows
   only on the cursor's row (channel 2: on every other row).
   File 1 JP/US + File 2 only.
   Both games. */
void RoomList_DrawRow(NetWidget *w) {
    char buf[128];
    NetListLine *line;
    NetFrontWork *f;
#ifndef VERSION_F2
    s32 length; /* match: declared here, the floor count and the width take the original's registers */
#endif
    NetListLine *page;
    s32 k;
    s32 channel;
#ifndef VERSION_F2
    s32 count;
    s32 width;
#endif

    switch (w->step) {
    case 0:
        w->step++;
        w->x = 0x28;
        w->y = BY_GAME(D_005E97E8, D_005E8238)[w->unk3];
        break;
    case 1:
        f = (NetFrontWork *)gNetFront;
        if (w->channel != 2) {
            if (f->unk445 == w->unk3) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
            }
        } else if (w->channel == 2) {
            if (f->unk445 == w->unk3) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
        } else {
            w->drawn = 1;
        }
        channel = w->channel;
        if (channel == 0) {
            k = (s8)(f->unk444 + w->unk3);
            page = BY_GAME(D_005DDFC8, D_005DC708)[0];
            line = &page[PlazaInfo[k].status];
            ui_draw_set_size(line->size);
            ui_draw_set_color((s8)line->unk2);
            draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, line->text);
            line = &page[14];
            if (PlazaInfo[k].status >= 3) {
                sprintf(buf, BY_GAME(D_005FA4A0, f2_D_005F8F40), PlazaInfo[k].joined,
                        PlazaInfo[k].ri[0], line->text);
            } else {
                sprintf(buf, BY_GAME(D_005FA4A8, f2_D_005F8F48), line->text);
            }
            draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, buf);
            line = &page[10];
            ui_draw_set_size(line->size);
            ui_draw_set_color((s8)line->unk2);
            sprintf(buf, BY_GAME(D_005FA4B0, f2_D_005F8F50), PlazaInfo[k].number);
            draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, buf);
            line = &page[11];
            ui_draw_set_size(line->size);
            if (PlazaInfo[k].prop & 0x10000) {
                ui_draw_set_color(0x16);
                draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, BY_GAME(D_005DE2F0, D_005DCE90)[0][0]);
            } else if (PlazaInfo[k].prop & 0x20000) {
                ui_draw_set_color(0x15);
                draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, BY_GAME(D_005DE2F4, D_005DCE94)[0][0]);
            }
            if (f->unk445 == w->unk3) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            line = &page[13];
            ui_draw_set_size(line->size);
            sprintf(buf, D_005FA4B8, PlazaInfo[k].name);
            draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, buf);
            if (BY_GAME(PlazaInfo[k].status == 3, PlazaInfo[k].status >= 3)) {
                line = &page[12];
                if ((PlazaInfo[k].prop & 0x10000) || (PlazaInfo[k].prop & 0x20000)) {
                    ui_draw_set_size(line->size);
                    sprintf(buf, D_005FA4B8, resolve_profile_record_name((s8)PlazaInfo[k].prop));
                    draw_lobby_text(line->x, line->y + w->unk3 * 0x38, line->align, buf);
                }
            }
            if (w->unk3 == 0) {
                for (line = &page[15];; line++) {
                    ui_draw_set_size(line->size);
                    ui_draw_set_color((s8)line->unk2);
                    draw_lobby_text(line->x, line->y, line->align, line->text);
                    if ((s8)line->unk0 != 0) {
                        break;
                    }
                }
#ifndef VERSION_F2
                count = cnLbc_CheckInFloorOrder(1);
                length = strlen(line->text) + F1_US(8, 0x13);
                width = line->size / 2 * length;
                sprintf(buf, D_005FA4C0, count);
                draw_lobby_text(line->x + width, line->y, line->align, buf);
#endif
            }
        } else if ((channel & 0xFF) == 1) {
            if ((s8)w->drawn == 0) {
                w->fade = 0;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}
#pragma pop

/* The small picture beside a room's name in the five-row list, chosen by the room's scenario bits; shown while the
   room is open (state 3, or 3 and above in File 2) and the pad hint is on.
   File 1 JP/US + File 2 only.
   Both games. */
void update_room_scenario_icon(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)gNetFront;
    s32 *attr;
    s32 k;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        w->unk30 = 0;
    case 1:
        k = (s8)(f->unk444 + w->unk3);
        if (BY_GAME(D_0062960E[k].unk0 == 3, D_0062960E[k].unk0 >= 3)) {
            if (read_profile_signed_mode_byte() != 0) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
            }
        } else {
            w->drawn = 0;
        }
        attr = &D_00629614[k].attr;
        w->x = strlen(resolve_profile_record_name(*(s8 *)attr)) * 0xA + 0x70;
        w->y = w->unk3 * 0x38 + 0x77;
        w->pic = ((u32)(*attr & 0xF00000) >> 20) + BY_GAME(0x60, 0x64);
        break;
    }
}

/* RoomList_RowMarkerWidgetCb: room list, row marker widget callback.
   RoomList_RowMarkerWidgetCb: room list row marker widget callback.
   Shows a row's marker when that row of the room list has its flag set, at the row's place.
   File 1 JP/US + File 2 only.
   Both games. */
void RoomList_RowMarkerWidgetCb(s8 *w) {
    switch (w[4]) {
    case 0:
        w[4]++;
        *(s16 *)(w + 0x26) = D_005E9800[w[3]].x;
        *(s16 *)(w + 0x28) = D_005E9800[w[3]].y;
    case 1:
        if (D_0062960F[D_0062E674[0] + w[3]].unk0 != 0) {
            w[1] = 1;
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

void cnLBS_Get_AllocationProgressCount(s32 *);
void cnLBS_Get_RoomStatus(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_RoomPasswordInfo(u16, u8 *);

/* The plaza list's answer (cnLBS_Read_RoomAllocation): while it runs (val 2), moves the progress gauge; done
   (val 0), reads every plaza's entry into PlazaInfo; else keeps the server's message.
   File 1 JP/US + File 2 only.
   Both games. */
void consume_room_browse_results(NET_RES(res)) {
    NET_RES_TAKE(res)
#ifdef VERSION_F1_US    /* match: US File 1 reads the second byte where it is used */
#define BROWSE_SUB res.unk1[0]
#else
#define BROWSE_SUB sub
    s8 sub = res.unk1[0];
#endif

    if (gNetFront[0] != 6 && (u8)(u8)gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)BROWSE_SUB) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                create_progress_overlay(count);
                break;
            }
            case 11:
                progress_gauge_advance();
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            Cnet_GetRoomCount((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &((NetPlazaInfo *)PlazaInfo)[i];

                p->number = i + 1;
                cnLBS_Get_RoomStatus(i + 1, &p->status);
                Lobby_ReadRoomJoinedUsers(i + 1, (u8 *)&p->joined);
                Lobby_ReadRoomName(i + 1, p->name);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->ri[0], &p->ri[1], &p->ri[2], &p->ri[3], &p->ri[4]);
                cnLBS_Get_RoomPasswordInfo(i + 1, &p->pwinfo);
                cnLBS_Get_RoomProperty(i + 1, &p->prop);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0]++;
            request_modal_close_by_id_or_all_marker(0x4C);
            progress_gauge_dismiss();
        } else {
#ifdef VERSION_F1_US    /* US File 1 closes the notice and goes back to the first screen */
            request_modal_close_by_id_or_all_marker(0x4C);
            gNetFrontAwaitedRequest[0] = 0;
            switch_front_subscreen(gNetFront, 0);
#else
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
#endif
        }
    }
}
#undef BROWSE_SUB

void place_room_config_field_frames();

/* Builds the room entry dialog's widgets for a page kind from 0 to 3: the frames and pulsing arrows of its entry
   fields, or for kind 3 the three buttons; then the kind's widget table and its header.
   File 1 JP/US + File 2 only.
   Both games. */
void spawn_room_entry_widgets(s32 kind) {
    s8 k;
    NetWidget *o;
    WidgetDef *d;
    s32 j;

    gModalCloseId[0] = -1;
    clear_overlay_callback_pool();
    k = kind;
    switch (k) {
    case 0:
    case 1:
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x4C, 0x50);
        o->task = (void *)place_room_config_field_frames;
        o->channel = 2;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x4D, 0x51);
        o->task = (void *)place_room_config_field_frames;
        o->channel = 2;
        o->unk3 = 1;
        for (j = 0; j < 2; j++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            o->inUse = 1;
            o->drawn = 1;
            o->channel = j;
            o->unk3 = 1;
            o->pic = j + BY_GAME(0xC4, 0xD9);
            o->task = (void *)RoomEntry_PulseArrows;
        }
        goto last;
    case 2:
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x4C, 0x50);
        o->task = (void *)place_room_config_field_frames;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x4D, 0x51);
        o->task = (void *)place_room_config_field_frames;
        o->unk3 = 1;
        for (j = 0; j < 2; j++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            o->inUse = 1;
            o->drawn = 1;
            o->channel = j;
            o->unk3 = 0;
            o->pic = j + BY_GAME(0xC4, 0xD9);
            o->task = (void *)RoomEntry_PulseArrows;
        }
    last:
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x4C, 0x50);
        o->task = (void *)place_room_config_field_frames;
        o->channel = 1;
        break;
    case 3:
        for (j = 0; (u32)j < 3; j++) {
            d = &D_005E9820[j];
            o = (NetWidget *)alloc_menu_widget_obj(d);
            if (o == NULL) {
                return;
            }
            o->x = D_005E9A10[d->pos].x;
            o->y = D_005E9A10[d->pos].y;
            o->channel = kind & 0xFF;
            if (j == 2) {
                o->colour = 0x32003CFF;
            }
            o->unk30 = 1;
        }
        break;
    }
    for (d = D_005E9A00[k]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->x = D_005E9A10[d->pos].x;
        o->y = D_005E9A10[d->pos].y;
        o->channel = kind & 0xFF;
        o->unk30 = 1;
    }
    if (k == 1) {
        spawn_room_header_widget(0x1C);
    } else if (kind == 0 || k == 2) {
        spawn_room_header_widget(0xB);
    }
    enable_special_black_overlay_pass();
}

/* Shows the widget and resets its two slide values.
   File 1 JP/US + File 2 only.
   Both games. */
void show_widget_and_reset_slide(u8 *o) {
    o[1] = 1;
    *(s32 *)(o + 0x30) = 0;
    *(s32 *)(o + 0x34) = -0x1A;
}

/* Places a small picture after the chosen name on the room settings page; hidden when no name is chosen.
   File 1 JP/US + File 2 only.
   Both games. */
void place_scenario_icon_in_config(s8 *w) {
    char *s;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 1;
    case 1:
        if (read_profile_signed_mode_byte() != 0) {
            w[1] = 1;
        } else {
            w[1] = 0;
        }
        if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != 0) {
            *(s16 *)(w + 0x26) = SHOWN_LENGTH(s) * 10 + 0x84;
            *(s16 *)(w + 0x28) = 0x6C;
            *(s16 *)(w + 0x22) = (s8)read_profile_record_byte_one_when_valid(*(s8 *)gLobbyDialogGrow)
                    + BY_GAME(0x5F, 0x63);
        } else {
            w[1] = 0;
        }
        break;
    }
}

/* Draws the room entry dialog's page: the room name and password (with blanks while empty), the rule and each choice
   for the rooms found, the chosen character and the search button, lighting the field the cursor is on.
   File 1 JP/US + File 2 only.
   Both games. */
void draw_room_entry_page(s8 *w) {
    char buf[128];
    char *s;
    char *name;
    s32 n;
    s32 j;
    s32 cnt;
    s32 y;
    NetAreaList *r;
    s32 i;
    s32 len;
    s32 k;

    if (w[4] == 0) {
        if ((s8)w[3] >= 2 && (s8)w[3] - 2 >= D_005FFF94[0]) {
            release_overlay_callback_record();
            return;
        }
        w[4]++;
        w[1] = 1;
    }
    if ((s8)w[3] >= 0) {
        return;
    }
    ui_draw_set_size(0x10);
    ui_draw_set_color(0x15);
    draw_lobby_text(0x48, 0x3C, 0, D_005DE250[0][0]);
    draw_lobby_text(0x130, 0x3C, 0, D_005DE254[0][0]);
    ui_draw_set_size(0x12);
    if (*(u8 *)gNetAreaList == 1) {
        ui_draw_set_color(0);
        draw_lobby_text(0x48, 0x56, 0, D_005DE1E4[0][0]);
        if (*(s8 *)D_0062EB07 == 0) {
            ui_draw_set_color(0xF);
        }
        strcpy(buf, (char *)D_005FFF52);
        len = strlen(buf);
        if (len == 0) {
            draw_lobby_text(0x130, 0x56, 0, buf);
            for (i = len / 2; i < 10; i++) {
                draw_lobby_text(i * 0x12 + 0x130, 0x56, 0, D_005FA4D0);
            }
        } else {
            draw_lobby_text(0x130, 0x56, 0, buf);
        }
    } else {
        ui_draw_set_color(2);
        draw_lobby_text(0x48, 0x56, 0, D_005DE1E4[0][0]);
        if (*(s8 *)D_0062EB07 == 0) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        strcpy(buf, (char *)D_005FFF52);
        strlen(buf);
        draw_lobby_text(0x130, 0x56, 0, buf);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    if (D_005FFF41[0] != 1) {
        ui_draw_set_color(2);
    }
    draw_lobby_text(0x48, 0x72, 0, D_005DE1E8[0][0]);
    if (*(s8 *)D_0062EB07 == 1) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if (D_005FFF41[0] == 1) {
        strcpy(buf, (char *)D_005FFF42);
        n = strlen(buf);
        if (n == 0) {
            draw_lobby_text(0x130, 0x72, 0, buf);
            for (len = n / 2; len < 4; len++) {
                draw_lobby_text(len * 0x12 + 0x130, 0x72, 0, D_005FA4D0);
            }
        } else {
            draw_lobby_text(0x130, 0x72, 0, buf);
        }
    } else {
        draw_lobby_text(0x130, 0x72, 0, D_005DE1EC[0][0]);
    }
    j = 0;
    cnt = D_005FFF94[0];
    ui_draw_set_size(0x12);
    for (k = 0; k < cnt; k++, j++) {
        memset(buf, 0, 0x80);
        ui_draw_set_color(0);
        r = &gNetAreaList[j];
        if (r->enabled != 1) {
            ui_draw_set_color(2);
        }
        strcpy(buf, r->name);
        strlen(buf);
        y = (k + 2) * 0x1C + 0x56;
        draw_lobby_text(0x48, y, 0, buf);
        if (*(s8 *)D_0062EB07 == k + 2) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        strcpy(buf, r->member[r->cur]);
        strlen(buf);
        draw_lobby_text(0x130, y, 0, buf);
    }
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    draw_lobby_text(0x48, 0x136, 0, D_005FA4D8);
    if (*(s8 *)D_0062EB07 == 8) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
        draw_lobby_text(0x130, 0x136, 0, s);
    }
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    draw_lobby_text(0x48, 0x152, 0, D_005FA4F0);
    if (*(s8 *)D_0062EB07 == 9) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if ((s8)D_0062E24A[D_0062E234[0]].kind == 0) {
        if ((name = get_scenario_name(D_0062E24A[D_0062E234[0]].id)) != NULL) {
            s8 t = D_0062E24A[D_0062E234[0]].sub;

            if (t != 0) {
                sprintf(buf, D_005FA508, name, D_005DE358[(s8)(s32)t]);
                draw_lobby_text(0x148, 0x152, 0, buf);
            } else {
                draw_lobby_text(0x148, 0x152, 0, name);
            }
        }
    } else {
        n = lookup_id_to_index(D_0062E24A[D_0062E234[0]].id);
        if (n >= 0) {
            if ((s = get_alternate_character_name(n)) != NULL) {
                draw_lobby_text(0x148, 0x152, 0, s);
            }
        }
    }
    ui_draw_set_size(0x12);
    if (*(s8 *)D_0062EB07 == 0xA) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    draw_lobby_text(JP_US(0x11C, 0x125), 0x16E, 0, D_005DE1F0[0][0]);
}

/* The room entry dialog's frames (kind 0: the questions; 2: the texts), lit ones
   cycling their colour; 1: the chosen scenario's picture.
   File 1 JP/US + File 2 only.
   Both games. */
void place_room_config_field_frames(NetWidget *w) {
    s32 n;
    s32 step = w->channel;

    if (step == 0) {
        w->x = D_005E9A50[*(s8 *)D_0062EB07].x;
        w->y = D_005E9A50[*(s8 *)D_0062EB07].y;
        w->pic = D_005E9A50[*(s8 *)D_0062EB07].frame;
        if (w->unk3 != 0) {
            w->pic = D_005E9A50[*(s8 *)D_0062EB07].lit;
            if (w->step == 0) {
                w->step++;
                w->colour = 0xFF804000;
                w->fadeSpeed = 1;
                w->flags |= 0x400;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
    } else if ((u8)step == 1) {
        w->drawn = 1;
        w->x = JP_PAL_F2(0x130, 0x148);
        w->y = 0x150;
        n = D_0062E234[0];
        if ((s8)D_0062E24A[n].kind != 0) {
            w->pic = BY_GAME(0xC1, 0xD6);
        } else {
            w->pic = D_0062E24A[n].id + BY_GAME(0xB9, 0xCE);
        }
    } else {
        w->x = D_005E9A98[*(s8 *)D_0062EB08].x;
        w->y = D_005E9A98[*(s8 *)D_0062EB08].y;
        w->pic = D_005E9A98[*(s8 *)D_0062EB08].frame;
        if (w->unk3 != 0) {
            w->pic = D_005E9A98[*(s8 *)D_0062EB08].lit;
            if (w->step == 0) {
                w->step++;
                w->colour = 0xFF804000;
                w->fadeSpeed = 1;
                w->flags |= 0x400;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
    }
}

typedef struct { u8 unk0[0xC8]; s16 unkC8; s16 unkCA; u8 unkCC[sizeof(NetRoomRec) - 0xCC]; } NetRoom3A8;
typedef struct { u8 unk0[BY_GAME(F1_US(0x2C40, 0x2E58), F2_WEST(0x2E88, 0x30C0))]; NetRoom3A8 rooms[8]; } NetRoomView;

/* The two arrows beside the room entry dialog's current line, fading in and out. On the questions the right arrow
   sits just past the line's text; a line with nothing to choose hides both. On the buttons below they show for the
   first button only.
   File 1 JP/US + File 2 only.
   Both games. */
void RoomEntry_PulseArrows(NetWidget *w) {
    s16 width;
    s32 line;
    char *name;
    f32 wave;

    switch (w->step) {
    case 0:
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->colour = -1;
        w->flags |= 0x80;
        if (w->channel == 0) {
            w->x = JP_PAL_F2(0x110, 0x128);
        }
    case 1:
        if (*(s8 *)D_0062EB7E != 0) {
            line = *(s8 *)D_0062EB07;
            if (line == 8) {
                if (D_0062E74E[0] > 1) {
                    w->drawn = 1;
                    if ((name = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
                        width = (s8)strlen(name) * 9 + BY_GAME(0x10, 0);
                    } else {
                        w->drawn = 0;
                    }
                } else {
                    w->drawn = 0;
                }
            } else if (line == 9) {
                width = 0x6C;
                w->drawn = 1;
            } else if ((u32)line <= 1 || line == 0xA || (line >= 2 && gNetAreaList[line - 2].enabled == 0)) {
                w->drawn = 0;
            } else {
                width = (s8)strlen(gNetAreaList[line - 2].member[(s8)gNetAreaList[line - 2].cur]) * 9;
                w->drawn = 1;
            }
            if (w->channel != 0) {
                w->x = width + JP_PAL_F2(0x140, 0x158);
            }
            w->y = D_005E9AB0[*(s8 *)D_0062EB07];
        } else {
            if (*(s8 *)D_0062EB08 == 0) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
            }
            if (w->channel != 0) {
                w->x = 0x1E8;
            }
            w->y = D_005E9AB0[*(s8 *)D_0062EB08 + 9];
        }
        *(u16 *)&w->fadeSpeed += 0x400;
        *(u16 *)&w->fadeSpeed &= 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        wave = flSin(kTwoPi * (s32)*(u16 *)&w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)(255.0f * wave) << 24;
        break;
    }
}

/* Shows the picture of the character a member picked (a fixed picture for an extra character), or hides it when the
   slot is empty.
   File 1 JP/US + File 2 only.
   Both games. */
void MemberIcon_Show(u8 *o) {
    NetRoom3A8 *r;

    if (D_00630E54[*(s8 *)(o + 3) * sizeof(NetRoomRec)] == 0) {
        o[1] = 0;
    } else {
        o[1] = 1;
    }
    r = &((NetRoomView *)gNetFront)->rooms[*(s8 *)(o + 3)];
    if (r->unkCA != 0) {
        *(s16 *)(o + 0x22) = BY_GAME(0xC1, 0xD6);
    } else {
        *(s16 *)(o + 0x22) = r->unkC8 + BY_GAME(0xB9, 0xCE);
    }
}

/* The room summary's texts, by the widget's kind. Kind 0: the room's name, password (or the rule's name) and each
   choice of the rooms found; kind 1: the members listed, each with id, name and scenario or character; both end
   with the player's own name, chosen scenario or character and the button. Kind 3: the chosen character's name and
   help text (File 1 as one tagged text, File 2 as a list of lines). A row's widget hides itself when its member is
   not listed, and the list's ends when it has no room to show.
   File 1 JP/US + File 2 only.
   Both games. */
void RoomSummary_DrawTexts(s8 *w) {
    char buf[128];
    char *s;
    char *name;
#ifdef VERSION_F2
    char **lines;
    u16 top;
#else
    char *text;
#endif
    s32 n;
    s32 y;
    s32 i;
    s32 cnt;
    s32 k;
    NetAreaList *r;
    s32 j;
    s32 y2;
    NetListedView *rec;
    NetMiniData *d;

    if (w[4] == 0) {
        switch ((u8)w[2]) {
        case 1:
            break;
        case 0:
            if (w[3] >= 2 && w[3] - 2 >= D_005FFF94[0]) {
                release_overlay_callback_record();
                return;
            }
            break;
        }
        w[4]++;
        w[1] = 1;
    }
    if ((u8)w[2] == 1 && w[3] >= 0 && w[3] < 8) {
        if (D_00630E54[w[3] * sizeof(NetRoomRec)] == 0) {
            w[1] = 0;
        } else {
            w[1] = 1;
        }
    }
    if (w[3] >= 0) {
        return;
    }
    if ((u8)w[2] == 3) {
        if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
            ui_draw_set_size(0x14);
            ui_draw_set_color(0);
            draw_lobby_text(0x64, 0x68, 0, s);
        }
#ifdef VERSION_F2
        if ((lines = func_001C1A40(gLobbyDialogGrow[0])) != NULL) {
            ui_draw_set_size(0x12);
            ui_draw_set_color(0);
            for (top = 0x94; *lines != NULL; lines++, top += 0x16) {
                draw_lobby_text(0x5C, top, 0, *lines);
            }
        }
#else
        if ((text = resolve_profile_record_resource(*(s8 *)gLobbyDialogGrow)) != NULL) {
            draw_tagged_text_sized(100.0f, 148.0f, 0.0f, 0.0f, 20.0f, (u8 *)text);
        }
#endif
        return;
    }
    if ((u8)w[2] == 0) {
        ui_draw_set_size(0x10);
        ui_draw_set_color(0x15);
        draw_lobby_text(0x48, 0x3C, 0, D_005DE254[0][0]);
        draw_lobby_text(0x130, 0x3C, 0, D_005DE250[0][0]);
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x14);
        draw_lobby_text(0x48, 0x56, 0, D_005DE1E4[0][0]);
        draw_lobby_text(0x130, 0x56, 0, (char *)D_005FFF52);
        ui_draw_set_size(0x12);
        draw_lobby_text(0x48, 0x72, 0, D_005DE1E8[0][0]);
        if (*(s8 *)D_0062EB7E != 0 && D_005FFF42 != NULL) {
            draw_lobby_text(0x130, 0x72, 0, (char *)D_005FFF42);
        } else {
            draw_lobby_text(0x130, 0x72, 0, D_005DE264[D_005FFF92[0]][0]);
        }
        for (k = 0, cnt = D_005FFF94[0], i = 0; i < cnt; i++, k++) {
            memset(buf, 0, sizeof(buf));
            r = &gNetAreaList[k];
            y = (i + 2) * 0x1C + 0x56;
            draw_lobby_text(0x48, y, 0, r->name);
            draw_lobby_text(0x130, y, 0, r->member[r->cur]);
        }
    } else if ((u8)w[2] == 1) {
        ui_draw_set_size(0x10);
        ui_draw_set_color(0x15);
        draw_lobby_text(0x48, 0x3C, 0, D_005DE258[0][0]);
#ifndef VERSION_F1_US
        draw_lobby_text(0x130, 0x3C, 0, D_005DE25C[0][0]);
#endif
        draw_lobby_text(F1_US(0x1D8, 0x172), 0x3C, 0, D_005DE260[0][0]);
        ui_draw_set_size(0x12);
        for (i = 0, j = 0; i < 4; i++) {
            /* match: the view moved on by i rooms (indexing rec[i] adds the array's offset too early) */
            rec = (NetListedView *)(gNetFront + i * sizeof(NetRoomRec));
            if (rec->rec[0].name[0] != 0) {
                sprintf(buf, D_005FA4B8, rec->rec[0].unk288);
                ui_draw_set_color(0x11);
                y2 = j * 0x1C + 0x56;
                draw_lobby_text(0x48, y2, 0, buf);
#ifndef VERSION_F1_US
                sprintf(buf, D_005FA4B8, rec->rec[0].name);
                ui_draw_set_color(0x10);
                draw_lobby_text(0x130, y2, 0, buf);
#endif
                d = (NetMiniData *)rec->rec[0].info;
                ui_draw_set_color(0);
                if (d->kind == 0) {
                    sprintf(buf, D_005FA508, get_scenario_name(d->id), D_005DE358[d->sub]);
                    draw_lobby_text(F1_US(0x1F8, 0x192), y2, 0, buf);
                } else {
                    n = lookup_id_to_index(d->id);
                    if (n >= 0) {
                        if ((s = get_alternate_character_name(n)) != NULL) {
                            draw_lobby_text(F1_US(0x1F8, 0x192), y2, 0, s);
                        }
                    }
                }
                j++;
            }
        }
    }
    ui_draw_set_size(0x12);
    ui_draw_set_color(0x14);
    draw_lobby_text(0x48, 0x136, 0, D_005FA4D8);
    if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
        draw_lobby_text(0x130, 0x136, 0, s);
    }
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    draw_lobby_text(0x48, 0x152, 0, D_005FA4F0);
    if (*(s8 *)D_0062EB08 == 0) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if ((s8)D_0062E24A[D_0062E234[0]].kind == 0) {
        if ((name = get_scenario_name(D_0062E24A[D_0062E234[0]].id)) != NULL) {
            s8 t = D_0062E24A[D_0062E234[0]].sub;

            if (t != 0) {
                sprintf(buf, D_005FA508, name, D_005DE358[(s8)(s32)t]);
                draw_lobby_text(0x148, 0x152, 0, buf);
            } else {
                draw_lobby_text(0x148, 0x152, 0, name);
            }
        }
    } else {
        n = lookup_id_to_index(D_0062E24A[D_0062E234[0]].id);
        if (n >= 0) {
            if ((s = get_alternate_character_name(n)) != NULL) {
                draw_lobby_text(0x148, 0x152, 0, s);
            }
        }
    }
    ui_draw_set_size(0x12);
    if (*(s8 *)D_0062EB08 == 1) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    draw_lobby_text(F1_US(0x125, 0x113), 0x16E, 0, D_005DE1F8[0][0]);
}

/* Places a small picture after the chosen name on the room summary page; hidden when no name is chosen.
   File 1 JP/US + File 2 only.
   Both games. */
void place_scenario_icon_in_summary(u8 *w) {
    char *s;

    *(s32 *)(w + 0x30) = 0;
    if (read_profile_signed_mode_byte() != 0) {
        if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != 0) {
            *(s16 *)(w + 0x26) = strlen(s) * 9 + JP_PAL_F2(0x138, 0x150);
            *(s16 *)(w + 0x28) = 0x136;
            w[1] = 1;
            *(s16 *)(w + 0x22) = (s8)read_profile_record_byte_one_when_valid(*(s8 *)gLobbyDialogGrow)
                    + BY_GAME(0x5F, 0x63);
        } else {
            w[1] = 0;
        }
    } else {
        w[1] = 0;
    }
}

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/character_choice_f2.c. */
/* Lists the characters a player can pick for a room: the eight characters, each followed by its unlocked costumes (up
   to two), then the unlocked extra characters.
   File 1 JP/US only.
   File 1 only. */
void CharChoice_Build(u8 *w) {
    NetListView *v = (NetListView *)w;
    s32 n = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        NetListEntry *e = &v->e[n++];
        u8 bits;

        e->kind = 0;
        e->sub = 0;
        e->id = i;
        bits = gSystemSave.unk4[i];
        for (j = 0; j < 2; j++) {
            if (bits & (1 << j)) {
                e = &v->e[n++];
                e->kind = 0;
                e->id = i;
                e->sub = j + 1;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        if (gSystemSave.unkC[i >> 5] & (1 << (i % 32))) {
            v->e[n].kind = 1;
            v->e[n].sub = 0;
            v->e[n].id = gNpcIdRecords[i].id + 1;
            n++;
        }
    }
    v->count = n;
}

/* Returns the position of an id in the character table (ids are stored plus 1), or -1 when it is not listed.
   File 1 JP/US + File 2 only.
   Both games. */
s32 lookup_id_to_index(s32 id) {
    s32 i = 0;

    for (;;) {
        if (gNpcIdRecords[i].id == 999) {
            i = -1;
            break;
        }
        if (id - 1 == gNpcIdRecords[i].id) {
            break;
        }
        i++;
    }
    return i;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char **D_005DE1F0[4] = {
    (char **)0x24a670, (char **)0x24a674, (char **)0x24a678, (char **)0x24a67c,
};
#else
char **D_005DE1F0[4] = {
    (char **)0x23b450, (char **)0x23b454, (char **)0x23b458, (char **)0x23b45c,
};
#endif

char D_005FA4D0[32] = {
    -127, 81, 0, 0, 0, 0, 0, 0, -125, 118, -125, -116, -125, 67, -125, 86, -125, 105, -125, -118, -125, 73, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0,
};

char D_005FA4F0[24] = "\216g\227p\203L\203\203\203\211\203N\203^\201[";

char D_005FA508[] = "%s%s";
