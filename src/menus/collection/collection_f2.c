// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_f2.c */
/* DEMO.BIN, File 2 only: the Collection menu ("COLLECTION MENU", "DATA CONVERT"), its work block D_0024B074
   and the list screen's D_0024B078. */
#include "common.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
extern ShopWork *D_0024B078;
char D_0056C030[] = "%sdm%03d.bin";       /* a path format */
extern char D_0056C040[];
extern u16 D_003137BA[];
extern s32 D_003137FC[];        /* File 2's D_00306590 (Options) at 0x5C; include/options.h lacks File 2's layout */
extern s32 D_00311D34[];
extern volatile s16 D_003064FC[];   /* the left stick (File 1's D_003064FC) */
extern volatile s16 D_003064FE[];
char D_0056B9C8[] = "COLLECTION";       /* "COLLECTION" */
char D_0056BC60[] = "COLLECTION MENU";       /* "COLLECTION MENU" */
char D_0056BC70[] = "DATA CONVERT";       /* "DATA CONVERT" */

s32 Vram_AllocBlock(u32 size);
void set_font_line_and_advance_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 a);
void set_active_font_palette_index_word(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);

void clr_eft_work(void);
void load_font_and_start_text_list(s32 mode);
void unregister_render_callback(void (*fn)(void));
void register_unique_render_callback_up(void (*fn)(void));
void set_palette_entry_opaque(s32 a);
void release_assets_by_key_range(s32 id, s32 n);
void stop_three_stream_channels(void);
void func_001AEFE0(s32 a);
void release_vram_block(u16 id);
void flPS2ReleaseSystemMemory(void *p);
void func_005442B0(void);
void func_00549DA0(void);
void func_00545F80(void);
void func_00548CE0(void);
void func_005458B0(void);
void func_00545700(s32 x, s32 y, s32 w, s32 h);
void func_005466E0(void);
void func_0054EED0(void);
s32 func_00549A20(s32 row, s32 n);
void flMemcpy(void *dst, const void *src, s32 n);
extern u8 D_00311D53[];
extern u8 D_00311D55[];
extern u8 D_00311D38[];
extern u32 D_003130BC[];
extern u32 D_00312758[];
extern u8 D_00301D60[];         /* the system save */

/* The files that unlock things (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */
extern UnlockFile D_0035A080[];

/* The unlockable list of the second screen. */
typedef struct {
    u16 unk0;
    u16 n;                  /* 0x2 */
    u16 unk4;
    s16 id;                 /* 0x6 */
} UnlockItem;
UnlockItem D_00565450[14] = {
    { 1, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 2, 2, 2 },
    { 1, 3, 3, 3 },
    { 1, 4, 4, 4 },
    { 1, 5, 5, 5 },
    { 1, 6, 6, 6 },
    { 1, 7, 7, 7 },
    { 1, 8, 8, 8 },
    { 1, 9, 9, 9 },
    { 1, 10, 10, 10 },
    { 1, 11, 11, 11 },
    { 1, 12, 12, 12 },
    { 1, 13, 13, 13 },
};


/* A packed table being appended to (0x18-byte records, their offsets relative to its base). */
typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    s32 unk8;
    s32 unkC;
    u8 *rec;                /* 0x10 */
} PackTable;
/* A movie's subtitle record (0x18 bytes). */
typedef struct {
    u16 unk0;
    u16 time;               /* 0x2: the frame it shows on (0xFFFF ends) */
    u16 unk4;
    s16 line;               /* 0x6: its entry of the text file */
    s32 frames;             /* 0x8: how long */
    u8 unkC[0xC];
} SubtitleRec;

/* The subtitle files added to others (D_00568950). */
typedef struct {
    s32 b;
    s32 c;
    s32 d;                  /* -1: the movie's own */
} SubtitleAdd;

typedef struct {
    u8 unk0[0xC];
    u8 unkC;
} CardMsgWork;

extern SubtitleAdd D_00568950[];
SpriteBox D_00568AE0[15] = {
    { 68, 312, 32, 32, 0xFFFFFFFFU, 64, 192, 32, 32 },
    { 540, 312, 32, 32, 0xFFFFFFFFU, 96, 192, 32, 32 },
    { 68, 376, 32, 32, 0xFFFFFFFFU, 64, 256, 32, 32 },
    { 540, 376, 32, 32, 0xFFFFFFFFU, 96, 256, 32, 32 },
    { 76, 344, 488, 32, 0xFFFFFFFFU, 74, 224, 16, 32 },
    { 100, 312, 440, 32, 0xFFFFFFFFU, 88, 192, 16, 32 },
    { 100, 376, 440, 32, 0xFFFFFFFFU, 88, 256, 16, 32 },
    { 68, 312, 32, 32, 0xFFFFFFFFU, 0, 192, 32, 32 },
    { 540, 312, 32, 32, 0xFFFFFFFFU, 32, 192, 32, 32 },
    { 68, 376, 32, 32, 0xFFFFFFFFU, 0, 256, 32, 32 },
    { 540, 376, 32, 32, 0xFFFFFFFFU, 32, 256, 32, 32 },
    { 68, 344, 32, 32, 0xFFFFFFFFU, 0, 224, 32, 16 },
    { 540, 344, 32, 32, 0xFFFFFFFFU, 32, 224, 32, 16 },
    { 100, 312, 440, 32, 0xFFFFFFFFU, 24, 192, 16, 32 },
    { 100, 376, 440, 32, 0xFFFFFFFFU, 24, 256, 16, 32 },
};
char D_0056C050[] = "dm%02d%02d%c.bin";       /* the subtitle file's path format */
extern u8 D_003137AC[];         /* 1: 30 frames a second */
extern s32 *D_002496A0[2];
s32 func_0054EE50(u8 *file, PackTable *t);
s32 func_0054ED50(PackTable *src, PackTable *dst);
void load_item_menu_list_entry(s32 a);
void func_001C2920(void);
void func_001C2930(void);
void advance_queued_text_lifetimes(void);
void clear_ui_render_state_and_register(void);
void clear_resident_text_queue_work_only(void);
void draw_queued_messages(void);
void create_text_message_unless_suppressed(s32 a, s32 b, u8 *c, s32 d, s32 e, u8 *f);
void *memset(void *p, s32 c, u32 n);
void func_0054E9F0(s32 *out);
void func_0054EA60(s32 a, s32 b, s32 c, s32 d);
s32 rescache_lookup_current(s32 id);
void emit_textured_sprite_from_desc(SpriteBox *s);
char **func_001C1D40(void);

/* match: func_005446C0 passes its screen to these, as the original does, so they have no prototypes here. */
void func_00546170();
void func_00546190();
void func_005461B0();
void func_005459A0(void *w);
void func_00544D10();
int sprintf(char *s, const char *fmt, ...);
extern char D_0056BC80[];       /* a text file's name from an entry's */
u32 *append_gs_image_upload_dma_packet(u32 *p, u8 *src, s32 dbp, s32 dbw, s32 psm, s32 x, s32 y, s32 w, s32 h);
void func_00546870(u32 *p, void *arg);
void func_0054A190(ShopWork *l);
void initialize_render_state_if_flag_clear(void);
void publish_combined_render_mode(s32 a, s32 b);
void flSetRenderState(s32 cmd, u32 arg);
extern u32 flPs2VIF1Control[];
s32 flPS2DmaAddQueue(u32 entry, void *q);
void flPS2DmaWait(void);
s32 measure_text_width(char *s);
void decode_ff_xor_message_string(char *s, char *out);
void *open_archive_member_by_name(char *name, s32 mode);
s32 ADXF_GetFsizeSct(void *adxf);
s32 ADXF_ReadNw(void *adxf, s32 sectors, void *buf);
s32 ADXF_GetStat(void *adxf);
void ADXF_Close(void *adxf);
void *memcpy(void *dst, const void *src, u32 n);
void func_005485F0(s32 a);

char D_0056BC50[] = "GALLERY.DAT";
void *flPS2GetSystemMemoryHandle(u32 size, s32 mode);
u32 flPS2GetSystemBuffAdrs(void *handle);
void func_005447E0(void);
void func_00544B40(void);
void initialize_model_part_record_arena(s32 a);
void func_00547C50(s32 a);

/* Starts the Collection menu in the task's memory: the shop's work, then its own (D_0024B074) with the draw
   buffers, and the list file loaded after them with the arrays its counts ask for; then the file loads. */
