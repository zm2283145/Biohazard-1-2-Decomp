/* BOTH GAMES | menus > inventory map and files > files_and_map.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"

typedef struct {
    s32 loaded;         /* 0x00 */
    u8 *end;            /* 0x04 */
    s32 *rooms;         /* 0x08 */
    u8 unkC[0x18 - 0xC];
    u8 *seen;           /* 0x18: per room */
} MapData;

/* The map screen's state (D_0023BFB8). */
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

/* The files screen's background (0x594 bytes; its start is laid out as MapState's). */
typedef struct {
    u8 unk0[0x14];
    u32 nclut;          /* 0x14 */
    u8 *src;            /* 0x18: the image file */
    u8 *clut;           /* 0x1C */
    u8 *pkt[2];         /* 0x20 */
    u8 *pktEnd[2];      /* 0x28 */
    s32 unk30;          /* 0x30 */
    u8 *unk34;          /* 0x34 */
    s32 tbp;            /* 0x38 */
    s32 tbp2;           /* 0x3C */
    s32 used;           /* 0x40 */
    s32 unk44;          /* 0x44 */
    u8 unk48[0x68 - 0x48];
    s32 unk68[6];       /* 0x68 */
    u8 unk80[0xAC - 0x80];
    u32 ang[32];        /* 0xAC: the sparks' */
    f32 vel[32][2];     /* 0x12C */
    s32 unk22C[32][2];  /* 0x22C */
    f32 pos[32][2];     /* 0x32C */
    s32 unk42C[32];     /* 0x42C */
    s32 unk4AC[32];     /* 0x4AC */
    s8 ofs[32][2];      /* 0x52C */
    s8 unk56C[32];      /* 0x56C */
    u8 unk58C[0x594 - 0x58C];
} FileBg;

