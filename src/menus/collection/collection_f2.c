// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_f2.c */
/* DEMO.BIN, File 2 only: the Collection menu ("COLLECTION MENU", "DATA CONVERT") and the two screens it opens on a
   picked entry. Start with Collection_RunTask, which sets the menu up (Collection_Start) and then runs the screen the
   mode names: 0 nothing, 1 the list (func_00549BB0, in the list files), 2 the pictures (CollectionPictures_Run), 3 the
   3D preview (CollectionPreview_Run) and 4 to 6 three more screens (func_00546180, func_005461A0, func_005461C0).
   CollectionChoice_RunTask is the earlier choice screen. Unlocks and subtitles are in collection_unlocks_f2.c and
   collection_subtitles_f2.c. */
#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"
#include "collection_f2.h"

extern ShopWork *gShopWork;
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);
void reserve_image_buffer(void);
s32 free_image_buffer(void);
void clear_frame_callbacks(void);
void load_eighth_font_into_own_block(s32 n);
void release_common_ui_keys_1_to_6(void);
void load_overlay_4_or_6(s32 n);
void load_demo_common_texture(void);
void load_demo_common_pictures(s32 *tex);
extern s32 *gTitleWorkWords[];      /* the title's work; its pictures start at 0x10 */
#define LOCAL_NAME(name) localize_file_name(name)
#else
#define LOCAL_NAME(name) (name)
#endif
extern s32 gOptionsWorkMemory[];        /* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's
                                           layout */
extern s32 D_00311D34[];
extern volatile s16 D_003064FC[];   /* the left stick (File 1's D_003064FC) */
extern volatile s16 D_003064FE[];
char D_0056B9C8[] = "COLLECTION";       /* "COLLECTION" */
char D_0056BC60[] = "COLLECTION MENU";       /* "COLLECTION MENU" */
char D_0056BC70[] = "DATA CONVERT";       /* "DATA CONVERT" */

s32 Vram_AllocBlock(u32 size);
void set_active_font_draw_order(s32 a);

void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*fn)(void));
void set_background_colour(s32 a);
void release_assets_by_key_range(s32 id, s32 n);
void stop_three_stream_channels(void);
void set_frame_wait_and_remember(s32 a);
void release_vram_block(u16 id);
void flPS2ReleaseSystemMemory(void *p);
void draw_scrolling_menu_background(void);
void Shop_DrawScreen(void);
void CollectionPreview_Draw(void);
void func_00548CE0(void);
void CollectionPictures_Draw(void);
void CollectionFrame_Draw(s32 x, s32 y, s32 w, s32 h);
void CollectionPicture_DrawPackets(void);








/* match: Collection_SwitchScreen passes its screen to these, as the original does, so they have no prototypes here. */
void func_00546170();
void func_00546190();
void func_005461B0();
void CollectionPreview_Leave(void *w);
void CollectionPictures_Leave();
extern char D_0056BC80[];       /* a file name made from an entry's */
u32 *append_gs_image_upload_dma_packet();
u32 *func_00546870(u32 *p, u32 color);
void Shop_ReadPickedEntry(ShopWork *l);
extern u32 flPs2VIF1Control[];
s32 flPS2DmaAddQueue(u32 entry, void *q);
void flPS2DmaWait(void);
s32 measure_text_width(char *s);
void *open_archive_member_by_name(char *name, s32 mode);
s32 ADXF_GetFsizeSct(void *adxf);
s32 ADXF_ReadNw(void *adxf, s32 sectors, void *buf);
s32 ADXF_GetStat(void *adxf);
void ADXF_Close(void *adxf);
void Collection_FreeModels(s32 a);

char D_0056BC50[] = "GALLERY.DAT";
void *flPS2GetSystemMemoryHandle(u32 size, s32 mode);
u32 flPS2GetSystemBuffAdrs(void *handle);
void Collection_LoadPictures(void);
void func_00544B40(void);
void initialize_model_part_record_arena(s32 a);
void func_00547C50(s32 a);

extern u8 D_0056BAF8[];

u8 D_00567250[208] = {
    4, 0, 0, 0, 0, 0, 0, 0, 164, 0, 49, 1,
    4, 0, 0, 0, 144, 0, 0, 0, 8, 0, 49, 1,
    4, 0, 0, 0, 164, 0, 0, 0, 92, 1, 49, 1,
    5, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1,
    3, 0, 0, 0, 0, 0, 48, 0, 32, 0, 32, 0,
    3, 0, 0, 0, 0, 0, 128, 0, 220, 0, 128, 0,
    3, 0, 0, 0, 0, 0, 128, 0, 220, 0, 64, 0,
    3, 0, 0, 0, 0, 0, 214, 0, 220, 0, 44, 0,
    3, 0, 0, 0, 16, 0, 0, 0, 16, 0, 16, 0,
    3, 0, 0, 0, 48, 0, 0, 0, 16, 0, 16, 0,
    3, 0, 0, 0, 0, 0, 16, 0, 62, 0, 12, 0,
    3, 0, 0, 0, 0, 0, 28, 0, 20, 0, 20, 0,
    3, 0, 0, 0, 20, 0, 28, 0, 20, 0, 20, 0,
    3, 0, 0, 0, 32, 0, 48, 0, 32, 0, 32, 0,
    4, 0, 0, 0, 0, 0, 54, 1, 64, 0, 64, 0,
    3, 0, 0, 0, 64, 0, 0, 0, 62, 0, 12, 0,
    3, 0, 0, 0, 40, 0, 28, 0, 20, 0, 20, 0,
    0, 0, 0, 0,
};

char D_0056BB10[16] = ": \212G\202\314\212g\221\345/\217k\217\254";

char D_0056BB20[16] = ": \212G\202\314\210\332\223\256";

char D_0056BB30[32] = ": \221\200\215\354\220\340\226\276 ON/OFF";

char D_0056BB50[32] = ": \215w\223\374\211\346\226\312\202\311\226\337\202\351";

char *D_005684D0[8] = {
    (char *)D_0056BAF8, (char *)D_0056BB10, (char *)D_0056BB20, (char *)D_0056BB30, (char *)D_0056BB50, NULL, NULL,
    NULL,
};

char D_0056BB70[16] = ": \221O/\216\237\202\314\203\202\203f\203\213";

char D_0056BB80[16] = ": \203\202\203f\203\213\202\314\211\361\223]";

char D_0056BB90[24] = ": \203\202\203f\203\213\202\314\212g\221\345/\217k\217\254";

char D_0056BBA8[] = ": \203\202\203f\203\213\202\314\210\332\223\256";    /* Move model */

char *D_005684F0[8] = {
    (char *)D_0056BB70, (char *)D_0056BB80, (char *)D_0056BB90, (char *)D_0056BBA8, (char *)D_0056BB30,
    (char *)D_0056BB50, NULL, NULL,
};

u8 D_00568530[64] = {
    4, 0, 0, 0, 0, 0, 128, 1, 16, 0, 56, 0,
    4, 0, 0, 0, 16, 0, 128, 1, 48, 0, 56, 0,
    4, 0, 0, 0, 64, 0, 128, 1, 16, 0, 56, 0,
    8, 0, 0, 0, 0, 0, 128, 0, 0, 1, 64, 0,
    8, 0, 0, 0, 0, 0, 192, 0, 0, 1, 64, 0,
    0, 0, 0, 0,
};

