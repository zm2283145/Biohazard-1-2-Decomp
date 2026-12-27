/* FILE 2 ONLY | menus > inventory map and files > inventory_drawing_f2.c */
/* Draws the inventory screen (File 2): draw_inventory_screen starts everything (backdrop, player tabs, lists,
   buttons, counts, virus percent); draw_item_counts and draw_item_count_digits draw the counts, draw_item_atlas_icon
   one item icon. combine_selected_items also lives here: it reacts to Item_Combine's answer for the slot and the
   selected storage slot. */
#include "common.h"
#include "inventory_screens_f2.h"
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
    u8 pad[6];
    u8 w;
    u8 h;
} AtlasEntry;

extern u8 gGamePlayerNo[];
extern s16 D_006FEDC2[];
extern volatile u8 D_00389742[];
s8 Item_Combine(u8 ia, u8 ib);
void ItemSlot_PutAway(u8 slot);
void Char_TidyItems(DrawObjFull *o);
void play_bank_sound_default(s32 id, s32 bank);
void mark_own_items_changed(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_zero(void);
s32 rescache_lookup_current(s32 id);
s32 flReloadTexture(s32 n, s32 *handles);
void flSetRenderState(s32 cmd, u32 arg);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
extern DrawObjFull gPlayers[];
extern u8 D_00720B81[];
extern u8 D_00755218[];
extern u8 D_00720B80[];
extern u8 D_00723F94[];
extern s16 D_0023B208;
s32 item_shows_count(s32 flags, u16 content);
void draw_held_item_marker(s32 n);
s32 count_sprites(UiSprite *s);
void draw_player_item_panel(s32 player, s32 slot);
void send_item_icon_packets(void);
void func_006B4C70(void);
void draw_item_message(void);
void Inventory_DrawVirusPercent(void);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);

AtlasEntry D_006FE570[66] = {
    { { 0, 0, 0, 0, 0, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0x40, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0x80, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0xC0, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0, 0x40 }, 0x38, 0x38 },
    { { 0, 0, 0, 0, 0x38, 0x40 }, 0x38, 0x38 },
    { { 0, 0, 0, 0, 0x70, 0x40 }, 0x38, 0x40 },
    { { 0, 0, 0, 0, 0xA8, 0x40 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0, 0x78 }, 0x70, 0x28 },
    { { 0, 0, 0, 0, 0, 0xA0 }, 0x70, 0x18 },
    { { 0, 0, 0, 0, 0, 0xB8 }, 0x70, 0x18 },
    { { 0, 0, 0, 0, 0, 0xD0 }, 0x50, 0x18 },
    { { 0, 0, 0, 0, 0, 0xE8 }, 0x50, 0x18 },
    { { 0, 0, 0, 0, 0x70, 0xC0 }, 0x28, 0x10 },
    { { 0, 0, 0, 0, 0x98, 0xC0 }, 0x20, 0x10 },
    { { 0, 0, 0, 0, 0x80, 0xD0 }, 0x38, 0x10 },
    { { 0, 0, 0, 0, 0x80, 0xE0 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0x80, 0xF0 }, 0x20, 0x10 },
    { { 0, 0, 0, 0, 0x50, 0xF0 }, 0x28, 0x10 },
    { { 0, 0, 0, 0, 0x50, 0xD0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x60, 0xD0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x70, 0xD0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x50, 0xE0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x60, 0xE0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x70, 0xE0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xB0, 0x90 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0xC8, 0xA0 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xD0 }, 0x20, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xE0 }, 0x40, 0x10 },
    { { 0, 0, 0, 0, 0xC8, 0xB0 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xF0 }, 0x40, 0x10 },
    { { 0, 0, 0, 0, 0xD8, 0xD0 }, 0x28, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xC0 }, 0x30, 0x10 },
    { { 3, 0, 0, 0, 0, 0 }, 0x38, 0x10 },
    { { 3, 0, 0, 0, 0, 0x20 }, 0x28, 0x10 },
    { { 3, 0, 0, 0, 0x38, 0 }, 0x28, 0x10 },
    { { 3, 0, 0, 0, 0x28, 0x20 }, 0x28, 0x10 },
    { { 3, 0, 0, 0, 0, 0x10 }, 0x68, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x40 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x40 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x40 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x50 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x50 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x50 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x60 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x60 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x60 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x70 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x70 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x70 }, 8, 0x10 },
    { { 3, 0, 0, 0, 0, 0x30 }, 0x80, 0x10 },
    { { 3, 0, 0, 0, 0, 0x40 }, 0x58, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x90 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xE0, 0x90 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0xC0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xA8, 0xF0 }, 8, 8 },
    { { 1, 0, 0, 0, 0, 0 }, 0x60, 0x60 },
    { { 1, 0, 0, 0, 0x60, 0 }, 0x10, 0x60 },
    { { 1, 0, 0, 0, 0x70, 0 }, 0x78, 0x30 },
    { { 1, 0, 0, 0, 0xE8, 0 }, 0x10, 0x30 },
    { { 1, 0, 0, 0, 0, 0x60 }, 0x80, 0x80 },
    { { 1, 0, 0, 0, 0x70, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0x80, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0x90, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0xA0, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0xB0, 0x50 }, 0x10, 0x10 },
};

