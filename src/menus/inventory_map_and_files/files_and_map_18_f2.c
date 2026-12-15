/* FILE 2 ONLY | menus > inventory map and files > files_and_map_18_f2.c */
/* GAME.BIN, File 2: draws the inventory screen and combines its items. */
#include "common.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "object.h"
#include "sprite2d.h"

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

typedef struct {
    u8 present;
    u8 id;
    u16 content;
    s16 count;
    u8 pad6[0x48 - 6];
    s32 flags;
    u8 pad4C[0x98 - 0x4C];
} InvCell;

typedef struct {
    u8 pad[6];
    u8 w;
    u8 h;
} AtlasEntry;

extern u8 D_0048BF7D[];
extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
extern volatile u8 D_0038AE32[];
s8 Item_Combine(u8 ia, u8 ib);
void ItemSlot_PutAway(u8 slot);
void Char_TidyItems(DrawObjFull *o);
void DemoCameraRequest(s32 id, s32 bank);
void mark_selected_actor_context_notification(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_zero(void);
s32 rescache_lookup_current(s32 id);
void admit_texture_palette_residency(s32 n, s32 *handles);
void flSetRenderState(s32 cmd, u32 arg);
s32 emit_textured_sprite_from_desc(Sprite2D *s);
extern DrawObjFull D_00476DD0[];
extern u8 D_00720B81[];
extern u8 D_00755218[];
extern UiSprite D_006FEA80[];
extern UiSprite D_006FE9F0[];
extern UiSprite D_006FEAD0[];
extern UiSprite D_006FEDE0[];
extern AtlasEntry D_006FE570[];
extern u8 D_00720B80[];
extern u8 D_00723F94[];
extern s16 D_0023B208;
s32 test_item_detail_shown(s32 flags, u16 content);
void func_006B5440(s32 n);
s32 count_cbyte_ui_descriptors(UiSprite *s);
void func_006B5B60(s32 player, s32 slot);
void draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate(void);
void enqueue_item_icon_map_packets(void);
void func_006B4C70(void);
void draw_and_count_down_inventory_transient(void);
void func_006B7020(void);
void func_006B6F00(void);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiSprite *s, s32 n, u32 color);
void func_006B54B0(s32 player);

/* Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading
   zeros; an all-zero string still draws one zero. D_006FEDC0 and D_006FEDC2 hold the row's x and y
   per index. */
void func_006B5330(s32 idx, s8 *digits) {
    UiSprite s;
    s32 started;

    s.id = 0x65;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDC0[idx * 2];
    s.y = D_006FEDC2[idx * 2];
    started = 0;
    s.w = 10;
    s.h = 16;
    while (*digits != 0) {
        if (started != 0 || *digits != 0x30) {
            started = 1;
            s.id = (s8)(s32)*digits + 0x35;
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
        }
        digits++;
        s.x += 10;
    }
    if (started == 0) {
        s.x -= 10;
        s.id = 0x65;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
    }
}

/* Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells
   wide, at (x, y); mode 1 draws it fully opaque white, any other value half-transparent. */
void func_006B42E0(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        if (mode == 1) {
            s.color = -1;
        } else {
            s.color = 0x80FFFFFF;
        }
        s.x = x;
        s.y = y;
        s.w = n * 0x30;
        s.h = 0x30;
        s.u0 = (id % 5) * 0x30;
        s.v0 = (id / 5) * 0x30;
        s.u1 = s.u0 + 0x30;
        s.v1 = s.v0 + 0x30;
        emit_textured_sprite_from_desc(&s);
    }
}

/* Combines the item in *slot with the one in the selected storage slot and answers the result: 0 nothing, 1 both stay,
   2 the first is gone, 3 the second is gone; puts away an item in hand that was used up and tells the other players.
   match: D_0038AE32 (the selected slot) is volatile: the original reads it again for each use instead of keeping the
   first read. */