/* An upload of part of the image: where in the file, its size and where in VRAM. */
typedef struct {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

typedef struct {
    u8 unk0[4];
    u8 open;            /* 0x04: 0 closed, 1 the menu, 2 ..., 4, 5 */
    u8 unk5[0x32C0 - 5];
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

extern MapData D_00720990;
extern char D_0070D9B0[];   /* "data\\rom\\scene\\item_msg\\" */
extern char D_0070DAB8[];   /* "%sitmsg.dat" */
extern char D_0070DAC8[];   /* "%sitmsge.dat" */
extern char D_0070DAE0[];   /* "%sitmsg%03d.dat" */
extern char D_0070DAF0[];   /* "%sitmsg%03de.dat" */
extern char D_0070DB08[];   /* "itmsg%03d.dat" */
extern char D_0070DB18[];   /* "itmsg%03de.dat" */
extern char D_0070DB30[];   /* "data\\rom\\scene\\item_msg\\spitem.dat" */
extern char D_0070DB58[];   /* "%sspitem.dat" */
extern void *D_0023BFB8;
extern s32 D_0023BFB4;
extern u8 *D_0023BFC0;      /* the common messages */
extern u8 *D_0023BFD0;      /* the special items' */
extern char D_0070DA38[];   /* "%smap%03d.dat" */
extern char D_0070DA48[];   /* "map%03d.dat" */
extern DrawObjFull D_00476DD0[8];
extern MapState D_00720AA0;
extern char D_0070D970[];   /* "data\\rom\\scene\\item_msg\\cp_back.img" */
extern char D_0070D998[];   /* "%sfile%03d.dat" */
extern char D_0070D9D0[];   /* "%sfile%03de.dat" */
extern FileBg *D_0023BFD4;      /* the files screen's background */
extern u32 D_006FF680[]; /* palettes 0-2 (16 words each), then for 3-12 a colour and the one for the other 15 */
extern u8 D_006FF790[32]; /* palettes 13-15: alphas */
extern FileBgPart D_006FF7C0[]; /* ended by w 0 */
extern void *D_006FF8A4[];
extern u32 D_006FF640[16]; /* the map's palette */
extern MapScreen D_00720BE0;
extern s8 D_00723F94[];
extern u8 D_00720B98[];
extern u8 D_00720B81[];
extern u8 D_00723F9E;
extern f32 D_006FFCB0[12];
#ifdef VERSION_F2
extern DrawObjFull D_00476DD0[8];
#else
extern DrawObjFull D_00476DD0[];
#endif
extern Ctrl D_003063E0;
extern s32 D_006FFC90[][2]; /* per button setting: the two buttons swapped */
extern s32 D_006FFC94[][2];
extern s32 D_0048C020[];
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern u8 D_007209B0[0xE8]; /* the text window's state (func_006ABD70 shows a text) */
extern Entry358F00 D_00358F00[]; /* ends with id 999 */
extern char D_007204E0[];
extern char D_0070DDD0[]; /* a format with one %s */
extern char D_0070DDE8[];
extern u8 D_00723F9F[];
extern u8 *D_00720B84[];
extern s16 D_006FFC30[][5];
extern u8 D_007205E0[];

void func_006AB4B0(void);
void func_006A7BE0(s32 room, s32 *parts);
void admit_map_room_and_mark_its_door_record_groups_candidate(s32 room);
s32 sprintf(char *dst, const char *fmt, ...);
s32 func_006A5BA0(s32 which, s32 a);
void *memset(void *p, s32 c, u32 n);
f32 func_00191B60(f32 x);
u8 *append_item_message_16_color_clut_upload(MapState *st, u8 *p);
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
void func_006A6140(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
s32 func_006A5A30(void);
void initialize_map_texture_three_palettes(s32 a, u8 *p, u16 tbp, MapView *m);
s32 find_map_view_containing_room_with_height_layer_admission_candidate(u8 room, s16 y);
s32 get_session_mode_byte(void);
u32 strlen(const char *s);

/* The map screen. */
void unregister_render_callback(void (*fn)(void));

void func_006B7020(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(void *p, s32 a, u8 b);
void clear_scene_text_counter_and_first_byte_candidate(void);
void request_bank_zero_sound_event_one(void);
void disable_shared_ui_render_callback_when_registered_flag_one_candidate(void);

/* Each frame: the virus gauge opens the map at 95% and at the marks of D_006FFCB0 (when nothing
   holds the virus back), and closes it again below 95% once its time is up. */
f32 Player_GetVirusPercent(void);

void func_006AA8A0(void);
s32 is_session_submode_1_or_2(void);
void tick_actor_stat_threshold_notification(u8 mode);
void Char_TidyItems(DrawObjFull *p);
void cycle_ui_subpage(void);
void func_006AF010(void);
void func_006B3600(void);
void func_006B32D0(void);
void func_006B38E0(void);
void tick_original_options_edit_defaults_quit(void);
void func_006BA610(void);
s32 test_byte_bank_flag_unbounded(u32 n);
#ifdef VERSION_F2
void flSetRenderState(s32 cmd, u32 arg);
#else
int flSetRenderState(int state, u32 value);
#endif
void emit_full_viewport_color_packet(s32 a, s32 b);
void tick_item_message_background_and_enqueue_selected_packet_candidate(u8 *w);
void Loading_Request(void);
void func_006ADE30(s32 a, u8 *out);

extern char D_0070DB70[];
extern char D_0070DB98[];
s32 func_005C1060(DrawObjFull *p);

#ifdef VERSION_F2
void publish_combined_render_mode(s32 a, s32 b);
extern u8 *D_24B22C;
#endif

extern u8 D_00720BE4[]; /* the menu page that is open (4: the options screen, draw_options_screen) */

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

extern Pos16 D_006FEDA0[];

void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(Sprite2 *s, s32 n, u32 color);
void func_006AA0E0(void);
void copy_up_to_sixteen_map_view_identifier(u8 *out);
f32 read_selected_map_view_float_scale(s32 n);
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p);
void func_006AE930(void);

/* (empty) */
void timed_message_expiry_cleanup_original(void) {
}

/* Loads the files screen's background (once, into VRAM) and the room's file texts after it,
   past the map in the map buffer: where they are, or 0. */
#ifdef NON_MATCHING /* memset's argument is reloaded from the global in the original */
s32 func_006A5A30(void) {
    char name[0x100];
    u8 *buf;
    s32 n;

    if (D_0048BF60.unkAE == 0) {
        D_0023BFD4 = (FileBg *)(buf = (u8 *)(((s32)D_00306590.mapBuf + 0x8003F) / 64 * 64));
        memset(D_0023BFD4, 0, 0x594);
        buf = (u8 *)(((s32)buf + 0x5D3) / 64 * 64);
        n = gfx_decode_image_dispatch(D_0070D970, buf, 1, 0);
        if (n == 0) {
            D_0023BFD4 = NULL;
        } else {
            func_006A6140(0, buf, 0x20, FIELD(&D_00306590, u16, 0x56) + 0x400, n);
            D_0048BF60.unkAE = 1;
        }
        if (D_0023BFD4 != NULL) {
            buf += (D_0023BFD4->used + 0x3F) & ~0x3F;
        }
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070D998, D_0070D9B0, D_00306590.scenario);
        } else {
            sprintf(name, D_0070D9D0, D_0070D9B0, D_00306590.scenario);
        }
        if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) == 0) {
            buf = NULL;
        }
    } else {
        buf = (u8 *)D_0023BFB4;
    }
    return (s32)buf;
}
#endif

/* Sets the files screen's background up from its image file: 16 palettes after the image, two
   upload packets after them, and 32 sparks at random. */
