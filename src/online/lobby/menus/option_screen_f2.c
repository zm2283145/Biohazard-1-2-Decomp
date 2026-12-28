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

extern s8 D_0062E28F[], D_0062E291[], D_0062E292[], D_0062E293[], D_0062E294[], D_0062E295[], D_0062E296[],
    D_0062E297[], D_0062E298[], D_0062E299[];
extern F2Options gBootInfo;
extern char f2_D_005F94B8[], f2_D_005F94C0[];

void func_007D4EC0(s8, s8);
s32 PlazaTable_GetTrailingByte(NetWidget *);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);

u32 f2_D_005F92D0[4] = {
    0x0000F182U, 0x00000000U, 0x00009383U, 0x00000000U,
};

u8 f2_D_005F92E0[4] = {
    221, 0, 0, 0,
};

char f2_D_005F94C0[16] = "%2d/2";

F2PickColors D_005E89A0 = {
    {
        0x64A7A7FF, 0x64A7F1A7, 0x64FFA7A7, 0x64FFF1A7, 0x64BDBDBD, 0x64FFC294, 0x64FFA7CE, 0x64CEA7FF, 0x64A7EBFF,
        0x64A7FFEB,
    },
};

/* Widget task: sets the widget's colour from the table D_005E89A0, by the chosen area (area[7]).
   @bug: the clamp lets index 0xA read past the ten colours.
   File 2 only. */
void set_area_marker_colour(NetWidget *w) {
    F2PickColors c = D_005E89A0;
    s8 *area = gLobbySelection.b;
    s32 n;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        w->flags |= 0x80;
    case 1:
        n = area[7];
        if ((u32)n > 0xA) {
            n = 0xA;
        }
        w->colour = c.color[n];
        break;
    }
}

/* Copies the option screen's choices into the game's options and sends netaq the last two.
   File 2 only. */
void apply_option_flags(void) {
    F2Options *o = &gBootInfo;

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

/* Widget task: a scroll bar, its length the share of the lines shown and its top at the first line.
   File 2 only. */
void Lobby_RunScrollBar(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;

    switch (w->step) {
    case 0:
        w->step++;
        w->x = 0x257;
        w->y = 0x30;
        w->flags |= 0x200;
        w->unk3C = 0x10;
        w->unk3E = 0x90;
    case 1:
        if (gLobbySelection.m.unk9 <= gLobbySelection.m.unkA) {
            r = 1.0f;
        } else {
            r = (f32)gLobbySelection.m.unkA / (f32)gLobbySelection.m.unk9;
        }
        n = gLobbySelection.m.unk9 - gLobbySelection.m.unkA;
        h = 304.0f * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (0x130 - h) / (s16)n;
        }
        w->y = (f32)(step * gLobbySelection.m.unk7 + 0x48) - gLobbySelection.m.unk14 / 100.0f * step;
        w->unk3E = h;
        break;
    }
}

/* Widget task: prints the area number at the top right.
   File 2 only. */
void func_005B8E60(NetWidget *w) {
    char buf[0x80];
    s8 *area = gLobbySelection.b;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        w->unk34 = -0x1A;
    case 1:
        if (PlazaTable_GetTrailingByte(w) != 0) {
            sprintf(buf, f2_D_005F94B8, area[4] + 1);
        } else {
            sprintf(buf, f2_D_005F94C0, area[4] + 1);
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        draw_lobby_text(0x212, 0x18, 2, buf);
        break;
    }
}