void func_005448B0(u8 *w) {
    u8 *buf;
    u32 queue;
    s32 size;

    func_001AEFE0(0);
    func_005447E0();
    D_0024B078 = (ShopWork *)w;
    memset(D_0024B078, 0, sizeof(ShopWork));
    D_0024B074 = (CollectionWork *)(w + 0xB40);
    memset(D_0024B074, 0, sizeof(CollectionWork));
    D_0024B074->unk40 = flPS2GetSystemMemoryHandle(0x38283F, 1);
    D_0024B074->pics = (CollectionPic *)((flPS2GetSystemBuffAdrs(D_0024B074->unk40) + 0x3F) & ~0x3F);
    /* match: added as a number (seven CollectionPic slots in) */
    D_0024B074->unk2114 = (u8 *)((u32)D_0024B074->pics + 7 * sizeof(CollectionPic));
    queue = (u32)(w + 0xB40 + sizeof(CollectionWork) + 0x3F) & ~0x3F;
    buf = (u8 *)((queue + 0x4BF) & ~0x3F);
    D_0024B074->queue[0] = queue;
    D_0024B074->queue[1] = queue + 0x240;
    D_0024B074->unk2244 = (u32 *)buf;
    size = gfx_decode_image_dispatch(D_0056BC50, D_0024B074->unk2244, 0x10001, 0);
    if (size != 0) {
        u8 *p = (u8 *)D_0024B074->unk2244;    /* match: the header and then the arrays through one pointer */

        D_0024B074->unk2248 = (CollectionEntry *)(p + ((u32 *)p)[0]);
        D_0024B074->unk224C = ((u32 *)p)[1];
        D_0024B074->unk2250 = (CollectionFile *)((u8 *)D_0024B074->unk2244 + ((u32 *)p)[2]);
        D_0024B074->unk2254 = ((u32 *)p)[3];
        D_0024B074->unk2258 = (CollectionRow *)((u8 *)D_0024B074->unk2244 + ((u32 *)p)[4]);
        D_0024B074->unk225C = ((u32 *)p)[5];
        D_0024B074->unk2260 = (CollectionRow *)((u8 *)D_0024B074->unk2244 + ((u32 *)p)[6]);
        D_0024B074->unk2264 = ((u32 *)p)[7];
        D_0024B074->unk2268 = (CollectionRow *)((u8 *)D_0024B074->unk2244 + ((u32 *)p)[8]);
        D_0024B074->unk226C = ((u32 *)p)[9];
        p = (u8 *)D_0024B074->unk2244 + size;
        D_0024B074->unk2274 = p;
        p += D_0024B074->unk224C;
        D_0024B074->unk2278 = p;
        p += D_0024B074->unk2254;
        D_0024B074->unk2288 = p;
        p += D_0024B074->unk224C;
        D_0024B074->unk228C = p;
        p += D_0024B074->unk2254;
        D_0024B074->unk229C = p;
        p += D_0024B074->unk224C;
        D_0024B074->unk22A0 = p;
        p += D_0024B074->unk2254;
        buf = (u8 *)(((u32)p + 0x3F) & ~0x3F);
        D_0024B074->unk2270 = buf;
        buf += 0x100000;        /* the load buffer's size */
        func_00544B40();
    }
    D_0024B074->unk22D8 = D_0024B074->unk2270;
    D_0024B074->unk22DC = (s32 *)((u32)D_0024B074->unk22D8 + 0x8000);
    D_0024B074->unk22BC = buf - (w + 0xB40);
    initialize_model_part_record_arena(0x400);
    D_0024B074->unkE8 = 0;
    func_00547C50(0);
    load_font_and_start_text_list(7);
    clear_ui_render_state_and_register();
}

extern u8 D_00568530[];
extern u8 D_00568570[], D_005685B6[], D_005685C4[];
SpriteBox D_005685E0[15] = {
    { 68, 276, 32, 32, 0xFFFFFFFFU, 64, 192, 32, 32 },
    { 540, 276, 32, 32, 0xFFFFFFFFU, 96, 192, 32, 32 },
    { 68, 340, 32, 32, 0xFFFFFFFFU, 64, 256, 32, 32 },
    { 540, 340, 32, 32, 0xFFFFFFFFU, 96, 256, 32, 32 },
    { 76, 308, 488, 32, 0xFFFFFFFFU, 74, 224, 16, 32 },
    { 100, 276, 440, 32, 0xFFFFFFFFU, 88, 192, 16, 32 },
    { 100, 340, 440, 32, 0xFFFFFFFFU, 88, 256, 16, 32 },
    { 68, 276, 32, 32, 0xFFFFFFFFU, 0, 192, 32, 32 },
    { 540, 276, 32, 32, 0xFFFFFFFFU, 32, 192, 32, 32 },
    { 68, 340, 32, 32, 0xFFFFFFFFU, 0, 256, 32, 32 },
    { 540, 340, 32, 32, 0xFFFFFFFFU, 32, 256, 32, 32 },
    { 68, 308, 32, 32, 0xFFFFFFFFU, 0, 224, 32, 16 },
    { 540, 308, 32, 32, 0xFFFFFFFFU, 32, 224, 32, 16 },
    { 100, 276, 440, 32, 0xFFFFFFFFU, 24, 192, 16, 32 },
    { 100, 340, 440, 32, 0xFFFFFFFFU, 24, 256, 16, 32 },
};
char **func_001C1DA0(void);
void func_0054C050(void *items, void *font, s32 n, u32 color);

/* The Collection menu's screen: its title and two entries (the one not picked by sel greyed), the frame
   (D_005685E0, u1 and v1 given as sizes), the centred heading and the picked entry's four lines. unk22B0's
   kinds 4 and 5 leave out the frame and the lines. */
void func_00543C40(void) {
    /* match: this declaration order */
    s32 y;
    s8 *o;
    s32 i;
    s32 tex;
    char **lines;
    CollectionWork *w;
    char **msg;
    SpriteBox *p;
    SpriteBox s;

    func_0054C050(D_00568570, D_00568530, 5, -1);
    w = D_0024B074;
    o = w->unk22B0;
    if (o == NULL || !((u32)(o[2] - 4) <= 1)) {
        if (w->sel == 0) {
            func_0054C050(D_005685B6, D_00568530, 1, -1);
            func_0054C050(D_005685C4, D_00568530, 1, 0xFF505050);
        } else {
            func_0054C050(D_005685B6, D_00568530, 1, 0xFF505050);
            func_0054C050(D_005685C4, D_00568530, 1, -1);
        }
        tex = rescache_lookup_current(0xC);
        if (tex != 0) {
            flSetRenderState(0xD, 0);
            flSetRenderState(0x5F, 5);
            flSetRenderState(0x60, 0);
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            publish_combined_render_mode(4, 5);
            for (p = D_005685E0, i = 0; i < 15; i++) {
                s = *p;
                p++;
                s.u1 += s.u0;
                s.v1 += s.v0;
                emit_textured_sprite_from_desc(&s);
            }
        }
    }
    msg = func_001C1DA0();
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x18);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    {
        s32 chars = measure_text_width(msg[4]);     /* match: a local, for the multiply's registers */

        set_active_font_cursor_xy((0x280 - chars * 12) / 2, 0x32);
    }
    draw_text_at_cursor(msg[4]);
    o = D_0024B074->unk22B0;
    if (o != NULL && (o[2] == 4 || o[2] == 5)) {
        return;
    }
    y = 0x130;
    set_active_font_packed_rgba(0x80008080);
    set_font_line_and_advance_size(0x14);
    lines = D_0024B074->sel == 0 ? &msg[5] : &msg[9];
    for (i = 0; i < 4; i++, y += 0x16) {
        set_active_font_cursor_xy(0x74, y);
        draw_text_at_cursor(*lines++);
    }
}

extern f32 D_0024B098, D_0024B09C;      /* the background's scroll */
extern f32 D_00249198, D_002491EC;      /* its speeds */
void request_bank_twelve_sound_by_event(s32 id);
void func_001C2A50(s32 a, s32 b);
s32 func_001C2E20(void);
s32 McActResult(void);
void func_00544250(s32 w);      /* (title_screen/own1_f2.c; the task's address) */
void func_00543C40(void);

/* The Collection menu's task (its step at 2; the work from 0x228): fades in, waits for a choice (buttons 1 and 2
   pick, 0x20 takes it, 0x10 leaves), fades out through func_001C2A50, then goes back unless McActResult is good
   for the second entry. The background scrolls once set up. */
