/* BOTH GAMES | menus > inventory map and files > files_and_map_2.c */
/* The menu's icon drawing switches and palette settings, the floor lookup for NPCs, the scrolling backdrop and the
   file icon packet, the virus tint, the position records of the other players and the menu pages' draw entry points.
   Several of these have a File 2 twin in the *_f2.c files of this folder. */

#include "common.h"
#include "menu_ver.h"
#include "ver.h"
#include "gamedecl.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"

extern s32 gMapScreen[];
extern s32 D_00720AB8[];
extern u8 D_00720B81[];
s32 find_floor_of_room(u8 room, s32 y);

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
extern MapViews *gMapDefinition;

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

extern FilesBackground *gFilesBackground;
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
extern DoorData gMapData;
extern char D_0070DA80[];   /* "data\rom\scene\item_msg\door%03d.dat" */
extern char D_0070DAA8[];   /* "door%03d.dat" */
s32 sprintf(char *buf, const char *fmt, ...);

/* D_00720BE0 as the inventory sees it (pools.c and mapdata.c have the other views): two small tables, then the
   transient message and the frames left to show it. */
typedef struct {
    u8 pad0[MENU_AT(0x3048)];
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
void draw_item_icon_entry(s32 a, s32 x, s32 y, u8 *cell, s32 e, s32 mode);
void set_active_font_draw_order(s32 a);
void set_font_square_size(s32 a);
void set_active_font_packed_rgba(u32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);
extern u8 D_00720BE1[];
extern u8 D_00720BE5[];
extern u8 D_00389744[];

/* A record of gPositionRecords (8 bytes): its top bit marks it in use, then an id and three halfwords. */
typedef struct {
    u8 flags;
    u8 id;
    s16 a;
    s16 b;
    s16 c;
} PositionRecord;

extern u8 D_00723F95[];
extern u8 D_00723F9E[];
extern PositionRecord gPositionRecords[];

void draw_menu_page(void);
void unregister_render_callback(void *fn);
s32 count_sprites();
void draw_ui_sprites(u8 *d, s32 n, s32 x);
void flSetRenderState(s32 cmd, u32 arg);
void draw_inventory_screen(void);
void draw_special_item_list_page(void);
void draw_file_reader_page(void);
void draw_menu_border(void);

#ifdef VERSION_F2
u8 D_006FF560[272] = {
    0x7E, 0, 0, 0, 0x40, 0, 0x48, 0, 0x18, 0, 0x18, 0, 0x7E, 0,    0, 1, 0x28, 2, 0x48, 0, 0x18, 0, 0x18, 0,
    0x7F, 0, 0, 0, 0x40, 0, 0x60, 1, 0x18, 0, 0x18, 0, 0x7F, 0,    0, 1, 0x28, 2, 0x60, 1, 0x18, 0, 0x18, 0,
    0x80, 0, 0, 0, 0x40, 0, 0x60, 0, 0x18, 0, 0,    1, 0x80, 0,    0, 0, 0x28, 2, 0x60, 0, 0x18, 0, 0,    1,
    0x80, 0, 0, 0, 0x58, 0, 0x48, 0, 0xD0, 1, 0x30, 1, 0x79, 0,    0, 0, 0x40, 0, 0x48, 0, 0x18, 0, 0x18, 0,
    0x79, 0, 0, 1, 0x28, 2, 0x48, 0, 0x18, 0, 0x18, 0, 0x7A, 0,    0, 0, 0x40, 0, 0x60, 1, 0x18, 0, 0x18, 0,
    0x7A, 0, 0, 1, 0x28, 2, 0x60, 1, 0x18, 0, 0x18, 0, 0x7C, 0,    0, 0, 0x58, 0, 0x48, 0, 0xD0, 1, 8,    0,
    0x7B, 0, 0, 0, 0x40, 0, 0x60, 0, 8,    0, 0x40, 0, 0x7B, 0,    0, 0, 0x40, 0, 0xA0, 0, 8,    0, 0x40, 0,
    0x7B, 0, 0, 0, 0x40, 0, 0xE0, 0, 8,    0, 0x40, 0, 0x7B, 0,    0, 0, 0x40, 0, 0x20, 1, 8,    0, 0x40, 0,
    0x7B, 0, 0, 1, 0x38, 2, 0x60, 0, 8,    0, 0x40, 0, 0x7B, 0,    0, 1, 0x38, 2, 0xA0, 0, 8,    0, 0x40, 0,
    0x7B, 0, 0, 1, 0x38, 2, 0xE0, 0, 8,    0, 0x40, 0, 0x7B, 0,    0, 1, 0x38, 2, 0x20, 1, 8,    0, 0x40, 0,
    0x7D, 0, 0, 0, 0x58, 0, 0x70, 1, 0xD0, 1, 8,    0, 0xFF, 0xFF, 0, 0, 0,    0, 0,    0, 0,    0, 0,    0,
    0,    0, 0, 0, 0,    0, 0,    0,
};
#else
u8 D_006FF560[224] = {
    126, 0, 0,   0, 88,  0, 136, 0, 24,  0,   24,  0, 126, 0, 0,   1, 16,  2, 136, 0, 24,  0, 24,  0, 127, 0, 0,   0,
    88,  0, 32,  1, 24,  0, 24,  0, 127, 0,   0,   1, 16,  2, 32,  1, 24,  0, 24,  0, 128, 0, 0,   0, 112, 0, 136, 0,
    160, 1, 176, 0, 128, 0, 0,   0, 88,  0,   160, 0, 24,  0, 128, 0, 128, 0, 0,   0, 32,  2, 160, 0, 24,  0, 128, 0,
    121, 0, 0,   0, 88,  0, 136, 0, 24,  0,   24,  0, 121, 0, 0,   1, 16,  2, 136, 0, 24,  0, 24,  0, 122, 0, 0,   0,
    88,  0, 32,  1, 24,  0, 24,  0, 122, 0,   0,   1, 16,  2, 32,  1, 24,  0, 24,  0, 124, 0, 0,   0, 112, 0, 136, 0,
    160, 1, 8,   0, 123, 0, 0,   0, 88,  0,   160, 0, 8,   0, 64,  0, 123, 0, 0,   0, 88,  0, 224, 0, 8,   0, 64,  0,
    123, 0, 0,   1, 32,  2, 160, 0, 8,   0,   64,  0, 123, 0, 0,   1, 32,  2, 224, 0, 8,   0, 64,  0, 125, 0, 0,   0,
    112, 0, 48,  1, 160, 1, 8,   0, 255, 255, 0,   0, 0,   0, 0,   0, 0,   0, 0,   0, 0,   0, 0,   0, 0,   0, 0,   0,
};
#endif

u32 D_006FFC00[4] = {
    0x2858504Cu,
    0x28446341u,
    0x28314873u,
    0x28170480u,
};

#ifndef VERSION_F2
char D_0070DA80[96] = "data\\rom\\scene\\item_msg\\door%03d.dat\0\0\0\0"
                      "door%03d.dat\0\0\0\0"
                      "%sitmsg.dat\0\0\0\0\0"
                      "%sitmsge.dat";
#endif

/* Switches the item icon drawing on (1) or off (0); it stays off when the icon buffer was never allocated.
   Both games. */
void set_item_icon_drawing(s32 v) {
    if (D_00720AB8[0] == 0) {
        v = 0;
    }
    gMapScreen[0] = v;
}

/* Looks up the floor that shows the NPC's room at its height. The original drops the answer, so this does nothing.
   Both games. */
void find_npc_floor(Npc *n) {
    find_floor_of_room(*(u8 *)&n->room, (s32)n->pos[1]);
}

/* Returns the index of the next map view that is set and differs from the current one, or -1.
   Both games. */
s32 find_next_map_view(void) {
    s32 idx;
    s32 i;
    u8 *curId;
    MapViews *m;

    m = gMapDefinition;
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

#if defined(VERSION_F2) || defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* Writes the scrolling texture coordinates of the item message background.
   File 2 (File 1 keeps a static copy in files_sparks_f1.c). */
#ifndef VERSION_F2
void write_background_scroll_uv(FilesBackground *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = t->scrollU;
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
#endif
#endif

/* Scrolls the item message background by 16 and wraps it at 0x200.
   Both games. */
void advance_background_scroll(ItemMsgBg *o) {
    o->scroll += 0x10;
    if (o->scroll > 0x200) {
        o->scroll -= 0x200;
    }
}

/* Builds the packet that uploads a file icon's 128 by 128 texture and draws it; clutIndex picks the palette.
   Both games. */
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
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    offsetY = 0x980;
#else
    offsetY = 0xB80;
#endif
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

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_background_f2.c. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* write_dma_tag: write DMA copy tag.
   Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command.
   File 2 (File 1 keeps a static copy in files_sparks_f1.c).
   File 2 only. */
void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}
#endif

/* Sets the tint for the local player's virus level and recolours the palette only when the tint steps changed.
   Both games. */
void update_files_background_tint(void) {
    FilesBackground *bg;
    s32 before;
    s32 level;
    u32 *clut;
    u32 *tint;
    s32 i;

    bg = gFilesBackground;
    before = bg->tintSteps;
    level = Player_GetVirusLevel(gGamePlayerNo[0]);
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

/* Sets the background's tint steps and colour for the local player's virus level and restarts the sparks' count.
   Both games. */
void reset_files_background_tint(void) {
    FilesBackground *bg;
    s32 level;
    s32 i;
    u32 *clut;
    u32 *tint;

    bg = gFilesBackground;
    bg->sparkFrame = 0;
    level = Player_GetVirusLevel(gGamePlayerNo[0]);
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

/* Loads the scenario's door file (door%03d.dat, by gOptions.scenario) into gOptions.door and makes its offsets
   pointers.
   File 1 only. */
void load_door_records(void) {
    char name[0x100];
    DoorData *d;
    u8 *buf;
    s32 size;

    if (gOptions.door == NULL) {
        return;
    }
    memset(gOptions.door, 0, 0x4000);
    memset(&gMapData, 0, sizeof(gMapData));
    gMapData.buf = gOptions.door;
    d = &gMapData;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070DA80, gOptions.scenario);
        size = gfx_decode_image_dispatch(name, gMapData.buf, 1, 0);
    } else {
        sprintf(name, D_0070DAA8, gOptions.scenario);
        size = read_room_file(name, gMapData.buf);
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
   D_0023BFBC from 3 into 2 and anything else into 0.
   Both games. */
void reset_item_screen_marks(s32 reset) {
    s32 i;
    u8 *p;

    if (reset == 0) {
        p = &D_0023BFBC->unk303B;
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

/* Calls func_006AE420 in mode 3 for our player, with the argument in the upper half.
   Both games. */
void show_obtained_file(s32 a) {
    func_006AE420((a << 16) | 3, gGamePlayerNo[0]);
}

/* Ends the inventory screen's selection mode.
   Both games. */
void end_item_selection(void) {
    D_00720B81[0] = 0;
}

/* Resets the inventory screen's state and plays a menu sound.
   Both games. */
void reset_item_screen_state(void) {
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

/* Draws the icon of the first extra storage cell when the character is ours and no selection is being made.
   Both games. */
void draw_local_extra_storage_icon(DrawObjFull *o) {
    if (D_00720B81[0] == 0 && o->kind == gGamePlayerNo[0]) {
        draw_item_icon_entry(0, D_0023B218, D_0023B21A, (u8 *)D_0023BFBC->storage, 0, 1);
    }
}

/* Tells whether the inventory screen is in its main mode with all its flags set.
   Both games. */
s32 is_item_page_ready(void) {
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

/* Whether a content id is one of the numeric ones the detail view takes (ranges and singles).
   Both games. */
s32 is_countable_item(s32 id) {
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

/* Draws the inventory screen's temporary message and clears it when its time runs out.
   Both games. */
void draw_item_message(void) {
    InvScreen *m = &D_00720BE0;

    if (D_00723EE0[0] != 0) {
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x9A, 0x172);
        draw_text_at_cursor(m->text);
        m->timer--;
        if (m->timer == 0) {
            m->text[0] = 0;
        }
    }
}

/* Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows.
   Both games. */
void draw_menu_page_five(void) {
    s32 n = count_sprites(D_006FF560);

    draw_ui_sprites(D_006FF560, n, -1);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

/* Draws the inventory page the screen is on and its border rectangles.
   Both games. */
void draw_item_file_pages(void) {
    switch (D_00723F9E[0]) {
    case 0:
        draw_inventory_screen();
        break;
    case 1:
        draw_special_item_list_page();
        break;
    case 2:
        draw_file_reader_page();
        break;
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

/* Removes the interface page's draw callback when it is registered and clears the flag.
   Both games. */
void unregister_menu_draw(void) {
    if (D_00723F95[0] == 1) {
        D_00723F95[0] = 0;
        unregister_render_callback(draw_menu_page);
    }
}

/* Removes the first position record with the given id from the list of 64 and shifts the rest up.
   Both games. */
void remove_first_position_record_id(s32 id) {
    PositionRecord *dst;
    PositionRecord *src;
    s32 i;

    for (i = 0, dst = gPositionRecords; i < 64; i++, dst++) {
        if ((dst->flags & 0x80) && dst->id == id) {
            dst->flags &= 0x7F;
            break;
        }
    }
    for (src = dst + 1; i < 63; i++, src++, dst++) {
        *dst = *src;
    }
}
