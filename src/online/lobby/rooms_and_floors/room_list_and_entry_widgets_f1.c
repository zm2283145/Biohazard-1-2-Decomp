/* FILE 1 ONLY | online > lobby > rooms and floors > room_list_and_entry_widgets_f1.c */
/* NETWK.BIN, File 1: the widgets built from a front end screen's table, the member list and its blinking arrow. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

extern u8 D_005E01F0[];
extern u8 D_005EE220[];
extern u8 D_005F0060[];
extern u8 D_005F10A0[];
extern u8 D_005F1310[];
extern u8 D_005F1358[];
extern u8 D_005F1368[];
extern u8 D_005F1378[];
extern u8 D_005F1388[];
extern u8 D_005F1408[];
extern u8 D_00600046[];
extern u8 D_006000BA[];
extern u8 D_0060018E[];

u32 D_005DDD20[8] = {
    0x00001201U, 0x003F0212U, (u32)D_005F1310, 0x00001202U, 0x003F01C8U, (u32)D_005EE220, 0x00000000U, 0x00000000U,
};

char D_005F1320[16] = "\214\273\215\335\202\314\216Q\211\301\220l\220\224";

char D_005F1330[32] = "\225\224\211\256\203G\203\212\203A\202\360\221I\221\360\202\265\202\304\202\255"
                      "\202\276\202\263\202\242\201B";

u32 D_005DDD40[12] = {
    0x00001000U, 0x00C001D0U, (u32)D_005F1320, 0x00001001U, 0x00D00218U, (u32)D_005F1310,
    0x00001002U, 0x01700030U, (u32)D_005F1330, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005F1350[4] = {
    0xC2897395U,
    0x00000000U,
    0xAB82F38BU,
    0x00000000U,
};

u32 D_005F1360[4] = {
    0xE892DD90U,
    0x00008692U,
    0x578FE595U,
    0x00008692U,
};

u32 D_005F1370[4] = {
    0xF5889E96U,
    0x00000000U,
    0x80835183U,
    0x00008692U,
};

u32 D_005F1380[4] = {
    0xFA954A8AU,
    0x00008692U,
    0x8F8CF08FU,
    0x00007395U,
};

char D_005F1390[16] = "\225\241\224\324\225s";

char D_005F13A0[24] = "No.  TITLE & SCENARIO";

char D_005F13B8[] = "HEADS";

char D_005F13C0[56] = "\220V\202\265\202\255\225\224\211\256\202\360\215\354\202\351\217\352\215\207"
                      "\202\315\201u\213\363\202\253\201v\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242"
                      "\201B";

u32 D_005DDD70[56] = {
    0x00021200U, 0x007401F0U,     (u32)D_005F1350, 0x00001200U, 0x007401F0U,     (u32)D_005F1358,
    0x00121200U, 0x007401F0U,     (u32)D_005F1360, 0x00151200U, 0x007401F0U,     (u32)D_005F1368,
    0x00131200U, 0x007401F0U,     (u32)D_005F1370, 0x00131200U, 0x007401F0U,     (u32)D_005F1378,
    0x00131200U, 0x007401F0U,     (u32)D_005F1380, 0x00021200U, 0x007401F0U,     (u32)D_005F1388,
    0x00021200U, 0x007401F0U,     (u32)D_005F1390, 0x00001200U, 0x00B80218U,     (u32)D_005F1310,
    0x00001200U, 0x005E0036U,     (u32)D_005F1310, 0x00041200U, 0x005E017EU,     (u32)D_005F1310,
    0x00001400U, 0x00750060U,     (u32)D_005F1310, 0x00001000U, (u32)D_005F0060, (u32)D_005F1310,
    0x00001000U, (u32)D_005E01F0, (u32)D_005F1310, 0x00151000U, 0x00430036U,     (u32)D_005F13A0,
    0x00151000U, 0x004301F0U,     (u32)D_005F13B8, 0x00001001U, 0x01780030U,     (u32)D_005F13C0,
    0x00000000U, 0x00000000U,
};

char D_005F13F8[] = "ID:";

u32 D_005F1400[8] = {
    0x003A4E48U, 0x00000000U, 0x52414843U, 0x45544341U, 0x00003A52U, 0x00000000U, 0xBE8CAD94U, 0x0020D28EU,
};

u32 D_005DDE50[20] = {
    0x00001001U,     0x0040020AU,     (u32)D_005F1310, 0x00001201U,     0x003F01C8U,
    (u32)D_005F10A0, 0x00001401U,     0x003E0038U,     (u32)D_005F10A0, 0x00001401U,
    (u32)D_00600046, (u32)D_005F13F8, 0x00001401U,     (u32)D_006000BA, (u32)D_005F1400,
    0x00001401U,     (u32)D_0060018E, (u32)D_005F1408, 0x00000000U,     0x00000000U,
};

NetListLine *D_005DDFC0[4] = {
    (NetListLine *)D_005DDD20,
    (NetListLine *)D_005DDD40,
    (NetListLine *)D_005DDD70,
    (NetListLine *)D_005DDE50,
};

NetRowSize D_005E9710[20] = {
    {0, 0},    {40, 120}, {40, 152}, {40, 184}, {40, 216}, {40, 248}, {40, 280}, {40, 312}, {40, 344}, {56, 124},
    {56, 156}, {56, 188}, {56, 220}, {56, 252}, {56, 284}, {56, 316}, {56, 348}, {0, 0},    {0, 0},    {0, 0},
};

NetTabDef D_005E97B0[13] = {
    {51, -58, 1},    {53, -26, 0},           {57, -58, 1}, {0, 0, 0},    {72, 112, 152},  {192, 232, 272},
    {312, 0, 31868}, {31872, 32638, -32128}, {135, 0, 0},  {0, 88, 144}, {200, 256, 312}, {0, 0, 0},
    {0, 0, 0},
};

char D_005FA380[16] = {
    37, 52, 100, 37, 115, 0, 0, 0, -126, 119, 37, 48, 50, 100, 0, 0,
};

/* Builds the widgets of a front end screen kind from its table (picture, place, task) and adds the screen's header.
   File 1 only. */