void func_00543F50(s8 *w) {
    if (w[2] != 0) {
        D_0024B074->unk22B0 = w;
        D_0024B098 += D_00249198;
        if (D_0024B098 >= 512.0f) {
            D_0024B098 -= 512.0f;
        }
        D_0024B09C += D_002491EC;
        if (D_0024B09C >= 512.0f) {
            D_0024B09C -= 512.0f;
        }
    }
    switch (w[2]) {
    case 0:
        load_font_and_start_text_list(7);
        D_0024B074 = (CollectionWork *)(w + 0x228);
        memset(D_0024B074, 0, sizeof(CollectionWork));
        register_unique_render_callback_up(func_005442B0);
        register_unique_render_callback_up(func_00543C40);
        func_001BA7A0(8);
        D_0024B074->unk22B0 = w;
        D_0024B074->unk24 = 0x14;
        w[2]++;
        break;
    case 1:
        if (--D_0024B074->unk24 == 0) {
            w[2]++;
        }
        break;
    case 2: {
        u16 pad = *(u16 *)(w + 0x58);

        if ((pad & 1) && D_0024B074->sel != 0) {
            request_bank_twelve_sound_by_event(2);
            D_0024B074->sel = 0;
        } else if ((pad & 2) && D_0024B074->sel == 0) {
            request_bank_twelve_sound_by_event(2);
            D_0024B074->sel = 1;
        } else {
            u16 hit = *(u16 *)(w + 0x52);

            if (hit & 0x20) {
                request_bank_twelve_sound_by_event(4);
                w[2]++;
            } else if (hit & 0x10) {
                request_bank_twelve_sound_by_event(1);
                func_001BA7A0(7);
                D_0024B074->unk24 = 0x14;
                w[2] = 0x63;
            }
        }
        break;
    }
    case 3:
        if (D_0024B074->sel == 0) {
            func_001C2A50(5, 1);
        } else {
            func_001C2A50(5, 2);
        }
        w[2]++;
        break;
    case 4:
        if (func_001C2E20() == 0) {
            if (D_0024B074->sel == 1 && McActResult() >= 0) {
                func_001C2A50(1, 1);
                w[2]++;
            } else {
                D_0024B074->unk24 = 5;
                w[2] = 1;
            }
        }
        break;
    case 5:
        if (func_001C2E20() == 0) {
            D_0024B074->unk24 = 5;
            w[2] = 1;
        }
        break;
    case 0x63:
        if (--D_0024B074->unk24 == 0) {
            func_00544250((s32)w);
        }
        break;
    }
}

void func_00546290(void);
void func_00546420(void);
void func_00544690(u8 *w);
void func_005448B0(u8 *w);
void func_005403B0(void *w);
void func_001DAC90(void);
void clear_voice_archive_slot_bytes(void);
void func_001DAC60(void);
void unregister_render_callback(void (*fn)(void));
void func_00549BB0(s8 *w);      /* (the screens: some take no argument) */
void func_005450A0(s8 *w);
void func_00545B20(s8 *w);
void func_00546180(s8 *w);
void func_005461A0(s8 *w);
void func_005461C0(s8 *w);

/* The Collection's task (its step at 2): sets the menu's work up at 0x228, waits for the task's unk68 before
   going to the menu (func_00544690), then runs the screen D_0024B074->mode picks with the pad's buttons, and
   leaves. The background scrolls once set up. */
void f2_func_00544370(s8 *w) {
    if (w[2] != 0) {
        D_0024B074->unk22B0 = w;
        D_0024B098 += D_00249198;
        if (D_0024B098 >= 512.0f) {
            D_0024B098 -= 512.0f;
        }
        D_0024B09C += D_002491EC;
        if (D_0024B09C >= 512.0f) {
            D_0024B09C -= 512.0f;
        }
    }
    switch (w[2]) {
    default:
        return;
    case 0:
        func_001DAC90();
        clear_voice_archive_slot_bytes();
        func_005448B0((u8 *)w + 0x228);
        register_unique_render_callback_up(func_005442B0);
        w[2]++;
        break;
    case 1:
        D_0024B074->pressed = *(u16 *)(w + 0x58);
        D_0024B074->unk36 = *(u16 *)(w + 0x56);
        D_0024B074->unk38 = *(u16 *)(w + 0x5A);
        if (*(s32 *)(w + 0x68) == 0) {
            func_00544690((u8 *)w);
        }
        break;
    case 2:
        D_0024B074->pressed = *(u16 *)(w + 0x58);
        D_0024B074->unk36 = *(u16 *)(w + 0x56);
        D_0024B074->unk38 = *(u16 *)(w + 0x5A);
        switch (D_0024B074->mode) {
        case 0:
            break;
        case 1:
            func_00549BB0(w);
            break;
        case 2:
            func_005450A0(w);
            break;
        case 3:
            func_00545B20(w);
            break;
        case 4:
            func_00546180(w);
            break;
        case 5:
            func_005461A0(w);
            break;
        case 6:
            func_005461C0(w);
            break;
        }
        func_00546290();
        break;
    case 3:
        break;
    case 4:
        load_font_and_start_text_list(6);
        func_001DAC60();
        unregister_render_callback(func_005442B0);
        func_00546420();
        func_005403B0(w);
        break;
    }
}

/* Clears the effect work, sets a collection menu field and loads font 6. */
void func_005445A0(void) {
    clr_eft_work();
    ((s8 *)D_0024B074->unk22B0)[2] = 4;
    load_font_and_start_text_list(6);
}

/* Moves the collection menu to mode 2 with the given selection and removes its two draw callbacks. */
void func_005445E0(s32 sel) {
    D_0024B074->mode = 2;
    D_0024B074->unk8 = 0;
    D_0024B074->sel = sel;
    unregister_render_callback(func_005442B0);
    unregister_render_callback(func_00549DA0);
}

/* Moves the collection menu to mode 3 with the given selection. */
void func_00544630(s32 sel) {
    D_0024B074->mode = 3;
    D_0024B074->unk8 = 0;
    D_0024B074->sel = sel;
}

/* Moves the collection menu to mode 1 with no selection and marks entry 0 of w as 2. */
void func_00544690(u8 *w) {
    w[2] = 2;
    D_0024B074->mode = 1;
    D_0024B074->unk8 = 0;
    D_0024B074->sel = 0;
}

