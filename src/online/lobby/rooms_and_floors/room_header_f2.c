/* FILE 2 ONLY | online > lobby > rooms and floors > room_header_f2.c */
/* NETWK.BIN, File 2: the room header widget (File 1's draw_header_label in the shared
   online_front_end_small.c draws one text, without the player's own line). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"

extern u16 f2_D_005DE0B0[];
extern char *D_005DCFE0[];
extern s32 *D_005DCEE0[];
extern s32 *D_005DCDA0[];
extern u8 D_0062E6D5[];
extern u8 ClassInfo_by39[];
extern u8 D_008B90AC[];
extern char f2_D_005F1358[], f2_D_005F1360[], f2_D_0062CAE0[];
void release_overlay_callback_record(void *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s8, void *);
s32 PlazaTable_GetEntryBar(s32);
s32 PlazaTable_GetName(s32);
s32 sprintf(char *, const char *, ...);

/* The room header's task: takes its header number from the header table (0 ends it), then draws each frame what
   the number's top bits ask: 0x8000 the room's text and a line for the chosen class's record (and a second line
   when the record has one), 0x4000 one line from the header text table. */
void draw_header_label(NetWidget *w) {
    char buf[0x80];
    u16 id;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        id = f2_D_005DE0B0[w->unk3];
        w->unk22 = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->unk22 & 0x8000 || (u16)w->unk22 & 0x4000 || (u16)w->unk22 & 0x2000) {
            w->unk1 = 0;
        }
        w->unk34 = -0x1A;
    case 1:
        if ((u16)w->unk22 & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            func_00542BF0(0x30, 0x10, 2, D_008B90AC);
            ui_draw_set_size(0x14);
            sprintf(buf, f2_D_005F1358, f2_D_0062CAE0 + (ClassInfo_by39[0] - 1) * 0x15C + 0x18,
                    PlazaTable_GetName((ClassInfo_by39[0] - 1) & 0xFFFF));
            func_00542BF0(0x30, 0x30, 0, buf);
            if (PlazaTable_GetEntryBar((ClassInfo_by39[0] - 1) & 0xFFFF) & 0xFF) {
                sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0], *D_005DCDA0[0]);
                ui_draw_set_size(0x10);
                func_00542BF0(0x1D0, 0x30, 0, buf);
            }
        } else if ((u16)w->unk22 & 0x4000) {
            ui_draw_set_size(0x1C);
            ui_draw_set_color(0);
            func_00542BF0(0x20, 0x10, 2, D_005DCFE0[(u8)w->unk22]);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}
