/* BOTH GAMES | menus > inventory map and files > files_and_map.c */
/* The in-game menu: the item and file pages, the map, the options page and the virus meter, and how they load.

   gameplay_ui_update_dispatch runs once a frame and acts on the menu state (D_00720BE0.open):
     0  closed: waits for the open buttons and opens the item or file page (or, online, the page asked for)
     1  the item and file pages: cycle_ui_subpage and update_files_background_tint first, then the page D_00723F9E
     names:
        0 update_item_page, 1 update_special_item_list_page, 2 update_file_reader_page; any other page waits for cancel
        (closes it) or the
        two page buttons
     2  Map_RunScreen
     3  nothing
     4  the options page: update_options_screen
     5  update_suspend_screen
   close_status_menu closes whichever page is open. draw_menu_page (files_and_map_21_f1.c, files_and_map_27_f2.c)
   draws the open page every frame. update_virus_meter shows the virus percent when it reaches 95 or one of the marks
   of D_006FFCB0. Loading: open_map_view reads the room's map file, load_files_screen_data the files screen background,
   load_item_message_files the item message files. File 2's own versions of several of these are in the *_f2.c files of
   this
   folder. */

#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"
#include "files_background.h"

/* The map screen's state (gMapDefinition). */
typedef struct {
    u8 unk0[0x14];
    u8 floor;           /* 0x14: the floor shown */
    u8 nrooms;          /* 0x15 */
    u8 unk16[4];
    u8 here;            /* 0x1A: the floor we are on */
    u8 unk1B;
    f32 zoom;           /* 0x1C */
    f32 unk20;          /* 0x20: the floor's scale */
    s16 scroll[4];      /* 0x24 */
    u8 unk2C[4];
    u8 *file;           /* 0x30: the map file: a header of 8 words, offsets from here */
    u8 unk34;           /* 0x34 */
    u8 nfloors;         /* 0x35: floor records (D_00720B18, 0x5C bytes) */
    u8 nused;           /* 0x36: floors with rooms */
    u8 unk37;           /* 0x37: the shown floor's record byte 0x40 */
    u8 *unk38;          /* 0x38 */
    u8 *unk3C;          /* 0x3C */
    s16 unk40;          /* 0x40 */
    s16 unk42;          /* 0x42 */
    u8 *unk44;          /* 0x44 */
    u8 unk48[0x58 - 0x48]; /* 0x48: (copy_up_to_sixteen_map_view_identifier) */
    u8 level[16];       /* 0x58: per floor record, its level (0xFF: not shown) */
} MapView;

typedef struct {
    u8 unk0[4];
    u8 open;            /* 0x04: 0 closed, 1 the menu, 2 ..., 4, 5 */
    u8 unk5[MENU_AT(0x32C0) - 5];
    u16 pad;            /* 0x32C0: buttons pressed */
    u16 held;           /* 0x32C2: (swapped as the button setting says) */
    u16 repeat;         /* 0x32C4 */
    s16 rx;             /* 0x32C6 */
    s16 lx;             /* 0x32C8 */
    s16 ry;             /* 0x32CA */
    s16 ly;             /* 0x32CC */
    s16 rmag;           /* 0x32CE */
    s16 lmag;           /* 0x32D0 */
    u8 unk32D2[0x33C0 - 0x32D2];
    s8 unk33C0;         /* 0x33C0 */
} MapScreen;

typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

extern char D_0070D9B0[];   /* "data\\rom\\scene\\item_msg\\" */
extern void *gMapDefinition;
extern s32 D_0023BFB4;
extern char D_0070DA38[];   /* "%smap%03d.dat" */
extern char D_0070DA48[];   /* "map%03d.dat" */
extern DrawObjFull gPlayers[8];
extern MapState gMapScreen;
extern char D_0070D970[];   /* "data\\rom\\scene\\item_msg\\cp_back.img" */
extern char D_0070D998[];   /* "%sfile%03d.dat" */
extern char D_0070D9D0[];   /* "%sfile%03de.dat" */
extern FilesBackground *gFilesBackground;      /* the files screen's background */
extern u32 D_006FF680[]; /* palettes 0-2 (16 words each), then for 3-12 a colour and the one for the other 15 */
extern u8 D_006FF790[]; /* palettes 13-15: alphas */
extern FileBgPart D_006FF7C0[]; /* ended by w 0 */
extern void *D_006FF8A4[];
extern u32 D_006FF640[16]; /* the map's palette */
extern MapScreen D_00720BE0;
extern s8 D_00723F94[];
extern u8 D_00720B98[];
extern u8 D_00720B81[];
extern u8 D_00723F9E[];
extern f32 D_006FFCB0[12];
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];
extern s32 D_00281DB4[];
#ifdef VERSION_F2
extern DrawObjFull gPlayers[8];
#else
extern DrawObjFull gPlayers[];
#endif
extern Ctrl gMenuPad;
extern s32 D_006FFC90[][2]; /* per button setting: the two buttons swapped */
extern s32 D_006FFC94[][2];
extern s32 D_0048C020[];
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern u8 D_007209B0[0xE8]; /* the text window's state (func_006ABD70 shows a text) */
extern Entry358F00 D_00358F00[]; /* ends with id 999 */
extern char D_007204E0[];
extern char D_0070DDD0[]; /* a format with one %s */
extern u8 D_00723F9F[];
extern u8 *D_00720B84[];
extern u8 D_007205E0[];

void reload_map_if_loaded(void);
void list_room_map_parts(s32 room, s32 *parts);
s32 sprintf(char *dst, const char *fmt, ...);
void *memset(void *p, s32 c, u32 n);
f32 flSin(f32 x);
u8 *append_palette_uploads(); /* match: unprototyped so initialize_map_texture_three_palettes passes q in $a2 */
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
s32 load_files_screen_data(void);
void initialize_map_texture_three_palettes(s32 a, u8 *p, s32 tbp, MapView *m);
s32 find_floor_of_room(u8 room, s16 y);
s32 get_session_mode_byte(void);
u32 strlen(const char *s);

/* The map screen. */
void unregister_render_callback(void (*fn)(void));