/* The menu: "COLLECTION" or "DATA CONVERT", the picked one highlighted. */
void func_00544B50(void) {
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x18);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808000);
    set_active_font_cursor_xy(0x40, 0x20);
    draw_text_at_cursor(D_0056BC60);
    set_font_line_and_advance_size(0x10);
    set_active_font_cursor_xy(0x40, 0x38);
    if (D_0024B074->sel == 0) {
        set_active_font_packed_rgba(0x80008080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(D_0056B9C8);
    set_active_font_cursor_xy(0x40, 0x48);
    if (D_0024B074->sel == 1) {
        set_active_font_packed_rgba(0x80008080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(D_0056BC70);
}

/* Sets up the collection screen's work area: clears its counters and reserves its video memory. */
void func_00544C40(void) {
    D_0024B074->unk54 = 0;
    D_0024B074->unk50 = D_0024B074->unk54;
    D_0024B074->unk58 = D_0024B074->unk54;
    D_0024B074->unk5C = 7;
    D_0024B074->unk2218 = (u16)Vram_AllocBlock(0x82000);
    D_0024B074->unk221C = D_0024B074->unk2218;
    D_0024B074->unk2220 = D_0024B074->unk221C + 0x800;
    D_0024B074->entries = (CollectionEntry *)D_0024B074->unk2250;
    D_0024B074->unk4C = D_0024B074->unk2254;
    D_0024B074->unk9C = 1;
    D_0024B074->unkA0 = 0;
    D_0024B074->zoom = 1.0f;
    D_0024B074->shown = 1.0f;
    D_0024B074->unk3D = 0;
    D_0024B074->unk3C = 0;
    register_unique_render_callback_up(func_005458B0);
}

/* L1 and R1 move between the screens 2 to 6: 1 when one was changed to. */
s32 func_005446C0(void *w) {
    s32 mode;

    if (D_0024B074->pressed & 0x800) {
        mode = D_0024B074->mode - 1;
        if (mode <= 0) {
            mode = 6;
        }
    } else if (D_0024B074->pressed & 0x400) {
        mode = D_0024B074->mode + 1;
        if (mode >= 7) {
            mode = 2;
        }
    } else {
        return 0;
    }
    switch (D_0024B074->mode) {
    case 0:
    case 1:
        break;
    case 2:
        func_00544D10(w);
        break;
    case 3:
        func_005459A0(w);
        break;
    case 4:
        func_00546170(w);
        break;
    case 5:
        func_00546190(w);
        break;
    case 6:
        func_005461B0(w);
        break;
    }
    D_0024B074->unk8 = 0;
    D_0024B074->mode = mode;
    return 1;
}

/* Asks for entry i's file: name2118 from D_0056BC80 and the entry's name, or empty. */
void func_00544DA0(s32 i) {
    char buf[0x40];
    CollectionFile *e;

    D_0024B074->name[0] = 0;
    if (i < D_0024B074->unk4C) {
        e = (CollectionFile *)D_0024B074->entries;
        e += i;
        if (e->name[0] != 0) {
            decode_ff_xor_message_string(e->name, buf);
            sprintf(D_0024B074->name, D_0056BC80, buf);
        }
    }
}

/* The left stick as d-pad bits into stick. */
void func_00544E20(void) {
    D_0024B074->stick = 0;
    if (D_003064FC[0] > 0) {
        D_0024B074->stick |= 8;
    }
    if (D_003064FC[0] < 0) {
        D_0024B074->stick |= 4;
    }
    if (D_003064FE[0] > 0) {
        D_0024B074->stick |= 2;
    }
    if (D_003064FE[0] < 0) {
        D_0024B074->stick |= 1;
    }
}

/* Keeps *v from going past max, or below min. */
static inline void LimitHigh(f32 *v, f32 max) {
    if (!(*v <= max)) {
        *v = max;
    }
}

/* match: the helpers take the member's address, which gives the original's stores. */
static inline void SetCapped(f32 *v, f32 x, f32 max) {
    if (!(max <= x)) {
        *v = x;
    } else {
        *v = max;
    }
}

static inline void SetFloored(f32 *v, f32 x, f32 min) {
    if (min < x) {
        *v = x;
    } else {
        *v = min;
    }
}

/* Moves a picture's place *v so that its size size still reaches edge. */
static inline void KeepCovered(f32 *v, f32 size, f32 edge) {
    if (size + *v < edge) {
        *v = edge - size;
    }
}

static inline void PullBack(f32 *v, f32 by) {
    *v -= by;
}

#ifdef NON_MATCHING   /* DELAY-SLOT: three delay slots the original leaves empty are filled; 91 words at -O3,p */
/* Zooms the picture (640 x 402) from shown toward zoom about its middle, keeping it over the screen. */
void func_00544EB0(void) {
    f32 d;
    f32 right;
    f32 bottom;

    if (D_0024B074->shown < D_0024B074->zoom) {
        d = D_0024B074->zoom - D_0024B074->shown;
        D_0024B074->x += 640.0f * d / 2.0f;
        D_0024B074->y += 402.0f * d / 2.0f;
        LimitHigh(&D_0024B074->x, 0.0f);
        LimitHigh(&D_0024B074->y, 22.0f);
        right = 640.0f * D_0024B074->shown + D_0024B074->x;
        bottom = 402.0f * D_0024B074->shown + D_0024B074->y;
        if (right < 640.0f) {
            PullBack(&D_0024B074->x, right - 640.0f);
        }
        if (bottom < 425) {
            D_0024B074->y -= bottom - 425;
        }
    } else if (!(D_0024B074->shown <= D_0024B074->zoom)) {
        d = D_0024B074->shown - D_0024B074->zoom;
        D_0024B074->x -= 640.0f * d / 2.0f;
        D_0024B074->y -= 402.0f * d / 2.0f;
        if (640.0f * D_0024B074->shown + D_0024B074->x < 640.0f) {
            D_0024B074->x = 640.0f - 640.0f * D_0024B074->shown;
        }
        if (402.0f * D_0024B074->shown + D_0024B074->y < 425) {
            D_0024B074->y = 425 - 402.0f * D_0024B074->shown;
        }
    }
}
#endif

extern f32 D_00249210;          /* the zoom's step */
/* The alpha byte of a packed colour. */
#define COLOR_ALPHA(c) (((c) >> 24) & 0xFF)
#define SET_COLOR_ALPHA(c, a) ((c) = ((c) & 0xFFFFFF) | ((((a) & 0xFF) << 24) & 0xFF000000))
void func_00544C40(void);
void func_00544DA0(s32 i);
void func_00544E20(void);
s32 func_005461D0(s32 a, s32 slot, s32 c);
s32 func_00546240(s32 slot);
s32 func_005463F0(void);
void func_00546590(void);
void func_005467A0(u32 color);
void func_00544EB0(void);
void lz_decompress_halfwords(void *src, void *dst);

/* The Collection's picture screen (D_0024B074->unk8 is its step): loads the picked file's picture and fades it
   in, then zooms and scrolls it, toggles the help (0x200), moves to the previous or next file func_00549A20
   accepts (0x800, 0x400), or leaves (func_005463F0). */
/* match: the two search loops share their exits by goto; step and color are held as pointers. */
void func_005450A0(s8 *w) {
    u8 *step;

    func_00544E20();
    step = &D_0024B074->unk8;
    switch (*step) {
    case 0:
        func_00544C40();
        D_0024B074->unk8++;
        /* fallthrough */
    case 1:
        D_0024B074->unkA0 = D_0024B074->sel;
        D_0024B074->unk8++;
        /* fallthrough */
    case 2:
        func_00544DA0(D_0024B074->unkA0);
        if (D_0024B074->name[0] == 0) {
            D_0024B074->sel = (s16)D_0024B074->unkA0;
            D_0024B074->unk8 = 1;
            break;
        }
        D_0024B074->unk8++;
        /* fallthrough */
    case 3:
        if (func_005461D0(D_0024B074->unkA0, D_0024B074->unk54, 0) != 0) {
            break;
        }
        D_0024B074->unk8++;
        /* fallthrough */
    case 4:
        if (func_00546240(D_0024B074->unk54) == 0) {
            break;
        }
        lz_decompress_halfwords(D_0024B074->unk2110, &D_0024B074->pics[D_0024B074->unk54]);
        D_0024B074->unk3C = 0;
        func_00546590();
        D_0024B074->zoom = 1.0f;
        D_0024B074->shown = 1.0f;
        D_0024B074->x = 0.0f;
        D_0024B074->y = 22.0f;
        D_0024B074->unk8 = 10;
        D_0024B074->tint = 0x808080;
        break;
    case 5: {
        s32 sel;

        if (func_005463F0() != 0) {
            request_bank_twelve_sound_by_event(7);
            func_00544D10(w);
            func_00544690((u8 *)w);
            break;
        }
        if (D_0024B074->pressed & 0x200) {
            request_bank_twelve_sound_by_event(0);
            D_0024B074->unk3D ^= 1;
        }
        sel = D_0024B074->sel;
        if (D_0024B074->pressed & 0x800) {
            do {
                if (sel != 0) {
                    sel--;
                } else {
                    sel = D_0024B074->unk4C - 1;
                }
                if (sel == D_0024B074->sel) {
                    goto check_leave;
                }
            } while (func_00549A20(0, sel) == 0);
            D_0024B074->unk3C = 2;
            goto load_picked;
        } else if (D_0024B074->pressed & 0x400) {
            do {
                if (sel != D_0024B074->unk4C - 1) {
                    sel++;
                } else {
                    sel = 0;
                }
                if (sel == D_0024B074->sel) {
                    goto check_leave;
                }
            } while (func_00549A20(0, sel) == 0);
            D_0024B074->unk3C = 1;
        load_picked:
            request_bank_twelve_sound_by_event(4);
            D_0024B074->unkA0 = sel;
            func_00544DA0(D_0024B074->unkA0);
            if (D_0024B074->name[0] == 0) {
                D_0024B074->unk3C = 0;
                D_0024B074->unkA0 = D_0024B074->sel;
                goto draw;
            }
            D_0024B074->sel = (s16)D_0024B074->unkA0;
            D_0024B074->unk8 = 11;
            break;
        }
    check_leave:
        if (func_005463F0() != 0) {
            request_bank_twelve_sound_by_event(7);
            D_0024B074->sel = (s16)D_0024B074->unkA0;
            D_0024B074->unk8 = 1;
            break;
        }
        D_0024B074->zoom = D_0024B074->shown;
        if (D_0024B074->stick & 1) {
            SetCapped(&D_0024B074->shown, D_00249210 + D_0024B074->shown, 2.0f);
            func_00544EB0();
        } else if (D_0024B074->stick & 2) {
            SetFloored(&D_0024B074->shown, D_0024B074->shown - D_00249210, 1.0f);
            func_00544EB0();
        } else if (!(D_0024B074->shown <= 1.0f)) {
            if (D_0024B074->unk36 & 8) {
                D_0024B074->x -= 4.0f * D_0024B074->shown;
                KeepCovered(&D_0024B074->x, 640.0f * D_0024B074->shown, 640.0f);
            }
            if (D_0024B074->unk36 & 4) {
                D_0024B074->x += 4.0f * D_0024B074->shown;
                LimitHigh(&D_0024B074->x, 0.0f);
            }
            if (D_0024B074->unk36 & 2) {
                D_0024B074->y -= 4.0f * D_0024B074->shown;
                KeepCovered(&D_0024B074->y, 402.0f * D_0024B074->shown, 425);
            }
            if (D_0024B074->unk36 & 1) {
                D_0024B074->y += 4.0f * D_0024B074->shown;
                LimitHigh(&D_0024B074->y, 22.0f);
            }
        }
    draw:
        func_005467A0(0x80808080);
        break;
    }
    case 10: {
        u32 *color = &D_0024B074->tint;
        u32 alpha = COLOR_ALPHA(*color);

        if (alpha == 0x80) {
            *step = 5;
        } else {
            SET_COLOR_ALPHA(*color, alpha + 8);
        }
        func_005467A0(D_0024B074->tint);
        break;
    }
    case 11: {
        u32 *color = &D_0024B074->tint;
        u32 alpha = COLOR_ALPHA(*color);

        if (alpha == 0) {
            *step = 3;
        } else {
            SET_COLOR_ALPHA(*color, alpha - 8);
        }
        func_005467A0(D_0024B074->tint);
        break;
    }
    case 0x63:
        func_00544D10(w);
        w[2] = 1;
        break;
    }
}

/* Moves the second collection list to the first one's selection and starts its draw callbacks. */
void func_00544D10(void) {
    D_0024B078->sel = D_0024B074->sel;
    D_0024B078->top = D_0024B078->sel / 16 * 16;
    func_0054A190(D_0024B078);
    unregister_render_callback(func_005458B0);
    register_unique_render_callback_up(func_005442B0);
    register_unique_render_callback_up(func_00549DA0);
    D_0024B074->unk8 = 0;
    release_vram_block(D_0024B074->unk2218);
    D_0024B074->unk2218 = 0;
}

/* Draws collection menu parts picked by its step. */
void func_005458B0(void) {
    switch (D_0024B074->unk8) {
    case 1:
        break;
    case 5:
    case 10:
    case 11:
        func_005466E0();
        break;
    }
    if (D_0024B074->unk3D != 2 && D_0024B074->unk3D != 1) {
        func_00545700(0, 0, 0xF2, 0x80);
    }
}

/* A box of the menu's background (0xE bytes): what to draw, its place and its size. */
typedef struct {
    s16 v[3];
    s16 x;                  /* 0x6 */
    s16 y;                  /* 0x8 */
    s16 w;                  /* 0xA */
    s16 h;                  /* 0xC */
} MenuBox;

MenuBox D_005673A0[8] = {
    { { 5, 0, 1 }, 388, 278, 242, 128 },
    { { 10, 0, 1 }, 399, 291, 68, 16 },
    { { 11, 0, 1 }, 420, 311, 22, 20 },
    { { 12, 0, 1 }, 404, 333, 22, 20 },
    { { 16, 0, 1 }, 432, 333, 22, 20 },
    { { 8, 0, 1 }, 420, 357, 18, 16 },
    { { 9, 0, 1 }, 420, 379, 18, 16 },
    { { 0, 0, 0 }, 0, 0, 0, 0 },
};
MenuBox D_00567410[8] = {
    { { 5, 0, 1 }, 388, 278, 242, 128 },
    { { 10, 0, 1 }, 399, 291, 68, 16 },
    { { 15, 0, 1 }, 399, 313, 68, 16 },
    { { 11, 0, 1 }, 420, 333, 22, 20 },
    { { 12, 0, 1 }, 404, 355, 22, 20 },
    { { 16, 0, 1 }, 432, 355, 22, 20 },
    { { 8, 0, 1 }, 420, 379, 18, 16 },
    { { 9, 0, 1 }, 420, 401, 18, 16 },
};
extern char *D_005684D0[];      /* the lines under them, NULL-ended */
extern char *D_005684F0[];
extern u8 D_00567250[];
void func_0054BDB0(void *items, void *font, s32 n, u32 color);

/* The NULL-ended lines from (x, y), 0x16 apart. match: y before x in the list, and the call adds the offsets into
   the frame's own x and y; otherwise x + 0x1D6 is added inside the loop. */
static inline void DrawMenuLines(char **lines, s32 y, s32 x) {
    for (; *lines != NULL; lines++, y += 0x16) {
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*lines);
    }
}

/* The menu's frame at (x, y): its boxes, the first w by h, then its lines. */
void func_00545700(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    s32 n;
    char **lines;
    MenuBox *boxes;
    MenuBox b;

    if (D_0024B074->mode == 2) {
        lines = D_005684D0;
        boxes = D_005673A0;
        n = 7;
    } else {
        lines = D_005684F0;
        boxes = D_00567410;
        n = 8;
    }
    for (i = 0; i < n; i++) {
        u32 color = i == 0 ? 0xB0FFFFFF : -1;

        b = *boxes++;
        b.x += x;
        b.y += y;
        if (i == 0) {
            b.w = w;
            b.h = h;
        }
        func_0054BDB0(&b, D_00567250, 1, color);
    }
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x10);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    DrawMenuLines(lines, y += 0x120, x += 0x1D6);
}

extern MenuBox D_0056734A[];
MenuBox D_00567480[4] = {
    { { 0, 2, 0 }, 0, 0, 640, 100 },
    { { 0, 2, 0 }, 0, 0, 70, 448 },
    { { 0, 2, 0 }, 400, 0, 240, 448 },
    { { 0, 2, 0 }, 0, 388, 640, 60 },
};
extern MenuBox D_00567320[];
extern MenuBox D_00567360[];
extern MenuBox D_0056736E[];
extern MenuBox D_00567380[];
extern MenuBox D_0056738E[];
void func_0054B0A0(ShopWork *w);
void emit_full_viewport_color_packet(s32 a, s32 b);
void func_00545EE0(void);

/* Draws the collection menu: the list (func_0054B0A0), the frame, in step 4 its picture, and unless unk3D is 2
   the menu's boxes for unk3C and (unless unk3D is 1) its frame lines. */
void func_00545F80(void) {
    flSetRenderState(0x6C, 0);
    func_0054BDB0(D_0056734A, D_00567250, 1, 0x40FFFFFF);
    func_0054B0A0(D_0024B078);
    flSetRenderState(0x6C, 1);
    func_0054BDB0(D_00567480, D_00567250, 4, 0xFF000000);
    if (D_0024B074->unk8 == 4) {
        func_00548CE0();
    }
    flSetRenderState(0x6C, 1);
    emit_full_viewport_color_packet(0, 0);
    flSetRenderState(0x6C, 0);
    if (D_0024B074->unk3D != 2) {
        func_0054BDB0(D_00567320, D_00567250, 3, -1);
        switch (D_0024B074->unk3C) {
        case 0:
            func_0054BDB0(D_00567360, D_00567250, 1, -1);
            func_0054BDB0(D_0056736E, D_00567250, 1, -1);
            func_00545EE0();
            break;
        case 1:
            func_0054BDB0(D_00567360, D_00567250, 1, -1);
            func_0054BDB0(D_0056738E, D_00567250, 1, -1);
            break;
        case 2:
            func_0054BDB0(D_00567380, D_00567250, 1, -1);
            func_0054BDB0(D_0056736E, D_00567250, 1, -1);
            break;
        }
        if (D_0024B074->unk3D != 1) {
            func_00545700(0, 0, 0xF2, 0x94);
        }
    }
}

/* Sets up the collection menu's entry list and registers its draw callback. */
void func_00545940(void) {
    D_0024B074->entries = D_0024B074->unk2248;
    D_0024B074->unk4C = D_0024B074->unk224C;
    D_0024B074->unk9C = 1;
    D_0024B074->unkA0 = 0;
    D_0024B074->unkE0 = 100;
    D_0024B074->unk3C = 0;
    D_0024B074->unk3D = 0;
    register_unique_render_callback_up(func_00545F80);
}

/* Moves the second collection list to the first one's selection and removes two draw callbacks. */
void func_005459A0(void *w) {
    D_0024B078->sel = D_0024B074->sel;
    D_0024B078->top = D_0024B078->sel / 16 * 16;
    func_0054A190(D_0024B078);
    unregister_render_callback(func_00548CE0);
    unregister_render_callback(func_00545F80);
    func_005485F0(1);
    set_palette_entry_opaque(0);
    D_0024B074->unk8 = 0;
}

/* Takes the picked entry's items (four bytes each) into the menu; how many. */
s32 func_00545A20(void) {
    CollectionEntry *e;
    u8 *p;
    s32 i;
    s32 n;

    e = D_0024B074->unk2248;
    e += D_0024B074->sel;
    for (i = 0; i < 8; i++) {
        D_0024B074->unkAC[i] = 0xFF;
        D_0024B074->unkB4[i] = 0;
        D_0024B074->unkBC[i] = 0;
        D_0024B074->unkC4[i] = 0;
    }
    D_0024B074->unkA8 = 0xFF;
    p = e->items;
    n = e->n;
    for (i = 0; i < n; i++, p += 4) {
        D_0024B074->unkAC[i] = p[0];
        D_0024B074->unkB4[i] = p[1];
        D_0024B074->unkBC[i] = p[2];
        D_0024B074->unkC4[i] = p[3];
    }
    if (n != 0) {
        D_0024B074->unk3E = n;
        D_0024B074->unk3F = 0;
        D_0024B074->unk10 = 0;
    }
    return n;
}

s32 func_00545A20(void);
void func_00545940(void);
s32 func_005463F0(void);
void func_005488F0(void);
void func_00548840(void);
s32 func_00548370(DrawObjFull *o);
void func_00548AC0(DrawObjFull *o);
void func_00549040(DrawObjFull *o);

/* The Collection's preview screen (D_0024B074->unk8 is its step): shows the picked entry's items, loading them
   one model at a time, then turns them (buttons 0x40 and 0x80), toggles unk3D (0x200), moves to the previous
   or next entry that func_00549A20 accepts (0x800, 0x400), or leaves (func_005463F0). */
void func_00545B20(s8 *w) {
    func_00544E20();
    switch (D_0024B074->unk8) {
    case 0:
        func_00545940();
        D_0024B074->unk8++;
        /* fallthrough */
    case 1:
        D_0024B074->unkA0 = D_0024B074->sel;
        D_0024B074->unk8++;
        D_0024B074->unk24 = 3;
        break;
    case 2:
        if (--D_0024B074->unk24 != 0) {
            break;
        }
        D_0024B074->unk8++;
        if (func_00545A20() == 0) {
            D_0024B074->unk8 = 5;
            break;
        }
        func_00547C50(1);
        func_00548840();
        /* fallthrough */
    case 3: {
        /* match: &objs[unk3F] added as a number */
        DrawObjFull *o = (DrawObjFull *)((u32)D_0024B074->objs + D_0024B074->unk3F * sizeof(DrawObjFull));

        if (D_0024B074->unk3F != D_0024B074->unk3E) {
            D_0024B074->unkA8 = D_0024B074->unkAC[D_0024B074->unk3F];
            D_0024B074->unkA9[0] = D_0024B074->unkB4[D_0024B074->unk3F];
            D_0024B074->unkA9[1] = D_0024B074->unkBC[D_0024B074->unk3F];
            D_0024B074->unkA9[2] = D_0024B074->unkC4[D_0024B074->unk3F];
            if (func_00548370(o) != 0) {
                D_0024B074->unk8 = 1;
            } else {
                func_00548AC0(D_0024B074->objs);
                func_00549040(D_0024B074->objs);
                D_0024B074->unk3F++;
            }
            break;
        }
        D_0024B074->unk8 = 4;
        set_palette_entry_opaque(0);
        D_0024B074->unk3C = 0;
    }
        /* fallthrough */
    case 4: {
        DrawObjFull *o;
        s32 i;
        s32 sel;

        if (func_005463F0() != 0) {
            request_bank_twelve_sound_by_event(7);
            func_005459A0(w);
            func_00544690((u8 *)w);
            break;
        }
        o = D_0024B074->objs;
        func_005488F0();
        for (i = 0; i < D_0024B074->unk3E; i++, o++) {
            if (D_0024B074->unk36 & 0x40) {
                o->unk92 += 0x80;
            }
            if (D_0024B074->unk36 & 0x80) {
                o->unk92 -= 0x80;
            }
            func_00548AC0(o);
            func_00549040(o);
        }
        if (D_0024B074->pressed & 0x200) {
            D_0024B074->unk3D ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        sel = D_0024B074->sel;
        if (D_0024B074->pressed & 0x800) {
            do {
                s32 *p = &D_0024B074->sel;      /* match: the address held over the test */

                if (*p == 0) {
                    *p = D_0024B074->unk224C - 1;
                } else {
                    (*p)--;
                }
                if (sel == D_0024B074->sel) {
                    return;
                }
            } while (func_00549A20(1, D_0024B074->sel) == 0);
            D_0024B074->unk3C = 2;
        }
        if (D_0024B074->pressed & 0x400) {
            do {
                D_0024B074->sel++;
                if (D_0024B074->sel == D_0024B074->unk224C) {
                    D_0024B074->sel = 0;
                }
                if (sel == D_0024B074->sel) {
                    return;
                }
            } while (func_00549A20(1, D_0024B074->sel) == 0);
            D_0024B074->unk3C = 1;
        }
        if (sel != D_0024B074->sel) {
            D_0024B074->unk8 = 1;
            func_005485F0(1);
            set_palette_entry_opaque(0);
            request_bank_twelve_sound_by_event(4);
        }
        break;
    }
    case 0x63:
        func_005459A0(w);
        w[1] = 1;
        break;
    }
}

/* Prints the picked entry's text. */
void func_00545EE0(void) {
    char buf[0x100];
    CollectionEntry *e = D_0024B074->entries;

    e += D_0024B074->sel;

    if (measure_text_width(e->text) != 0) {
        set_active_font_draw_order_word78(-2);
        set_font_line_and_advance_size(0x10);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x1A4, 0xA0);
        decode_ff_xor_message_string(e->text, buf);
        draw_text_at_cursor(buf);
    }
}

/* Moves the queued file request on: opened, read in the background, copied unless unk20F4. */
void func_00546290(void) {
    if (D_0024B074 == NULL) {
        return;
    }
    switch (D_0024B074->unk20F0) {
    case 0:
        break;
    case 1:
        if ((D_0024B074->adxf = open_archive_member_by_name(D_0024B074->name, 1)) == NULL) {
            D_0024B074->unk20F0 = 0;
            D_0024B074->unk2100[D_0024B074->unk20FC] = 0;
            break;
        }
        D_0024B074->sectors = ADXF_GetFsizeSct(D_0024B074->adxf);
        ADXF_ReadNw(D_0024B074->adxf, D_0024B074->sectors, D_0024B074->unk2114);
        D_0024B074->unk20F0 = 2;
    case 2:
        if (ADXF_GetStat(D_0024B074->adxf) == 3) {
            if (D_0024B074->unk20F4 == 0) {
                memcpy(D_0024B074->unk2110, D_0024B074->unk2114, D_0024B074->sectors << 11);
            }
            D_0024B074->unk2100[D_0024B074->unk20FC] = 2;
            D_0024B074->unk20F0 = 0;
            ADXF_Close(D_0024B074->adxf);
            D_0024B074->adxf = NULL;
        }
        break;
    case 3:
        if (D_0024B074->adxf != NULL) {
            ADXF_Close(D_0024B074->adxf);
            D_0024B074->adxf = NULL;
            D_0024B074->unk2100[D_0024B074->unk20FC] = 0;
        }
        D_0024B074->unk20F0 = 0;
        break;
    }
}

/* Takes slot's loaded picture: its size and pixels, halving the CLUT's alphas to the GS's range. */
static void func_00546480(s32 slot) {
    CollectionPic *pic;
    u8 *p;
    s32 i;
    s32 n;

    D_0024B074->w[slot] = 0;
    D_0024B074->h[slot] = 0;
    D_0024B074->pixels = NULL;
    D_0024B074->clut = NULL;
    if (D_0024B074->unk2100[slot] == 2) {
        pic = &D_0024B074->pics[slot];
        D_0024B074->w[slot] = pic->w;
        D_0024B074->h[slot] = pic->h;
        n = D_0024B074->w[slot] * D_0024B074->h[slot];     /* match: read before pixels is stored */
        D_0024B074->pixels = pic->data;
        D_0024B074->clut = D_0024B074->pixels + n;
        p = D_0024B074->clut;
        p += 3;                             /* match: adds in p's register */
        for (i = 0; i < 256; i++, p += 4) {
            if (*p != 0) {
                if (*p == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = *p >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
}

/* Draws the picture's GS packet (two buffers in turn) when there is one. */
void func_005466E0(void) {
    if (D_0024B074->unk2240 != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0x63, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        flSetRenderState(0xD, 0);
        publish_combined_render_mode(4, 5);
        flPS2DmaAddQueue(D_0024B074->queue[D_0024B074->queueSide] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
        D_0024B074->queueSide ^= 1;
        flPS2DmaWait();
    }
}

/* Starts a request for a slot, unless one is already running. */
s32 func_005461D0(s32 a, s32 slot, s32 c) {
    if (D_0024B074 == NULL) {
        return 1;
    }
    if (D_0024B074->unk20F0 != 0) {
        return 1;
    }
    D_0024B074->unk2110 = (u8 *)D_003137FC[0];
    D_0024B074->unk20F4 = c;
    D_0024B074->unk20F8 = a;
    D_0024B074->unk20FC = slot;
    D_0024B074->unk20F0 = 1;
    D_0024B074->unk2100[slot] = 1;
    return 0;
}

/* Returns the state of a slot's request: 0 loading, 1 loaded and -1 for none or unknown. */
s32 func_00546240(s32 slot) {
    u8 s;

    if (D_0024B074 == NULL) {
        return -1;
    }
    s = D_0024B074->unk2100[slot];
    if (s == 1) {
        return 0;
    } else if (s == 2) {
        return 1;
    } else {
        return -1;
    }
}

/* Tells whether the confirm button was pressed in the collection menu. */
s32 func_005463F0(void) {
    if (D_0024B074 == NULL) {
        return 0;
    }
    return (D_0024B074->pressed & 0x10) != 0;
}

/* Closes the collection menu: frees its memory, stops the music streams and resets its pointer. */
void func_00546420(void) {
    D_00311D34[0] = D_0024B078->points;
    func_005485F0(0);
    release_assets_by_key_range(0x2600, 0x10);
    if (D_0024B074->unk40 != NULL) {
        flPS2ReleaseSystemMemory(D_0024B074->unk40);
    }
    D_0024B074 = NULL;
    stop_three_stream_channels();
    func_001AEFE0(1);
}

/* match: v itself. Reading the value through a call changes the order MW loads the arguments in. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* The GS packet that sends the picture's 256-colour CLUT. */
u32 *func_005467E0(u32 *p) {
    return append_gs_image_upload_dma_packet(p, D_0024B074->clut, S32Val(D_0024B074->unk2220), 1, 0, 0, 0, 16, 16);
}

/* The GS packet that sends slot unk54's pixels (PSMT8). */
u32 *func_00546820(u32 *p) {
    u32 w = D_0024B074->w[D_0024B074->unk54];

    return append_gs_image_upload_dma_packet(p, D_0024B074->pixels, D_0024B074->unk221C, w >> 6, 0x13, 0, 0, w,
                         D_0024B074->h[D_0024B074->unk54]);
}

/* Builds both draw packets for slot unk54's picture once it is loaded. */
void func_00546590(void) {
    u32 *p;
    u64 *gif;
    s32 slot;
    s32 i;

    D_0024B074->unk2240 = 0;
    slot = D_0024B074->unk54;
    func_00546480(slot);
    if (D_0024B074->w[slot] == 0 || D_0024B074->h[slot] == 0) {
        return;
    }
    D_0024B074->unk98 = 1.0f;
    D_0024B074->shown = D_0024B074->unk98;
    for (i = 0; i < 2; i++) {
        p = (u32 *)D_0024B074->queue[i];
        p[0] = 0x10000004;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0x51000004;
        gif = (u64 *)p;
        gif[2] = 3 | ((u64)0x10000000 << 32);
        gif[3] = 0xE;
        gif[4] = 0x3000F;
        gif[5] = 0x47;
        gif[6] = 0x44;
        gif[7] = 0x42;
        gif[8] = 5;
        gif[9] = 8;
        func_00546870(D_0024B074->unk2234[i] = func_00546820(func_005467E0(p + 0x14)), 0);
    }
    D_0024B074->queueSide = 0;
    D_0024B074->unk2240 = 1;
}

/* Applies the same step to each of the two lists of the collection menu. */
void func_005467A0(u32 color) {
    func_00546870(D_0024B074->unk2234[0], (void *)color);
    func_00546870(D_0024B074->unk2234[1], (void *)color);
}

/* Copies the second list's row i's two texts into the screen's. */
void func_0054D140(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < D_0024B074->unk2264) {
        r = D_0024B074->unk2260;
        r += i;
        decode_ff_xor_message_string(r->name, (char *)w + 0xB0);
        decode_ff_xor_message_string(r->text, (char *)w + 0x1B0);
    }
}

/* Marks entry i's picture (its bytes 0xC and 0xD) in D_00311D38. */
void func_0054D770(u32 i) {
    CollectionEntry *e;

    if (i < D_0024B074->unk224C) {
        e = D_0024B074->unk2248;
        e += i;
        D_00311D38[e->items[0]] |= (u8)(1 << (e->items[1] - 1));
    }
}

/* Marks the files that entry i's items unlock in the system save (bits from 0x10). */
void func_0054D7E0(u32 i) {
    CollectionEntry *e;
    s32 j;
    UnlockFile *f;
    s32 n;
    s32 k;
    u8 *p;
    u8 id;

    if (i < D_0024B074->unk224C) {
        e = D_0024B074->unk2248;
        e += i;
        n = e->n;
        p = e->items;
        for (j = 0; j < n; p += 4, j++) {
            id = p[2];
            for (f = D_0035A080, k = 0; f->id != 999; f++, k++) {
                if (f->id == id) {
                    break;
                }
            }
            if (f->id != 999) {
                ((u32 *)D_00301D60)[(k >> 5) + 4] |= 1 << (k % 32);
            }
        }
    }
}

/* Sets bit n of the second unlock byte. */
void func_0054D8C0(s32 n) {
    D_00311D55[0] |= (u8)(1 << n);
}

/* Sets bits in the first unlock byte. */
void func_0054D8F0(s32 bits) {
    D_00311D53[0] |= (u8)bits;
}

/* Sets flag n in both D_003130BC and D_00312758. */
#pragma push
#pragma optimization_level 4    /* match: at the file's level the bit and the addresses are set up in another order */
void func_0054D910(s32 n) {
    s32 w = n >> 5;
    u32 bit = 1 << (n % 32);

    D_003130BC[w] |= bit;
    D_00312758[w] |= bit;
}
#pragma pop

/* The same as func_0054D140 for the first list. */
void func_0054DC70(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < D_0024B074->unk225C) {
        r = D_0024B074->unk2258;
        r += i;
        decode_ff_xor_message_string(r->name, (char *)w + 0xB0);
        decode_ff_xor_message_string(r->text, (char *)w + 0x1B0);
    }
}

/* Lists the unlocked items of D_00565450 (row 3 of D_0031313C), keeping the picked one in view. */
void func_0054E2C0(ShopWork *l) {
    u16 i;
    u16 n;
    UnlockItem *it;

    l->pick = 0;
    for (n = 0, i = 0; i < 14; i++) {
        it = &D_00565450[i];
        if (func_00549A20(3, it->n) != 0) {
            l->shown[n].id = it->id;
            l->shown[n].unk2 = 0;
            if (i == l->sel) {
                l->pick = n;
            }
            n++;
        }
    }
    l->nShown = n;
    if (n < 4) {
        l->pickTop = 0;
    } else if (n - l->pick >= 4) {
        l->pickTop = l->pick;
    } else {
        l->pickTop = n - 4;
    }
}

/* Loads the picture file D_0056C030 names with D_003137BA (D_0056C040) to *out, 0 when it fails. */
void func_0054E9F0(s32 *out) {
    char path[0x100];

    sprintf(path, D_0056C030, D_0056C040, D_003137BA[0]);
    if (gfx_decode_image_dispatch(path, out, 0x10001, 0) <= 0) {
        *out = 0;
    }
}

/* Starts movie a (b, c, d its variant): its subtitles from D_0056C050's files, and (a not 1) the
   text file for them. */
#pragma push
#pragma optimization_level 4
void func_0054EA60(s32 a, s32 b, s32 c, s32 d) {
    char path[0x100];
    PackTable t;
    PackTable pack;
    u8 *file;
    u8 *copy;
    s32 n;
    s32 i;
    char *p;

    if (a == 1) {
        if (b == 1) {
            return;
        }
        load_item_menu_list_entry(d);
        D_0024B074->unk22D4 = 1;
    } else {
        D_0024B074->unk22D4 = 0;
        pack.base = 0;
        pack.n = 0;
        pack.unk8 = 0;
        pack.unkC = 0;
        pack.rec = (u8 *)D_003137FC[0];
        memset(pack.rec, 0, 0x3000);
        D_003137BA[0] = a;
        n = 0;
        if (a == 6) {
            if (b == 1) {
                if (c == 0) {
                    D_0024B074->unk22E0 = 0x28;
                }
            }
            if ((b == 9 && c == 2) || (b == 10 && c == 1)) {
                n = 1;
            }
        }
        if (a == 2) {
            if (b == 0) {
                D_003137BA[0] = 0x28;
            }
            if (b == 1) {
                b = 1;
                D_003137BA[0] = 6;
                c = 3;
                d = 0;
            }
        }
        file = (u8 *)(D_003137FC[0] + 0x10000);
        sprintf(path, D_0056C050, b, c, d + 0x61);
        p = path;
        if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
            return;
        }
        if (func_0054EE50(file, &t) == 0) {
            func_0054ED50(&t, &pack);
        }
        for (i = 0; i < n; i++) {
            /* match: the loop reads D_003137FC by its address, and the entry's fields are read in order */
            file = (u8 *)(*(s32 *)0x3137FC + 0x10000);
            {
                SubtitleAdd *f = &D_00568950[i];
                s32 mb = f->b;
                s32 mc = f->c;
                s32 md = f->d;

                if (md == -1) {
                    md = d;
                }
                sprintf(path, D_0056C050, mb, mc, md + 0x61);
            }
            if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
                return;
            }
            if (func_0054EE50(file, &t) == 0) {
                func_0054ED50(&t, &pack);
            }
        }
        copy = D_0024B074->unk22D8;
        memset(copy, 0, 0x8000);
        memcpy(copy, pack.rec, pack.n * 0x18);
        if (pack.n != 0) {
            D_0024B074->unk22D4 = (s32)copy;
            func_0054E9F0(D_0024B074->unk22DC);
        }
    }
    load_font_and_start_text_list(6);
    clear_ui_render_state_and_register();
}

#ifdef NON_MATCHING   /* the order of the added files' loads in the loop */
#pragma pop
#endif

/* Appends src's records to dst, moving their offsets (0xFFFF: none) to dst's base; an empty last record of
   dst's is dropped first. */
s32 func_0054ED50(PackTable *src, PackTable *dst) {
    s32 base;
    s32 i;
    u8 *r;

    base = dst->base;
    dst->base = base + src->base;
    r = dst->rec + dst->n * 0x18;
    if (dst->n != 0 && *(u16 *)(r - 0x16) == 0xFFFF) {
        r -= 0x18;
        dst->n--;
    }
    for (i = 0; i < src->n; i++, r += 0x18) {
        flMemcpy(r, src->rec + i * 0x18, 0x18);
        if (*(u16 *)(r + 2) != 0xFFFF) {
            *(u16 *)(r + 2) += base;
        }
    }
    dst->n += src->n;
    return 0;
}

/* Reads a packed file's header into t: its base at 0x20, then past n blocks of two chunk lists each to the
   record count and records. */
s32 func_0054EE50(u8 *file, PackTable *t) {
    s32 n;
    s32 i;
    s32 j;
    s32 v;

    t->base = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    file += 0x28;
    file += (n << 4) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            v = *(s32 *)file;
            file += 4;
            file += (v * 0x38) & ~3;
        }
    }
    t->n = *(s32 *)file;
    t->rec = file + 4;
    return 0;
}

