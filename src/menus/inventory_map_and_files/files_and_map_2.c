/* BOTH GAMES | menus > inventory map and files > files_and_map_2.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "item_msg_bg.h"

extern s32 D_00720AA0[];
extern s32 D_00720AB8[];
extern s32 D_00720B04[];
extern s32 D_00720B08[];
extern u8 D_00720B81[];
s32 find_map_view_containing_room_with_height_layer_admission_candidate(u8 room, s32 y);

/* An item icon's texture. */
typedef struct {
    u8 unk0[0x10];
    s32 stride; /* 0x10 */
    u8 unk14[4];
    u8 *pixels; /* 0x18 */
} IconTex;

typedef struct {
    u8 pad0[0x14];
    u8 cur;
    u8 pad15[0x37 - 0x15];
    u8 curId;
    u8 pad38[0x58 - 0x38];
    u8 ids[0x10];
} MapViews;

extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern MapViews *D_0023BFB8;

/* The item message window's background (its picture scrolls by scroll, a 0x200 wide wrap). */
typedef struct {
    u8 unk0[0x78];
    s32 scroll;     /* 0x78 */
} ItemMsgBg;

/* A file icon: the 128 by 128 texture of a save slot. */
typedef struct {
    u8 padC4[0xC4];
    u32 tbp;            /* 0xC4: GS address of the texture */
    s32 cbp;            /* 0xC8: GS address of the first palette */
} FileIcon;

extern s32 D_00281DBC[];    /* screen width */
extern s32 D_00281DC0[];    /* screen height */

/* match: declared without a prototype, as the original callers see it (the arguments are passed as plain ints). */
u32 *append_gs_image_upload_dma_packet();

/* The files screen's background (the same block as FileBg in mapdata.c). */
typedef struct {
    u8 pad0[0x1C];
    u32 *clut;          /* 0x1C: the palettes after the image */
    u8 pad20[0x84 - 0x20];
    s32 sparkFrame;     /* 0x84 */
    u8 pad88[0x58C - 0x88];
    s32 tintSteps;      /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;     /* 0x590 */
} FileBgTint;

extern FileBgTint *D_0023BFD4;
extern u32 D_006FFC00[];    /* the tint colour per virus level */

s32 Player_GetVirusLevel(s32 player);

/* The room's doors (door%03d.dat). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;
extern DoorData D_00720990;
extern char D_0070DA80[];   /* "data\rom\scene\item_msg\door%03d.dat" */
extern char D_0070DAA8[];   /* "door%03d.dat" */
s32 sprintf(char *buf, const char *fmt, ...);

/* D_00720BE0 as the inventory sees it (pools.c and mapdata.c have the other views): two small tables, then the
   transient message and the frames left to show it. */
typedef struct {
    u8 pad0[0x3048];
    u8 a[12];
    s16 b[6];
    u8 pad3060[0x3300 - 0x3060];
    s32 timer;
    char text[1];
} InvScreen;

extern u8 D_00720B8C[];
extern u8 D_00720B92[];
extern u8 D_00720BA0[];
extern u8 D_00720BA2[];
extern u8 D_00720BA3[];
extern u8 D_00720BE2[];
extern u8 D_00723F9A[];
extern InvScreen D_00720BE0;
extern s32 D_00723EE0[];
extern s16 D_0023B218;
extern s16 D_0023B21A;

void request_bank_zero_sound_event_two(void);
void func_006B4400(s32 a, s32 x, s32 y, u8 *cell, s32 e, s32 mode);
void set_active_font_draw_order_word78(s32 a);
void set_font_line_and_advance_size(s32 a);
void set_active_font_packed_rgba(u32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);
extern u8 D_00720BE1[];
extern u8 D_00720BE5[];
extern u8 D_00389744[];

/* A record of D_00724030 (8 bytes): its top bit marks it in use, then an id and three halfwords. */
typedef struct {
    u8 flags;
    u8 id;
    s16 a;
    s16 b;
    s16 c;
} PositionRecord;

extern u8 D_00723F95[];
extern u8 D_00723F9E[];
extern u8 D_006FF560[];
extern PositionRecord D_00724030[];

void registered_ui_render_callback_acquire(void);
void unregister_render_callback(void *fn);
s32 count_cbyte_ui_descriptors(u8 *d);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(u8 *d, s32 n, s32 x);
void flSetRenderState(s32 a, s32 b);
void func_006B60E0(void);
void func_006B8670(void);
void func_006B66F0(void);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);