void Inventory_DrawVirusPercent(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(void *p, s32 a, u8 b);
void clear_item_message(void);
void request_bank_zero_sound_event_one(void);
void unregister_menu_draw(void);

f32 Player_GetVirusPercent(void);

void update_files_background_tint(void);
s32 is_session_submode_1_or_2(void);
void update_virus_meter(u8 mode);
void Char_TidyItems(DrawObjFull *p);
void cycle_ui_subpage(void);
void update_item_page(void);
void update_special_item_list_page(void);
void update_file_reader_page(void);
void Map_RunScreen(void);
void update_options_screen(void);
void update_suspend_screen(void);
s32 FlagBank_Test(u32 n);
#ifdef VERSION_F2
void flSetRenderState(s32 cmd, u32 arg);
#else
void flSetRenderState(s32 cmd, u32 arg);
#endif
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void queue_menu_background(u8 *w);
void Loading_Request(void);
void fill_item_cell_text(s32 a, u8 *out);

extern char D_0070DB70[];
extern char D_0070DB98[];
s32 func_005C1060(DrawObjFull *p);

#ifdef VERSION_F2
void set_blend_mode(s32 a, s32 b);
extern u8 *D_24B22C;
#endif

extern u8 gOpenMenuPage[]; /* the menu page that is open (4: the options screen, draw_options_screen) */

/* A 2D sprite (12 bytes): its picture, or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

/* A position on the screen. */
typedef struct {
    s16 x;
    s16 y;
} Pos16;


void draw_ui_sprites(Sprite2 *s, s32 n, u32 color);
void set_files_background_draw_list(void);
void copy_up_to_sixteen_map_view_identifier(u8 *out);
f32 read_selected_map_view_float_scale(s32 n);
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p);
void close_status_menu(void);

Pos16 D_006FEDA0[8] = {
    { 516, 96 },
    { 564, 96 },
    { 516, 148 },
    { 564, 148 },
    { 564, 208 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

#ifndef VERSION_F2
u32 D_006FF640[16] = {
    0x00000000u, 0x06030303u, 0x80763F00u, 0x80000000u, 0x80000000u, 0x80000000u,
    0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u,
    0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u,
};

u32 D_006FF680[68] = {
    0x80020202u, 0x80060505u, 0x800B0505u, 0x800E0808u, 0x80110B0Cu, 0x80191010u,
    0x80201616u, 0x80261A1Bu, 0x802C1E1Fu, 0x80312425u, 0x80362829u, 0x80392C2Du,
    0x803F3131u, 0x80473939u, 0x80524344u, 0x805B4D4Eu, 0x80000000u, 0x80000000u,
    0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u,
    0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x00FFFFFFu, 0x05FFFFFFu,
    0x7FFFFFFFu, 0x80FFFFFFu, 0x6D2D201Au, 0x663A2C24u, 0x5856483Eu, 0x0D55493Eu,
    0x3D564A3Fu, 0x5064574Du, 0x2F6D6156u, 0x0D74695Eu, 0x49746860u, 0x3C847971u,
    0x018B7F75u, 0x19898076u, 0x3A948984u, 0x039B8F87u, 0x01A69B95u, 0x30A69C97u,
    0x00000000u, 0x80000000u, 0x80000000u, 0x80100404u, 0x00000000u, 0x40200F0Fu,
    0x18000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x00000000u, 0x80FFFFFFu,
    0x00000000u, 0x400000FFu, 0x80000000u, 0x00000000u, 0x80FFFFFFu, 0x80FFFFFFu,
    0x00000000u, 0x00000000u,
};
#endif

s16 D_006FFC30[8][5] = {
    { 400, -1, -1, -1, -1 },
    { 401, -1, -1, -1, -1 },
    { 403, -1, -1, -1, -1 },
    { 405, -1, -1, -1, -1 },
    { 406, 407, 408, 410, 409 },
    { 411, 414, 415, 416, 417 },
    { 412, -2, -2, -2, -2 },
    { 413, -2, -2, -2, -2 },
};

#ifndef VERSION_F2
s32 D_006FFC90[4][2] = {
    { 0, 0 },
    { 256, 16 },
    { 16, 32 },
    { 0, 0 },
};
#endif

f32 D_006FFCB0[12] = {
    10.0f, 40.0f, 60.0f, 70.0f, 75.0f, 80.0f,
    85.0f, 90.0f, 91.0f, 92.0f, 93.0f, 94.0f,
};

#ifndef VERSION_F2
char D_0070D970[64] =
    "data\\rom\\scene\\item_msg\\cp_back.img\0\0\0\0\0"
    "%sfile%03d.dat";

char D_0070D9B0[32] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\151\164\145\155\137"
    "\155\163\147\134"
};

char D_0070D9D0[16] = "%sfile%03de.dat";

char D_0070DB70[96] = {
    100, 97, 116, 97, 92, 114, 111, 109, 92, 115, 99, 101, 110, 101, 92, 108, 111, 97, 100, 95, 109, 115, 103, 92,
    100, 108, 109, 115, 103, 37, 48, 51, 100, 46, 100, 97, 116, 0, 0, 0, 100, 108, 109, 115, 103, 37, 48, 51, 100, 46,
    100, 97, 116, 0, 0, 0, 115, 97, 109, 101, 32, 116, 105, 109, 101, 0, 0, 0, 0, 0, 0, 0, -127, 98, -127, 64, -109,
    -81, -114, -98, -115, -113, 0, 0, 0, 0, 0, 0, -127, 98, 37, 115, 0, 0, 0, 0,
};
#endif

char D_0070DDD0[24] = "\045\163\202\360\216\147\227\160\202\265\202\334\202\265\202\275";

char D_0070DDE8[] = "\216g\227p\202\265\202\334\202\265\202\275";

#ifndef VERSION_F2
FileBgPart D_006FF7C0[8] = {
    { 0, 64, 64, 0 },
    { 2048, 128, 128, 32 },
    { 10240, 64, 64, 64 },
    { 12288, 32, 32, 96 },
    { 12800, 64, 64, 128 },
    { 14848, 256, 256, 160 },
    { 47616, 32, 32, 288 },
    { 0, 0, 0, 0 },
};
#endif

/* An empty hook the original calls when a text window ends (clear_text_window and the message subtitle code call it).
   Both games. */
void on_text_window_ended(void) {
}

#ifndef VERSION_F2
/* Loads the files screen's background (once, into VRAM) and the room's file texts after it,
   past the map in the map buffer: where they are, or 0.
   File 1 only. */
s32 load_files_screen_data(void) {
    s32 n;
    u8 *buf;
    s32 base;
    char name[256];

    if (gGame.filesScreenLoaded == 0) {
        base = ((s32)gOptions.mapBuf + 0x8003F) / 64 * 64;
        gFilesBackground = (FilesBackground *)base;
        memset(gFilesBackground, 0, 0x594);
        buf = (u8 *)((base + 0x5D3) / 64 * 64);
        n = gfx_decode_image_dispatch(D_0070D970, buf, 1, 0);
        if (n == 0) {
            gFilesBackground = NULL;
        } else {
            init_files_background(0, buf, 0x20, gOptions.unk_56 + 0x400, n);
            gGame.filesScreenLoaded = 1;
        }
        buf = (gFilesBackground != NULL) ? buf + ((gFilesBackground->used + 0x3F) & ~0x3F) : buf;
        if (gOptions.language == 0) {
            sprintf(name, D_0070D998, D_0070D9B0, gOptions.scenario);
        } else {
            sprintf(name, D_0070D9D0, D_0070D9B0, gOptions.scenario);
        }
        if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) == 0) {
            buf = NULL;
        }
    } else {
        buf = (u8 *)D_0023BFB4;
    }
    return (s32)buf;
}