/* Once a frame while a movie plays: shows the next subtitle on its frame and ends the box. */
void func_0054EED0(void) {
    SubtitleRec *r = (SubtitleRec *)D_0024B074->unk22D4;
    u16 time;
    u16 now;
    s32 count;
    s32 i;
    s32 *tab;
    u8 *file;
    s32 **entry;

    if ((s32)r == 1) {
        func_001C2920();
        D_0024B074->unk22D4 = 2;
        return;
    }
    if ((s32)r == 2) {
        advance_queued_text_lifetimes();
        func_001C2930();
        return;
    }
    if (r != NULL) {
        now = D_0024B074->unk22E0;
        time = r->time;
        if (D_003137AC[0] != 0) {
            time >>= 1;
            now >>= 1;
        }
        if (time == now) {
            file = (u8 *)D_0024B074->unk22DC;
            tab = (s32 *)(file + 4);
            memset(D_0024B074->unk22C0, 0, 0x14);
            if (*tab != 0) {
                if (D_003137AC[0] != 0) {
                    D_0024B074->unk22C8 = r->frames / 2;
                } else {
                    D_0024B074->unk22C8 = r->frames;
                }
                D_0024B074->unk22C4 = r->line;
                D_0024B074->unk22D0 = (s32)(file + tab[D_0024B074->unk22C4 * 2]);
                count = tab[D_0024B074->unk22C4 * 2 + 1];
                entry = &D_002496A0[count] - 1;
                for (i = 0; i < count; i++) {
                    create_text_message_unless_suppressed(0, 0, (u8 *)*entry + i * 0x16, D_0024B074->unk22C8, 0x18,
                                  file + ((s32 *)D_0024B074->unk22D0)[i]);
                }
            }
            r++;
            if (r->time == 0xFFFF) {
                if (D_0024B074->unk22C8 != 0) {
                    D_0024B074->unk22C8 *= 2;
                }
                r = NULL;
            }
        }
        D_0024B074->unk22D4 = (s32)r;
    }
    if (r == NULL) {
        if (D_0024B074->unk22C8 != 0) {
            D_0024B074->unk22C8--;
        }
        if (D_0024B074->unk22C8 == 0) {
            clear_resident_text_queue_work_only();
            unregister_render_callback(draw_queued_messages);
        }
    } else {
        advance_queued_text_lifetimes();
    }
}

