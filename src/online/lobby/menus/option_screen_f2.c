/* FILE 2 ONLY | online > lobby > menus > option_screen_f2.c */
/* NETWK.BIN, File 2: the option screen's widgets and the settings it applies. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

typedef struct { u32 color[10]; } F2PickColors;

/* the game's option bytes as the netwk overlay sets them */
typedef struct {
    u8 unk0;
    u8 flags;                       /* 0x1 */
    u8 unk2[0x23 - 2];
    s8 unk23;                       /* 0x23 */
    s8 unk24;                       /* 0x24 */
    s8 unk25;                       /* 0x25 */
    s8 unk26;                       /* 0x26 */
    s8 unk27;                       /* 0x27 */
} F2Options;

extern F2PickColors D_005E89A0;
extern s8 D_0062E28F[], D_0062E291[], D_0062E292[], D_0062E293[], D_0062E294[], D_0062E295[], D_0062E296[],
    D_0062E297[], D_0062E298[], D_0062E299[];
extern F2Options D_002F88B0;
extern char f2_D_005F94B8[], f2_D_005F94C0[];

void func_007D4EC0(s8, s8);
s32 PlazaTable_GetTrailingByte(NetWidget *);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s32, char *);

/* Widget task: the colour of the chosen area (D_005E89A0).
   @bug: the clamp lets index 0xA read past the ten colours. */
void draw_cb_pick_position_by_sel(NetWidget *w) {
    F2PickColors c = D_005E89A0;
    s8 *area = D_0062EB00.b;
    s32 n;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        w->unk24 |= 0x80;
    case 1:
        n = area[7];
        if ((u32)n > 0xA) {
            n = 0xA;
        }
        w->unk2C = c.color[n];
        break;
    }
}

/* Copies the option screen's choices into the game's options and sends netaq the last two. */
void apply_option_flags(void) {
    F2Options *o = &D_002F88B0;

    if (D_0062E28F[0] != 0) {
        o->flags |= 2;
    } else {
        o->flags &= ~2;
    }
    if (D_0062E292[0] != 0) {
        o->flags |= 8;
    } else {
        o->flags &= ~8;
    }
    if (D_0062E293[0] != 0) {
        o->flags |= 1;
    } else {
        o->flags &= ~1;
    }
    o->unk24 = D_0062E291[0];
    o->unk27 = D_0062E297[0];
    o->unk23 = D_0062E296[0];
    o->unk25 = D_0062E295[0];
    o->unk26 = D_0062E294[0];
    func_007D4EC0(D_0062E298[0], D_0062E299[0]);
}

/* Widget task: a scroll bar, its length the share of the lines shown and its top at the first line. */
void func_005B8CF0(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk26 = 0x257;
        w->unk28 = 0x30;
        w->unk24 |= 0x200;
        w->unk3C = 0x10;
        w->unk3E = 0x90;
    case 1:
        if (D_0062EB00.m.unk9 <= D_0062EB00.m.unkA) {
            r = 1.0f;
        } else {
            r = (f32)D_0062EB00.m.unkA / (f32)D_0062EB00.m.unk9;
        }
        n = D_0062EB00.m.unk9 - D_0062EB00.m.unkA;
        h = 304.0f * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (0x130 - h) / (s16)n;
        }
        w->unk28 = (f32)(step * D_0062EB00.m.unk7 + 0x48) - D_0062EB00.m.unk14 / 100.0f * step;
        w->unk3E = h;
        break;
    }
}

/* Widget task: prints the area number at the top right. */
void func_005B8E60(NetWidget *w) {
    char buf[0x80];
    s8 *area = D_0062EB00.b;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        w->unk34 = -0x1A;
    case 1:
        if (PlazaTable_GetTrailingByte(w) != 0) {
            sprintf(buf, f2_D_005F94B8, area[4] + 1);
        } else {
            sprintf(buf, f2_D_005F94C0, area[4] + 1);
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        func_00542BF0(0x212, 0x18, 2, buf);
        break;
    }
}
