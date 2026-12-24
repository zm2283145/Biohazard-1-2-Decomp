/* FILE 1 ONLY | online > lobby > rooms and floors > room_list_and_entry_widgets_f1.c */
/* NETWK.BIN, File 1: the widgets built from a front end screen's table, the member list and its blinking arrow. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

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

    for (i = 0; i < 3; i++) {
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
    spawn_menu_widgets_from_table(1, 0, w + NFU(0x8D6), 3);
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