void func_006B3000(DrawObjFull *o, u8 *slot) {
    o->unkDA2 = *slot;
    o->unkDA3 = o->unkC88[D_0038AE32[0]];
    switch (Item_Combine(*slot, o->unkC88[D_0038AE32[0]])) {
    case 0:
        request_bank_zero_sound_event_three();
        break;
    case 1:
        DemoCameraRequest(5, 0);
        mark_selected_actor_context_notification(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        DemoCameraRequest(5, 0);
        if (*slot == o->unkC7C) {
            ItemSlot_PutAway(*slot);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        *slot = 0;
        o->unkC88[0x1C] = o->unkC88[D_0038AE32[0]];
        o->unkC88[D_0038AE32[0]] = 0;
        Char_TidyItems(o);
        mark_selected_actor_context_notification(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        DemoCameraRequest(5, 0);
        if (o->unkC88[D_0038AE32[0]] == o->unkC7C) {
            ItemSlot_PutAway(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        o->unkC88[D_0038AE32[0]] = 0;
        if (slot != &o->unkC88[0x1C]) {
            o->unkC88[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_selected_actor_context_notification(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}

/* Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected. */
void func_006B60E0(void) {
    UiSprite s;
    s32 i;
    UiSprite *p;
    s16 *pw;
    s16 *ph;
    AtlasEntry *e;
    s32 n;
    UiSprite *q;

    if (D_0023BFBC->sel != 0xFF) {
        p = D_006FEA80;
        i = 0;
        pw = &s.w;
        ph = &s.h;
        for (; i < 5; i++) {
            s = *p++;
            if (i == 3 || i == 4) {
                s.id += D_00720B80[D_0048BF7D[0] + 0x49];
                e = &D_006FE570[s.id];
                *pw = e->w;
                *ph = e->h;
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, 0x80FFFFFF);
            } else {
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
            }
        }
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(
            D_006FE9F0, count_cbyte_ui_descriptors(D_006FE9F0), -1);
        q = D_006FEAD0;
        n = count_cbyte_ui_descriptors(q) - 1;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(q, n, -1);
        q += n;
        s = *q;
        s.x = D_0023B208;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_006FEDE0, 1, -1);
        for (i = 0; i < 4; i++) {
            if (D_0023BFBC->players[i] != 0xFF) {
                func_006B5B60(D_0023BFBC->players[i], i);
            }
        }
        draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate();
        enqueue_item_icon_map_packets();
        func_006B54B0(D_0048BF7D[0]);
        func_006B4C70();
        draw_and_count_down_inventory_transient();
        func_006B7020();
        if (D_00723F94[0] != 0) {
            func_006B6F00();
        }
    }
}

/* Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot),
   marking the slot of the item in hand. With the selection mode on it draws the grouped counts instead. */
void func_006B54B0(s32 player) {
    InvCell *c;
    s32 i;
    DrawObjFull *o;
    s32 j;
    s32 n;
    s32 held;
    u8 buf[0x10];

    if (player == D_0048BF7D[0]) {
        o = &D_00476DD0[player];
        if (D_00720B81[0] == 0) {
            c = (InvCell *)((u8 *)D_0023BFBC + player * 0x720 + 0x20);
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (c->present != 0) {
                    if (test_item_detail_shown(c->flags, c->content) == 1) {
                        sprintf(buf, D_00755218, c->count);
                        func_006B5330(i, (s8 *)buf);
                    }
                    held = o->unkC7C;
                if (held != 0 && c->id == (u8)held) {
                        func_006B5440(i);
                    }
                }
            }
            c = (InvCell *)((u8 *)D_0023BFBC + 0x1D38);
            if (c->present != 0) {
                if (test_item_detail_shown(c->flags, c->content) == 1) {
                    sprintf(buf, D_00755218, c->count);
                    func_006B5330(i, (s8 *)buf);
                }
                held = o->unkC7C;
                if (held != 0 && c->id == (u8)held) {
                    func_006B5440(i);
                }
            }
        } else {
            c = (InvCell *)((u8 *)D_0023BFBC + 0x1D38);
            c++;
            if (o->unkB98 == 7) {
                j = 0;
                n = 0;
                do {
                    for (i = 0; i < 9; i++, c++) {
                        if (c->present != 0) {
                            n++;
                        }
                    }
                    if (n != 0) {
                        sprintf(buf, D_00755218, n);
                        func_006B5330(j, (s8 *)buf);
                    }
                    j++;
                    n = 0;
                } while (j < 3);
                return;
            }
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (test_item_detail_shown(c->flags, c->content) == 1) {
                    sprintf(buf, D_00755218, c->count);
                    func_006B5330(i, (s8 *)buf);
                }
                held = o->unkC7C;
                if (held != 0 && c->id == (u8)held) {
                    func_006B5440(i);
                }
            }
        }
    }
}