#ifdef NON_MATCHING /* frame and loop code match; the tbp argument is kept in s1 and the packet pointer in s2 (original: s2 and s1), and the colour table loops compare into v1 where the original uses at */
void func_006A6140(s32 a, u8 *img, s32 count, s32 tbp, s32 size) {
    FileBg *bg = D_0023BFD4;
    u32 *src;
    u8 *b;
    u8 *q;
    FileBgPart *e;
    u32 *c;
    u8 *p;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;
    s32 vtbp;
    u8 *vsrc;

    if (bg == NULL) {
        return;
    }
    bg->nclut = 16;
    bg->unk44 = count;
    bg->src = img;
    img = (u8 *)(((u32)img + size + 0x3F) & ~0x3F);
    bg->clut = img;
    c = (u32 *)bg->clut;
    p = (u8 *)(((u32)img + bg->nclut * 64 + 0x3F) & ~0x3F);
    memset(c, 0, 4);
    src = D_006FF680;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *src++;
        }
    }
    for (; i < 13; i++) {
        *c++ = src[0];
        for (j = 1; j < 16; j++) {
            *c++ = src[1];
        }
        src += 2;
    }
    b = D_006FF790;
    for (; i < 14; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = (*b++ << 24) | 0xFFFFFF;
        }
    }
    for (; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *b++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    for (i = 0; i < 2; i++) {
        bg->pkt[i] = p;
        q = append_item_message_16_color_clut_upload((MapState *)bg, p);
        p += 0x8000;
        for (e = D_006FF7C0, vtbp = bg->tbp, vsrc = bg->src; e->w != 0; e++) {
            bw = e->w / 64;
            if (bw == 0) {
                bw = 1;
            }
            q = (u8 *)append_gs_image_upload_dma_packet((u32 *)q, (u32)(vsrc + e->ofs), vtbp + e->tbp, bw, 0x14, 0, 0, e->w, e->h);
        }
        bg->pktEnd[i] = q;
    }
    func_006AA0E0();
    bg->unk30 = 0;
    bg->unk34 = bg->pktEnd[0];
    bg->used = (p - bg->src + 0x612) & ~0x3F;
    bg->unk68[0] = 0x7F0;
    bg->unk68[1] = 0x3F0;
    bg->unk68[2] = 0x9D0;
    bg->unk68[3] = 0x5A0;
    bg->unk68[4] = 0x1F0;
    bg->unk68[5] = -0x40;
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((random_number(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        bg->unk22C[i][0] = 0;
        bg->unk22C[i][1] = 0;
        bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
        bg->vel[i][0] = 0.5f * func_00191B60(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        bg->vel[i][1] = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        bg->ofs[i][0] = (s32)(16.0f * func_00191B60(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        bg->ofs[i][1] = (s32)(16.0f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        x = 0x21E;
        bg->pos[i][0] = x + bg->ofs[i][0];
        bg->pos[i][1] = 368.0f + bg->ofs[i][1];
    }
}
#endif

/* The item messages (itmsg, and the English patch's itmsg...e files), the room's, and the
   special items'. */

/* Loads the room's map file into buf: its size, or 0 if it is missing or over 0x78000 bytes. */
s32 Map_LoadFile(void *buf) {
    char name[0x100];
    s32 size;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_0070DA38, D_0070D9B0, D_00306590.scenario);
        size = flFileLength(name);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
        gfx_decode_image_dispatch(name, buf, 1, size);
    } else {
        sprintf(name, D_0070DA48, D_00306590.scenario);
        size = read_room_file(name, buf);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
    }
    return size;
}

/* Opens the map: loads its file (once per room), reads its header, and sets up the floors
   with the one we are on shown. */
s32 load_map_definition_bind_relative(MapView *m) {
    u8 cnt[16];
    u8 *buf;
    MapFloor *r;
    s32 *hdr;
    u8 *q;
    s32 i;
    s32 j;
    s32 f;

    func_003478F0();
    if (D_00306590.unk45 != 1) {
        return 0;
    }
    buf = D_00306590.mapBuf;
    memset(&D_00720AA0, 0, 0xD4);
    if (D_0048BF60.unkAD == 0) {
        if (Map_LoadFile(buf) == 0) {
            return 0;
        }
        D_0048BF60.unkAD = 1;
    }
    m->file = buf;
    hdr = (s32 *)buf;
    q = m->file + hdr[0];
    m->unk34 = hdr[1];
    m->unk38 = m->file + hdr[2];
    m->nfloors = hdr[3];
    m->unk3C = m->file + hdr[4];
    m->unk40 = hdr[5];
    m->unk42 = hdr[6];
    m->unk44 = m->file + hdr[7];
    initialize_map_texture_three_palettes(0, q, FIELD(&D_00306590, u16, 0x56), m);
    r = D_00720AA0.floors;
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
    f = find_map_view_containing_room_with_height_layer_admission_candidate(D_00476DD0[D_0048BF60.unk1D].unk1E2, D_00476DD0[D_0048BF60.unk1D].unk38[1]);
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
    r = D_00720AA0.floors;
    r += m->floor;
    m->unk37 = r->level;
    return func_006A5A30();
}

/* Sets the map module up from the opened map: its tables, its palettes (the second colour
   lit in the two other copies) and its two draw packets after them in p. */
#ifdef NON_MATCHING /* register allocation */
void initialize_map_texture_three_palettes(s32 a, u8 *p, u16 tbp, MapView *m) {
    MapState *st = &D_00720AA0;
    u8 *c;
    u32 *src;
    u8 *q;
    u32 i;
    s32 j;
    s32 k;
    s32 size;

    D_00720AA0.nfloors = m->nfloors;
    D_00720AA0.unk70 = m->unk34;
    D_00720AA0.rooms = (MapRoom *)m->unk38;
    D_00720AA0.floors = (MapFloor *)m->unk3C;
    D_00720AA0.width = (u16)m->unk40 << 8;
    D_00720AA0.height = (u16)m->unk42 << 8;
    switch (D_00720AA0.width) {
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
        src = D_006FF640;
        for (j = 0; j < 16; j++, src++, c += 4) {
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
    size = (st->unk44 * 0x90 + (st->nclut * 0x90 + 0x11F)) & ~0x3F;
    st->tbp = tbp;
    st->tbp2 = tbp + 0x600;
    for (k = 0; k < 2; k++) {
        q = p;
        st->pkt[k] = p;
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
        st->pktEnd[k] = append_map_psm4_texture_upload_reference(st, append_item_message_16_color_clut_upload(st, q + 0x40));
    }
    st->unk30 = 0;
    st->unk34 = st->pktEnd[0];
    st->used = p - m->file;
    st->unk58 = 0;
    st->unk5C = 0;
    st->unk60 = -2;
    st->unk64 = 0;
    st->rgba = 0x80808080;
}
#endif

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The map parts (byte 1 of each) of the floor room is on that belong to this scenario's
   variant of it, for the rooms with such parts. */
void func_006A7BE0(s32 room, s32 *parts) {
    MapState *st = &D_00720AA0;
    MapFloor *f;
    DrawObjFull *p;
    u8 *q;
    s32 n;
    s32 k;
    s32 cnt;
    u8 id;

    if (D_00720AA0.unk18 == NULL) {
        return;
    }
    if (D_00306590.scenario == 1 || D_00306590.scenario == 0x1C || D_00306590.scenario == 2 ||
        D_00306590.scenario == 0x29 ||
        D_00306590.scenario == 0 || D_00306590.scenario == 0x23) {
        if (get_session_mode_byte() == 1) {
            p = &D_00476DD0[D_0048BF60.unk1D];
        } else {
            p = &D_00476DD0[0];
        }
        f = st->floors;
        n = find_map_view_containing_room_with_height_layer_admission_candidate(room, p->unk38[1]);
        if (n == -1) {
            return;
        }
        f += n;
        q = (u8 *)(f->parts + (s32)D_00306590.mapBuf);
        cnt = f->nparts;
        for (k = 0; k < cnt; k++, q += 6) {
            id = st->rooms[q[0]].id;
            if (id != 0 && D_00306590.unk1C == id) {
                *parts++ = q[1];
            }
        }
    }
}

/* The floor of room at height y: the first whose parts include the room, among those of its
   group y is below the next one of; -1 if none. */
#ifdef NON_MATCHING /* the next floor is recomputed from its index in the original */
s32 find_map_view_containing_room_with_height_layer_admission_candidate(u8 room, s16 y) {
    u8 *buf = D_00306590.mapBuf;
    MapState *st = &D_00720AA0;
    u32 n = D_00720AA0.nfloors;
    MapFloor *f;
    u8 *p;
    u32 i;
    u32 j;
    s32 k;

    for (i = 0; i < n; i++) {
        f = &st->floors[i];
        if (i == n - 1 || st->floors[j = i + 1].group != f->group || y < (s16)(s32)st->floors[j].height) {
            p = (u8 *)(f->parts + (s32)buf);
            for (k = 0; k < f->nparts; p += 6, k++) {
                if (room == st->rooms[p[0]].id) {
                    return i;
                }
            }
        }
    }
    return -1;
}
#endif

/* The floors' levels, at most 16. */
void copy_up_to_sixteen_map_view_identifier(u8 *out) {
    u32 i;
    MapFloor *f = D_00720AA0.floors;
    MapState *st = &D_00720AA0;

    for (i = 0; i < st->nfloors; i++, f++) {
        *out++ = f->level;
        if (i == 15) {
            break;
        }
    }
}

/* Floor n's scale. */
f32 read_selected_map_view_float_scale(s32 n) {
    s32 i;
    MapFloor *f = D_00720AA0.floors;

    for (i = 0; i < n; i++, f++) {
    }
    return f->scale;
}

/* Packets uploading the map's palettes. */
u8 *append_item_message_16_color_clut_upload(MapState *st, u8 *p) {
    u32 i;

    for (i = 0; i < st->nclut; i++) {
        p = (u8 *)append_gs_image_upload_dma_packet((u32 *)p, (u32)&st->clut[i * 64], st->tbp2 + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

/* And its texture. */
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p) {
    return (u8 *)append_gs_image_upload_dma_packet((u32 *)p, *(u32 *)&st->unk18, st->tbp, st->width >> 6, 0x14, 0, 0, st->width,
                               st->height);
}

/* Points a pointer at 0x50 bytes into the map block. */
void func_006AA0E0(void) {
    D_006FF8A4[0] = (u8 *)D_0023BFD4 + 0x50;
}

/* The index of id in D_00358F00; -1 when it is not there. */
s32 func_006AAFC0(s32 id) {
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

/* Marks room (and the map parts it shows) seen. */
#ifdef NON_MATCHING /* not matching: 66 instructions differ (original: 89) */
void admit_map_room_and_mark_its_door_record_groups_candidate(s32 room) {
    s32 parts[16];
    MapData *m;
    s32 *r;
    u8 *e;
    s32 n;
    s32 i;
    s32 k;

    func_006AB4B0();
    n = 0;
    m = &D_00720990;
    if (D_00720990.loaded == 0) {
        return;
    }
    m->seen[room] = 1;
    for (i = 15; i >= 0; i--) {
        parts[i] = -1;
    }
    func_006A7BE0(room, parts);
    for (i = 0; i < 16; i++) {
        if (parts[i] != -1) {
            n++;
        }
    }
    for (i = 0; i < 16; i++) {
        if (parts[i] == -1) {
            continue;
        }
        r = m->rooms;
        for (k = 0; k < parts[i]; k++) {
            r = (s32 *)((u8 *)(r + 1) + r[0] * 8);
        }
        if ((u8 *)r >= m->end) {
            continue;
        }
        e = (u8 *)(r + 1);
        if (e != NULL && *(s16 *)e != -1) {
            for (k = 0; k < r[0]; k++, e += 8) {
                e[6] = 1;
            }
        }
    }
}
#endif

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_and_map_12_f2.c. */
/* Reloads the map, when there is one. */
void func_006AB4B0(void) {
    if (D_0023BFB8 != NULL) {
        Map_LoadFile(D_00306590.mapBuf);
        load_map_definition_bind_relative(D_0023BFB8);
    }
}

/* Loads the item messages (which -1: as the state says). */
#ifdef NON_MATCHING /* not matching: File 1: 342 instructions differ (original: 286), File 2: 267 instructions differ (original: 25) */
void func_006AB4E0(s32 which) {
    char name[0x100];
    u8 *buf;
    s32 size;

    if (D_0048BF60.unk28 != 0) {
        return;
    }
    if (which == -1) {
        if (D_0048BF60.unkAC == 0 && D_0048BF60.unkAD == 0) {
            which = 0;
        } else if (D_0048BF60.unkAC != 0) {
            which = 0;
        } else {
            which = 1;
        }
        D_0048BF60.unkAC = 0;
        D_0048BF60.unkAD = 0;
        FIELD(&D_0048BF60, s8, 0xAE) = 0;
    }
    switch (which) {
    case 1:
        D_0048BF60.unkAC = 0;
        break;
    case 0:
    case 2:
    case 3:
        D_0048BF60.unkAD = 0;
        break;
    }
    if (which == 1) {
        if (D_0023BFB8 != NULL) {
            D_0023BFB4 = load_map_definition_bind_relative(D_0023BFB8);
        }
        FIELD(D_0023BFB8, s16, 0x2C) = 0;
        FIELD(D_0023BFB8, s16, 0x2E) = 0;
        if (D_0023BFB4 == 0) {
            D_0048BF60.unkAD = 0;
            return;
        }
        D_0023BFC0 = NULL;
        buf = (u8 *)FIELD(&D_00306590, s32, 0x80);
        D_0023BFC4 = NULL;
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070DAB8, D_0070D9B0);
        } else {
            sprintf(name, D_0070DAC8, D_0070D9B0);
        }
        size = gfx_decode_image_dispatch(name, buf, 1, 0);
        if (size != 0) {
            D_0023BFC0 = buf;
        }
        buf += size;
        if (D_00306590.unk17 == 0) {
            if (D_00306590.unk3D == 0) {
                sprintf(name, D_0070DAE0, D_0070D9B0, D_00306590.scenario);
            } else {
                sprintf(name, D_0070DAF0, D_0070D9B0, D_00306590.scenario);
            }
            size = gfx_decode_image_dispatch(name, buf, 1, 0);
        } else {
            if (D_00306590.unk3D == 0) {
                sprintf(name, D_0070DB08, D_00306590.scenario);
            } else {
                sprintf(name, D_0070DB18, D_00306590.scenario);
            }
            size = read_room_file(name, buf);
        }
        if (size != 0) {
            D_0023BFC4 = buf;
        }
        buf += size;
        if (gfx_decode_image_dispatch(D_0070DB30, buf, 1, 0) != 0) {
            D_0023BFD0 = buf;
        }
        D_0048BF60.unkAD = 1;
        return;
    }
    if (D_0048BF60.unkAC != 0) {
        D_0023BFB4 = func_006A5BA0(which, -1);
        return;
    }
    D_0023BFC0 = NULL;
    buf = (u8 *)FIELD(&D_00306590, s32, 0x80);
    D_0023BFC4 = NULL;
    if (D_00306590.unk3D == 0) {
        sprintf(name, D_0070DAB8, D_0070D9B0);
    } else {
        sprintf(name, D_0070DAC8, D_0070D9B0);
    }
    size = gfx_decode_image_dispatch(name, buf, 1, 0);
    if (size != 0) {
        D_0023BFC0 = buf;
    }
    buf += size;
    if (D_00306590.unk17 == 0) {
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070DAE0, D_0070D9B0, D_00306590.scenario);
        } else {
            sprintf(name, D_0070DAF0, D_0070D9B0, D_00306590.scenario);
        }
        size = gfx_decode_image_dispatch(name, buf, 1, 0);
    } else {
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070DB08, D_00306590.scenario);
        } else {
            sprintf(name, D_0070DB18, D_00306590.scenario);
        }
        size = read_room_file(name, buf);
    }
    if (size != 0) {
        D_0023BFC4 = buf;
    }
    buf += size;
    sprintf(name, D_0070DB58, D_0070D9B0);
    if (gfx_decode_image_dispatch(name, buf, 1, 0) != 0) {
        D_0023BFD0 = buf;
    }
    D_0023BFB4 = func_006A5BA0(which, -1);
}
#endif

/* Copies src to dst with every byte inverted (at most its length), then a 0. */
/* likely: Str_CopyInverted (high; copies a string with every byte inverted;
   not applied: src/online/lobby/chat/pl78.c mentions it) */
void func_006AB960(s8 *src, s8 *dst) {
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
   the options by absolute address. */
/* match: D_00306590's members are read at their absolute addresses (the original has no symbol there) */
void load_loading_message(s32 mode) {
    char name[0x100];
    u8 *buf;
    s32 size;
    s32 base;

    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        base = *(s32 *)0x3065D8;
        D_0023BFCC = base + 0x236000;
        if (mode == 0) {
            buf = (u8 *)(base + 0x214000);
            if (*(s8 *)0x3065A7 == 0) {
                sprintf(name, D_0070DB70, *(u16 *)0x3065AA);
                size = gfx_decode_image_dispatch(name, buf, 1, 0);
                if (size != 0 && (u32)size <= 0x2000) {
                    D_0023BFC8 = (s32)buf;
                } else {
                    D_0023BFC8 = 0;
                }
            } else {
                sprintf(name, D_0070DB98, *(u16 *)0x3065AA);
                size = read_room_file(name, buf);
                if (size != 0 && (u32)size <= 0x2000) {
                    D_0023BFC8 = (s32)buf;
                } else {
                    D_0023BFC8 = 0;
                }
            }
        } else {
            D_0023BFC8 = *(s32 *)0x3065DC;
            if (Map_LoadFile((void *)D_0023BFC8) == 0) {
                D_0023BFC8 = 0;
            }
        }
    }
}

/* Clears the text window. */
void func_006ABBA0(void) {
    D_0023BFCC = 0;
    D_0023BFC8 = 0;
    memset(D_007209B0, 0, sizeof(D_007209B0));
    D_00306590.unk2A = 0;
    timed_message_expiry_cleanup_original();
    D_00306590.unk3E = 0;
}

void func_006AC230(void) {
    Ctrl *c;
    MapScreen *m;
    u32 b;
    s32 x;
    s32 y;
    u32 r;

    b = D_003063E0.cur;
    m = &D_00720BE0;
    c = &D_003063E0;
    x = D_006FFC90[D_00306590.unk2C][0];
    y = D_006FFC94[D_00306590.unk2C][0];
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

/* In modes 0 to 2 (D_00723F9F): clears the map screen's first four bytes and its unk33B4. */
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
        m[0x33B4] = 0;
        break;
    }
}

/* Whether the map screen is up (with 0x63 on; open 2 only when unk1E is set). */
/* likely: Map_IsScreenUp (high; reads the map screen state;
   not applied: src/engine/text/font.c calls it) */
s32 func_006AC490(void) {
    u8 open;

    if ((u8)D_0048BF60.unk63 == 0) {
        return 0;
    }
    open = D_00720BE0.open;
    if (open == 0) {
        return 0;
    }
    if (open == 2 && D_0048BF60.unk1E[0] == 0) {
        return 0;
    }
    return 1;
}

/* Whether the options screen is the open menu page. */
// src: MH2 0x008FE980
s32 QuestNet_IsRunning(void) {
    return D_00720BE4[0] == 4;
}

/* Once a frame: the in-game menu (opened with its buttons when it is closed). */
#ifdef NON_MATCHING /* 6 extra instructions: the original fills the branch delay slots (lui of the pointer table, the first argument of func_005C1060, the reload of 1 before the session-mode test) that ours leaves as nops or moves into the call's slot; the registers, jump table and frame match */
void gameplay_ui_update_dispatch(void) {
    MapScreen *m = &D_00720BE0;
    DrawObjFull *p;
    s32 r;

    if ((u8)D_0048BF60.unk63 == 0) {
        return;
    }
    func_006AC230();
    if (is_session_submode_1_or_2() == 1) {
        p = &D_00476DD0[D_0048BF60.unk1D];
    } else {
        p = D_00476DD0;
    }
    if (m->open != 1 && m->open < 4) {
        tick_actor_stat_threshold_notification(m->open);
    }
    switch (m->open) {
    case 0:
        if (D_0048BF60.unk1E[0] != 0) {
            break;
        }
        r = (u8)func_005C1060(p);
        if (get_session_mode_byte() == 1 && (m->pad & 0x4000)) {
            if (r != 0) {
                func_006AE420(4, D_0048BF60.unk1D);
            }
            return;
        }
        if (r != 1) {
            break;
        }
        if (m->pad & 0x200) {
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = p->kind + 1;
            memset(D_00389740, 0, sizeof(D_00389740));
            func_006AE420(1, p->kind);
        } else if (m->pad & 0x8000) {
            m->pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = p->kind + 1;
            memset(D_00389740, 0, sizeof(D_00389740));
            Char_TidyItems(p);
            func_006AE420(0, p->kind);
            D_00389740[0] = 0;
        }
        break;
    case 1:
        cycle_ui_subpage();
        func_006AA8A0();
        switch (D_00723F9E) {
        default:
            if (m->pad & 0x10) {
                func_006AE930();
            } else if (D_00720BE0.pad & 0x400) {
                m->unk33C0 = 1;
            } else if (m->pad & 0x800) {
                m->unk33C0 = 2;
            }
            break;
        case 0:
            func_006AF010();
            break;
        case 1:
            func_006B3600();
            break;
        case 2:
            func_006B32D0();
            break;
        }
        break;
    case 2:
        func_006B38E0();
        break;
    case 3:
        break;
    case 4:
        tick_original_options_edit_defaults_quit();
        break;
    case 5:
        func_006BA610();
        break;
    }
}
#endif

/* Removes the interface callback and clears two interface flags. */
void reset_ui_aux_flags_and_callback(void) {
    unregister_render_callback(func_006B7020);
    D_0048BF60.unkB0 = 0;
    D_0048BF60.unkB1 = 0;
}

void tick_actor_stat_threshold_notification(u8 mode) {
    GameState *g = &D_0048BF60;
    f32 v = Player_GetVirusPercent();
    s16 pct = v;
    s32 i;
    u32 t;

    if (D_0048BF60.unkBD != 0) {
        reset_ui_aux_flags_and_callback();
        return;
    }
    t = 10.0f * v;
    switch (g->unkB1) {
    case 0:
        if (!(v < 95.0f)) {
#ifdef VERSION_F2
            func_006BC0C0();
#else
            start_or_extend_actor_stat_notification_candidate();
#endif
            return;
        }
        for (i = 0; i < 12; i++) {
            if (t == (u32)(10.0f * D_006FFCB0[i])) {
                if (D_00476DD0[D_0048BF60.unk1D].unkBB6 != 0 || D_00476DD0[D_0048BF60.unk1D].unkBB8 != 0 ||
                    D_00476DD0[D_0048BF60.unk1D].unkBBA != 0) {
                    return;
                }
#ifdef VERSION_F2
                func_006BC0C0();
#else
                start_or_extend_actor_stat_notification_candidate();
#endif
                return;
            }
        }
        break;
    case 1:
        func_006AA8A0();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            g->unkB2--;
            if (g->unkB2 <= 0) {
                reset_ui_aux_flags_and_callback();
            }
        }
        break;
    case 2:
        func_006AA8A0();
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
    unregister_render_callback(func_006B7020);
    g->unkB0 = 0;
    g->unkB1 = 0;
}

/* Closes the map screen. */
/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_and_map_20_f2.c. */
/* likely: Map_Close (high; closes the map screen;
   not applied: src/engine/text/font.c calls it) */
void func_006AE930(void) {
    MapScreen *m;
    s32 k = D_0048BF60.unk1D;

    m = &D_00720BE0;
    D_00476DD0[k].unkBA0 &= ~0x8000;
    switch (m->open) {
    case 0:
        return;
    case 1:
        if (D_0023BFBC[0x310D] != 0) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate((u8 *)&D_00476DD0[k], 2, D_00476DD0[k].unkC7A);
        }
        D_00723F94[0] = 0;
        clear_scene_text_counter_and_first_byte_candidate();
        request_bank_zero_sound_event_one();
        FIELD(&D_0048BF60, s8, 0xB0) = 0;
        break;
    case 2:
        request_bank_zero_sound_event_one();
        break;
    }
    m->open = 0;
    disable_shared_ui_render_callback_when_registered_flag_one_candidate();
    FIELD(&D_0048BF60, s8, 0x1E) = 0;
    set_item_message_cache_control_word_when_allocated_candidate(0);
    reset_ui_aux_flags_and_callback();
}

/* func_006ADE30 into D_007205E0; returns that buffer's part at 0x54. */
u8 *func_006AEF10(s32 a) {
    func_006ADE30(a, D_007205E0);
    return D_007205E0 + 0x54;
}

/* How many of row n's first four entries of D_006FFC30 are in use (not -1). */
s32 count_four_non_sentinel_action_table(s32 n) {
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

/* Clears D_00720B98 and sets D_00720B81. */
void enable_inventory_ui_selection_flag(void) {
    D_00720B98[0] = 0;
    D_00720B81[0] = 1;
}

/* Whether D_00720B84's record differs from (a, b, c): its bytes 0 and 1 and its word at 2. */
s32 func_006B1CB0(s32 a, s32 b, s32 c) {
    u8 *p = D_00720B84[0];

    if (p[0] != a) {
        return 1;
    }
    if (FIELD(p, u16, 0x2) != c) {
        return 1;
    }
    return p[1] != b;
}

/* Draws a 40 by 16 sprite at the position the table gives for entry n. */
void func_006B5440(s32 n) {
    Sprite2 s;

    s.id = 0x12;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDA0[n].x;
    s.y = D_006FEDA0[n].y;
    s.w = 0x28;
    s.h = 0x10;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
}

/* The text for D_0023BFBC's unk3040 (formatted from its string at 8, or D_0070DDE8 when there
   is none) in D_007204E0; clears unk3073. */
char *format_inventory_item_use_confirmation_in_shared_buffer_candidate(void) {
    if (FIELD(D_0023BFBC, u8 *, 0x3040) != NULL) {
        sprintf(D_007204E0, D_0070DDD0, FIELD(D_0023BFBC, u8 *, 0x3040) + 8);
    } else {
        strcpy(D_007204E0, D_0070DDE8);
    }
    FIELD(D_0023BFBC, u8, 0x3073) = 0;
    return D_007204E0;
}

/* Takes the count from D_0023BFB4's first byte into the map work's unk3078 and counts how many
   of that many flags are set (all of them while flag 0x5B is). */
s32 func_006B6C00(void) {
    s32 n;
    s32 i;

    if (D_0023BFB4 == 0) {
        return 0;
    }
    FIELD(D_0023BFBC, s16, 0x3078) = *(u8 *)D_0023BFB4;
    for (i = 0, n = 0; i < FIELD(D_0023BFBC, s16, 0x3078); i++) {
        if (disabled_feature_query_zero(0x5B) == 0) {
            if (test_byte_bank_flag_unbounded(i) == 1) {
                n++;
            }
        } else {
            n++;
        }
    }
    return n;
}

/* Draws the map work (tick_item_message_background_and_enqueue_selected_packet_candidate) and the loading request with their render states. */
void func_006B9390(void) {
    flSetRenderState(0x6C, 1);
    emit_full_viewport_color_packet(0, 0);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
#ifdef VERSION_F2
    tick_item_message_background_and_enqueue_selected_packet_candidate(D_24B22C);
#else
    tick_item_message_background_and_enqueue_selected_packet_candidate(D_0023BFBC);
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
    publish_combined_render_mode(4, 5);
#endif
}
