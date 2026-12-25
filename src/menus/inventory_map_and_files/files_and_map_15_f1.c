// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | menus > inventory map and files > files_and_map_15_f1.c */
/* File 1's item pickup prompt and item preview model setup. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
#include "vu0.h"

/* The model slot that shows an item: its place, scale and turn, and a matrix per bone. */
typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    u8 pad3;
    s8 mode;
    u8 pad5[0x18 - 5];
    s32 unk18;
    u8 pad1C[0x30 - 0x1C];
    s8 on[6];
    u16 id;
    u8 pad38[0x40 - 0x38];
    Mat44 bone[6];
    Mat44 base;
    f32 unk200;
    f32 unk204;
    f32 unk208;
    u8 pad20C[0x21C - 0x20C];
    s16 unk21C;
    s16 unk21E;
    s16 unk220;
    u8 pad222[0x22C - 0x222];
    f32 unk22C;
    f32 unk230;
    f32 unk234;
    s16 unk238;
    u8 pad23A[0x23C - 0x23A];
    s32 unk23C;
    u8 pad240[2];
    s16 root;
} ModelSlotObj;

/* An item to show: its content id. */
typedef struct {
    u8 pad0[2];
    u16 id;
} ItemRef;

extern RoomObjModel D_0039A3D0;
extern f32 D_00239D30;
extern f32 D_00239D3C;
extern u8 D_0048C014[];
extern u8 D_0048C015[];
extern u8 D_00389740[];
extern u16 D_00723EA0[];

f32 get_content_property_zero_scaled(u16 id);
u16 get_content_property_unsigned_half_two(u16 id);
u16 get_content_property_unsigned_half_four(u16 id);
f32 get_content_property_signed_half_six(u16 id);
s16 func_00342450(s16 id);
void func_005C3950(DrawObjFull *o, s32 a);
void play_bank_sound_default(s32 id, s32 bank);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void Item_TakeConfirmed(DrawObjFull *o, u8 item);

/* The item pickup prompt. Mode 0 returns 1 when the player cancels it (cancel pressed, and confirm not), and 0 otherwise.
   Mode 1 gives the player the chosen item through the pickup route, clears the pending pickup and ends the prompt.
   File 1 only. */
s32 update_item_prompt(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        func_005C3950(o, 0);
        if (D_0048C014[0] < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & 0x20)) {
                if (flags & 0x10) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    return 1;
                }
                return 0;
            }
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            return 1;
        }
        break;
    case 1:
        if (D_0048C015[0] == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
        picked = o->items[D_00389740[0]];
        item = picked;
        Item_TakeConfirmed(o, picked);
        if (item != 0 && item == o->items[D_00389740[0]]) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, item);
        }
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
        D_0048C014[0] = 0;
        return 1;
    }
    return 0;
}

/* Sets up the model slot that shows an item: its bone matrices, scale, tilt and turn from the item's properties.
   File 1 only. */
void setup_item_preview_model(ModelSlotObj *o, ItemRef *item, s8 mode) {
    Mat44 m;
    u16 id;
    s32 rx;
    s32 rz;
    f32 scale;
    f32 yoff;
    s16 i;

    id = item->id;
    scale = get_content_property_zero_scaled(id);
    rx = get_content_property_unsigned_half_two(id);
    rz = get_content_property_unsigned_half_four(id);
    yoff = get_content_property_signed_half_six(id);
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk2 = 8;
    o->id = id;
    o->mode = mode;
    o->unk18 = 0;
    o->unk238 = 0xFF;
    flmatInit((f32 *)&o->base);
    o->root = func_00342450(id);
    o->unk23C = 0;
    for (i = 0; i < D_0039A3D0.count[o->root]; i++) {
        o->on[i] = 1;
        o->bone[i] = D_0039A3D0.world[o->root][i];
    }
    Mat_ScaleAll((f32 *)&o->base, scale);
    flmatRotXZY33((f32 *)&o->base, (D_00239D30 * (f32)(s32)(u16)rx) / 65536.0f, 0.0f,
                  (D_00239D30 * (f32)(s32)(u16)rz) / 65536.0f);
    flmatInit((f32 *)&m);
    flmatRotY33(&m, (D_00239D30 * (f32)(s32)D_0023BFBC->unk6) / 65536.0f);
    flmatMul33_2((f32 *)&o->base, (f32 *)&m);
    o->unk200 = D_00239D3C;
    o->unk204 = -27.0f + yoff;
    o->unk208 = -100.0f;
    o->unk220 = 0;
    o->unk21E = 0;
    o->unk21C = 0;
    o->unk234 = 1.0f;
    o->unk230 = 1.0f;
    o->unk22C = 1.0f;
}