/* Once a frame: counts frames (two at 30 fps) and runs the notice's timer. */
void func_0054F130(void) {
    u8 *note;

    if (D_00306590.unkC != 0) {
        D_0024B074->unk22E0 += 2;
    } else {
        D_0024B074->unk22E0 += 1;
    }
    func_0054EED0();
    note = D_0024B074->unk22C0;
    if (*(s16 *)(note + 8) != 0) {
        if (--*(s16 *)(note + 8) <= 0) {
            *(s16 *)(note + 8) = 0;
            *(s32 *)(note + 0x10) = 0;
        }
    }
}

/* The message box (D_00568AE0's pieces, u1 and v1 given as sizes) and its three lines (unkC: the
   second three). */
void func_0054F480(CardMsgWork *w) {
    s32 tex;
    SpriteBox s;
    char **msg;
    s32 i;
    SpriteBox *p;

    tex = rescache_lookup_current(0xC);
    if (tex != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        for (p = D_00568AE0, i = 0; i < 15; i++) {
            s = *p;
            p++;
            s.u1 += s.u0;
            s.v1 += s.v0;
            emit_textured_sprite_from_desc(&s);
        }
    }
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x64, 0x14A);
    msg = func_001C1D40();
    if (w->unkC == 0) {
        draw_text_at_cursor(msg[7]);
        draw_text_at_cursor(msg[8]);
        draw_text_at_cursor(msg[9]);
    } else {
        draw_text_at_cursor(msg[10]);
        draw_text_at_cursor(msg[11]);
        draw_text_at_cursor(msg[12]);
    }
}