/* Sets the item message cache control word, or zero when the cache is not allocated. */
void set_item_message_cache_control_word_when_allocated_candidate(s32 v) {
    if (D_00720AB8[0] == 0) {
        v = 0;
    }
    D_00720AA0[0] = v;
}

/* Sets the palette the item message's packet uses. */
void set_item_message_packet_palette_selection_candidate(s32 v) {
    D_00720B04[0] = v;
}

/* Sets the colour the item message's packet uses. */
void set_item_message_packet_rgba_word_candidate(s32 v) {
    D_00720B08[0] = v;
}

/* The pixel row y of an item icon's picture. */
u8 *address_item_icon_pixels_by_texture_stride(IconTex *tex, s32 y) {
    return tex->pixels + tex->stride * y;
}

/* Finds the map view that shows the NPC's room at its height. */
void find_map_view_for_actor_room_and_rounded_height_candidate(Npc *n) {
    find_map_view_containing_room_with_height_layer_admission_candidate(*(u8 *)&n->unk1E2, (s32)n->unk38[1]);
}

/* Returns the index of the next map view that is set and differs from the current one, or -1. */
s32 find_next_map_view(void) {
    s32 idx;
    s32 i;
    u8 *curId;
    MapViews *m;

    m = D_0023BFB8;
    idx = m->cur;
    curId = &m->curId;
    for (i = 0; i < 16; i++) {
        idx++;
        if (idx >= 0x10) {
            idx -= 0x10;
        }
        if (m->ids[idx] != *curId && m->ids[idx] != 0xFF) {
            return idx;
        }
    }
    return -1;
}

/* Writes the scrolling texture coordinates of the item message background. */
void write_item_message_background_uv_scroll(Thing *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = FIELD(t, s32, 0x78);
    a = 0;
    b = 0x200;
    u2 = u + 0x200;
    if (D_00281DB4[0] == 0) {
        a >>= 1;
        b >>= 1;
    }
    out[0] = (s64)u | ((s64)a << 16);
    out[2] = (s64)u2 | ((s64)b << 16);
}

/* Scrolls the item message background by 16 and wraps it at 0x200. */
void advance_item_message_background_uv(ItemMsgBg *o) {
    o->scroll += 0x10;
    if (o->scroll > 0x200) {
        o->scroll -= 0x200;
    }
}