u8 D_00568570[112] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0x20, 0, 0x90, 0, 0x38, 0, 1, 0, 0, 0, 0, 0, 0x90, 0, 0x20, 0, 0x30, 0, 0x38, 0, 2, 0, 0,
    0, 0, 0, 0xC0, 0, 0x20, 0, 0, 1, 0x38, 0, 1, 0, 0, 1, 0, 0, 0xC0, 1, 0x20, 0, 0x30, 0, 0x38, 0, 0, 0, 0, 0, 0, 0,
    0xF0, 1, 0x20, 0, 0x90, 0, 0x38, 0, 3, 0, 0, 0, 0, 0, 0xB4, 0, 0x70, 0, 0x18, 1, 0x40, 0, 4, 0, 0, 0, 0, 0, 0xB4,
    0, 0xC0, 0, 0x18, 1, 0x40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_0056BC80[16] = "%s.TEX";

/* Starts the Collection menu in the task's memory: the shop's work, then its own (gCollectionWork) with the draw
   buffers, and the list file loaded after them with the arrays its counts ask for; then the file loads.
   File 2 only. */
void Collection_Start(u8 *w) {
    u8 *buf;
    u32 queue;
    s32 size;
#ifdef VERSION_F2_PAL
    char *name;
#endif

    set_frame_wait_and_remember(0);
    Collection_LoadPictures();
    gShopWork = (ShopWork *)w;
    memset(gShopWork, 0, sizeof(ShopWork));
    gCollectionWork = (CollectionWork *)(w + 0xB40);
    memset(gCollectionWork, 0, sizeof(CollectionWork));
    gCollectionWork->unk40 = flPS2GetSystemMemoryHandle(0x38283F, 1);
    gCollectionWork->pics = (CollectionPic *)((flPS2GetSystemBuffAdrs(gCollectionWork->unk40) + 0x3F) & ~0x3F);
    /* match: added as a number (seven CollectionPic slots in) */
    gCollectionWork->unk2114 = (u8 *)((u32)gCollectionWork->pics + 7 * sizeof(CollectionPic));
    queue = (u32)(w + 0xB40 + sizeof(CollectionWork) + 0x3F) & ~0x3F;
#ifdef VERSION_F2_PAL
    gCollectionWork->queue[0] = queue;
    gCollectionWork->queue[1] = queue + 0x240;
    name = localize_file_name(D_0056BC50);
    buf = (u8 *)((queue + 0x4BF) & ~0x3F);
    gCollectionWork->unk2244 = (u32 *)buf;
    size = gfx_decode_image_dispatch(name, gCollectionWork->unk2244, 0x10001, 0);
#else
    buf = (u8 *)((queue + 0x4BF) & ~0x3F);
    gCollectionWork->queue[0] = queue;
    gCollectionWork->queue[1] = queue + 0x240;
    gCollectionWork->unk2244 = (u32 *)buf;
    size = gfx_decode_image_dispatch(D_0056BC50, gCollectionWork->unk2244, 0x10001, 0);
#endif
    if (size != 0) {
        u8 *p = (u8 *)gCollectionWork->unk2244;    /* match: the header and then the arrays through one pointer */

        gCollectionWork->unk2248 = (CollectionEntry *)(p + ((u32 *)p)[0]);
        gCollectionWork->unk224C = ((u32 *)p)[1];
        gCollectionWork->unk2250 = (CollectionFile *)((u8 *)gCollectionWork->unk2244 + ((u32 *)p)[2]);
        gCollectionWork->unk2254 = ((u32 *)p)[3];
        gCollectionWork->unk2258 = (CollectionRow *)((u8 *)gCollectionWork->unk2244 + ((u32 *)p)[4]);
        gCollectionWork->unk225C = ((u32 *)p)[5];
        gCollectionWork->unk2260 = (CollectionRow *)((u8 *)gCollectionWork->unk2244 + ((u32 *)p)[6]);
        gCollectionWork->unk2264 = ((u32 *)p)[7];
        gCollectionWork->unk2268 = (CollectionRow *)((u8 *)gCollectionWork->unk2244 + ((u32 *)p)[8]);
        gCollectionWork->unk226C = ((u32 *)p)[9];
        p = (u8 *)gCollectionWork->unk2244 + size;
        gCollectionWork->unk2274 = p;
        p += gCollectionWork->unk224C;
        gCollectionWork->unk2278 = p;
        p += gCollectionWork->unk2254;
        gCollectionWork->unk2288 = p;
        p += gCollectionWork->unk224C;
        gCollectionWork->unk228C = p;
        p += gCollectionWork->unk2254;
        gCollectionWork->unk229C = p;
        p += gCollectionWork->unk224C;
        gCollectionWork->unk22A0 = p;
        p += gCollectionWork->unk2254;
        buf = (u8 *)(((u32)p + 0x3F) & ~0x3F);
        gCollectionWork->unk2270 = buf;
        buf += 0x100000;        /* the load buffer's size */
        func_00544B40();
    }
    gCollectionWork->unk22D8 = gCollectionWork->unk2270;
    gCollectionWork->unk22DC = (s32 *)((u32)gCollectionWork->unk22D8 + 0x8000);
    gCollectionWork->unk22BC = buf - (w + 0xB40);
    initialize_model_part_record_arena(0x400);
    gCollectionWork->unkE8 = 0;
    func_00547C50(0);
    load_font_and_start_text_list(7);
    start_message_queue();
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

/* The Collection menu's screen: its title and two entries (the one not picked is greyed), the frame and the
   centred heading, then the four lines about the picked entry. Two of the task's steps leave out the frame and the
   lines.
   File 2 only. */
void CollectionChoice_Draw(void) {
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
    w = gCollectionWork;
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
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            set_blend_mode(4, 5);
            for (p = D_005685E0, i = 0; i < 15; i++) {
                s = *p;
                p++;
                s.u1 += s.u0;
                s.v1 += s.v0;
                Sprite2D_DrawTexRectScreen(&s);
            }
        }
    }
    msg = func_001C1DA0();
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    {
        s32 chars = measure_text_width(msg[4]);     /* match: a local, for the multiply's registers */

        set_active_font_cursor_xy((0x280 - chars * 12) / 2, 0x32);
    }
    draw_text_at_cursor(msg[4]);
    o = gCollectionWork->unk22B0;
    if (o != NULL && (o[2] == 4 || o[2] == 5)) {
        return;
    }
    y = JP_WEST_F2(0x130, 0x125);
    set_active_font_packed_rgba(0x80008080);
    set_font_square_size(0x14);
    lines = gCollectionWork->sel == 0 ? &msg[5] : &msg[9];
    for (i = 0; i < 4; i++, y += 0x16) {
        set_active_font_cursor_xy(JP_WEST_F2(0x74, 0x88), y);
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
void CollectionChoice_Draw(void);

/* The task of the choice screen (COLLECTION or DATA CONVERT): fades in, waits for a choice (left or right picks,
   confirm takes it, cancel leaves) and fades out, then goes back unless the memory card check passes for the
   second entry. The background scrolls once set up.
   File 2 only. */
void CollectionChoice_RunTask(s8 *w) {
    if (w[2] != 0) {
        gCollectionWork->unk22B0 = w;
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
        gCollectionWork = (CollectionWork *)(w + 0x228);
        memset(gCollectionWork, 0, sizeof(CollectionWork));
        register_unique_render_callback_up(draw_scrolling_menu_background);
        register_unique_render_callback_up(CollectionChoice_Draw);
        AreaFade_Start(8);
        gCollectionWork->unk22B0 = w;
        gCollectionWork->unk24 = 0x14;
        w[2]++;
        break;
    case 1:
        if (--gCollectionWork->unk24 == 0) {
            w[2]++;
        }
        break;
    case 2: {
        u16 pad = *(u16 *)(w + 0x58);

        if ((pad & 1) && gCollectionWork->sel != 0) {
            request_bank_twelve_sound_by_event(2);
            gCollectionWork->sel = 0;
        } else if ((pad & 2) && gCollectionWork->sel == 0) {
            request_bank_twelve_sound_by_event(2);
            gCollectionWork->sel = 1;
        } else {
            u16 hit = *(u16 *)(w + 0x52);

            if (hit & PAD_OK) {
                request_bank_twelve_sound_by_event(4);
                w[2]++;
            } else if (hit & PAD_BACK) {
                request_bank_twelve_sound_by_event(1);
                AreaFade_Start(7);
                gCollectionWork->unk24 = 0x14;
                w[2] = JP_PAL_F2(0x63, 0x5A);
            }
        }
        break;
    }
    case 3:
        if (gCollectionWork->sel == 0) {
            func_001C2A50(5, 1);
        } else {
            func_001C2A50(5, 2);
        }
        w[2]++;
        break;
    case 4:
        if (func_001C2E20() == 0) {
            if (gCollectionWork->sel == 1 && McActResult() >= 0) {
                func_001C2A50(1, 1);
                w[2]++;
            } else {
                gCollectionWork->unk24 = 5;
                w[2] = 1;
            }
        }
        break;
    case 5:
        if (func_001C2E20() == 0) {
            gCollectionWork->unk24 = 5;
            w[2] = 1;
        }
        break;
#ifdef VERSION_F2_PAL
    case 0x5A:
        if (--gCollectionWork->unk24 <= 0) {
            gCollectionWork->unk24 = 5;
            w[2] = 0x63;
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(CollectionChoice_Draw);
        }
        break;
#endif
    case 0x63:
        if (--gCollectionWork->unk24 == 0) {
            func_00544250((s32)w);
        }
        break;
    }
}

void Collection_PumpFileRequest(void);
void func_00546420(void);
void Collection_ReturnToList(u8 *w);
void Collection_Start(u8 *w);
void return_to_main_menu();
void func_001DAC90(void);
void clear_voice_archive_slot_bytes(void);
void func_001DAC60(void);
void func_00549BB0(s8 *w);      /* (the screens: some take no argument) */
void CollectionPictures_Run(s8 *w);
void CollectionPreview_Run(s8 *w);
void func_00546180(s8 *w);
void func_005461A0(s8 *w);
void func_005461C0(s8 *w);

/* The Collection's task: sets the menu's work up, waits until the task is ready before going to the list
   (Collection_ReturnToList), then runs the screen the mode picks with the pad's buttons, and leaves. The background
   scrolls once set up.
   File 2 only. */
void Collection_RunTask(s8 *w) {
    if (w[2] != 0) {
        gCollectionWork->unk22B0 = w;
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
#ifndef VERSION_F2_PAL
    default:
        return;
#endif
    case 0:
#ifdef VERSION_F2_PAL
        free_image_buffer();
#endif
        func_001DAC90();
        clear_voice_archive_slot_bytes();
        Collection_Start((u8 *)w + 0x228);
        register_unique_render_callback_up(draw_scrolling_menu_background);
        w[2]++;
        break;
    case 1:
        gCollectionWork->pressed = *(u16 *)(w + 0x58);
        gCollectionWork->unk36 = *(u16 *)(w + 0x56);
        gCollectionWork->unk38 = *(u16 *)(w + 0x5A);
        if (*(s32 *)(w + 0x68) == 0) {
            Collection_ReturnToList((u8 *)w);
        }
        break;
    case 2:
        gCollectionWork->pressed = *(u16 *)(w + 0x58);
        gCollectionWork->unk36 = *(u16 *)(w + 0x56);
        gCollectionWork->unk38 = *(u16 *)(w + 0x5A);
        switch (gCollectionWork->mode) {
        case 0:
            break;
        case 1:
            func_00549BB0(w);
            break;
        case 2:
            CollectionPictures_Run(w);
            break;
        case 3:
            CollectionPreview_Run(w);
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
        Collection_PumpFileRequest();
        break;
    case 3:
        break;
#ifdef VERSION_F2_PAL
    case 4:
    case 5:
        w[2]++;
        break;
    case 6:
        clear_frame_callbacks();
        unregister_render_callback(draw_scrolling_menu_background);
        w[2]++;
        break;
    case 7:
        w[2]++;
        break;
    case 8:
        load_eighth_font_into_own_block(6);
        func_001DAC60();
        func_00546420();
        release_common_ui_keys_1_to_6();
        reserve_image_buffer();
        load_overlay_4_or_6(1);
        load_demo_common_texture();
        load_demo_common_pictures(gTitleWorkWords[0] + 4);
#else
    case 4:
        load_font_and_start_text_list(6);
        func_001DAC60();
        unregister_render_callback(draw_scrolling_menu_background);
        func_00546420();
#endif
        return_to_main_menu(w);
        return;     /* match: a return in the last case, for PAL's empty delay slots */
    }
}

/* Asks the task to shut down: clears the effect work, sets the task's step to 4 and loads font 6.
   File 2 only. */
void Collection_RequestExit(void) {
    clear_frame_callbacks();
    ((s8 *)gCollectionWork->unk22B0)[2] = 4;
    load_font_and_start_text_list(6);
}

/* Moves the collection menu to mode 2 with the given selection and removes its two draw callbacks.
   File 2 only. */
void CollectionPictures_Enter(s32 sel) {
    gCollectionWork->mode = 2;
    gCollectionWork->unk8 = 0;
    gCollectionWork->sel = sel;
    unregister_render_callback(draw_scrolling_menu_background);
    unregister_render_callback(Shop_DrawScreen);
}

/* Moves the collection menu to mode 3 with the given selection.
   File 2 only. */
void CollectionPreview_Enter(s32 sel) {
    gCollectionWork->mode = 3;
    gCollectionWork->unk8 = 0;
    gCollectionWork->sel = sel;
}

/* Goes back to the list screen (mode 1, nothing picked) and sets the task's step to 2.
   File 2 only. */
void Collection_ReturnToList(u8 *w) {
    w[2] = 2;
    gCollectionWork->mode = 1;
    gCollectionWork->unk8 = 0;
    gCollectionWork->sel = 0;
}

/* The small title and the two plain lines COLLECTION and DATA CONVERT, the picked one lit; CollectionChoice_Draw draws
   the full choice screen with its sprites.
   File 2 only. */
void func_00544B50(void) {
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808000);
    set_active_font_cursor_xy(0x40, 0x20);
    draw_text_at_cursor(D_0056BC60);
    set_font_square_size(0x10);
    set_active_font_cursor_xy(0x40, 0x38);
    if (gCollectionWork->sel == 0) {
        set_active_font_packed_rgba(0x80008080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(D_0056B9C8);
    set_active_font_cursor_xy(0x40, 0x48);
    if (gCollectionWork->sel == 1) {
        set_active_font_packed_rgba(0x80008080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(D_0056BC70);
}

/* Sets up the collection screen's work area: clears its counters and reserves its video memory.
   File 2 only. */
void CollectionPictures_Setup(void) {
    gCollectionWork->unk54 = 0;
    gCollectionWork->unk50 = gCollectionWork->unk54;
    gCollectionWork->unk58 = gCollectionWork->unk54;
    gCollectionWork->unk5C = 7;
    gCollectionWork->unk2218 = (u16)Vram_AllocBlock(0x82000);
    gCollectionWork->unk221C = gCollectionWork->unk2218;
    gCollectionWork->unk2220 = gCollectionWork->unk221C + 0x800;
    gCollectionWork->entries = (CollectionEntry *)gCollectionWork->unk2250;
    gCollectionWork->unk4C = gCollectionWork->unk2254;
    gCollectionWork->unk9C = 1;
    gCollectionWork->unkA0 = 0;
    gCollectionWork->zoom = 1.0f;
    gCollectionWork->shown = 1.0f;
    gCollectionWork->unk3D = 0;
    gCollectionWork->unk3C = 0;
    register_unique_render_callback_up(CollectionPictures_Draw);
}

/* L1 goes to the previous screen number and R1 to the next one; R1 wraps from 6 to 2, and L1 from 2 goes to the
   list (1). The old screen's leave routine runs first. Returns 1 when the screen changed.
   File 2 only. */
s32 Collection_SwitchScreen(void *w) {
    s32 mode;

    if (gCollectionWork->pressed & 0x800) {
        mode = gCollectionWork->mode - 1;
        if (mode <= 0) {
            mode = 6;
        }
    } else if (gCollectionWork->pressed & 0x400) {
        mode = gCollectionWork->mode + 1;
        if (mode >= 7) {
            mode = 2;
        }
    } else {
        return 0;
    }
    switch (gCollectionWork->mode) {
    case 0:
    case 1:
        break;
    case 2:
        CollectionPictures_Leave(w);
        break;
    case 3:
        CollectionPreview_Leave(w);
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
    gCollectionWork->unk8 = 0;
    gCollectionWork->mode = mode;
    return 1;
}

/* Builds the file name of entry i's picture from its name, or leaves it empty.
   File 2 only. */
void Collection_BuildPictureFileName(s32 i) {
    char buf[0x40];
    CollectionFile *e;

    gCollectionWork->name[0] = 0;
    if (i < gCollectionWork->unk4C) {
        e = (CollectionFile *)gCollectionWork->entries;
        e += i;
        if (e->name[0] != 0) {
            decode_ff_xor_message_string(e->name, buf);
            sprintf(gCollectionWork->name, D_0056BC80, buf);
#ifdef VERSION_F2_PAL
            /* pictures 97 to 116 show text */
            if (i + 1 >= 97 && i + 1 < 117) {
                strcpy(gCollectionWork->name, localize_file_name(gCollectionWork->name));
            }
#endif
        }
    }
}

/* The left stick as d-pad bits into stick.
   File 2 only. */
void Collection_ReadStick(void) {
    gCollectionWork->stick = 0;
    if (D_003064FC[0] > 0) {
        gCollectionWork->stick |= 8;
    }
    if (D_003064FC[0] < 0) {
        gCollectionWork->stick |= 4;
    }
    if (D_003064FE[0] > 0) {
        gCollectionWork->stick |= 2;
    }
    if (D_003064FE[0] < 0) {
        gCollectionWork->stick |= 1;
    }
}

/* Keeps *v from going past max, or below min.
   File 2 only. */
static inline void LimitHigh(f32 *v, f32 max) {
    if (!(*v <= max)) {
        *v = max;
    }
}

/* match: the helpers take the member's address, which gives the original's stores.
   File 2 only. */
static inline void SetCapped(f32 *v, f32 x, f32 max) {
    if (!(max <= x)) {
        *v = x;
    } else {
        *v = max;
    }
}

/* File 2 only. */
static inline void SetFloored(f32 *v, f32 x, f32 min) {
    if (min < x) {
        *v = x;
    } else {
        *v = min;
    }
}

/* Moves a picture's place *v so that its size size still reaches edge.
   File 2 only. */
static inline void KeepCovered(f32 *v, f32 size, f32 edge) {
    if (size + *v < edge) {
        *v = edge - size;
    }
}

/* File 2 only. */
static inline void PullBack(f32 *v, f32 by) {
    *v -= by;
}

void CollectionPicture_ZoomAboutCentre(void) {
    f32 d;
    f32 right;
    f32 bottom;
#ifdef VERSION_F2_PAL
    f32 h = 402.0f;
#endif

    if (gCollectionWork->shown < gCollectionWork->zoom) {
        d = gCollectionWork->zoom - gCollectionWork->shown;
        gCollectionWork->x += 640.0f * d / 2.0f;
#ifdef VERSION_F2_PAL
        gCollectionWork->y += d * h / 2.0f;
#else
        gCollectionWork->y += 402.0f * d / 2.0f;
#endif
        LimitHigh(&gCollectionWork->x, 0.0f);
        LimitHigh(&gCollectionWork->y, 22.0f);
        right = 640.0f * gCollectionWork->shown + gCollectionWork->x;
#ifdef VERSION_F2_PAL
        bottom = gCollectionWork->y + h * gCollectionWork->shown;
#else
        bottom = 402.0f * gCollectionWork->shown + gCollectionWork->y;
#endif
        if (right < 640.0f) {
            PullBack(&gCollectionWork->x, right - 640.0f);
        }
        if (bottom < 425) {
            gCollectionWork->y -= bottom - 425;
        }
        return;
    }
    if (!(gCollectionWork->shown <= gCollectionWork->zoom)) {
        d = gCollectionWork->shown - gCollectionWork->zoom;
        gCollectionWork->x -= 640.0f * d / 2.0f;
#ifdef VERSION_F2_PAL
        gCollectionWork->y -= d * h / 2.0f;
#else
        gCollectionWork->y -= 402.0f * d / 2.0f;
#endif
        KeepCovered(&gCollectionWork->x, 640.0f * gCollectionWork->shown, 640.0f);
#ifdef VERSION_F2_PAL
        KeepCovered(&gCollectionWork->y, h * gCollectionWork->shown, 425);
#else
        KeepCovered(&gCollectionWork->y, 402.0f * gCollectionWork->shown, 425);
#endif
    }
}

extern f32 D_00249210;          /* the zoom's step */
/* The alpha byte of a packed colour. */
#define COLOR_ALPHA(c) (((c) >> 24) & 0xFF)
#define SET_COLOR_ALPHA(c, a) ((c) = ((c) & 0xFFFFFF) | ((((a) & 0xFF) << 24) & 0xFF000000))
void CollectionPictures_Setup(void);
void Collection_BuildPictureFileName(s32 i);
void Collection_ReadStick(void);
s32 Collection_RequestFile(s32 a, s32 slot, s32 c);
s32 Collection_FileStatus(s32 slot);
s32 Collection_CancelPressed(void);
void CollectionPicture_BuildPackets(void);
void CollectionPicture_SetTint(u32 color);
void CollectionPicture_ZoomAboutCentre(void);
void lz_decompress_halfwords(void *src, void *dst);

/* The Collection's picture screen: loads the picked entry's picture and fades it in, then lets the player zoom and
   scroll it, show or hide the help, move to the previous or next unlocked entry, or leave.
   File 2 only. */
/* match: the two search loops share their exits by goto; step and color are held as pointers. */
void CollectionPictures_Run(s8 *w) {
    u8 *step;

    Collection_ReadStick();
    step = &gCollectionWork->unk8;
    switch (*step) {
    case 0:
        CollectionPictures_Setup();
        gCollectionWork->unk8++;
        /* fallthrough */
    case 1:
        gCollectionWork->unkA0 = gCollectionWork->sel;
        gCollectionWork->unk8++;
        /* fallthrough */
    case 2:
        Collection_BuildPictureFileName(gCollectionWork->unkA0);
        if (gCollectionWork->name[0] == 0) {
            gCollectionWork->sel = (s16)gCollectionWork->unkA0;
            gCollectionWork->unk8 = 1;
            break;
        }
        gCollectionWork->unk8++;
        /* fallthrough */
    case 3:
        if (Collection_RequestFile(gCollectionWork->unkA0, gCollectionWork->unk54, 0) != 0) {
            break;
        }
        gCollectionWork->unk8++;
        /* fallthrough */
    case 4:
        if (Collection_FileStatus(gCollectionWork->unk54) == 0) {
            break;
        }
        lz_decompress_halfwords(gCollectionWork->unk2110, &gCollectionWork->pics[gCollectionWork->unk54]);
        gCollectionWork->unk3C = 0;
        CollectionPicture_BuildPackets();
        gCollectionWork->zoom = 1.0f;
        gCollectionWork->shown = 1.0f;
        gCollectionWork->x = 0.0f;
        gCollectionWork->y = 22.0f;
        gCollectionWork->unk8 = 10;
        gCollectionWork->tint = 0x808080;
        break;
    case 5: {
        s32 sel;

        if (Collection_CancelPressed() != 0) {
            request_bank_twelve_sound_by_event(7);
            CollectionPictures_Leave(w);
            Collection_ReturnToList((u8 *)w);
            break;
        }
        if (gCollectionWork->pressed & PAD_THIRD) {
            request_bank_twelve_sound_by_event(0);
            gCollectionWork->unk3D ^= 1;
        }
        sel = gCollectionWork->sel;
        if (gCollectionWork->pressed & 0x800) {
            do {
                if (sel != 0) {
                    sel--;
                } else {
                    sel = gCollectionWork->unk4C - 1;
                }
                if (sel == gCollectionWork->sel) {
                    goto check_leave;
                }
            } while (Collection_IsFlagSet(0, sel) == 0);
            gCollectionWork->unk3C = 2;
            goto load_picked;
        } else if (gCollectionWork->pressed & 0x400) {
            do {
                if (sel != gCollectionWork->unk4C - 1) {
                    sel++;
                } else {
                    sel = 0;
                }
                if (sel == gCollectionWork->sel) {
                    goto check_leave;
                }
            } while (Collection_IsFlagSet(0, sel) == 0);
            gCollectionWork->unk3C = 1;
        load_picked:
            request_bank_twelve_sound_by_event(4);
            gCollectionWork->unkA0 = sel;
            Collection_BuildPictureFileName(gCollectionWork->unkA0);
            if (gCollectionWork->name[0] == 0) {
                gCollectionWork->unk3C = 0;
                gCollectionWork->unkA0 = gCollectionWork->sel;
                goto draw;
            }
            gCollectionWork->sel = (s16)gCollectionWork->unkA0;
            gCollectionWork->unk8 = 11;
            break;
        }
    check_leave:
        if (Collection_CancelPressed() != 0) {
            request_bank_twelve_sound_by_event(7);
            gCollectionWork->sel = (s16)gCollectionWork->unkA0;
            gCollectionWork->unk8 = 1;
            break;
        }
        gCollectionWork->zoom = gCollectionWork->shown;
        if (gCollectionWork->stick & 1) {
            SetCapped(&gCollectionWork->shown, D_00249210 + gCollectionWork->shown, 2.0f);
            CollectionPicture_ZoomAboutCentre();
        } else if (gCollectionWork->stick & 2) {
            SetFloored(&gCollectionWork->shown, gCollectionWork->shown - D_00249210, 1.0f);
            CollectionPicture_ZoomAboutCentre();
        } else if (!(gCollectionWork->shown <= 1.0f)) {
            if (gCollectionWork->unk36 & 8) {
                gCollectionWork->x -= 4.0f * gCollectionWork->shown;
                KeepCovered(&gCollectionWork->x, 640.0f * gCollectionWork->shown, 640.0f);
            }
            if (gCollectionWork->unk36 & 4) {
                gCollectionWork->x += 4.0f * gCollectionWork->shown;
                LimitHigh(&gCollectionWork->x, 0.0f);
            }
            if (gCollectionWork->unk36 & 2) {
                gCollectionWork->y -= 4.0f * gCollectionWork->shown;
                KeepCovered(&gCollectionWork->y, 402.0f * gCollectionWork->shown, 425);
            }
            if (gCollectionWork->unk36 & 1) {
                gCollectionWork->y += 4.0f * gCollectionWork->shown;
                LimitHigh(&gCollectionWork->y, 22.0f);
            }
        }
    draw:
        CollectionPicture_SetTint(0x80808080);
        break;
    }
    case 10: {
        u32 *color = &gCollectionWork->tint;
        u32 alpha = COLOR_ALPHA(*color);

        if (alpha == 0x80) {
            *step = 5;
        } else {
            SET_COLOR_ALPHA(*color, alpha + 8);
        }
        CollectionPicture_SetTint(gCollectionWork->tint);
        break;
    }
    case 11: {
        u32 *color = &gCollectionWork->tint;
        u32 alpha = COLOR_ALPHA(*color);

        if (alpha == 0) {
            *step = 3;
        } else {
            SET_COLOR_ALPHA(*color, alpha - 8);
        }
        CollectionPicture_SetTint(gCollectionWork->tint);
        break;
    }
    case 0x63:
        CollectionPictures_Leave(w);
        w[2] = 1;
        break;
    }
}

/* Hands the picked entry back to the list screen (the shop list shows it again), swaps the draw callbacks back and
   frees the picture's video memory.
   File 2 only. */
void CollectionPictures_Leave(void) {
    gShopWork->sel = gCollectionWork->sel;
    gShopWork->top = gShopWork->sel / 16 * 16;
    Shop_ReadPickedEntry(gShopWork);
    unregister_render_callback(CollectionPictures_Draw);
    register_unique_render_callback_up(draw_scrolling_menu_background);
    register_unique_render_callback_up(Shop_DrawScreen);
    gCollectionWork->unk8 = 0;
    release_vram_block(gCollectionWork->unk2218);
    gCollectionWork->unk2218 = 0;
}

/* Draw callback of the picture screen: in its steps 5, 10 and 11 draws the picture, then the frame unless the
   player hid it.
   File 2 only. */
void CollectionPictures_Draw(void) {
    switch (gCollectionWork->unk8) {
    case 1:
        break;
    case 5:
    case 10:
    case 11:
        CollectionPicture_DrawPackets();
        break;
    }
    if (gCollectionWork->unk3D != 2 && gCollectionWork->unk3D != 1) {
        CollectionFrame_Draw(JP_PAL_F2(0, -0x10), 0, JP_PAL_F2(0xF2, 0x102), 0x80);
    }
}

/* A box of the menu's background: what to draw, its place and its size. */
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
};    /* the boxes for mode 2 */
MenuBox D_00567410[8] = {
    { { 5, 0, 1 }, 388, 278, 242, 128 },
    { { 10, 0, 1 }, 399, 291, 68, 16 },
    { { 15, 0, 1 }, 399, 313, 68, 16 },
    { { 11, 0, 1 }, 420, 333, 22, 20 },
    { { 12, 0, 1 }, 404, 355, 22, 20 },
    { { 16, 0, 1 }, 432, 355, 22, 20 },
    { { 8, 0, 1 }, 420, 379, 18, 16 },
    { { 9, 0, 1 }, 420, 401, 18, 16 },
};    /* and the others */
extern char *D_005684D0[];      /* the lines under them, NULL-ended */
extern char *D_005684F0[];
#ifdef VERSION_F2_PAL
extern char **gPictureHelpByLanguage[];
extern char **gMovieHelpByLanguage[];
char *localize_file_name(char *name);
#endif
extern u8 D_00567250[];
void func_0054BDB0(void *items, void *font, s32 n, u32 color);

/* The NULL-ended lines from (x, y), 0x16 apart. match: y before x in the list, and the call adds the offsets into
   the frame's own x and y; otherwise x + 0x1D6 is added inside the loop.
   File 2 only. */
static inline void DrawMenuLines(char **lines, s32 y, s32 x) {
    for (; *lines != NULL; lines++, y += 0x16) {
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*lines);
    }
}

/* The menu's frame at (x, y): its boxes, the first w by h, then its lines.
   File 2 only. */
void CollectionFrame_Draw(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    s32 n;
    char **lines;
    MenuBox *boxes;
    MenuBox b;

    if (gCollectionWork->mode == 2) {
#ifdef VERSION_F2_PAL
        lines = gPictureHelpByLanguage[gOptions.language];
#else
        lines = D_005684D0;
#endif
        boxes = D_005673A0;
        n = 7;
    } else {
#ifdef VERSION_F2_PAL
        lines = gMovieHelpByLanguage[gOptions.language];
#else
        lines = D_005684F0;
#endif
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
    set_active_font_draw_order(-2);
    set_font_square_size(0x10);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    {
        s32 lineX = x + 0x1D6;
        s32 lineY = y + 0x120;

        for (; *lines != NULL; lines++, lineY += 0x16) {
            set_active_font_cursor_xy(lineX, lineY);
            draw_text_at_cursor(*lines);
        }
    }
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
void Shop_DrawTitle();
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void CollectionEntry_DrawText(void);

/* Draw callback of the preview screen (CollectionPreview_Setup registers it): the list behind it, black bars, in
   step 4 the entry's 3D parts, the arrows and the entry's text, and unless hidden the frame.
   File 2 only. */
void CollectionPreview_Draw(void) {
    flSetRenderState(0x6C, 0);
    func_0054BDB0(D_0056734A, D_00567250, 1, 0x40FFFFFF);
    Shop_DrawTitle(gShopWork);
    flSetRenderState(0x6C, 1);
    func_0054BDB0(D_00567480, D_00567250, 4, 0xFF000000);
    if (gCollectionWork->unk8 == 4) {
        func_00548CE0();
    }
    flSetRenderState(0x6C, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(0x6C, 0);
    if (gCollectionWork->unk3D != 2) {
        func_0054BDB0(D_00567320, D_00567250, 3, -1);
        switch (gCollectionWork->unk3C) {
        case 0:
            func_0054BDB0(D_00567360, D_00567250, 1, -1);
            func_0054BDB0(D_0056736E, D_00567250, 1, -1);
            CollectionEntry_DrawText();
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
        if (gCollectionWork->unk3D != 1) {
            CollectionFrame_Draw(JP_PAL_F2(0, -0x10), 0, JP_PAL_F2(0xF2, 0x102), 0x94);
        }
    }
}

/* Sets up the collection menu's entry list and registers its draw callback.
   File 2 only. */
void CollectionPreview_Setup(void) {
    gCollectionWork->entries = gCollectionWork->unk2248;
    gCollectionWork->unk4C = gCollectionWork->unk224C;
    gCollectionWork->unk9C = 1;
    gCollectionWork->unkA0 = 0;
    gCollectionWork->unkE0 = 100;
    gCollectionWork->unk3C = 0;
    gCollectionWork->unk3D = 0;
    register_unique_render_callback_up(CollectionPreview_Draw);
}

/* Hands the picked entry back to the list screen (the shop list shows it again), removes the preview's two draw
   callbacks and clears the palette entry.
   File 2 only. */
void CollectionPreview_Leave(void *w) {
    gShopWork->sel = gCollectionWork->sel;
    gShopWork->top = gShopWork->sel / 16 * 16;
    Shop_ReadPickedEntry(gShopWork);
    unregister_render_callback(func_00548CE0);
    unregister_render_callback(CollectionPreview_Draw);
    Collection_FreeModels(1);
    set_background_colour(0);
    gCollectionWork->unk8 = 0;
}

/* Takes the picked entry's parts (four bytes each, at most 8) into the menu; returns how many.
   File 2 only. */
s32 CollectionPreview_LoadItems(void) {
    CollectionEntry *e;
    u8 *p;
    s32 i;
    s32 n;

    e = gCollectionWork->unk2248;
    e += gCollectionWork->sel;
    for (i = 0; i < 8; i++) {
        gCollectionWork->unkAC[i] = 0xFF;
        gCollectionWork->unkB4[i] = 0;
        gCollectionWork->unkBC[i] = 0;
        gCollectionWork->unkC4[i] = 0;
    }
    gCollectionWork->unkA8 = 0xFF;
    p = e->items;
    n = e->n;
    for (i = 0; i < n; i++) {
        gCollectionWork->unkAC[i] = *p++;
        gCollectionWork->unkB4[i] = *p++;
        gCollectionWork->unkBC[i] = *p++;
        gCollectionWork->unkC4[i] = *p++;
    }
    if (n != 0) {
        gCollectionWork->unk3E = n;
        gCollectionWork->unk3F = 0;
        gCollectionWork->unk10 = 0;
    }
    return n;
}

s32 CollectionPreview_LoadItems(void);
void CollectionPreview_Setup(void);
s32 Collection_CancelPressed(void);
void func_005488F0(void);
void Collection_ResetView(void);
s32 func_00548370(DrawObjFull *o);
void func_00548AC0(DrawObjFull *o);
void func_00549040(DrawObjFull *o);

/* The Collection's preview screen: shows the picked entry's items, loading them one model at a time, then lets the
   player turn them, show or hide the help, move to the previous or next unlocked entry, or leave.
   File 2 only. */
void CollectionPreview_Run(s8 *w) {
    Collection_ReadStick();
    switch (gCollectionWork->unk8) {
    case 0:
        CollectionPreview_Setup();
        gCollectionWork->unk8++;
        /* fallthrough */
    case 1:
        gCollectionWork->unkA0 = gCollectionWork->sel;
        gCollectionWork->unk8++;
        gCollectionWork->unk24 = 3;
        break;
    case 2:
        if (--gCollectionWork->unk24 != 0) {
            break;
        }
        gCollectionWork->unk8++;
        if (CollectionPreview_LoadItems() == 0) {
            gCollectionWork->unk8 = 5;
            break;
        }
        func_00547C50(1);
        Collection_ResetView();
        /* fallthrough */
    case 3: {
        /* match: &objs[unk3F] added as a number */
        DrawObjFull *o = (DrawObjFull *)((u32)gCollectionWork->objs + gCollectionWork->unk3F * sizeof(DrawObjFull));

        if (gCollectionWork->unk3F != gCollectionWork->unk3E) {
            gCollectionWork->unkA8 = gCollectionWork->unkAC[gCollectionWork->unk3F];
            gCollectionWork->unkA9[0] = gCollectionWork->unkB4[gCollectionWork->unk3F];
            gCollectionWork->unkA9[1] = gCollectionWork->unkBC[gCollectionWork->unk3F];
            gCollectionWork->unkA9[2] = gCollectionWork->unkC4[gCollectionWork->unk3F];
            if (func_00548370(o) != 0) {
                gCollectionWork->unk8 = 1;
            } else {
                func_00548AC0(gCollectionWork->objs);
                func_00549040(gCollectionWork->objs);
                gCollectionWork->unk3F++;
            }
            break;
        }
        gCollectionWork->unk8 = 4;
        set_background_colour(0);
        gCollectionWork->unk3C = 0;
    }
        /* fallthrough */
    case 4: {
        DrawObjFull *o;
        s32 i;
        s32 sel;

        if (Collection_CancelPressed() != 0) {
            request_bank_twelve_sound_by_event(7);
            CollectionPreview_Leave(w);
            Collection_ReturnToList((u8 *)w);
            break;
        }
        o = gCollectionWork->objs;
        func_005488F0();
        for (i = 0; i < gCollectionWork->unk3E; i++, o++) {
            if (gCollectionWork->unk36 & 0x40) {
                o->unk92 += 0x80;
            }
            if (gCollectionWork->unk36 & 0x80) {
                o->unk92 -= 0x80;
            }
            func_00548AC0(o);
            func_00549040(o);
        }
        if (gCollectionWork->pressed & PAD_THIRD) {
            gCollectionWork->unk3D ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        sel = gCollectionWork->sel;
        if (gCollectionWork->pressed & 0x800) {
            do {
                s32 *p = &gCollectionWork->sel;      /* match: the address held over the test */

                if (*p == 0) {
                    *p = gCollectionWork->unk224C - 1;
                } else {
                    (*p)--;
                }
                if (sel == gCollectionWork->sel) {
                    return;
                }
            } while (Collection_IsFlagSet(1, gCollectionWork->sel) == 0);
            gCollectionWork->unk3C = 2;
        }
        if (gCollectionWork->pressed & 0x400) {
            do {
                gCollectionWork->sel++;
                if (gCollectionWork->sel == gCollectionWork->unk224C) {
                    gCollectionWork->sel = 0;
                }
                if (sel == gCollectionWork->sel) {
                    return;
                }
            } while (Collection_IsFlagSet(1, gCollectionWork->sel) == 0);
            gCollectionWork->unk3C = 1;
        }
        if (sel != gCollectionWork->sel) {
            gCollectionWork->unk8 = 1;
            Collection_FreeModels(1);
            set_background_colour(0);
            request_bank_twelve_sound_by_event(4);
        }
        break;
    }
    case 0x63:
        CollectionPreview_Leave(w);
        w[1] = 1;
        break;
    }
}

/* Prints the picked entry's text.
   File 2 only. */
void CollectionEntry_DrawText(void) {
    char buf[0x100];
    CollectionEntry *e = gCollectionWork->entries;

    e += gCollectionWork->sel;

    if (measure_text_width(e->text) != 0) {
        set_active_font_draw_order(-2);
        set_font_square_size(0x10);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(JP_PAL_F2(0x1A4, 0x198), 0xA0);
        decode_ff_xor_message_string(e->text, buf);
        draw_text_at_cursor(buf);
    }
}

/* Moves the queued file request on: opens the file, reads it in the background and copies it when done.
   File 2 only. */
void Collection_PumpFileRequest(void) {
    if (gCollectionWork == NULL) {
        return;
    }
    switch (gCollectionWork->unk20F0) {
    case 0:
        break;
    case 1:
        if ((gCollectionWork->adxf = open_archive_member_by_name(gCollectionWork->name, 1)) == NULL) {
            gCollectionWork->unk20F0 = 0;
            gCollectionWork->unk2100[gCollectionWork->unk20FC] = 0;
            break;
        }
        gCollectionWork->sectors = ADXF_GetFsizeSct(gCollectionWork->adxf);
        ADXF_ReadNw(gCollectionWork->adxf, gCollectionWork->sectors, gCollectionWork->unk2114);
        gCollectionWork->unk20F0 = 2;
    case 2:
        if (ADXF_GetStat(gCollectionWork->adxf) == 3) {
            if (gCollectionWork->unk20F4 == 0) {
                memcpy(gCollectionWork->unk2110, gCollectionWork->unk2114, gCollectionWork->sectors << 11);
            }
            gCollectionWork->unk2100[gCollectionWork->unk20FC] = 2;
            gCollectionWork->unk20F0 = 0;
            ADXF_Close(gCollectionWork->adxf);
            gCollectionWork->adxf = NULL;
        }
        break;
    case 3:
        if (gCollectionWork->adxf != NULL) {
            ADXF_Close(gCollectionWork->adxf);
            gCollectionWork->adxf = NULL;
            gCollectionWork->unk2100[gCollectionWork->unk20FC] = 0;
        }
        gCollectionWork->unk20F0 = 0;
        break;
    }
}

/* Takes slot's loaded picture: its size and pixels, halving the CLUT's alphas to the GS's range.
   File 2 only. */
static void CollectionPicture_PrepareSlot(s32 slot) {
    CollectionPic *pic;
    u8 *p;
    s32 i;
    s32 n;

    gCollectionWork->w[slot] = 0;
    gCollectionWork->h[slot] = 0;
    gCollectionWork->pixels = NULL;
    gCollectionWork->clut = NULL;
    if (gCollectionWork->unk2100[slot] == 2) {
        pic = &gCollectionWork->pics[slot];
        gCollectionWork->w[slot] = pic->w;
        gCollectionWork->h[slot] = pic->h;
        n = gCollectionWork->w[slot] * gCollectionWork->h[slot];     /* match: read before pixels is stored */
        gCollectionWork->pixels = pic->data;
        gCollectionWork->clut = gCollectionWork->pixels + n;
        p = gCollectionWork->clut;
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

/* Draws the picture's GS packet (two buffers in turn) when there is one.
   File 2 only. */
void CollectionPicture_DrawPackets(void) {
    if (gCollectionWork->unk2240 != 0) {
        begin_render_pass_once();
        flSetRenderState(0x63, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        flSetRenderState(0xD, 0);
        set_blend_mode(4, 5);
        flPS2DmaAddQueue(gCollectionWork->queue[gCollectionWork->queueSide] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
        gCollectionWork->queueSide ^= 1;
        flPS2DmaWait();
    }
}

/* Starts a request for a slot, unless one is already running.
   File 2 only. */
s32 Collection_RequestFile(s32 a, s32 slot, s32 c) {
    if (gCollectionWork == NULL) {
        return 1;
    }
    if (gCollectionWork->unk20F0 != 0) {
        return 1;
    }
    gCollectionWork->unk2110 = (u8 *)gOptionsWorkMemory[0];
    gCollectionWork->unk20F4 = c;
    gCollectionWork->unk20F8 = a;
    gCollectionWork->unk20FC = slot;
    gCollectionWork->unk20F0 = 1;
    gCollectionWork->unk2100[slot] = 1;
    return 0;
}

/* Returns the state of a slot's request: 0 loading, 1 loaded and -1 for none or unknown.
   File 2 only. */
s32 Collection_FileStatus(s32 slot) {
    u8 s;

    if (gCollectionWork == NULL) {
        return -1;
    }
    s = gCollectionWork->unk2100[slot];
    if (s == 1) {
        return 0;
    } else if (s == 2) {
        return 1;
    } else {
        return -1;
    }
}

/* Tells whether the cancel button (the one that leaves a Collection screen) was pressed.
   File 2 only. */
s32 Collection_CancelPressed(void) {
    if (gCollectionWork == NULL) {
        return 0;
    }
    return (gCollectionWork->pressed & PAD_BACK) != 0;
}

/* Closes the Collection menu: saves the shop's points, frees its memory, stops the music streams and resets its
   pointer.
   File 2 only. */
void func_00546420(void) {
    D_00311D34[0] = gShopWork->points;
    Collection_FreeModels(0);
    release_assets_by_key_range(0x2600, 0x10);
    if (gCollectionWork->unk40 != NULL) {
        flPS2ReleaseSystemMemory(gCollectionWork->unk40);
    }
    gCollectionWork = NULL;
    stop_three_stream_channels();
    set_frame_wait_and_remember(1);
}

/* match: v itself. Reading the value through a call changes the order MW loads the arguments in.
   File 2 only. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* The GS packet that sends the picture's 256-colour CLUT.
   File 2 only. */
u32 *CollectionPicture_AddClutPacket(u32 *p) {
    return append_gs_image_upload_dma_packet(p, gCollectionWork->clut, S32Val(gCollectionWork->unk2220), 1, 0, 0, 0,
            16, 16);
}

/* The GS packet that sends the picture's pixels (8 bits each).
   File 2 only. */
u32 *CollectionPicture_AddPixelsPacket(u32 *p) {
    u32 w = gCollectionWork->w[gCollectionWork->unk54];

    return append_gs_image_upload_dma_packet(p, gCollectionWork->pixels, gCollectionWork->unk221C, w >> 6, 0x13, 0, 0,
            w,
                         gCollectionWork->h[gCollectionWork->unk54]);
}

extern s32 D_00281DB4[];
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];

/* Writes the picture's draw packet at p: the texture set-up and one textured sprite of the picture, scaled to the
   screen width, placed from the picture's own x and y and sized by its zoom, in the given colour. Returns the end of
   the packet.
   File 2 only. */
u32 *func_00546870(u32 *p, u32 color) {
    s32 y0;
    s32 widthBits;
    s32 n;
    f32 scale;
    s32 offY;
    s32 x;
    s32 y;
    s32 oddHeight;
    s32 x1;
    u32 height;
    s32 y1;
    s32 offX;
    u32 w;
    s32 x0;
    u32 width;
    s32 odd;
    u32 h;
    s32 heightBits;

    scale = (f32)D_00281DBC[0] / 640.0f;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    w = gCollectionWork->w[gCollectionWork->unk54];
    h = gCollectionWork->h[gCollectionWork->unk54];
    widthBits = 0;
    odd = 0;
    for (n = w; n >= 2; widthBits++) {
        if (odd == 0) {
            odd = n % 2;
        }
        n /= 2;
    }
    n = h;
    if (odd != 0) {
        widthBits++;
    }
    heightBits = 0;
    oddHeight = 0;
    for (; n >= 2; heightBits++) {
        if (oddHeight == 0) {
            oddHeight = n % 2;
        }
        n /= 2;
    }
    if (oddHeight != 0) {
        heightBits++;
    }
    offY = (u32)gCollectionWork->y << 4;
    height = (u32)(0.9f * ((f32)h * gCollectionWork->shown)) << 4;
    offX = (s32)((f32)(s32)((u32)gCollectionWork->x << 4) * scale);
    width = (u32)((f32)w * gCollectionWork->shown) << 4;
    width = width * scale;
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        height >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + width;
    y1 = y0 + height;
#ifdef VERSION_F2_PAL      /* match: PAL steps through the packet's words */
    *p++ = 0x10000008;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000008;
    *((u64 *)p)++ = 3 | ((u64)0x10000000 << 32);
    *((u64 *)p)++ = 0xE;
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = 0x3F;
    *((u64 *)p)++ = (u64)(u32)gCollectionWork->unk221C | ((u64)(w >> 6) << 14) | 0x1300000 |
                    ((u64)(u32)widthBits << 26) |
                    ((u64)(u32)heightBits << 30) | ((u64)4 << 32) | ((u64)(u32)gCollectionWork->unk2220 << 37) |
                    ((u64)0x20000000 << 32);
    *((u64 *)p)++ = 6;
    *((u64 *)p)++ = 0x60;
    *((u64 *)p)++ = 0x14;
    *((u64 *)p)++ = 0x8001 | ((u64)0x64000000 << 32);
    *((u64 *)p)++ = 0x535310;
    *((u64 *)p)++ = 0x156;
    *((u64 *)p)++ = color;
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = ((s64)x0 | ((s64)y0 << 16)) | ((u64)0xFFFFFFF0 << 32);
    *((u64 *)p)++ = (u64)((w << 4) - 8) | ((u64)((h << 4) - 8) << 16);
    *((u64 *)p)++ = ((s64)x1 | ((s64)y1 << 16)) | ((u64)0xFFFFFFF0 << 32);
    *p++ = 0xF0000000;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    return p;
#else
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = (u64)(u32)gCollectionWork->unk221C | ((u64)(w >> 6) << 14) | 0x1300000 |
                    ((u64)(u32)widthBits << 26) |
                    ((u64)(u32)heightBits << 30) | ((u64)4 << 32) | ((u64)(u32)gCollectionWork->unk2220 << 37) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = color;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((s64)x0 | ((s64)y0 << 16)) | ((u64)0xFFFFFFF0 << 32);
    ((u64 *)p)[16] = (u64)((w << 4) - 8) | ((u64)((h << 4) - 8) << 16);
    ((u64 *)p)[17] = ((s64)x1 | ((s64)y1 << 16)) | ((u64)0xFFFFFFF0 << 32);
    p[36] = 0xF0000000;
    p[37] = 0;
    p[38] = 0;
    p[39] = 0;
    return p + 40;
#endif
}


/* Builds both draw packets for the loaded picture.
   File 2 only. */
void CollectionPicture_BuildPackets(void) {
    u32 *p;
    s32 slot;
    s32 i;

    gCollectionWork->unk2240 = 0;
    slot = gCollectionWork->unk54;
    CollectionPicture_PrepareSlot(slot);
    if (gCollectionWork->w[slot] == 0 || gCollectionWork->h[slot] == 0) {
        return;
    }
    gCollectionWork->unk98 = 1.0f;
    gCollectionWork->shown = gCollectionWork->unk98;
    for (i = 0; i < 2; i++) {
        p = (u32 *)gCollectionWork->queue[i];
        *p++ = 0x10000004;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x51000004;
        *((u64 *)p)++ = 3 | ((u64)0x10000000 << 32);
        *((u64 *)p)++ = 0xE;
        *((u64 *)p)++ = 0x3000F;
        *((u64 *)p)++ = 0x47;
        *((u64 *)p)++ = 0x44;
        *((u64 *)p)++ = 0x42;
        *((u64 *)p)++ = 5;
        *((u64 *)p)++ = 8;
        func_00546870(gCollectionWork->unk2234[i] = CollectionPicture_AddPixelsPacket(CollectionPicture_AddClutPacket(p)), 0);
    }
    gCollectionWork->queueSide = 0;
    gCollectionWork->unk2240 = 1;
}

/* Sets the tint colour of the picture in both of its draw packets.
   File 2 only. */
void CollectionPicture_SetTint(u32 color) {
    func_00546870(gCollectionWork->unk2234[0], color);
    func_00546870(gCollectionWork->unk2234[1], color);
}

MenuBox D_00567320[4] = {
    { { 0, 0, 1 }, -12, 96, 180, 305 },
    { { 1, 0, 1 }, 168, 96, 104, 305 },
    { { 2, 0, 1 }, 272, 96, 382, 305 },
    { { 14, 0, 0 }, 62, 96, 360, 305 },
};

MenuBox D_00567360[2] = {
    { { 13, 0, 1 }, 36, 337, 36, 32 },
    { { 13, 256, 1 }, 366, 337, 36, 32 },
};

MenuBox D_00567380[2] = {
    { { 4, 0, 1 }, 36, 337, 36, 32 },
    { { 4, 256, 1 }, 366, 337, 36, 32 },
};
