/* FILE 2 ONLY | online > lobby > rooms and floors > room_header_f2.c */
/* NETWK.BIN, File 2: the room header widget (File 1's draw_header_label in the shared
   online_front_end_small.c draws one text, without the player's own line). */
#include "common.h"
#include "netwk_front.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"

extern s32 *D_005DCDA0[];
extern u8 D_0062E6D5[];
extern u8 ClassInfo_by39[];
extern u8 D_008B90AC[];
extern char f2_D_005F1358[], f2_D_005F1360[];
void release_overlay_callback_record(void *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32, s32, s8, void *);
s32 PlazaTable_GetEntryBar(s32);
u8 *PlazaTable_GetName(u16 i);
s32 sprintf(char *, const char *, ...);

s32 *D_005DCEE0[4] = {
    (s32 *)0x24a7c0,
    (s32 *)0x24a7c4,
    (s32 *)0x24a7c8,
    NULL,
};

char D_005DCF60[32] = "RESULT POINTS RANKING";

char D_005DCF80[32] = "CLEAR TIME RANKING";

char f2_D_005DCFA0[24] = "EXTRA SCENARIO RANKING";

char D_005DCFB8[] = "\203t\203\214\203\223\203h\203\212\203X\203g";

char D_005DCFC8[] = "\224\255\214\276\216\322\225\\\216\246\220\330\221\326";

char *D_005DCFE0[40] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (char *)D_005DCF60,
    (char *)D_005DCF80,
    (char *)f2_D_005DCFA0,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (char *)D_005DCFB8,
    (char *)D_005DCFC8,
    NULL,
    NULL,
    NULL,
};

u16 f2_D_005DE0B0[40] = {
    0, 0, 0,     0,     0,     32768, 239, 0, 0,  243, 0, 75, 111, 134, 0,   0,     0,     0, 242, 0,
    0, 0, 16406, 16407, 16408, 0,     0,   0, 76, 0,   0, 29, 28,  116, 115, 16419, 16420, 0, 0,   0,
};

char f2_D_005F1360[16] = "%s %2d%s";

/* The room header's task: takes its header number from the header table (0 ends it), then draws each frame what
   the number's top bits ask: 0x8000 the room's text and a line for the chosen class's record (and a second line
   when the record has one), 0x4000 one line from the header text table.
   File 2 only. */
void draw_header_label(NetWidget *w) {
    char buf[0x80];
    u16 id;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        id = f2_D_005DE0B0[w->unk3];
        w->pic = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->pic & 0x8000 || (u16)w->pic & 0x4000 || (u16)w->pic & 0x2000) {
            w->drawn = 0;
        }
        w->unk34 = -0x1A;
    case 1:
        if ((u16)w->pic & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            draw_lobby_text(0x30, 0x10, 2, D_008B90AC);
            ui_draw_set_size(0x14);
            sprintf(buf, f2_D_005F1358, ((u8 *)gPlazaInfo) + (ClassInfo_by39[0] - 1) * 0x15C + 0x18,
                    PlazaTable_GetName((ClassInfo_by39[0] - 1) & 0xFFFF));
            draw_lobby_text(0x30, 0x30, 0, buf);
            if (PlazaTable_GetEntryBar((ClassInfo_by39[0] - 1) & 0xFFFF) & 0xFF) {
#if defined(NETFRONT_REGIONAL)
                sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0]);
#else
                sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0], *D_005DCDA0[0]);
#endif
                ui_draw_set_size(0x10);
                draw_lobby_text(F2_WEST(0x1D0, 0x178), 0x30, 0, buf);
            }
        } else if ((u16)w->pic & 0x4000) {
            ui_draw_set_size(0x1C);
            ui_draw_set_color(0);
            draw_lobby_text(0x20, 0x10, 2, D_005DCFE0[(u8)w->pic]);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}