/* Builds the packet that uploads a file icon's 128 by 128 texture and draws it; clutIndex picks the palette. */
u32 *build_file_icon_packet(FileIcon *icon, u32 *p, u32 src, s32 clutIndex) {
    s32 i;
    s32 offsetY;
    s32 x;
    s32 y;
    s32 offsetX;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 cbp;
    s32 screenWidth;
    u32 height;
    u32 width;
    f32 scale;
    f32 sprX;
    f32 sprW;

    p = append_gs_image_upload_dma_packet(p, src, icon->tbp, 2, 0x13, 0, 0, 0x80, 0x80);
    screenWidth = D_00281DBC[0];
    offsetY = VER(0xB80, 0x980);
    x = ((0x1000 - screenWidth) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = 0x800;
    scale = (f32)screenWidth / 640.0f;
    sprX = 256.0f * scale;
    sprW = 128.0f * scale;
    offsetX = (s32)(16.0f * sprX);
    width = (u32)(16.0f * sprW);
    if (D_00281DB4[0] == 0) {
        offsetY >>= 1;
        height >>= 1;
    }
    cbp = icon->cbp;
    x0 = x + offsetX;
    y0 = y + offsetY;
    x1 = x0 + width;
    y1 = y0 + height;
    for (i = 0; i < clutIndex; i++, cbp += 4) {
    }
    /* DMA tag and VIF DIRECT code */
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    /* GIF tag: three A+D writes (TEXFLUSH, TEX0_1, TEX1_1) */
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->tbp | ((((u64)0xDD30 << 16) | 0x8000) | ((u64)5 << 32))) | ((u64)(u32)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    /* GIF tag: one sprite given as PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = ((u64)0x8040 << 16) | 0x4040;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)-16 << 32);
    ((u64 *)p)[16] = 0x07F807F8;
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)-16 << 32);
    return p + 36;
}

/* Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command. */
void patch_guest_dma(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}

/* Sets the tint for the local player's virus level and recolours the palette only when the tint steps changed. */
void func_006AA8A0(void) {
    FileBgTint *bg;
    s32 before;
    s32 level;
    u32 *clut;
    u32 *tint;
    s32 i;

    bg = D_0023BFD4;
    before = bg->tintSteps;
    level = Player_GetVirusLevel(D_0048BF7D[0]);
    switch (level) {
    case 3:
        bg->tintSteps = 0x20;
        break;
    case 2:
        bg->tintSteps = 0x18;
        break;
    case 1:
        bg->tintSteps = 0x10;
        break;
    case 0:
        bg->tintSteps = 4;
        break;
    }
    bg->virusLevel = level;
    tint = &D_006FFC00[level];
    if (bg->tintSteps != before) {
        clut = bg->clut;
        clut += 0x21;
        for (i = 1; i < 16; i++) {
            *clut = (*clut & 0xFF000000) | (*tint & 0xFFFFFF);
            clut++;
        }
    }
}

/* Sets the background's tint steps and colour for the local player's virus level and restarts the sparks' count. */
void func_006AA980(void) {
    FileBgTint *bg;
    s32 level;
    s32 i;
    u32 *clut;
    u32 *tint;

    bg = D_0023BFD4;
    bg->sparkFrame = 0;
    level = Player_GetVirusLevel(D_0048BF7D[0]);
    switch (level) {
    case 3:
        bg->tintSteps = 0x20;
        break;
    case 2:
        bg->tintSteps = 0x18;
        break;
    case 1:
        bg->tintSteps = 0x10;
        break;
    case 0:
        bg->tintSteps = 4;
        break;
    }
    bg->virusLevel = level;
    tint = &D_006FFC00[level];
    clut = bg->clut;
    clut += 0x21;
    for (i = 1; i < 16; i++) {
        *clut = (*clut & 0xFF000000) | (*tint & 0xFFFFFF);
        clut++;
    }
}

/* Loads the scenario's door file (door%03d.dat, by D_00306590.scenario) into D_00306590.door and makes its offsets
   pointers. */
void load_scenario_door_records_and_initialize_admission_bytes_candidate(void) {
    char name[0x100];
    DoorData *d;
    u8 *buf;
    s32 size;

    if (D_00306590.door == NULL) {
        return;
    }
    memset(D_00306590.door, 0, 0x4000);
    memset(&D_00720990, 0, sizeof(D_00720990));
    D_00720990.buf = D_00306590.door;
    d = &D_00720990;
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_0070DA80, D_00306590.scenario);
        size = gfx_decode_image_dispatch(name, D_00720990.buf, 1, 0);
    } else {
        sprintf(name, D_0070DAA8, D_00306590.scenario);
        size = read_room_file(name, D_00720990.buf);
    }
    d->size = size;
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* Clears three bytes and three halfwords of the screen state; when `reset` is 0 it first turns byte 0x303B of
   D_0023BFBC from 3 into 2 and anything else into 0. */
void func_006AE370(s32 reset) {
    s32 i;
    u8 *p;

    if (reset == 0) {
        p = D_0023BFBC + 0x303B;
        if (*p == 3) {
            *p = 2;
        } else {
            *p = 0;
        }
    }
    for (i = 2; i >= 0; i--) {
        D_00720BE0.a[i] = 0;
        D_00720BE0.b[i] = 0;
    }
}

/* Calls func_006AE420 in mode 3 for our player, with the argument in the upper half. */
void func_006AE910(s32 a) {
    func_006AE420((a << 16) | 3, D_0048BF7D[0]);
}

/* Ends the inventory screen's selection mode. */
void clear_inventory_ui_selection_flag_candidate(void) {
    D_00720B81[0] = 0;
}

/* Resets the inventory screen's state and plays a menu sound. */
void func_006B1C60(void) {
    D_00389740[0] = 0;
    D_00723F9A[0] = 0;
    D_00720BA2[0] = 1;
    D_00720BA3[0] = 0;
    D_00720B8C[0] = 0;
    D_00720B92[0] = 0;
    D_00720BA0[0] = 0;
    D_00720BE2[0] = 0;
    request_bank_zero_sound_event_two();
}

/* Draws the icon of the first extra storage cell when the character is ours and no selection is being made. */
void draw_local_extra_storage_icon(DrawObjFull *o) {
    if (D_00720B81[0] == 0 && o->kind == D_0048BF7D[0]) {
        func_006B4400(0, D_0023B218, D_0023B21A, D_0023BFBC + 0x1D38, 0, 1);
    }
}

/* Tells whether the inventory screen is in its main mode with all its flags set. */
s32 test_inventory_primary_modal_action(void) {
    if (D_00720BE1[0] != 1) {
        return 0;
    }
    if (D_00720BE2[0] != 1) {
        return 0;
    }
    if (D_00389744[0] != 1) {
        return 0;
    }
    return D_00720BE5[0] == 0x10;
}

/* Whether a content id is one of the numeric ones the detail view takes (ranges and singles). */
s32 test_numeric_inventory_content_subset(s32 id) {
    if (id >= 0x198 && id < 0x19B) {
        return 1;
    }
    if (id - 0x136 <= 1U || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    if (id >= VER(0x9C, 0x9B) && id < 0xA0) {
        return 1;
    }
    if (id == 0x72) {
        return 1;
    }
    if (id == 0x1D) {
        return 1;
    }
    return id == 0x1C;
}

/* Draws the inventory screen's temporary message and clears it when its time runs out. */
void draw_and_count_down_inventory_transient(void) {
    InvScreen *m = &D_00720BE0;

    if (D_00723EE0[0] != 0) {
        set_active_font_draw_order_word78(-2);
        set_font_line_and_advance_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x9A, 0x172);
        draw_text_at_cursor(m->text);
        m->timer--;
        if (m->timer == 0) {
            m->text[0] = 0;
        }
    }
}

/* Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows. */
void func_006B92B0(void) {
    s32 n = count_cbyte_ui_descriptors(D_006FF560);

    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_006FF560, n, -1);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}

