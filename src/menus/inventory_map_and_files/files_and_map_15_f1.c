// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | menus > inventory map and files > files_and_map_15_f1.c */
/* File 1's menu sprite packets (alpha mode, texture, geometry), the backdrop sprite drawing and the item pickup
   prompt. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
#include "vu0.h"

#ifdef NON_MATCHING /* append_background_sprite: 1 word (the two operands of the add that forms the texture base are
                       swapped). To link it
                       the four builders must move here as statics. */
/* What the sprite drawn before it left behind. */
typedef struct {
    u8 pad0[0x1E];
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
} FileBgPrev;

/* The files screen background as the sprite drawer sees it (the FileBg block of mapdata.c). */
typedef struct {
    u8 pad0[0x30];
    s32 uvSlot;         /* 0x30 */
    u64 *cursor;        /* 0x34: the next free packet position */
    s32 tbp;            /* 0x38 */
    s32 cbp;            /* 0x3C */
    u8 pad40[0x84 - 0x40];
    s32 frame;          /* 0x84 */
    FileBgPrev prev;    /* 0x88 */
} FileBgDraw;

/* A sprite of the background: its screen box, its picture box and how it is blended. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    s16 u;              /* 0x08 */
    s16 v;              /* 0x0A */
    u16 tw;             /* 0x0C */
    u16 th;             /* 0x0E */
    s32 color;          /* 0x10 */
    s32 depth;          /* 0x14 */
    s8 part;            /* 0x18 */
    s8 clut;            /* 0x19 */
    u8 flipU;           /* 0x1A */
    u8 pad1B[2];
    u8 flush;           /* 0x1D */
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
    void **uvSlots;     /* 0x20 */
} FileBgSprite;

typedef struct {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

extern FileBgDraw *gFilesBackground;
extern FileBgPart D_006FF7C0[];
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];

static void write_dma_tag(u32 *p, u32 n);
#endif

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

#ifdef NON_MATCHING /* append_background_sprite: 1 word (the two operands of the add that forms the texture base are
                       swapped). To link it
                       the four builders must move here as statics. */

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value.
   File 1 only. */
static u64 *append_sprite_blend_state(u64 *p, u32 blend, s32 mode) {
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        p[2] = 3 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        p[2] = 1 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p += 4;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3400F;
        p[5] = 0x47;
        p += 6;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    }
    switch (blend) {
    case 0:
        p[0] = 0xA1 | ((u64)0x80 << 32);
        p++;
        break;
    case 1:
        p[0] = 0x68 | ((u64)0x80 << 32);
        p++;
        break;
    case 2:
        p[0] = 0x58;
        p++;
        break;
    case 3:
        p[0] = 0x44;
        p++;
        break;
    case 4:
        p[0] = 0x54;
        p++;
        break;
    case 5:
        p[0] = 0x54;
        p++;
        break;
    }
    p[0] = 0x42;
    p++;
    if (mode == 0) {
        p[0] = 0;
        p[1] = 8;
        p += 2;
    }
    return p;
}

/* Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its
   palette at cbp, optionally preceded by a texture flush; the log2 sizes are worked out from w and h.
   File 1 only. */
static u64 *append_sprite_texture_setup(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
    s32 tw;
    s32 th;
    s32 tbw;

    th = 0;
    tw = 0;
    if (w > 0x200) {
        tw = 10;
    } else {
        s32 t = w;
        for (;;) {
            t = t >> 1;
            if (t <= 1) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        h = h >> 1;
        if (h <= 1) {
            break;
        }
        th++;
    }
    if (flush == 1) {
        p[0] = 3 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p[2] = 0;
        p[3] = 0x3F;
        p += 4;
    } else {
        p[0] = 2 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p += 2;
    }
    tbw = w / 64;
    p[0] = ((u64)cbp << 37) | (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32)) | ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}

/* Appends the draw packet for one item message sprite's geometry and returns the next packet.
   File 1 only. */
static u64 *append_sprite_geometry(u64 *p, s32 *s, void **uv) {
    p[0] = 0x8001 | ((u64)0x64000000 << 32);
    p[1] = 0x535310;
    p[2] = 0x156;
    p[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 4;
    }
    p[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    p[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    p[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    p[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 8;
}

/* write_dma_tag: write DMA copy tag.
   Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command.
   File 1 only. */
static void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}

/* Appends one sprite of the files background to its draw packet: the alpha mode, the texture upload and the textured
   quad, scaled to the screen width.
   File 1 only. */
void append_background_sprite(FileBgSprite *spr) {
    FileBgDraw *bg;
    FileBgPart *part;
    FileBgPrev *prev;
    u64 *body;
    u64 *tag;
    u64 *end;
    s32 tbp;
    s32 cbp;
    s32 w;
    s32 h;
    u64 *p;
    s32 mode;
    s32 box[10];
    f32 scale;
    s32 offX;
    s32 offY;
    void **uv;

    bg = gFilesBackground;
    p = bg->cursor;
    part = &D_006FF7C0[spr->part];
    prev = &bg->prev;
    tbp = part->tbp + bg->tbp;
    w = part->w;
    h = part->h;
    cbp = bg->cbp + spr->clut;
    if (bg->frame == 0) {
        prev->blend = spr->blend;
        prev->mode = 0;
        body = (tag = append_sprite_blend_state(p, spr->blend, 0)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 0);
    } else {
        if (prev->mode == spr->mode) {
            mode = 1;
        } else if (spr->mode == 0) {
            mode = 3;
        } else {
            mode = 2;
        }
        prev->blend = spr->blend;
        prev->mode = spr->mode;
        body = (tag = append_sprite_blend_state(p, spr->blend, mode)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 1);
    }
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (0x1000 - D_00281DBC[0]) / 2;
    offY = (0x1000 - D_00281DC0[0]) / 2;
    box[0] = offX * 16 + (s32)(16.0f * ((f32)spr->x * scale));
    box[1] = (offY + spr->y) * 16;
    box[2] = box[0] + (s32)(16.0f * ((f32)spr->w * scale));
    box[3] = box[1] + spr->h * 16;
    box[4] = spr->u * 16;
    box[5] = spr->v * 16;
    box[6] = box[4] + (spr->tw - 1) * 16;
    box[7] = box[5] + spr->th * 16;
    box[8] = spr->color;
    box[9] = spr->depth;
    if (spr->flipU != 0) {
        s32 t = box[4];
        box[4] = box[6];
        box[6] = t;
    }
    uv = spr->uvSlots;
    if (uv != NULL) {
        uv += bg->uvSlot;
    }
    end = append_sprite_geometry(end, box, uv);
    write_dma_tag((u32 *)tag, (u32)((u8 *)end - (u8 *)body) >> 4);
    bg->cursor = end;
    bg->frame++;
}
#endif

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
