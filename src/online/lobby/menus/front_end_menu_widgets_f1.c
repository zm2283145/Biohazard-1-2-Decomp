/* FILE 1 ONLY | online > lobby > menus > front_end_menu_widgets_f1.c */
/* NETWK.BIN, File 1: the front end menu's widgets and small captions. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

void Screen_MakeKindWidgets(s32, s32);

void Lobby_RunRankingLine();
void Lobby_RunScrollBar();
void func_005C04F0();
void func_005C1060(u8 *w);

u32 D_005E9D80[8] = {
    0x00010089U, 0x00000000U, (u32)func_005C1060, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_005E9DA0[48] = {
    0x0080008BU, 0x00000000U, (u32)Lobby_RunRankingLine, 0x0080008BU, 0x00000100U, (u32)Lobby_RunRankingLine, 0x0081008BU,
    0x00000000U, (u32)Lobby_RunRankingLine, 0x0081008BU, 0x00000100U, (u32)Lobby_RunRankingLine, 0x0082008BU, 0x00000000U,
    (u32)Lobby_RunRankingLine, 0x0082008BU, 0x00000100U, (u32)Lobby_RunRankingLine, 0x0083008BU, 0x00000000U,
    (u32)Lobby_RunRankingLine, 0x0083008BU, 0x00000100U, (u32)Lobby_RunRankingLine, 0x0084008BU, 0x00000000U,
    (u32)Lobby_RunRankingLine, 0x0084008BU, 0x00000100U, (u32)Lobby_RunRankingLine, 0x0085008BU, 0x00000000U,
    (u32)Lobby_RunRankingLine, 0x0085008BU, 0x00000100U, (u32)Lobby_RunRankingLine, 0x0000008FU, 0x00000000U, 0x00000000U,
    0x00000090U, 0x00000000U, (u32)Lobby_RunScrollBar, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_005E9E60[64] = {
    0x0080008BU, 0x00000000U, (u32)func_005C04F0, 0x0080008BU, 0x00000100U, (u32)func_005C04F0, 0x0080008BU,
    0x00000200U, (u32)func_005C04F0, 0x0081008BU, 0x00000000U, (u32)func_005C04F0, 0x0081008BU, 0x00000100U,
    (u32)func_005C04F0, 0x0081008BU, 0x00000200U, (u32)func_005C04F0, 0x0082008BU, 0x00000000U,
    (u32)func_005C04F0, 0x0082008BU, 0x00000100U, (u32)func_005C04F0, 0x0082008BU, 0x00000200U,
    (u32)func_005C04F0, 0x0083008BU, 0x00000000U, (u32)func_005C04F0, 0x0083008BU, 0x00000100U,
    (u32)func_005C04F0, 0x0083008BU, 0x00000200U, (u32)func_005C04F0, 0x0084008BU, 0x00000000U,
    (u32)func_005C04F0, 0x0084008BU, 0x00000100U, (u32)func_005C04F0, 0x0084008BU, 0x00000200U,
    (u32)func_005C04F0, 0x0085008BU, 0x00000000U, (u32)func_005C04F0, 0x0085008BU, 0x00000100U,
    (u32)func_005C04F0, 0x0085008BU, 0x00000200U, (u32)func_005C04F0, 0x0000008FU, 0x00000000U, 0x00000000U,
    0x00000090U, 0x00000000U, (u32)Lobby_RunScrollBar, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u8 *D_005E9F60[12] = {
    (u8 *)D_005E9D80, (u8 *)D_005E9DA0, (u8 *)D_005E9DA0, (u8 *)D_005E9E60, (u8 *)D_005E9E60, NULL, NULL,
    (u8 *)0x180020, (u8 *)0x200130, NULL, NULL, NULL,
};

u8 D_005FAB20[16] = {
    78, 79, 32, 82, 69, 67, 79, 82, 68, 0, 0, 0,
    0, 0, 0, 0,
};

u8 D_005FAB50[16] = {
    0x53, 0x43, 0x45, 0x4E, 0x41, 0x52, 0x49, 0x4F, 0x20, 0x4D, 0x4F, 0x44, 0x45, 0, 0, 0,
};

u8 D_005FAB60[16] = {
    0x46, 0x52, 0x45, 0x45, 0x20, 0x4D, 0x4F, 0x44, 0x45, 0, 0, 0, 0, 0, 0, 0,
};

/* Moves the front end menu to its next state and builds the widgets of the next screen kind (Screen_MakeKindWidgets).
   File 1 only. */
s32 FrontMenu_NextState(s32 a0, u8 *o) {
    ((s8 *)o)[0]++;
    o[1] = 0;
    o[6] = 0;
    Screen_MakeKindWidgets(a0, ((s8 *)o)[4] + 1);
    return 1;
}

typedef struct { u8 unk0[0x26]; s16 unk26; s16 unk28; } ObWidgetPos;

/* Draws a caption above the widget.
   File 1 only. */
void func_005C0490(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

/* Draws a caption above the widget (the same text as func_005C0490).
   File 1 only. */
void func_005C0E70(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

/* Hides the widget and draws two captions.
   File 1 only. */
void func_005C1060(u8 *w) {
    w[1] = 0;
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    draw_lobby_text(0xFA, 0x54, 0, D_005FAB50);
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    draw_lobby_text(0x10E, 0xF4, 0, D_005FAB60);
}

/* Sets the front end to screen 10 and clears its steps.
   File 1 only. */
void FrontEnd_GoToScreen10(u8 *o) {
    o[0] = 0xA;
    o[1] = 0;
    o[0x11] = 0;
    o[0x10] = 0;
    o[0xF] = 0;
    o[0xE] = 0;
}

/* Makes screen kind's widgets from its list, which ends with a negative entry.
   File 1 only. */
void Screen_MakeKindWidgets(s32 unused, s32 kind) {
    u8 *entry;
    u8 *w;
    s32 place;

    clear_overlay_callback_pool();
    for (entry = D_005E9F60[kind]; *(s16 *)entry >= 0; entry += 0xC) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w[2] = kind;
        place = *(s16 *)(entry + 2);
        if ((place & 0x80) == 0) {
            *(s16 *)(w + 0x26) = D_005E9F78[place][0];
            *(s16 *)(w + 0x28) = D_005E9F78[*(s16 *)(entry + 2)][1];
        } else {
            w[0x38] = place & 0x7F;
        }
    }
    if (kind == 0) {
        spawn_room_header_widget(0x16);
    } else {
        spawn_room_header_widget(kind + 0x16);
    }
    enable_special_black_overlay_pass();
}