UiSprite D_006FE9F0[12] = {
    { 111, 0, 0, 144, 320, 24, 24 },
    { 111, 0, 1, 474, 320, 24, 24 },
    { 113, 0, 0, 144, 392, 24, 24 },
    { 113, 0, 1, 474, 392, 24, 24 },
    { 112, 0, 0, 168, 323, 306, 91 },
    { 112, 0, 0, 145, 344, 23, 49 },
    { 112, 0, 0, 474, 344, 23, 49 },
    { 56, 0, 0, 80, 320, 96, 96 },
    { 57, 0, 0, 176, 320, 288, 96 },
    { 56, 0, 1, 464, 320, 96, 96 },
    { -1, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_006FEA80[6] = {
    { 58, 0, 0, 80, 280, 120, 45 },
    { 59, 0, 0, 200, 280, 240, 45 },
    { 58, 0, 1, 440, 280, 120, 45 },
    { 70, 0, 0, 464, 296, 28, 12 },
    { 70, 0, 0, 136, 296, 28, 12 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_006FEAD0[8] = {
    { 12, 0, 0, 200, 24, 80, 24 },
    { 13, 0, 0, 222, 28, 40, 16 },
    { 12, 0, 0, 280, 24, 80, 24 },
    { 15, 0, 0, 293, 28, 56, 16 },
    { 12, 0, 0, 360, 24, 80, 24 },
    { 14, 0, 0, 385, 28, 32, 16 },
    { 11, 0, 0, 160, 24, 80, 24 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

s16 D_006FEDC0[16] = {
    526, 126, 576, 126, 526, 176, 576, 176, 576, 240, 0, 0, 0, 0, 0, 0,
};

UiSprite D_006FEDE0[4] = {
    { 60, 0, 0, 20, 304, 128, 128 },
    { 60, 0, 0, 492, 304, 128, 128 },
    { -1, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

u32 D_0073F590[156] = {
    0x00000001U, 0x101050C0U, 0x00000001U, 0x101050D0U, 0x00000001U, 0x101050E0U, 0x00000001U, 0x101050F0U,
    0x00000001U, 0x0C1C6080U, 0x00000001U, 0x0C346C80U, 0x00000001U, 0x0C347880U, 0x00000001U, 0x0C308480U,
    0x00000001U, 0x0C289080U, 0x00000001U, 0x0C249C80U, 0x00000001U, 0x0C20A880U, 0x00000001U, 0x142860B8U,
    0x00000001U, 0x102078B8U, 0x00000001U, 0x102878D8U, 0x00000001U, 0x104888B8U, 0x00000001U, 0x104898B8U,
    0x00000001U, 0x1060A8A0U, 0x00000001U, 0x1048B8B8U, 0x00000001U, 0x1048C8B8U, 0x00000001U, 0x101060E0U,
    0x00000001U, 0x101060F0U, 0x00000001U, 0x20483070U, 0x00000001U, 0x201030B8U, 0x00000001U, 0x2050E000U,
    0x00000001U, 0x2010E050U, 0x00000001U, 0x1810E860U, 0x00000001U, 0x1818E870U, 0x00000001U, 0x1810E888U,
    0x00000001U, 0x2018D8E8U, 0x00000001U, 0x100FE098U, 0x00000001U, 0x1010E0A8U, 0x00000001U, 0x1010E0B8U,
    0x00000001U, 0x1010F098U, 0x00000001U, 0x1010F0A8U, 0x00000001U, 0x1010F0B8U, 0x00000000U, 0x1009A070U,
    0x00000000U, 0x1009A078U, 0x00000000U, 0x1009A080U, 0x00000000U, 0x1009A088U, 0x00000000U, 0x1009A090U,
    0x00000000U, 0x1009A098U, 0x00000000U, 0x1009A0A0U, 0x00000000U, 0x1008A0A8U, 0x00000000U, 0x1009A0B0U,
    0x00000000U, 0x1009A0B8U, 0x00000001U, 0x1818B880U, 0x00000001U, 0x1010B898U, 0x00000001U, 0x1818D080U,
    0x00000001U, 0x201030C8U, 0x00000001U, 0x201830D8U, 0x00000001U, 0x201030F0U, 0x00000001U, 0x1010D8C8U,
    0x00000001U, 0x1010D8D8U, 0x00000001U, 0x1010E8C8U, 0x00000001U, 0x1010E8D8U, 0x00000002U, 0x18180000U,
    0x00000002U, 0x18181800U, 0x00000002U, 0x40080038U, 0x00000002U, 0x08080018U, 0x00000002U, 0x08082818U,
    0x00000002U, 0x18180020U, 0x00000002U, 0x18181820U, 0x00000002U, 0x10103028U, 0x00000002U, 0x10283000U,
    0x00000003U, 0x10505000U, 0x00000000U, 0x1038B090U, 0x00000003U, 0x104C6000U, 0x00000000U, 0x1810B800U,
    0x00000000U, 0x1810B810U, 0x00000000U, 0x1810B860U, 0x00000000U, 0x1810A000U, 0x00000000U, 0x1810A010U,
    0x00000000U, 0x1810A060U, 0x00000001U, 0x1010C898U, 0x00000001U, 0x1010C8A8U, 0x00000000U, 0x1038E080U,
    0x00000000U, 0x1870B800U, 0x00000000U, 0x00000000U,
};

/* Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading zeros; an all-zero
   string still draws one zero. D_006FEDC0 and D_006FEDC2 hold the row's x and y per index.
   File 2 only. */
void draw_item_count_digits(s32 idx, s8 *digits) {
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
            draw_ui_sprites(&s, 1, -1);
        }
        digits++;
        s.x += 10;
    }
    if (started == 0) {
        s.x -= 10;
        s.id = 0x65;
        draw_ui_sprites(&s, 1, -1);
    }
}

/* Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells
   wide, at (x, y); mode 1 draws it fully opaque white, any other value half-transparent.
   File 2 only. */
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        flReloadTexture(1, &tex);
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
        Sprite2D_DrawTexRectScreen(&s);
    }
}

/* Combines the item in *slot with the one in the selected storage slot and reacts to Item_Combine's answer: 0 they do
   not combine (error sound), 1 a result without losing either (notifies the other players), 2 the item in the slot is
   used up, 3 the stored item is used up; puts away an item in hand that was used up and tells the other players.
   match: D_00389742 (the selected slot) is volatile: the original reads it again for each use instead of keeping the
   first read.
   File 2 only. */
void combine_selected_items(DrawObjFull *o, u8 *slot) {
    o->itemA = *slot;
    o->itemB = o->extraItems[D_00389742[0]];
    switch (Item_Combine(*slot, o->extraItems[D_00389742[0]])) {
    case 0:
        request_bank_zero_sound_event_three();
        break;
    case 1:
        play_bank_sound_default(5, 0);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        play_bank_sound_default(5, 0);
        if (*slot == o->handItem) {
            ItemSlot_PutAway(*slot);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        *slot = 0;
        o->extraItems[0x1C] = o->extraItems[D_00389742[0]];
        o->extraItems[D_00389742[0]] = 0;
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        play_bank_sound_default(5, 0);
        if (o->extraItems[D_00389742[0]] == o->handItem) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        o->extraItems[D_00389742[0]] = 0;
        if (slot != &o->extraItems[0x1C]) {
            o->extraItems[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}

/* Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected.
   File 2 only. */
void draw_inventory_screen(void) {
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
                s.id += D_00720B80[gGamePlayerNo[0] + 0x49];
                e = &D_006FE570[s.id];
                *pw = e->w;
                *ph = e->h;
                draw_ui_sprites(&s, 1, 0x80FFFFFF);
            } else {
                draw_ui_sprites(&s, 1, -1);
            }
        }
        draw_ui_sprites(
            D_006FE9F0, count_sprites(D_006FE9F0), -1);
        q = D_006FEAD0;
        n = count_sprites(q) - 1;
        draw_ui_sprites(q, n, -1);
        q += n;
        s = *q;
        s.x = D_0023B208;
        draw_ui_sprites(&s, 1, -1);
        draw_ui_sprites(D_006FEDE0, 1, -1);
        for (i = 0; i < 4; i++) {
            if (D_0023BFBC->players[i] != 0xFF) {
                draw_player_item_panel(D_0023BFBC->players[i], i);
            }
        }
        draw_item_action_buttons();
        send_item_icon_packets();
        draw_item_counts(gGamePlayerNo[0]);
        func_006B4C70();
        draw_item_message();
        Inventory_DrawVirusPercent();
        if (D_00723F94[0] != 0) {
            draw_item_screen_item_model();
        }
    }
}

/* Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot),
   marking the slot of the item in hand. With the selection mode on it draws the grouped counts instead.
   File 2 only. */
void draw_item_counts(s32 player) {
    InvCell *c;
    s32 i;
    DrawObjFull *o;
    s32 j;
    s32 n;
    s32 held;
    u8 buf[0x10];

    if (player == gGamePlayerNo[0]) {
        o = &gPlayers[player];
        if (D_00720B81[0] == 0) {
            c = (InvCell *)((u8 *)D_0023BFBC + player * 0x720 + 0x20);
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (c->present != 0) {
                    if (item_shows_count(c->flags, c->content) == 1) {
                        sprintf(buf, D_00755218, c->count);
                        draw_item_count_digits(i, (s8 *)buf);
                    }
                    held = o->handItem;
                if (held != 0 && c->id == (u8)held) {
                        draw_held_item_marker(i);
                    }
                }
            }
            c = (InvCell *)((u8 *)D_0023BFBC + 0x1D38);
            if (c->present != 0) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_00755218, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        } else {
            c = (InvCell *)((u8 *)D_0023BFBC + 0x1D38);
            c++;
            if (o->character == 7) {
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
                        draw_item_count_digits(j, (s8 *)buf);
                    }
                    j++;
                    n = 0;
                } while (j < 3);
                return;
            }
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_00755218, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        }
    }
}
