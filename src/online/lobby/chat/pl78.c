/* BOTH GAMES | online > lobby > chat > pl78.c */
/* NETWK.BIN: clearing the player's move work, and reading the labels the game stores as inverted text: the map file's
 * labels here, the item labels in item_label.c; File 2 also keeps the network screens' scrolling picture strip here.
 * Not chat code: the file waits for the one-tree move.
 *
 * clr_move_work is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
 * mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/pl/pl78.c. */
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "capcom/sprite.h"
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"
#include "netwk_ext_decls.h"
#include "netwk_ext_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "netwk_ext_decls.h"
#include "pl78_decls.h"

/* The start of the map file: where its labels start. */
typedef struct {
    u8 unk0[8];
    s32 labels;                     /* from the start of the file */
} MapFileHead;

/* One of the map file's labels (0x58 bytes). */
typedef struct {
    u8 unk0;
    u8 id;                          /* the number Map_FindLabel looks for */
#ifdef VERSION_F1_US
    u8 unk2[0x26];
    s8 label[0x30];                 /* stored inverted; US File 1 reads the one 0x20 bytes further on */
#else
    u8 unk2[6];
    s8 label[0x50];                 /* stored inverted */
#endif
} MapLabel;

#define MAP_LABEL_COUNT 127

#ifdef VERSION_F2
u32 D_005E5750[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

/* Clears the work of the sets, effects, shells and items (File 2 also frees its image buffer).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00154EE0
void clr_move_work(void) {
#ifdef VERSION_F2
    free_image_buffer();
#endif
    clr_set_work();
    clear_frame_callbacks();
    clr_shell_work();
    go_to_front_end();
}

/* Copies a label the game stores with every byte inverted into dst as readable text.
   File 1 JP/US + File 2 only.
   Both games. */
void Text_DecodeInverted(s8 *src, s8 *dst) {
    s32 n = strlen((char *)src);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*src == 0) {
            break;
        }
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
}

/* Finds the map file's record with the given number among its 127 records and returns its label as readable
   text. Returns 0 when the map file is not loaded or no record has that number.
   File 1 JP/US + File 2 only.
   Both games. */
s8 *Map_FindLabel(u16 id) {
    s32 i;
    MapLabel *r;

    i = 0;
    if (D_00306648[0] == 0) {
        return 0;
    }
    r = (MapLabel *)(D_00306648[0] + ((MapFileHead *)D_00306648[0])->labels);
    id &= 0xFF;
    while (r->id != id) {
        i++;
        r++;
        if (i >= MAP_LABEL_COUNT) {
            return 0;
        }
    }
    Text_DecodeInverted(r->label, D_0068C850);
    return D_0068C850;
}

#ifdef VERSION_F2
/* Draws a 512-texel-wide strip of the current texture in the rectangle at (x, y) of size w, h, starting u texels in:
   File 1's Prim_Sprite with a moving left edge, for the network screens' scrolling background. The sprite's own u0
   and u1 are not read.
   File 2 only. */
void Prim_ScrollSprite(Sprite *s, f32 u) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 right;
    f32 sx;
    u32 c;
    u64 z;

    if (flPs2State.drawOff != 0) {
        return;
    }
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    x = 16.0f * (s->x * sx);
    y = s->y * 16;
    w = 16.0f * (s->w * sx);
    h = s->h * 16;
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x += ox;
    y += oy;
    flPS2_Mem_move16_16A((u128 *)D_005E5750, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(s->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = (s64)((s32)(16.0f * u) + 8) | ((s64)(s->v0 * 16 + 8) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000038) = z | ((s64)x | ((s64)y << 16));
    /* match: the half texel added in its own statement (in one expression 16.0 and v1 swap registers) */
    right = 16.0f * (511.0f + u);
    right += 8;
    *(u64 *)PS2_SPR(0x70000040) = (s64)right | ((s64)(s->v1 * 16 + 8) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000048) = z | ((s64)(x + w) | ((s64)(y + h) << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
}
#endif