void Screen_BuildKindWidgets(s8 kind) {
    NetRowDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_0023B7D0[kind]; d->unk0 >= 0; d++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->unk0;
        o->task = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->x = D_005E9710[d->unk2].a;
        o->y = D_005E9710[d->unk2].b;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

void func_005AB3B0(u8 *);

/* Starts the blinking arrow widget (func_005AB3B0).
   File 1 only. */
void func_005AB360(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x39;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_005AB3B0;
    }
}

/* The blinking arrow: while the front end's flag is set it flips between two pictures every 12 frames, and plays a
   sound once when the flag came with a request for it.
   File 1 only. */
void func_005AB3B0(u8 *obj) {
    s8 *w = (s8 *)obj;
    s8 *f = (s8 *)gNetFront;

    switch (w[4]) {
    case 0:
        if (f[0x981] != 0) {
            w[4] = 1;
            w[8] = 0xC;
            w[9] = 0;
            if (f[0x983] != 0) {
                request_bank12_sound_by_event(3);
                f[0x983] = 0;
            }
        } else {
            *(s16 *)(w + 0x22) = 0x39;
        }
        break;
    case 1:
        if (f[0x981] == 0) {
            w[4] = 0;
            *(s16 *)(w + 0x22) = 0x39;
        } else if (--w[8] < 0) {
            w[9] ^= 1;
            w[8] = 0xC;
            *(s16 *)(w + 0x22) = w[9] + 0x39;
        }
        break;
    }
}

void func_005ABAB0(NetWidget *o);

/* Builds the member list's widgets: its three text widgets, the menu, the blinking arrow, the header and the chat row
   markers.
   File 1 only. */
void func_005AB9D0(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < F1_US(3, 2); i++) {     /* US File 1 has two of these, not three */
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = D_005E97B0[i].a;
        o->unk34 = D_005E97B0[i].b;
        o->unk30 = D_005E97B0[i].c;
        o->channel = i;
        o->task = func_005ABAB0;
    }
    spawn_menu_widgets_from_table(1, 0, w + NFU(0x8D6), F1_US(3, 2));
    Caption_Spawn(4, 2, w + NFU(0x8D6));
    func_005AB360();
    spawn_room_header_widget(5);
    alloc_chat_row_marker_cbs(0);
    enable_special_black_overlay_pass();
}

/* The member list's widgets: with kind 0 the floor's name and how many of its members are marked; with kind 1 the
   chat window's arrow.
   File 1 only. */
void func_005ABAB0(NetWidget *o) {
    char buf[0x50];
    NetListLine *line;
    s32 count;
    s32 marked;
    u8 kind;
    s32 i;

    switch (o->step) {
    case 0:
        o->step++;
        /* fallthrough */
    case 1:
        kind = o->channel;
        if (kind == 0) {
            line = D_005DDFC0[0];
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, D_005FA380, D_0062DB5E[0], line[0].text);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
#ifndef VERSION_F1_US
            ui_draw_set_size(line[1].size);
            ui_draw_set_color((s8)line[1].unk2);
            count = D_0062EBB0[0];
            for (i = 0, marked = 0; i < count; i++) {
                if (((u8 *)gNetFront)[i * 0x9D + 0x984] != 0) {
                    marked++;
                }
            }
            sprintf(buf, D_005FA388, marked, i);
            draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
#endif
            func_005A8650(0);
        } else if ((u8)(s32)kind == 1) {
            if (gChatFocus[0] != 0) {
                o->drawn = 0;
            } else {
                o->drawn = 1;
                o->pic = 0x35;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}