/* Draws the inventory page the screen is on and its border rectangles. */
void func_006B9300(void) {
    switch (D_00723F9E[0]) {
    case 0:
        func_006B60E0();
        break;
    case 1:
        func_006B8670();
        break;
    case 2:
        func_006B66F0();
        break;
    }
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}

/* Removes the interface page's draw callback when it is registered and clears the flag. */
void disable_shared_ui_render_callback_when_registered_flag_one_candidate(void) {
    if (D_00723F95[0] == 1) {
        D_00723F95[0] = 0;
        unregister_render_callback(registered_ui_render_callback_acquire);
    }
}

/* Removes the first position record with the given id from the list of 64 and shifts the rest up. */
void remove_first_position_record_id(s32 id) {
    PositionRecord *dst;
    PositionRecord *src;
    s32 i;

    for (i = 0, dst = D_00724030; i < 64; i++, dst++) {
        if ((dst->flags & 0x80) && dst->id == id) {
            dst->flags &= 0x7F;
            break;
        }
    }
    for (src = dst + 1; i < 63; i++, src++, dst++) {
        *dst = *src;
    }
}

/* Scrolls and draws the item-message or file-screen background packet, submits it to VIF1, and flips its buffer. */
void ItemMsg_StepBackground(s32 onlySpark) {
    ItemMsgBgDraw *bg = (ItemMsgBgDraw *)D_0023BFD4;
    s32 i;
    u8 (*spr)[36];
    u64 *uv;
    s32 v0;
    s32 v1;
    u32 *p;

    if (bg != NULL) {
        if (D_003065D5[0] != 1) {
            D_00720AA0[0] = 0;
        } else {
            if (D_00720AA0[0] != 0) {
                if (onlySpark == 1) {
                    return;
                }
            }
            if (onlySpark == 1) {
                func_006AAE20();
            } else {
                bg->scroll -= 2;
                if (bg->scroll < 0) {
                    bg->scroll += 0x800;
                }
                for (i = 0, spr = D_006FF860; i < 4; i++, spr++) {
                    func_006A9E20((FileBgSprite *)spr);
                }
                uv = bg->uv[bg->side];
                if (uv != NULL) {
                    v0 = bg->scroll;
                    v1 = v0 + 0x1800;
                    if (D_00281DB4[0] == 0) {
                        v0 >>= 1;
                        v1 >>= 1;
                    }
                    uv[0] = (s64)v0 << 16;
                    uv[2] = ((s64)v1 << 16) | 0x1800;
                }
                if (D_00720BE4[0] == 1) {
                    switch (D_00723F9E[0]) {
                    case 0:
                        func_006AA210(onlySpark);
                        func_006AAE20();
                        break;
                    case 1:
                    case 2:
                        break;
                    }
                    func_006AA100();
                    advance_item_message_background_uv((ItemMsgBg *)bg);
                }
            }
            if (bg->count != 0) {
                func_006A9E20((FileBgSprite *)D_006FFB40);
                p = bg->cur;
                p[0] = 0xF0000000;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
                flPS2DmaAddQueue(bg->tag[bg->side] & 0x0FFFFFFF, (DmaQueue *)flPs2VIF1Control);
            }
        }
        bg->side ^= 1;
        bg->cur = bg->buf[bg->side];
        bg->count = 0;
    }
}