/* Sets the files screen's background up from its image file: 16 palettes after the image, two
   upload packets after them, and 32 sparks at random.
   File 1 only. */
#pragma push
#pragma optimization_level 4 /* match: -O4 schedules spark modulo and DMA upload loop */
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    FilesBackground *bg = gFilesBackground;
    s32 vtbp;
    u8 *b;
    u8 *q;
    FileBgPart *e;
    s32 w;
    s32 ofs;
    s32 h;
    s32 etbp;
    u32 *c;
    u8 *p;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;
    u32 *src;
    u8 *vsrc;
    FilesBackground *b8;
    FilesBackground *bo;
    s32 i2;
#else
    FilesBackground *bg = gFilesBackground;
    u32 *src;
    u8 *b;
    u8 *q;
    FileBgPart *e;
    s32 w;
    s32 ofs;
    s32 h;
    s32 etbp;
    u32 *c;
    u8 *p;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;
    s32 vtbp;
    u8 *vsrc;
    FilesBackground *b8;
    FilesBackground *bo;
    s32 i2;
#endif

    if (bg == NULL) {
        return;
    }
    p = (u8 *)bg;
    ((FilesBackground *)p)->nclut = 16;
    ((FilesBackground *)p)->unk44 = count;
    ((FilesBackground *)p)->src = img;
    img = (u8 *)(((u32)img + size + 0x3F) & ~0x3F);
    bg->clut = (u32 *)img;
    c = bg->clut;
    p = (u8 *)(((u32)img + bg->nclut * 64 + 0x3F) & ~0x3F);
    memset(c, 0, 4);
    src = D_006FF680;
    for (i = 0; i <= 2; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *src++;
        }
    }
    for (; i <= 12; i++) {
        *c++ = src[0];
        for (j = 1; j < 16; j++) {
            *c++ = src[1];
        }
        src += 2;
    }
    b = D_006FF790;
    for (; i <= 13; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = (*b++ << 24) | 0xFFFFFF;
        }
    }
    for (; i <= 15; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *b++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    for (i = 0; i < 2; i++) {
        bg->pkt[i] = p;
        c = (u32 *)p;
        p += 0x8000;
        q = append_palette_uploads((MapState *)bg, (u8 *)c);
        for (e = D_006FF7C0, vtbp = bg->tbp, vsrc = bg->src; *(u32 *)&e->w != 0;) {
            w = e->w;
            ofs = e->ofs;
            h = e->h;
            etbp = e->tbp;
            e++;
            bw = w / 64;
            if (bw == 0) {
                bw = 1;
            }
            q = (u8 *)append_gs_image_upload_dma_packet((u32 *)q, (u32)(vsrc + ofs), vtbp + etbp, bw, 0x14, 0, 0, w, h);
        }
        bg->pktEnd[i] = q;
    }
    set_files_background_draw_list();
    bg->uvSlot = 0;
    bg->unk34 = bg->pktEnd[0];
    bg->used = (p - bg->src + 0x612) & ~0x3F;
    bg->unk68[0] = 0x7F0;
    bg->unk68[1] = 0x3F0;
    bg->unk68[2] = 0x9D0;
    bg->unk68[3] = 0x5A0;
    bg->scrollU = 0x1F0;
    bg->unk7C = -0x40;
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((random_number(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        b8 = (FilesBackground *)((u8 *)bg + i * 8);
        b8->unk22C[0][0] = 0;
        b8->unk22C[0][1] = 0;
        bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
        b8->vel[0].x = 0.5f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        b8->vel[0].y = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        x = (s32)(16.0f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        i2 = i << 1;
        bo = (FilesBackground *)((u8 *)bg + i2);
        ((FilesBackground *)((u8 *)bg + i2))->ofs[0][0] = x;
        bo->ofs[0][1] = (s32)(16.0f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        x = 0x21E;
        b8->pos[0].x = (f32)x + ((FilesBackground *)((u8 *)bg + i2))->ofs[0][0];
        b8->pos[0].y = 368.0f + bo->ofs[0][1];
    }
}
#pragma pop
#endif

/* The item messages (itmsg, and the English patch's itmsg...e files), the room's, and the
   special items'. */

/* Loads the room's map file into buf: its size, or 0 if it is missing or over 0x78000 bytes.
   File 1 only. */
s32 Map_LoadFile(void *buf) {
    char name[0x100];
    s32 size;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070DA38, D_0070D9B0, gOptions.scenario);
        size = flFileLength(name);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
        gfx_decode_image_dispatch(name, buf, 1, size);
    } else {
        sprintf(name, D_0070DA48, gOptions.scenario);
        size = read_room_file(name, buf);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
    }
    return size;
}

#ifdef VERSION_F1_PAL
extern s32 gScreenDataEntries[];   /* SLES_515.89: what the screen data loader read */
extern s32 gMapPictureMemory[];    /* where the map's palettes and lists go */
s32 Map_InitTexture(s32 a, u8 *p, u32 tbp, MapView *m);   /* regional/menus/map_texture_pal.c */
#endif

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_and_map_port_f2.c. */
/* Opens the map: loads its file (once per room), reads its header, and sets up the floors
   with the one we are on shown.
   File 1 only. */
s32 open_map_view(MapView *m) {
    u8 cnt[16];
    u8 *buf;
#ifndef VERSION_F1_PAL
    MapFloor *r;
#endif
    s32 *hdr;
    u8 *q;
    s32 i;
#ifdef VERSION_F1_PAL
    MapFloor *r;    /* match: declared after i here, as in File 2 */
#endif
    s32 j;
    s32 f;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 takes the map from the screen data its loader read (entry 8), as File 2 does, and returns where
       the free memory starts. */
    s32 r2;
    s32 old = gMapPictureMemory[0];

    if (gScreenDataEntries[8] == 0) {
        return old;
    }
    func_003478F0();
    if (gOptions.unk45 != 1) {
        return old;
    }
    memset(&gMapScreen, 0, 0xD4);
    hdr = (s32 *)gScreenDataEntries[8];
    m->file = (u8 *)hdr;
#else

    func_003478F0();
    if (gOptions.unk45 != 1) {
        return 0;
    }
    buf = gOptions.mapBuf;
    memset(&gMapScreen, 0, 0xD4);
    if (gGame.mapLoaded == 0) {
        if (Map_LoadFile(buf) == 0) {
            return 0;
        }
        gGame.mapLoaded = 1;
    }
    m->file = buf;
    hdr = (s32 *)buf;
#endif
    q = m->file + hdr[0];
    m->unk34 = hdr[1];
    m->unk38 = m->file + hdr[2];
    m->nfloors = hdr[3];
    m->unk3C = m->file + hdr[4];
    m->unk40 = hdr[5];
    m->unk42 = hdr[6];
    m->unk44 = m->file + hdr[7];
#ifdef VERSION_F1_PAL
    r2 = Map_InitTexture(0, q, gOptions.unk_56, m);
#else
    initialize_map_texture_three_palettes(0, q, gOptions.unk_56, m);
#endif
    r = gMapScreen.floors;
    m->nused = 0;
    for (i = 0; i < m->nfloors; r++, i++) {
        if (Map_IsLevelShown(r->level) == 1) {
            m->level[i] = r->level;
        } else {
            m->level[i] = 0xFF;
        }
    }
    for (; i < 16; i++) {
        m->level[i] = 0xFF;
    }
    for (i = 0; i < 16; i++) {
        cnt[i] = 0xFF;
        for (j = 0; j < 16; j++) {
            if (m->level[j] == i) {
                cnt[i]++;
            }
        }
    }
    m->nused = 0;
    for (i = 0; i < 16; i++) {
        if (cnt[i] != 0xFF) {
            m->nused++;
        }
    }
    f = find_floor_of_room(gPlayers[gGame.playerNo].room,
            gPlayers[gGame.playerNo].pos[1]);
    if (f < 0) {
        f = 0;
    }
    m->here = f;
    m->floor = m->here;
    m->nrooms = m->nfloors;
    m->zoom = 1.0f;
    m->scroll[0] = 0;
    m->scroll[1] = 0;
    m->scroll[2] = 0;
    m->scroll[3] = 0;
    copy_up_to_sixteen_map_view_identifier(m->unk48);
    m->unk20 = read_selected_map_view_float_scale(m->floor);
    r = gMapScreen.floors;
    r += m->floor;
    m->unk37 = r->level;
#ifdef VERSION_F1_PAL
    return r2;
#else
    return load_files_screen_data();
#endif
}

#ifndef VERSION_F2
/* Sets the map module up from the opened map: its tables, its palettes (the second colour
   lit in the two other copies) and its two draw packets after them in p.
   File 1 only. */
void initialize_map_texture_three_palettes(s32 a, u8 *p, s32 tbp, MapView *m) {
    u32 i;
    s32 size;
    MapState *st = &gMapScreen;
    u8 *c;
    s32 j;
    u32 *src;
    s32 *slot;
    s32 k;

    gMapScreen.nfloors = m->nfloors;
    gMapScreen.unk70 = m->unk34;
    gMapScreen.rooms = (MapRoom *)m->unk38;
    gMapScreen.floors = (MapFloor *)m->unk3C;
    gMapScreen.width = (u16)m->unk40 << 8;
    gMapScreen.height = (u16)m->unk42 << 8;
    switch (gMapScreen.width) {
    case 0x100:
        st->tw = 8;
        break;
    case 0x200:
        st->tw = 9;
        break;
    case 0x300:
        st->tw = 10;
        break;
    case 0x400:
        st->tw = 10;
        break;
    default:
        st->tw = 8;
        break;
    }
    switch (st->height) {
    case 0x100:
        st->th = 8;
        break;
    case 0x200:
        st->th = 9;
        break;
    case 0x300:
        st->th = 10;
        break;
    case 0x400:
        st->th = 10;
        break;
    default:
        st->th = 8;
        break;
    }
    st->unk18 = m->unk44;
    st->nclut = 3;
    st->unk44 = 0x80;
    st->clut = p;
    c = st->clut;
    for (i = 0; i < st->nclut; i++) {
        for (j = 0, src = D_006FF640; j < 16; j++, src++, c += 4) {
            if (j == 1 && i != 0) {
                if (i == 1) {
                    c[3] = 7;
                    c[0] = 0;
                    c[1] = 0x15;
                    c[2] = 0;
                } else {
                    c[3] = 7;
                    c[0] = 0x15;
                    c[1] = 0;
                    c[2] = 0;
                }
            } else {
                c[3] = (*src & 0xFF000000) >> 24;
                c[2] = (*src & 0xFF0000) >> 16;
                c[1] = (*src & 0xFF00) >> 8;
                c[0] = *src;
            }
        }
    }
    p += st->nclut * 64;
    size = (st->nclut * 0x90 + 0x11F + st->unk44 * 0x90) & ~0x3F;
    st->tbp = tbp;
    st->tbp2 = tbp + 0x600;
    for (k = 0; k < 2; k++) {
        u8 *q = p;

        slot = (s32 *)st + k;
        slot[8] = (s32)p;
        p += size;
        ((u32 *)q)[0] = 0x10000003;
        ((u32 *)q)[1] = 0;
        ((u32 *)q)[2] = 0;
        ((u32 *)q)[3] = 0x51000003;
        ((u64 *)q)[2] = 0x1000000000000002;
        ((u64 *)q)[3] = 0xE;
        ((u64 *)q)[4] = 0x0000008000000068;
        ((u64 *)q)[5] = 0x42;
        ((u64 *)q)[6] = 5;
        ((u64 *)q)[7] = 8;
        slot[10] = (s32)append_map_psm4_texture_upload_reference(st, append_palette_uploads(st, q + 0x40, q));
    }
    st->unk30 = 0;
    st->cursor = st->pktEnd[0];
    st->used = p - m->file;
    st->spriteX = 0;
    st->spriteY = 0;
    st->spriteZ = -2;
    st->palette = 0;
    st->rgba = 0x80808080;
}
#endif

#ifdef VERSION_F2
s32 scenario_silences_map_close(void);
#endif
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
extern s32 D_0076A700[];
#endif
/* The map parts (byte 1 of each) of the floor room is on that belong to this scenario's
   variant of it, for the rooms with such parts.
   Both games. */
void list_room_map_parts(s32 room, s32 *parts) {
    MapState *st = &gMapScreen;
    MapFloor *f;
    DrawObjFull *p;
    u8 *q;
    s32 n;
    s32 k;
    s32 cnt;
    u8 id;

    if (gMapScreen.unk18 == NULL) {
        return;
    }
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    /* File 2 lists them in the scenarios where the map can be closed (scenario_silences_map_close says no). */
    if (scenario_silences_map_close() == 0) {
#else
    if (gOptions.scenario == 1 || gOptions.scenario == 0x1C || gOptions.scenario == 2 ||
        gOptions.scenario == 0x29 ||
        gOptions.scenario == 0 || gOptions.scenario == 0x23) {
#endif
        if (get_session_mode_byte() == 1) {
            p = &gPlayers[gGame.playerNo];
        } else {
            p = &gPlayers[0];
        }
        f = st->floors;
        n = find_floor_of_room(room, p->pos[1]);
        if (n == -1) {
            return;
        }
        f += n;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
        q = (u8 *)(f->parts + (u32)D_0076A700[0]);    /* File 2 and PAL File 1 keep the map file's address here */
#else
        q = (u8 *)(f->parts + (s32)gOptions.mapBuf);
#endif
#ifdef VERSION_F2
        cnt = *(u8 *)&f->nparts;    /* File 2 reads the count as a byte */
#else
        cnt = f->nparts;
#endif
        for (k = 0; k < cnt; k++, q += 6) {
            id = st->rooms[q[0]].id;
            if (id != 0 && gOptions.room == id) {
                *parts++ = q[1];
            }
        }
    }
}

#ifndef VERSION_F2
/* The floor of room at height y: the first whose parts include the room, among those of its
   group y is below the next one of; -1 if none.
   File 1 only. */
#pragma push
#pragma optimization_level 4 /* match: -O4 hoists st->nfloors and schedules floor height load into group branch delay slot */
s32 find_floor_of_room(u8 room, s16 y) {
    s32 cnt;
    MapState *st;
    s32 k;
    MapFloor *f;
    u8 grp;
    s16 fh;
    u8 *p;
    u32 j;
    MapFloor *floors;
    u8 id;
    u8 *buf;
    u32 i;

#ifdef VERSION_F1_PAL
    buf = (u8 *)D_0076A700[0];
#else
    buf = gOptions.mapBuf;
#endif
    st = &gMapScreen;
    for (i = 0; i < st->nfloors; i++) {
        floors = st->floors;
        f = &floors[i];
        if (i != st->nfloors - 1) {
            j = i + 1;
            floors += j;
            grp = floors->group;
            fh = floors->height;
            if (grp == f->group && y >= fh) {
                continue;
            }
        }
        p = (u8 *)(f->parts + (s32)buf);
        cnt = f->nparts;
        for (k = 0; k < cnt; p += 6, k++) {
            id = st->rooms[p[0]].id;
            if (id == room) {
                return i;
            }
        }
    }
    return -1;
}
#pragma pop
#endif

/* The floors' levels, at most 16.
   Both games. */
void copy_up_to_sixteen_map_view_identifier(u8 *out) {
    u32 i;
    MapFloor *f = gMapScreen.floors;
    MapState *st = &gMapScreen;

    for (i = 0; i < st->nfloors; i++, f++) {
        *out++ = f->level;
        if (i == 15) {
            break;
        }
    }
}

/* Floor n's scale.
   Both games. */
f32 read_selected_map_view_float_scale(s32 n) {
    s32 i;
    MapFloor *f = gMapScreen.floors;

    for (i = 0; i < n; i++, f++) {
    }
    return f->scale;
}

/* Appends one upload packet for each palette of the map or of the files screen background and returns the next free
   byte.
   Both games. */
u8 *append_palette_uploads(st, p)
    MapState *st;
    u8 *p;
{
    u32 i;

    for (i = 0; i < st->nclut; i++) {
        p = (u8 *)append_gs_image_upload_dma_packet((u32 *)p, (u32)&st->clut[i * 64], st->tbp2 + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

/* And its texture.
   Both games. */
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p) {
    return (u8 *)append_gs_image_upload_dma_packet((u32 *)p, *(u32 *)&st->unk18, st->tbp, st->width >> 6, 0x14, 0, 0, st->width,
                               st->height);
}

/* Appends one textured map tile sprite packet scaled to the screen width from the map draw state's cached UVs, palette
   and RGBA, and returns the next free packet byte.
   Both games. */
u8 *append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate(MapState *map, u8 *pkt) {
    u64 *p = (u64 *)pkt;
    s32 x0;
    f32 scale;
    s32 y0;
    s32 offY;
    u32 u1;
    s32 x;
    s32 x1;
    s32 y;
    s32 y1;
    s32 offX;
    u32 cbp;
    u32 u0;
    u32 v0;
    u32 w;
    u32 v1;
    u32 uw;
    u32 h;
    u32 vh;

    offY = map->spriteY << 4;
    v0 = map->v << 4;
    u0 = map->u << 4;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    h = map->spriteH << 4;
    vh = map->vh << 4;
    uw = map->uw << 4;
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (s32)(((f32)map->spriteX * scale) * 16.0f);
    w = (u32)(((f32)map->spriteW * scale) * 16.0f);
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        h >>= 1;
        vh >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + w;
    y1 = y0 + h;
    v1 = v0 + vh;
    u1 = u0 + uw;
    if (u0 >= 8) {
        u0 -= 8;
    }
    if (u1 >= 8) {
        u1 -= 8;
    }
    if (v0 >= 8) {
        v0 -= 8;
    }
    if (v1 >= 8) {
        v1 -= 8;
    }
    cbp = map->tbp2 + map->palette;
    ((u32 *)p)[0] = 0x10000008;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x51000008;
    p[2] = 3 | ((u64)0x10000000 << 32);
    p[3] = 0xE;
    p[4] = 0;
    p[5] = 0x3F;
    p[6] = ((u64)cbp << 37) |
           (((u64)map->th << 30) | (((u64)map->tw << 26) | (((u32)map->tbp | ((u64)(u32)(map->width >> 6) << 14)) | 0x1400000)) | ((u64)4 << 32)) |
           ((u64)0x20000000 << 32);
    p[7] = 6;
    p[8] = 0x60;
    p[9] = 0x14;
    p[10] = 0x8001 | ((u64)0x64000000 << 32);
    p[11] = 0x535310;
    p[12] = 0x156;
    p[13] = map->rgba;
    p[14] = (u64)(u0 + 8) | ((u64)(v0 + 8) << 16);
    p[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)map->spriteZ << 32);
    p[16] = (u64)(u1 + 8) | ((u64)(v1 + 8) << 16);
    p[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)map->spriteZ << 32);
    return (u8 *)(p + 18);
}

/* Remembers where the files screen background's draw list starts (0x50 bytes into the background).
   Both games. */
void set_files_background_draw_list(void) {
    D_006FF8A4[0] = (u8 *)gFilesBackground + 0x50;
}

/* The index of id in D_00358F00; -1 when it is not there.
   Both games. */
s32 find_npc_model_name_index(s32 id) {
    Entry358F00 *e = D_00358F00;
    s32 i = 0;

    for (;;) {
        if (e->id == 999) {
            return -1;
        }
        if (e->id == id) {
            return i;
        }
        e++;
        i++;
    }
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/map_screen_loading_f2.c. */
/* Reloads the map, when there is one.
   File 1 only. */
#ifdef VERSION_F1_PAL
/* SLES_515.89 reads its screen data with one loader, as File 2 does (regional/menus/screen_data_pal.c). */
extern s32 gScreenDataEnd[];   /* where what it read ends */
extern s32 gScreenDataFree[];  /* the next free place after that */
#endif
void reload_map_if_loaded(void) {
    if (gMapDefinition != NULL) {
#ifdef VERSION_F1_PAL
        /* SLES_515.89 gives back the memory after the screen data, as File 2 does. */
        gScreenDataFree[0] = gScreenDataEnd[0];
#else
        Map_LoadFile(gOptions.mapBuf);
#endif
        open_map_view(gMapDefinition);
    }
}

/* Copies src to dst with every byte inverted (at most its length), then a 0.
   File 1 only. */
void String_CopyInverted(s8 *src, s8 *dst) {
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

/* Points the load message area (D_0023BFC8) at the room's dlmsg%03d.dat (1 to 0x2000 bytes, from the disc or the scenario
   archive) in mode 0, or at the room's map in any other mode, and sets the text window area D_0023BFCC. The original reads
   the options by absolute address.
   File 1 only. */
#ifdef VERSION_F1_PAL
/* SLES_515.89 has File 2's form (select_loading_message_pack): the load messages are entry 9 of the screen data,
   which mode 0 reads (load_screen_data_packs, regional/menus/screen_data_packs_pal.c), and the map is entry 8. */
extern s32 gScreenDataSizes[];
extern s32 gLoadTextMemory[];      /* the word after gOptions: the memory the text window area is in */
void load_screen_data_packs(void);

void load_loading_message(s32 mode) {
    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        D_0023BFCC = gLoadTextMemory[0] + 0x22000;
        if (mode == 0) {
            if (gScreenDataSizes[9] == 0) {
                D_0023BFC8 = 0;
            } else {
                load_screen_data_packs();
                D_0023BFC8 = gScreenDataEntries[9];
            }
        } else if (gScreenDataSizes[8] == 0) {
            D_0023BFC8 = 0;
        } else {
            D_0023BFC8 = gScreenDataEntries[8];
        }
    }
}
#else
void load_loading_message(s32 mode) {
    char name[0x100];
    u8 *buf;
    s32 size;
    s32 base;

    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        base = gOptions.unk48;
        D_0023BFCC = base + 0x236000;
        if (mode == 0) {
            buf = (u8 *)(base + 0x214000);
            if (gOptions.useArchives == 0) {
                sprintf(name, D_0070DB70, gOptions.scenario);
                size = gfx_decode_image_dispatch(name, buf, 1, 0);
                if (size != 0 && (u32)size <= 0x2000) {
                    D_0023BFC8 = (s32)buf;
                } else {
                    D_0023BFC8 = 0;
                }
            } else {
                sprintf(name, D_0070DB98, gOptions.scenario);
                size = read_room_file(name, buf);
                if (size != 0 && (u32)size <= 0x2000) {
                    D_0023BFC8 = (s32)buf;
                } else {
                    D_0023BFC8 = 0;
                }
            }
        } else {
            D_0023BFC8 = gOptions.workMemory;
            if (Map_LoadFile((void *)D_0023BFC8) == 0) {
                D_0023BFC8 = 0;
            }
        }
    }
}
#endif

/* Clears the text window.
   Both games. */
void clear_text_window(void) {
    D_0023BFCC = 0;
    D_0023BFC8 = 0;
    memset(D_007209B0, 0, sizeof(D_007209B0));
    gOptions.unk2A = 0;
    on_text_window_ended();
    gOptions.unk3E = 0;
}

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
extern s16 gMenuInputPad[];    /* D_00720BE0.pad, by its own address (the disc's code does not go through m) */
s32 is_session_submode_1_or_2(void);
#endif

/* copy_controller_to_menu_input: copy controller to menu state.
   Copies the pad's held buttons, repeats and both sticks into the menu state (D_00720BE0), first swapping the two
   buttons that the chosen button layout (gOptions.buttonType) swaps.
   File 1 only. */
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* SLES_515.89 and SLUS_207.65 have File 2's form: the held buttons are the local player's (the first player's when the session is
   not mode 1 or 2), and no two buttons are swapped. */
void copy_controller_to_menu_input(void) {
    Ctrl *c;
    MapScreen *m;

    m = &D_00720BE0;
    c = &gMenuPad;
    gMenuInputPad[0] = D_0048C020[0];
    if (is_session_submode_1_or_2() == 1) {
        m->held = gPlayers[gGame.playerNo].ctrl.cur;
    } else {
        m->held = gPlayers[0].ctrl.cur;
    }
    m->repeat = c->repeat;
    m->rx = c->rx;
    m->ry = c->ry;
    m->rmag = c->rmag;
    m->lx = c->lx;
    m->ly = c->ly;
    m->lmag = c->lmag;
}
#else
void copy_controller_to_menu_input(void) {
    Ctrl *c;
    MapScreen *m;
    u32 b;
    s32 x;
    s32 y;
    u32 r;

    b = gMenuPad.cur;
    m = &D_00720BE0;
    c = &gMenuPad;
    x = D_006FFC90[gOptions.buttonType][0];
    y = D_006FFC94[gOptions.buttonType][0];
    r = 0;

    if (x != 0 || y != 0) {
        if (b & x) {
            r |= y;
        }
        if (b & y) {
            r |= x;
        }
        b = r | (b & ~(x | y));
    }
    m->pad = D_0048C020[0];
    m->held = b;
    m->repeat = c->repeat;
    m->rx = c->rx;
    m->ry = c->ry;
    m->rmag = c->rmag;
    m->lx = c->lx;
    m->ly = c->ly;
    m->lmag = c->lmag;
}
#endif

/* In modes 0 to 2 (D_00723F9F): clears the first four bytes and byte 0x33B4 of the menu state (D_00720BE0).
   Both games. */
void reset_ui_state_for_previous_subpage(void) {
    u8 *m = (u8 *)&D_00720BE0;

    switch (D_00723F9F[0]) {
    case 0:
    case 1:
    case 2:
        m[3] = 0;
        m[2] = 0;
        m[1] = 0;
        m[0] = 0;
        m[MENU_AT(0x33B4)] = 0;
        break;
    }
}

/* Whether a menu page is open: never while gGame.unk63 is 0, and the page with state 2 only when gGame.unk1E is set.
   Both games. */
s32 func_006AC490(void) {
    u8 open;

    if ((u8)gGame.unk63 == 0) {
        return 0;
    }
    open = D_00720BE0.open;
    if (open == 0) {
        return 0;
    }
    if (open == 2 && gGame.unk1E[0] == 0) {
        return 0;
    }
    return 1;
}

/* Whether the options screen is the open menu page.
   Both games. */
// src: MH2 0x008FE980
s32 Menu_IsOptionsPageOpen(void) {
    return gOpenMenuPage[0] == 4;
}

#ifndef VERSION_F2
/* Once a frame: the in-game menu (opened with its buttons when it is closed).
   File 1 only. */
#pragma push
#pragma optimization_level 4 /* match: -O4 hoists jump-table base and call arguments into branch delay slots */
void gameplay_ui_update_dispatch(void) {
    MapScreen *m = &D_00720BE0;
    DrawObjFull *p;
    s32 r;

    if ((u8)gGame.unk63 == 0) {
        return;
    }
    copy_controller_to_menu_input();
    if (is_session_submode_1_or_2() == 1) {
        p = &gPlayers[gGame.playerNo];
    } else {
        p = gPlayers;
    }
    if (m->open != 1 && m->open < 4) {
        update_virus_meter(m->open);
    }
    switch (m->open) {
    case 0:
        if (gGame.unk1E[0] != 0) {
            break;
        }
        r = (u8)func_005C1060(p);
#ifdef VERSION_F1_PAL
        if (disabled_feature_query_zero(0x54) == 0 && get_session_mode_byte() == 1 && (m->pad & 0x4000)) {
#else
        if (get_session_mode_byte() == 1 && (m->pad & 0x4000)) {
#endif
            if (r != 0) {
                func_006AE420(4, gGame.playerNo);
            }
            break;
        }
        if (r != 1) {
            break;
        }
        if (m->pad & 0x200) {
            gGame.unk1E[0] = p->kind + 1;
            gGame.unk38 = 0;
            memset(D_00389740, 0, sizeof(D_00389740));
            func_006AE420(1, p->kind);
        } else if (m->pad & 0x8000) {
            m->pad &= 0x7FFF;
            gGame.unk1E[0] = p->kind + 1;
            gGame.unk38 = 0;
            memset(D_00389740, 0, sizeof(D_00389740));
            Char_TidyItems(p);
            func_006AE420(0, p->kind);
            D_00389740[0] = 0;
        }
        break;
    case 1:
        cycle_ui_subpage();
        update_files_background_tint();
        switch (D_00723F9E[0]) {
        case 0:
            update_item_page();
            break;
        case 1:
            update_special_item_list_page();
            break;
        case 2:
            update_file_reader_page();
            break;
        default:
            if (m->pad & 0x10) {
                close_status_menu();
            } else if (D_00720BE0.pad & 0x400) {
                m->unk33C0 = 1;
            } else if (m->pad & 0x800) {
                m->unk33C0 = 2;
            }
            break;
        }
        break;
    case 2:
        Map_RunScreen();
        break;
    case 3:
        break;
    case 4:
        update_options_screen();
        break;
    case 5:
        update_suspend_screen();
        break;
    }
}
#pragma pop
#endif

/* Hides the virus meter: unregisters its draw callback and clears its two state flags.
   Both games. */
void hide_virus_meter(void) {
    unregister_render_callback(Inventory_DrawVirusPercent);
    gGame.unkB0 = 0;
    gGame.unkB1 = 0;
}

/* Each frame: shows the virus meter when the virus percent reaches 95 or one of the marks of D_006FFCB0 (when nothing
   holds the virus back), and hides it again below 95 once its time is up.
   Both games. */
void update_virus_meter(u8 mode) {
    GameState *g = &gGame;
    f32 v = Player_GetVirusPercent();
    s16 pct = v;
    s32 i;
    u32 t;

    if (gGame.unkBD != 0) {
        hide_virus_meter();
        return;
    }
    t = 10.0f * v;
    switch (g->unkB1) {
    case 0:
        if (!(v < 95.0f)) {
            show_virus_meter();
            return;
        }
        for (i = 0; i < 12; i++) {
            if (t == (u32)(10.0f * D_006FFCB0[i])) {
                if (gPlayers[gGame.playerNo].virusHold1 != 0
                        || gPlayers[gGame.playerNo].virusHold2 != 0 ||
                    gPlayers[gGame.playerNo].virusHold3 != 0) {
                    return;
                }
                show_virus_meter();
                return;
            }
        }
        break;
    case 1:
        update_files_background_tint();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            g->unkB2--;
            if (g->unkB2 <= 0) {
                hide_virus_meter();
            }
        }
        break;
    case 2:
        update_files_background_tint();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            if (--g->unkB2 <= 0) {
                goto close;
            }
        }
        break;
    }
    return;
close:
    unregister_render_callback(Inventory_DrawVirusPercent);
    g->unkB0 = 0;
    g->unkB1 = 0;
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/item_notices_f2.c. */
/* Closes the open item menu page: frees the picked-up item, clears the screen flag and resets the shared menu state.
   Page 1 is the item screen with its file tabs; page 2 is not known (it plays a sound unless
   scenario_silences_map_close answers).
   Called by the item confirm screens, the file pages menu, the room change and the font code.
   File 1 only. */
void close_status_menu(void) {
    MapScreen *m;
    s32 k = gGame.playerNo;

    m = &D_00720BE0;
    gPlayers[k].status &= ~0x8000;
    switch (m->open) {
    case 0:
        return;
    case 1:
        if (D_0023BFBC->unk310D != 0) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate((u8 *)&gPlayers[k], 2,
                    gPlayers[k].pickUpItem);
        }
        D_00723F94[0] = 0;
        clear_item_message();
        request_bank_zero_sound_event_one();
        gGame.unkB0 = 0;
        break;
    case 2:
        request_bank_zero_sound_event_one();
        break;
    }
    m->open = 0;
    unregister_menu_draw();
    gGame.unk_1E = 0;
    set_item_icon_drawing(0);
    hide_virus_meter();
}

/* fill_item_cell_text into D_007205E0; returns that buffer's part at 0x54.
   Both games. */
u8 *get_item_cell_text(s32 a) {
    fill_item_cell_text(a, D_007205E0);
    return D_007205E0 + 0x54;
}

/* How many of row n's first four entries of D_006FFC30 are in use (not -1).
   Both games. */
s32 count_row_entries_in_use(s32 n) {
    s16 *p = D_006FFC30[n];
    s32 c = 0;
    s32 i;

    for (i = 1; i < 5; i++, p++) {
        if (*p != -1) {
            c++;
        }
    }
    return c;
}

/* Clears D_00720B98 and sets D_00720B81.
   Both games. */
void start_item_selection(void) {
    D_00720B98[0] = 0;
    D_00720B81[0] = 1;
}

/* Whether D_00720B84's record differs from (a, b, c): its bytes 0 and 1 and its word at 2.
   Both games. */
s32 selected_cell_differs(s32 a, s32 b, s32 c) {
    u8 *p = D_00720B84[0];

    if (p[0] != a) {
        return 1;
    }
    if (FIELD(p, u16, 0x2) != c) {
        return 1;
    }
    return p[1] != b;
}

/* Draws a 40 by 16 sprite at the position the table gives for entry n.
   Both games. */
void draw_held_item_marker(s32 n) {
    Sprite2 s;

    s.id = 0x12;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDA0[n].x;
    s.y = D_006FEDA0[n].y;
    s.w = 0x28;
    s.h = 0x10;
    draw_ui_sprites(&s, 1, -1);
}

/* The text for D_0023BFBC's selectedRecord (formatted from its string at 8, or D_0070DDE8 when there
   is none) in D_007204E0; clears unk3073.
   Both games. */
char *format_selected_item_text(void) {
    if (D_0023BFBC->selectedRecord != NULL) {
        sprintf(D_007204E0, D_0070DDD0, D_0023BFBC->selectedRecord + 8);
    } else {
        strcpy(D_007204E0, D_0070DDE8);
    }
    D_0023BFBC->unk3073 = 0;
    return D_007204E0;
}

/* Counts how many of the room's files the player has found: the first byte of the file texts (D_0023BFB4) is the
   number of files, and the count of that many flags that are set is the answer (all of them while feature 0x5B is
   on). The number of files is also kept in the item screen state (fileCount).
   Both games. */
s32 count_found_files(void) {
    s32 n;
    s32 i;

    if (D_0023BFB4 == 0) {
        return 0;
    }
    D_0023BFBC->fileCount = *(u8 *)D_0023BFB4;
    for (i = 0, n = 0; i < D_0023BFBC->fileCount; i++) {
        if (disabled_feature_query_zero(0x5B) == 0) {
            if (FlagBank_Test(i) == 1) {
                n++;
            }
        } else {
            n++;
        }
    }
    return n;
}

/* Draws the menu backdrop: a full-screen colour and the scrolling background, then queues the Loading request, each
   with its render states.
   Both games. */
void draw_menu_backdrop(void) {
    flSetRenderState(0x6C, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
#ifdef VERSION_F2
    queue_menu_background(D_24B22C);
#else
    queue_menu_background((u8 *)D_0023BFBC);
    flSetRenderState(0x6C, 1);
#endif
    Loading_Request();
#ifdef VERSION_F2
    flSetRenderState(0xD, 0);
#endif
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
#ifdef VERSION_F2
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
#endif
}

#ifndef VERSION_F2
u8 D_006FF790[48] = {
    0, 9, 0x0E, 0x13, 0x15, 0x19, 0x1C, 0x1E, 0x20, 0x23, 0x26, 0x2D, 0x31, 0x36, 0x3C, 0x3F, 0, 5, 0x0B, 0x13, 0x1A,
    0x1F, 0x26, 0x2E, 0x37, 0x3D, 0x43, 0x4C, 0x58, 0x64, 0x70, 0x7C, 0, 9, 0x0E, 0x13, 0x15, 0x19, 0x1C, 0x1E, 0x20,
    0x23, 0x26, 0x2D, 0x31, 0x36, 0x3C, 0x3F,
};
#endif
