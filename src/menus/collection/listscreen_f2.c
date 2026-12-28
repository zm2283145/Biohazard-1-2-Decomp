// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > listscreen_f2.c */
/* DEMO.BIN, File 2 only: the list screen after the Collection menu (gCollectionWork's models, gShopWork's
   counters). */
#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "collection.h"
#include "vu0.h"

extern ShopWork *gShopWork;
extern u32 D_00311D34[];
extern s32 gOptionsWorkMemory[];        /* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's
                                           layout */
extern f32 D_00568730[3];
extern char *D_005684BC[];      /* three prompts */
extern s32 gCollectionFonts[];
extern s32 D_00565FA4[];
extern char D_0056BC40[];       /* the screen's picture file */
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);
extern char **gShopTextByLanguage[];
extern char **gPictureGroupNamesByLanguage[];
extern char gShopTwoTexts[];       /* two texts on one line */
#define PICTURE_GROUP_NAMES gPictureGroupNamesByLanguage[gOptions.language]
#define PROMPT_BOXES(jp, pal) &gCollectionLayout[(gOptions.language - 1) * 6 + (pal)]
#define LAST_LINE 0      /* after a step of two */
#define SHOP_TEXT(first, n) (&gShopTextByLanguage[gOptions.language][n])
#else
#define PICTURE_GROUP_NAMES D_00568510
#define PROMPT_BOXES(jp, pal) &gCollectionLayout[jp]
#define LAST_LINE 2
#define SHOP_TEXT(first, n) (first)
#endif

int sprintf(char *s, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
void release_char_motion_record(void *p);
void destroy_model_nodes_and_parts(void *p);
void f2_func_001B1E30(void *p);
void release_assets_by_key_range(s32 id, s32 n);
void flCompact(void);
void Collection_SetFlag(s32 a, s32 b, s32 c);
void request_bank_twelve_sound_by_event(s32 a);
void func_0054BDB0(void *items, void *font, s32 n, u32 color);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);

/* A row of a list's 8-byte entries (D_00565520[list]). */
typedef struct {
    u16 unk0;
    u16 id;                 /* 0x2 */
    s16 picture;            /* 0x4: its picture in D_00565FE0 */
    u8 unk6[2];
} ShopItem;

typedef struct {
    u16 x, y, w, h;
} UiBox;

extern MenuText2 gCollectionLayout[];
extern s32 gMenuPad[];        /* pad buttons (two pads: gMenuPad, D_00313608) */
extern s32 D_00313608[];
extern u8 D_003137DD[];
extern s32 D_00565520[];        /* per list, its entries */
extern u8 D_00565F18[];
extern char *D_00568488[];      /* the yes/no prompt's three lines */
extern char *D_00568494[];
extern char *D_005684B8[];
extern u8 D_00568870[2][5][2];     /* dim and lit tabs */
extern char D_0056BF10[];
s32 measure_text_width(char *s);
void register_unique_render_callback_up(void (*fn)(void));
void AreaFade_Start(s32 a);
void decode_ff_xor_message_string(char *s, char *out);
void CollectionPictures_Enter(s32 sel);
void CollectionPreview_Enter(s32 sel);
void func_00544650(ShopWork *w, s32 sel);
void func_00544670(ShopWork *w, s32 sel);
s8 CollectionFlagsA_IsSetByte(s32 kind, s32 id);
s8 CollectionFlagsB_IsSetByte(s32 kind, s32 id);
void Shop_RunState(ShopWork *w);
void Shop_DrawScreen(void);
void Shop_ChangeList(ShopWork *w, s32 next);
void Shop_ReadPickedEntry(ShopWork *w);
void Shop_BrowseStep(ShopWork *w, u16 pad);
void Shop_BuyStep(ShopWork *w, u16 pad);
void Shop_ConfirmPurchase(ShopWork *w, u16 pad);
void Shop_CountPointsDown(ShopWork *w, u16 pad);
s32 Shop_AnimateWindow(ShopWork *w, s32 closing);
void Shop_DrawPrompts(ShopWork *w);
void Shop_DrawLeavePrompt(ShopWork *w);
void Shop_DrawTitle();
void func_0054B2A0(ShopWork *w);
void Shop_DrawPoints();
void Shop_DrawBuyWindow(ShopWork *w);
void func_0054BC60(ShopWork *w, s32 k);
void Shop_PicturesStep(ShopWork *w, u16 pad);
void Shop_SoundPlayerStep(ShopWork *w, u16 pad);
void Shop_DrawSoundPlayer(ShopWork *w);
void Shop_LeaveStep(ShopWork *w, u16 pad);
void Shop_ApplyAndLeave(ShopWork *w, u16 pad);
void func_0054DC70(u8 *w, u32 i);
void Shop_DrawPictures(ShopWork *w);

extern u32 f2_D_00564880[];
extern u8 D_005644B8[];
extern u8 D_005644E8[];
extern u8 D_0057000A[];
extern u8 D_00580006[];
extern u8 D_0058000A[];
extern u8 D_00590004[];
extern u8 D_00590006[];
extern u8 D_00590008[];
extern u8 D_005A0004[];
extern u8 D_005A0005[];
extern u8 D_005A0007[];
extern u8 D_005A0008[];
extern u8 D_005A0009[];
extern u8 D_005A000A[];
extern u8 D_005A000B[];

u32 f2_D_00564480[4] = {
    0x00100003U, 0x00110003U, 0x003B0003U, 0x00200003U,
};

u32 D_00564490[4] = {
    0x00390003U, 0x00280003U, 0x00360003U, 0x00000000U,
};

u32 D_005644A0[12] = {
    0x001A0003U, 0x001C0003U, 0x001E0003U, 0x003C0003U, 0x00350003U, 0x00000000U, 0x00180003U, 0x00240003U,
    0x00250003U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005644D0[12] = {
    0x00120003U, 0x00140003U, 0x00210003U, 0x00220003U, 0x002F0003U, 0x00230003U, 0x000F0003U, 0x00370003U,
    0x00260003U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00564500[32] = {
    0x00030004U, 0x000D0004U, 0x00130004U, 0x00270004U, 0x002A0004U, 0x002E0004U, 0x00320004U, 0x00360004U,
    0x003D0004U, 0x003F0004U, 0x00410004U, 0x00490004U, 0x004A0004U, 0x004D0004U, 0x004F0004U, 0x00530004U,
    0x00550004U, 0x00560004U, (u32)D_00590004, (u32)D_005A0004, (u32)D_005A0004, (u32)D_005A0004,
    (u32)D_005A0004, (u32)D_005A0004, (u32)D_005A0004, (u32)D_005A0004, (u32)D_005A0004, (u32)D_005A0004,
    (u32)D_005A0004, (u32)D_005A0004, 0x00000000U, 0x00000000U,
};

u32 f2_D_00564580[32] = {
    0x00020005U, 0x000E0005U, 0x00240005U, 0x00250005U, 0x002A0005U, 0x002C0005U, 0x00300005U, 0x00350005U,
    0x00360005U, 0x003B0005U, 0x003C0005U, 0x00410005U, 0x00430005U, 0x00470005U, 0x004B0005U, 0x00520005U,
    0x00540005U, 0x00550005U, 0x00560005U, (u32)D_005A0005, (u32)D_005A0005, (u32)D_005A0005,
    (u32)D_005A0005, (u32)D_005A0005, (u32)D_005A0005, (u32)D_005A0005, (u32)D_005A0005, (u32)D_005A0005,
    (u32)D_005A0005, (u32)D_005A0005, 0x00000000U, 0x00000000U,
};

u32 D_00564600[32] = {
    0x00080006U, 0x000D0006U, 0x00240006U, 0x00270006U, 0x002F0006U, 0x00350006U, 0x00370006U, 0x003C0006U,
    0x003F0006U, 0x00400006U, 0x00430006U, 0x00470006U, 0x00490006U, 0x004B0006U, 0x004F0006U, 0x00500006U,
    (u32)D_00580006, (u32)D_00590006, 0x005D0006U, 0x00620006U, 0x00620006U, 0x00620006U, 0x00620006U,
    0x00620006U, 0x00620006U, 0x00620006U, 0x00620006U, 0x00620006U, 0x00620006U, 0x00620006U, 0x00000000U,
    0x00000000U,
};

u32 f2_D_00564680[32] = {
    0x000B0007U, 0x000D0007U, 0x00140007U, 0x00230007U, 0x00280007U, 0x00290007U, 0x002A0007U, 0x002F0007U,
    0x00330007U, 0x00360007U, 0x003B0007U, 0x003D0007U, 0x00410007U, 0x00430007U, 0x00440007U, 0x00480007U,
    0x00490007U, 0x004B0007U, 0x00540007U, (u32)D_005A0007, (u32)D_005A0007, (u32)D_005A0007,
    (u32)D_005A0007, (u32)D_005A0007, (u32)D_005A0007, (u32)D_005A0007, (u32)D_005A0007, (u32)D_005A0007,
    (u32)D_005A0007, (u32)D_005A0007, 0x00000000U, 0x00000000U,
};

u32 D_00564700[32] = {
    0x00020008U, 0x00250008U, 0x00260008U, 0x00290008U, 0x002D0008U, 0x00300008U, 0x00330008U, 0x00360008U,
    0x00370008U, 0x00390008U, 0x003F0008U, 0x00400008U, 0x00430008U, 0x00460008U, 0x00490008U, 0x004E0008U,
    0x00500008U, 0x00540008U, (u32)D_00590008, (u32)D_005A0008, (u32)D_005A0008, (u32)D_005A0008,
    (u32)D_005A0008, (u32)D_005A0008, (u32)D_005A0008, (u32)D_005A0008, (u32)D_005A0008, (u32)D_005A0008,
    (u32)D_005A0008, (u32)D_005A0008, 0x00000000U, 0x00000000U,
};

u32 f2_D_00564780[32] = {
    0x00050009U, 0x000C0009U, 0x00140009U, 0x002B0009U, 0x002C0009U, 0x002E0009U, 0x00300009U, 0x00330009U,
    0x00360009U, 0x00370009U, 0x00380009U, 0x003F0009U, 0x00410009U, 0x004A0009U, 0x004B0009U, 0x004C0009U,
    0x00510009U, 0x00530009U, 0x00540009U, (u32)D_005A0009, (u32)D_005A0009, (u32)D_005A0009,
    (u32)D_005A0009, (u32)D_005A0009, (u32)D_005A0009, (u32)D_005A0009, (u32)D_005A0009, (u32)D_005A0009,
    (u32)D_005A0009, (u32)D_005A0009, 0x00000000U, 0x00000000U,
};

u32 D_00564800[32] = {
    0x0002000AU, 0x0008000AU, 0x000A000AU, 0x0025000AU, 0x002D000AU, 0x0030000AU, 0x0035000AU, 0x0039000AU,
    0x003A000AU, 0x003F000AU, 0x0041000AU, 0x0043000AU, 0x0049000AU, 0x004D000AU, 0x004E000AU, 0x004F000AU,
    0x0052000AU, (u32)D_0057000A, (u32)D_0058000A, (u32)D_005A000A, (u32)D_005A000A, (u32)D_005A000A,
    (u32)D_005A000A, (u32)D_005A000A, (u32)D_005A000A, (u32)D_005A000A, (u32)D_005A000A, (u32)D_005A000A,
    (u32)D_005A000A, (u32)D_005A000A, 0x00000000U, 0x00000000U,
};

u32 f2_D_00564880[52] = {
    0x0000000BU, 0x0006000BU, 0x000A000BU, 0x0026000BU, 0x002A000BU, 0x002C000BU, 0x002E000BU, 0x002F000BU,
    0x0035000BU, 0x0037000BU, 0x003A000BU, 0x003D000BU, 0x003F000BU, 0x0040000BU, 0x0043000BU, 0x004A000BU,
    0x0051000BU, 0x0052000BU, 0x0056000BU, (u32)D_005A000B, (u32)D_005A000B, (u32)D_005A000B,
    (u32)D_005A000B, (u32)D_005A000B, (u32)D_005A000B, (u32)D_005A000B, (u32)D_005A000B, (u32)D_005A000B,
    (u32)D_005A000B, (u32)D_005A000B, 0x00000000U, 0x00000000U, (u32)f2_D_00564480, (u32)D_00564490,
    (u32)D_005644A0, (u32)D_005644B8, (u32)D_005644D0, (u32)D_005644E8, (u32)D_00564500, (u32)f2_D_00564580,
    (u32)D_00564600, (u32)f2_D_00564680, (u32)D_00564700, (u32)f2_D_00564780, (u32)D_00564800,
    (u32)f2_D_00564880, 0x003B0091U, 0x000E0092U, 0x0000000BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* Returns the id of entry i of a list.
   File 2 only. */
static inline u16 ItemId(ShopItem *list, s32 i) {
    return list[i].id;
}

/* An item shown from the shop (D_00567F00, five bytes each): its group, then MovieSubtitles_Start's four. */
typedef struct {
    s8 group;
    u8 a, b, c, d;
} ShopShow;

/* An entry of the unlockable items' list (D_00564FC0). */
typedef struct {
    u16 unk0;
    u16 id;                 /* 0x2: its bit in row 2 */
    u16 unk4;
    s16 show;               /* 0x6: its D_00567F00 entry */
} ShopUnlock;

ShopUnlock D_00564FC0[146] = {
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
    { 1, 14, 14, 14 },
    { 1, 15, 15, 15 },
    { 1, 16, 16, 16 },
    { 1, 17, 17, 17 },
    { 1, 18, 18, 18 },
    { 1, 19, 19, 19 },
    { 1, 20, 20, 20 },
    { 1, 21, 21, 21 },
    { 1, 22, 22, 22 },
    { 1, 23, 23, 23 },
    { 1, 24, 24, 24 },
    { 1, 25, 25, 25 },
    { 1, 26, 26, 26 },
    { 1, 27, 27, 27 },
    { 1, 28, 28, 28 },
    { 1, 29, 29, 29 },
    { 1, 30, 30, 30 },
    { 1, 31, 31, 31 },
    { 1, 32, 32, 32 },
    { 1, 33, 33, 33 },
    { 1, 34, 34, 34 },
    { 1, 35, 35, 35 },
    { 1, 36, 36, 36 },
    { 1, 37, 37, 37 },
    { 1, 38, 38, 38 },
    { 1, 39, 39, 39 },
    { 1, 40, 40, 40 },
    { 1, 41, 41, 41 },
    { 1, 42, 42, 42 },
    { 1, 43, 43, 43 },
    { 1, 44, 44, 44 },
    { 1, 45, 45, 45 },
    { 1, 46, 46, 46 },
    { 1, 47, 47, 47 },
    { 1, 48, 48, 48 },
    { 1, 49, 49, 49 },
    { 1, 50, 50, 50 },
    { 1, 51, 51, 51 },
    { 1, 52, 52, 52 },
    { 1, 53, 53, 53 },
    { 1, 54, 54, 54 },
    { 1, 55, 55, 55 },
    { 1, 56, 56, 56 },
    { 1, 57, 57, 57 },
    { 1, 58, 58, 58 },
    { 1, 59, 59, 59 },
    { 1, 60, 60, 60 },
    { 1, 61, 61, 61 },
    { 1, 62, 62, 62 },
    { 1, 63, 63, 63 },
    { 1, 64, 64, 64 },
    { 1, 65, 65, 65 },
    { 1, 66, 66, 66 },
    { 1, 67, 67, 67 },
    { 1, 68, 68, 68 },
    { 1, 69, 69, 69 },
    { 1, 70, 70, 70 },
    { 1, 71, 71, 71 },
    { 1, 72, 72, 72 },
    { 1, 73, 73, 73 },
    { 1, 74, 74, 74 },
    { 1, 75, 75, 75 },
    { 1, 76, 76, 76 },
    { 1, 77, 77, 77 },
    { 1, 78, 78, 78 },
    { 1, 79, 79, 79 },
    { 1, 80, 80, 80 },
    { 1, 81, 81, 81 },
    { 1, 82, 82, 82 },
    { 1, 83, 83, 83 },
    { 1, 84, 84, 84 },
    { 1, 85, 85, 85 },
    { 1, 86, 86, 86 },
    { 1, 87, 87, 87 },
    { 1, 88, 88, 88 },
    { 1, 89, 89, 89 },
    { 1, 90, 90, 90 },
    { 1, 91, 91, 91 },
    { 1, 92, 92, 92 },
    { 1, 93, 93, 93 },
    { 1, 94, 94, 94 },
    { 1, 95, 95, 95 },
    { 1, 96, 96, 96 },
    { 1, 97, 97, 97 },
    { 1, 98, 98, 98 },
    { 1, 99, 99, 99 },
    { 1, 100, 100, 100 },
    { 1, 101, 101, 101 },
    { 1, 102, 102, 102 },
    { 1, 103, 103, 103 },
    { 1, 104, 104, 104 },
    { 1, 105, 105, 105 },
    { 1, 106, 106, 106 },
    { 1, 107, 107, 107 },
    { 1, 108, 108, 108 },
    { 1, 109, 109, 109 },
    { 1, 110, 110, 110 },
    { 1, 111, 111, 111 },
    { 1, 112, 112, 112 },
    { 1, 113, 113, 113 },
    { 1, 114, 114, 114 },
    { 1, 115, 115, 115 },
    { 1, 116, 116, 116 },
    { 1, 117, 117, 117 },
    { 1, 118, 118, 118 },
    { 1, 119, 119, 119 },
    { 1, 120, 120, 120 },
    { 1, 121, 121, 121 },
    { 1, 122, 122, 122 },
    { 1, 123, 123, 123 },
    { 1, 124, 124, 124 },
    { 1, 125, 125, 125 },
    { 1, 126, 126, 126 },
    { 1, 127, 127, 127 },
    { 1, 128, 128, 128 },
    { 1, 129, 129, 129 },
    { 1, 130, 130, 130 },
    { 1, 131, 131, 131 },
    { 1, 132, 132, 132 },
    { 1, 133, 133, 133 },
    { 1, 134, 134, 134 },
    { 1, 135, 135, 135 },
    { 1, 136, 136, 136 },
    { 1, 137, 137, 137 },
    { 1, 138, 138, 138 },
    { 1, 139, 139, 139 },
    { 1, 140, 140, 140 },
    { 1, 141, 141, 141 },
    { 1, 142, 142, 142 },
    { 1, 143, 143, 143 },
    { 1, 144, 144, 144 },
    { 1, 145, 145, 145 },
};
extern u16 D_0056493C[];        /* D_00564FC0's count */
ShopShow D_00567F00[147] = {
    { 0, 0, 0, 0, 0 },
    { 1, 2, 0, 0, 0 },
    { 1, 40, 1, 0, 0 },
    { 1, 40, 2, 0, 0 },
    { 1, 40, 2, 0, 1 },
    { 1, 40, 2, 0, 2 },
    { 1, 40, 2, 0, 3 },
    { 1, 40, 2, 0, 4 },
    { 1, 40, 2, 0, 5 },
    { 1, 40, 2, 0, 6 },
    { 1, 40, 2, 0, 7 },
    { 1, 40, 3, 0, 0 },
    { 1, 40, 9, 0, 0 },
    { 1, 40, 10, 0, 0 },
    { 1, 40, 11, 0, 0 },
    { 1, 40, 4, 0, 0 },
    { 1, 40, 5, 0, 0 },
    { 1, 40, 6, 0, 0 },
    { 1, 40, 7, 0, 0 },
    { 1, 40, 8, 0, 0 },
    { 1, 40, 8, 0, 1 },
    { 1, 40, 8, 0, 2 },
    { 1, 40, 8, 0, 3 },
    { 1, 40, 8, 0, 4 },
    { 1, 40, 8, 0, 5 },
    { 1, 40, 8, 0, 6 },
    { 1, 40, 8, 0, 7 },
    { 2, 10, 0, 0, 0 },
    { 2, 10, 1, 0, 0 },
    { 2, 10, 2, 0, 0 },
    { 2, 10, 3, 0, 0 },
    { 2, 10, 4, 0, 0 },
    { 2, 10, 5, 0, 0 },
    { 2, 10, 6, 0, 0 },
    { 2, 10, 6, 0, 1 },
    { 2, 10, 6, 0, 2 },
    { 2, 10, 6, 0, 3 },
    { 2, 10, 6, 0, 4 },
    { 2, 10, 6, 0, 5 },
    { 2, 10, 6, 0, 6 },
    { 2, 10, 6, 0, 7 },
    { 2, 10, 7, 0, 0 },
    { 2, 10, 7, 0, 1 },
    { 2, 10, 7, 0, 2 },
    { 2, 10, 7, 0, 3 },
    { 2, 10, 7, 0, 4 },
    { 2, 10, 7, 0, 5 },
    { 2, 10, 7, 0, 6 },
    { 2, 10, 7, 0, 7 },
    { 2, 10, 8, 0, 0 },
    { 2, 10, 8, 0, 1 },
    { 2, 10, 8, 0, 2 },
    { 2, 10, 8, 0, 3 },
    { 2, 10, 8, 0, 4 },
    { 2, 10, 8, 0, 5 },
    { 2, 10, 8, 0, 6 },
    { 2, 10, 8, 0, 7 },
    { 3, 26, 0, 0, 0 },
    { 3, 26, 1, 0, 0 },
    { 3, 26, 2, 0, 0 },
    { 3, 26, 3, 0, 0 },
    { 3, 26, 4, 0, 0 },
    { 3, 26, 5, 0, 0 },
    { 3, 26, 6, 0, 0 },
    { 3, 26, 8, 0, 0 },
    { 3, 26, 9, 0, 0 },
    { 3, 26, 10, 0, 0 },
    { 3, 26, 13, 0, 0 },
    { 3, 26, 13, 0, 1 },
    { 3, 26, 13, 0, 2 },
    { 3, 26, 13, 0, 3 },
    { 3, 26, 13, 0, 4 },
    { 3, 26, 13, 0, 5 },
    { 3, 26, 13, 0, 6 },
    { 3, 26, 13, 0, 7 },
    { 3, 26, 11, 0, 0 },
    { 3, 26, 11, 0, 1 },
    { 3, 26, 11, 0, 2 },
    { 3, 26, 11, 0, 3 },
    { 3, 26, 11, 0, 4 },
    { 3, 26, 11, 0, 5 },
    { 3, 26, 11, 0, 6 },
    { 3, 26, 11, 0, 7 },
    { 4, 15, 0, 0, 0 },
    { 4, 15, 1, 0, 0 },
    { 4, 15, 2, 0, 0 },
    { 4, 15, 3, 0, 0 },
    { 4, 15, 3, 0, 1 },
    { 4, 15, 3, 0, 2 },
    { 4, 15, 3, 0, 3 },
    { 4, 15, 3, 0, 4 },
    { 4, 15, 3, 0, 5 },
    { 4, 15, 3, 0, 6 },
    { 4, 15, 3, 0, 7 },
    { 4, 15, 4, 0, 0 },
    { 4, 15, 4, 0, 1 },
    { 4, 15, 4, 0, 2 },
    { 4, 15, 4, 0, 3 },
    { 4, 15, 4, 0, 4 },
    { 4, 15, 4, 0, 5 },
    { 4, 15, 4, 0, 6 },
    { 4, 15, 4, 0, 7 },
    { 5, 6, 1, 0, 0 },
    { 5, 2, 1, 0, 0 },
    { 5, 6, 2, 0, 0 },
    { 5, 6, 3, 0, 0 },
    { 5, 6, 12, 0, 0 },
    { 5, 6, 4, 0, 0 },
    { 5, 6, 4, 0, 1 },
    { 5, 6, 4, 0, 2 },
    { 5, 6, 4, 0, 3 },
    { 5, 6, 4, 0, 4 },
    { 5, 6, 4, 0, 5 },
    { 5, 6, 4, 0, 6 },
    { 5, 6, 4, 0, 7 },
    { 5, 6, 11, 0, 0 },
    { 5, 6, 5, 0, 0 },
    { 5, 6, 6, 0, 0 },
    { 5, 6, 7, 0, 0 },
    { 5, 6, 8, 0, 0 },
    { 5, 6, 9, 0, 0 },
    { 5, 6, 10, 1, 0 },
    { 5, 6, 10, 1, 1 },
    { 5, 6, 10, 1, 2 },
    { 5, 6, 10, 1, 3 },
    { 5, 6, 10, 1, 4 },
    { 5, 6, 10, 1, 5 },
    { 5, 6, 10, 1, 6 },
    { 5, 6, 10, 1, 7 },
    { 5, 6, 9, 2, 0 },
    { 5, 6, 9, 2, 1 },
    { 5, 6, 9, 2, 2 },
    { 5, 6, 9, 2, 3 },
    { 5, 6, 9, 2, 4 },
    { 5, 6, 9, 2, 5 },
    { 5, 6, 9, 2, 6 },
    { 5, 6, 9, 2, 7 },
    { 6, 1, 1, 0, 0 },
    { 6, 1, 2, 0, 0 },
    { 6, 1, 2, 0, 1 },
    { 6, 1, 2, 0, 2 },
    { 6, 1, 2, 0, 3 },
    { 6, 1, 2, 0, 4 },
    { 6, 1, 2, 0, 5 },
    { 6, 1, 2, 0, 6 },
    { 6, 1, 2, 0, 7 },
    { 0, 0, 0, 0, 0 },
};
extern ShopShow D_00249698;     /* shown after entry 0x89 */
extern s16 *D_00568440[];       /* per unlocked item: its settings */
extern UiBox D_00568890[];
extern s32 D_0024B07C;          /* the D_00567F00 entry being shown (-1) */
extern u16 gOptionsScenario[];
s32 Collection_IsFlagSet(s32 row, s32 n);
void stop_three_stream_channels(void);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
void unregister_render_callback(void (*fn)(void));
void set_frame_wait_and_remember(s32 a);
void initialize_model_part_record_arena(s32 a);
void draw_queued_messages(void);
void clear_message_queue(void);
void load_font_and_start_text_list(s32 a);
void select_room_archive(u16 a);
void play_sound_table_entry(s32 a, s32 b);
void draw_transition_panel_10(void);
void func_001C2A50(s32 a, s32 b);
s32 func_001C2E20(void);
void draw_scrolling_menu_background(void);
void Collection_RequestExit(void);
void func_005447C0(ShopWork *w);
void Collection_FreeModels(s32 keep);
void func_00544B50(void);
void func_00547C50(s32 a);
void func_0054C2F0(ShopWork *w);
void Shop_ShowItem(ShopWork *w, u16 pad);
void func_0054D770(s32 n);
void CollectionEntry_MarkUnlockedFiles(u32 i);
void func_0054D970(s32 n);
void UnlockList_Build(ShopWork *w);
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d);
void MovieSubtitles_Tick(void);
s32 start_recorded_scene();
s32 finish_scene_when_movie_ends(void);
s32 wait_scene_stream_ready(void);
void func_0055C2F0(void);

void func_0054D140(ShopWork *w, s32 id);
void draw_shaded_boxes();
extern char D_0056BFD8[];       /* a setting's format */
extern char *D_0056849C[];
extern char *D_005684A0[];
extern char *D_005684A8[];
extern char *D_005684C8[];
char *strcpy(char *d, const char *s);
void Shop_DrawScrollBar(void *list, s16 x, s16 y, s32 rows, s32 steps, s32 pos, s32 h);

extern char *D_00568484[];
extern char *D_0056848C[];
extern char *D_00568498[];
extern char *D_005684B4[];
extern char *D_005684A4[];
extern char *D_005684AC[];
extern char *D_005684B0[];
extern char *D_00568510[];      /* the groups' names */
extern char D_0056BF60[];       /* the cost's format */
void Text_WidenToDoubleByte();

/* Loads the screen's pictures (rescache 0x2600 on) from its packed file.
   File 2 only. */
void Collection_LoadPictures(void) {
    u8 *out;
    s32 n;
    u8 *file;
    s32 *entry;
    s32 i;
    char buf[0x100];

    gOptions.scenario = 0xFFFF;
#ifdef VERSION_F2_PAL
    strcpy(buf, localize_file_name(D_0056BC40));
#else
    sprintf(buf, D_0056BC40);
#endif
    file = (u8 *)gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(buf, file, 0x10001, 0) > 0) {
        n = ((s32 *)file)[1];
        out = (u8 *)((u32)gOptionsWorkMemory[0] + 0x180000);
        for (entry = (s32 *)(file + 8), i = 0; i < n; entry += 2, i++) {
            lz_decompress_halfwords(file + *entry, out);
            rescache_alloc_load_variantA(i + 0x2600, out);
        }
    }
}

/* Frees the screen's models (those it made when keep is 0) and its textures.
   File 2 only. */
void Collection_FreeModels(s32 keep) {
    s32 i;

    if (keep == 0) {
        release_char_motion_record(gCollectionWork->unk16C);
    }
    for (i = 0; i < 8; i++) {
        ModelSlot *slot = gCollectionWork->slots + i;

        if (slot != NULL) {
            destroy_model_nodes_and_parts(slot);
            f2_func_001B1E30(gCollectionWork->slots + i);
        }
    }
    release_assets_by_key_range(0x1000, 0x40);
    release_assets_by_key_range(0x1400, 0x40);
    flCompact();
}

/* The view's start: the eye 550 back, looking at 105 up.
   File 2 only. */
void Collection_ResetView(void) {
    gCollectionWork->eye[0] = 0.0f;
    gCollectionWork->eye[1] = 0.0f;
    gCollectionWork->eye[2] = 550;
    gCollectionWork->dist = flvecCalcDistance(gCollectionWork->eye, D_00568730);
    gCollectionWork->eye[1] = 105.0f;
    gCollectionWork->unk20CC[0] = gCollectionWork->eye[0];
    gCollectionWork->unk20CC[1] = 105.0f;
    gCollectionWork->unk20CC[2] = gCollectionWork->eye[2] - 100.0f;
    gCollectionWork->unk20E4[0] = 0.0f;
    gCollectionWork->unk20E4[1] = 0.0f;
    gCollectionWork->unk20E4[2] = 0.0f;
}

/* Starts the count from the points (at most 999999999), then runs it.
   File 2 only. */
void func_00549BB0(void) {
    switch (gShopWork->step) {
    case 0:
        gShopWork->step++;
        gShopWork->next = 0;
        gShopWork->timer = 30;
        gShopWork->done = 0;
        gShopWork->unk10 = 0;
        gShopWork->points = D_00311D34[0] > 999999999U ? 999999999U : D_00311D34[0];
    case 1:
        Shop_RunState(gShopWork);
        break;
    }
}

/* The shop screen's frame: opens (its drawing turned on), waits, then runs its state.
   File 2 only. */
void Shop_RunState(ShopWork *w) {
    u16 pad = gMenuPad[0] | D_00313608[0];

    switch (w->next) {
    case 0:
        w->next++;
        w->sub = 0;
        w->timer = 10;
        w->unkA4 = D_00565520[w->unk10];
        switch (w->unk10) {
        case 0:
            w->n = gCollectionWork->unk2254;
            break;
        }
        register_unique_render_callback_up(Shop_DrawScreen);
        w->draw = 1;
        AreaFade_Start(8);
        break;
    case 1:
        if (--w->timer <= 0) {
            w->next++;
        }
        break;
    case 2:
        Shop_BrowseStep(w, pad);
        break;
    case 3:
        Shop_BuyStep(w, pad);
        break;
    case 4:
        Shop_PicturesStep(w, pad);
        break;
    case 5:
        Shop_SoundPlayerStep(w, pad);
        break;
    case 6:
        Shop_LeaveStep(w, pad);
        break;
    case 7:
        Shop_ApplyAndLeave(w, pad);
        break;
    }
}

/* The shop screen's drawing callback: its frame, then by state the lists, the picked entry's text and
   cost, or the windows over them.
   File 2 only. */
void Shop_DrawScreen(void) {
    char buf[0x20];
    ShopWork *w;
    s32 x;
    s32 y;

    if (gCollectionWork->mode == 1 && (w = gShopWork) != NULL) {
        Shop_DrawTitle(w);
        if (w->draw != 0) {
            func_0054B2A0(w);
            Shop_DrawPoints(w);
            switch (w->next) {
            case 0:
            case 1:
            case 7:
                break;
            case 2:
                Shop_DrawPrompts(w);
                if (w->unk2B8 != 0 || w->unk2BC != 0) {
                    set_active_font_draw_order(-2);
                    set_active_font_palette_index(0);
                    set_active_font_packed_rgba(0x80808080);
                    if (measure_text_width(w->text[0]) != 0) {
                        set_font_square_size(0x10);
                        set_active_font_cursor_xy(0x1C, 0x134);
                        draw_text_at_cursor(w->text[0]);
                        if (w->unk10 != 1 && measure_text_width(w->text[1]) != 0) {
                            set_active_font_cursor_xy(0x1C, 0x144);
                            draw_text_at_cursor(w->text[1]);
                        }
                        if (w->unk2BC != 0) {
                            if (D_003137DD[0] == 0) {
                                x = 0x134;
                                y = 0x172;
                            } else {
                                x = 0x98;
                                y = 0x178;
                            }
                            set_active_font_packed_rgba(0x80000080);
                            set_active_font_cursor_xy(x, y);
                            draw_text_at_cursor(SHOP_TEXT(D_00568494, 5)[0]);
                            set_active_font_packed_rgba(0x80808080);
                        }
                        sprintf(buf, D_0056BF10, w->cost, SHOP_TEXT(D_005684B8, 14)[0]);
                        set_active_font_cursor_xy(JP_PAL_F2(0x120, 0x128), 0x134);
                        draw_text_at_cursor(buf);
                    }
                }
                break;
            case 3:
                if (w->sub >= 2) {
                    Shop_DrawBuyWindow(w);
                    func_0054BC60(w, 0);
                }
                break;
            case 4:
                if (w->sub != 9) {
                    Shop_DrawPictures(w);
                    func_0054BC60(w, 3);
                }
                break;
            case 5:
                Shop_DrawSoundPlayer(w);
                func_0054BC60(w, 4);
                break;
            case 6:
                if (w->sub != 9) {
                    Shop_DrawLeavePrompt(w);
                    func_0054BC60(w, 1);
                }
                break;
            }
        }
    }
}

/* Moves to the next or previous list (five of them), keeping the picked row and its page in range.
   File 2 only. */
void Shop_ChangeList(ShopWork *w, s32 next) {
    s32 t;

    request_bank_twelve_sound_by_event(2);
    if (next == 0) {
        w->unk10--;
        if (w->unk10 < 0) {
            w->unk10 = 4;
        }
    } else {
        w->unk10++;
        if (w->unk10 >= 5) {
            w->unk10 = 0;
        }
    }
    switch (w->unk10) {
    case 0:
        w->n = gCollectionWork->unk2254;
        break;
    case 1:
        w->n = gCollectionWork->unk224C;
        break;
    case 3:
        w->n = gCollectionWork->unk2264;
        break;
    case 2:
        w->n = gCollectionWork->unk225C;
        break;
    case 4:
        w->n = gCollectionWork->unk226C;
        break;
    }
    w->text[0][0] = 0;
    w->text[1][0] = 0;
    if (w->sel >= w->n) {
        w->sel = w->n - 1;
    }
    if (w->n < 0x10) {
        w->top = 0;
    } else {
        t = w->sel / 8 * 8;
        if (t + 8 >= w->n) {
            w->top = t - 8;
        } else {
            w->top = t;
        }
    }
    w->unkA4 = D_00565520[w->unk10];
}

/* Reads the picked entry: its two text lines, its cost and what CollectionFlagsA_IsSetByte and
   CollectionFlagsB_IsSetByte say
   of it.
   File 2 only. */
/* match: one unsigned copy of sel per case, and a pointer per list type, give the original's registers. */
void Shop_ReadPickedEntry(ShopWork *w) {
    s32 id;
    s32 a;
    s32 b;

    switch (w->next) {
    case 2:
        w->text[0][0] = 0;
        w->text[1][0] = 0;
        w->cost = 0;
        w->unk2B4 = 0;
        w->unk2B8 = 0;
        w->unk2BC = 0;
        id = ItemId((ShopItem *)w->unkA4, w->sel);
        a = (s8)CollectionFlagsA_IsSetByte(w->unk10, id);
        b = (s8)CollectionFlagsB_IsSetByte(w->unk10, id);
        if (a != 0 || b != 0) {
            switch (w->unk10) {
            case 0:
                {
                CollectionFile *f;
                u32 i = w->sel;

                if (i < gCollectionWork->unk2254) {
                    f = gCollectionWork->unk2250;

                    f += i;

                    decode_ff_xor_message_string(f->title, w->text[0]);
                    decode_ff_xor_message_string(f->text, w->text[1]);
                    w->cost = f->cost;
                    w->unk2B4 = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 1:
                {
                CollectionEntry *e;
                u32 i = w->sel;

                if (i < gCollectionWork->unk224C) {
                    e = gCollectionWork->unk2248;

                    e += i;

                    decode_ff_xor_message_string(e->title, w->text[0]);
                    decode_ff_xor_message_string(e->text, w->text[1]);
                    w->cost = e->cost;
                    w->unk2B4 = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 2:
                {
                CollectionRow *r;
                u32 i = w->sel;

                if (i < gCollectionWork->unk225C) {
                    r = gCollectionWork->unk2258;

                    r += i;

                    decode_ff_xor_message_string(r->name, w->text[0]);
                    decode_ff_xor_message_string(r->text, w->text[1]);
                    w->cost = r->cost;
                    w->unk2B4 = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 3:
                {
                CollectionRow *r;
                u32 i = w->sel;

                if (i < gCollectionWork->unk2264) {
                    r = gCollectionWork->unk2260;

                    r += i;

                    decode_ff_xor_message_string(r->name, w->text[0]);
                    decode_ff_xor_message_string(r->text, w->text[1]);
                    w->cost = r->cost;
                    w->unk2B4 = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 4:
                {
                CollectionRow *r;
                u32 i = w->sel;

                if (i < gCollectionWork->unk226C) {
                    r = gCollectionWork->unk2268;

                    r += i;

                    decode_ff_xor_message_string(r->name, w->text[0]);
                    decode_ff_xor_message_string(r->text, w->text[1]);
                    w->cost = r->cost;
                    w->unk2B4 = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            }
        }
        break;
    }
}

/* The browsing state: the left stick's directions move the pick (4, 8 by one, 1, 2 by a row of eight),
   0x800 and 0x400 the list, 0x20 opens the picked entry, 0x10 leaves.
   File 2 only. */
void Shop_BrowseStep(ShopWork *w, u16 pad) {
    s32 i;
    u16 id;

    Shop_ReadPickedEntry(w);
    if (pad & 4) {
        if (--w->sel < 0) {
            w->sel = 0;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (w->top > w->sel) {
            w->top -= 8;
        }
        return;
    } else if (pad & 8) {
        if (++w->sel >= w->n) {
            w->sel = w->n - 1;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (w->top + 0x10 <= w->sel) {
            w->top += 8;
        }
        return;
    } else if (pad & 1) {
        i = w->sel - 8;
        if (i < 0) {
            i = 0;
            if (w->sel / 8 * 8 == 0) {
                i = w->sel;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        w->sel = i;
        if (w->top > w->sel) {
            w->top -= 8;
        }
        return;
    } else if (pad & 2) {
        i = w->sel + 8;
        if (i >= w->n) {
            i = w->n - 1;
            if (i / 8 * 8 == w->sel / 8 * 8) {
                i = w->sel;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        w->sel = i;
        if (w->top + 0x10 <= w->sel) {
            w->top += 8;
        }
        return;
    } else if (pad & 0x800) {
        Shop_ChangeList(w, 0);
    } else if (pad & 0x400) {
        Shop_ChangeList(w, 1);
    } else {
        if (pad & PAD_OK) {
            id = ItemId((ShopItem *)w->unkA4, w->sel);
            if (CollectionFlagsB_IsSetByte(w->unk10, id)) {
                switch (w->unk10) {
                case 0:
                    request_bank_twelve_sound_by_event(1);
                    CollectionPictures_Enter(w->sel);
                    return;
                case 1:
                    request_bank_twelve_sound_by_event(1);
                    CollectionPreview_Enter(w->sel);
                    return;
                case 3:
                    request_bank_twelve_sound_by_event(1);
                    func_00544670(w, w->sel);
                    return;
                case 2:
                    request_bank_twelve_sound_by_event(1);
                    func_00544650(w, w->sel);
                    return;
                case 4:
                    return;
                }
            }
            if (CollectionFlagsA_IsSetByte(w->unk10, id)) {
                request_bank_twelve_sound_by_event(1);
                w->next = 3;
                w->sub = 0;
                w->subStep = 0;
                return;
            }
        }
        if (gMenuPad[0] & PAD_BACK) {
            w->next = 6;
            w->sub = 0;
            request_bank_twelve_sound_by_event(7);
        }
    }
}

/* The buying screen: opens its window, asks, counts the points down, closes.
   File 2 only. */
void Shop_BuyStep(ShopWork *w, u16 pad) {
    switch (w->sub) {
    case 0:
        w->sub++;
        w->timer = 1;
        w->unk80 = 0;
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
            w->cursor = 1;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 3:
        Shop_ConfirmPurchase(w, pad);
        break;
    case 4:
        Shop_CountPointsDown(w, pad);
        break;
    case 5:
        if (--w->timer <= 0) {
            w->sub = 3;
            w->unk84 = 0;
        }
        break;
    case 6:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 7:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 1) != 0) {
            w->next = 2;
            w->sub = 2;
            w->subStep = 0;
        }
        break;
    }
}

/* The yes/no prompt: buys when the points cover the cost (the count down's speed from it), else
   says no.
   File 2 only. */
void Shop_ConfirmPurchase(ShopWork *w, u16 pad) {
    u32 v;

    if (pad & 0xC) {
        w->cursor ^= 1;
        request_bank_twelve_sound_by_event(0);
    }
    if (pad & PAD_OK) {
        if (w->cursor == 0) {
            if (w->points >= w->cost) {
                w->sub++;
                w->points = D_00311D34[0] > 999999999U ? 999999999U : D_00311D34[0];
                w->unk34 = w->points - w->cost;
                w->speed = w->cost / 37;
                if (w->speed < 7) {
                    w->speed = 7;
                } else if (w->speed % 10 < 2) {
                    w->speed += 2;
                }
                request_bank_twelve_sound_by_event(1);
            } else {
                w->sub += 2;
                w->timer = 30;
                w->unk84 = 1;
                request_bank_twelve_sound_by_event(8);
            }
        } else {
            w->sub = 6;
            w->subStep = 0;
            w->timer = 5;
            request_bank_twelve_sound_by_event(7);
        }
        return;
    }
    if (pad & PAD_BACK) {
        w->sub = 6;
        w->subStep = 0;
        w->timer = 5;
        request_bank_twelve_sound_by_event(7);
    }
}

/* One step of the points counting down to unk34; PAD_OK jumps there.
   File 2 only. */
void Shop_CountPointsDown(ShopWork *w, u16 pressed) {
    w->points -= w->speed;
    if (w->points <= w->unk34 || (pressed & PAD_OK)) {
        w->sub = 6;
        w->timer = 10;
        D_00311D34[0] = w->unk34;
        w->points = w->unk34;
        Collection_SetFlag(w->unk10, w->unk2B4, 1);
        w->done = 1;
    }
    request_bank_twelve_sound_by_event(3);
}

/* The window's opening (closing 0) or closing animation; 1 when done.
   File 2 only. */
s32 Shop_AnimateWindow(ShopWork *w, s32 closing) {
    s32 done = 0;

    if (closing != 0) {
        switch (w->anim) {
        case 0:
            w->anim++;
            w->unk70 = 0;
            w->unk74 = 0;
            w->unk78 = 0;
            w->unk80 = 1;
            request_bank_twelve_sound_by_event(6);
            break;
        case 1:
            if (w->unk78 >= 0xDF) {
                w->anim++;
                w->unk78 = 0xFF;
                w->unk80 = 0;
            } else {
                w->unk78 += 0x20;
            }
            break;
        case 2:
            if (++w->unk74 >= 3) {
                w->anim++;
                w->unk74 = 3;
            }
            break;
        case 3:
            if (++w->unk70 >= 4) {
                w->unk78 = 0;
                done = 1;
            }
            break;
        }
    } else {
        switch (w->anim) {
        case 0:
            w->anim++;
            w->unk70 = 4;
            w->unk74 = 3;
            w->unk78 = 0xFF;
            w->unk80 = 0;
            request_bank_twelve_sound_by_event(5);
            break;
        case 1:
            if (--w->unk70 <= 0) {
                w->anim++;
                w->unk70 = 0;
            }
            break;
        case 2:
            if (--w->unk74 <= 0) {
                w->anim++;
                w->unk74 = 0;
                w->unk80 = 1;
            }
            break;
        case 3:
            if (w->unk78 <= 0x40) {
                w->unk78 = 0;
                done = 1;
                w->unk80 = 2;
            } else {
                w->unk78 -= 0x20;
            }
            break;
        }
    }
    return done;
}

/* The three prompts along the bottom.
   File 2 only. */
/* match: with constant propagation the original's pointer to the prompts (kept in a saved register) is
   folded away. */
#pragma push
#pragma opt_propagation off
void Shop_DrawPrompts(ShopWork *w) {
    char **prompt;

    func_0054BDB0(D_00565FA4, gCollectionFonts, 3, -1);
    prompt = SHOP_TEXT(D_005684BC, 15);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x12);
    set_active_font_cursor_xy(JP_US_PAL_F2(0xC8, 0xC0, 0x80), JP_WEST_F2(0x1A8, 0x1A0));
    draw_text_at_cursor(prompt[0]);
    set_active_font_cursor_xy(JP_US_PAL_F2(0x160, 0x168, 0x158), JP_WEST_F2(0x1A8, 0x1A0));
    draw_text_at_cursor(prompt[1]);
#ifdef VERSION_F2_PAL
    prompt += 2;
#endif
    set_active_font_cursor_xy(JP_US_PAL_F2(0x1B8, 0x1BE, 0x1DF), JP_WEST_F2(0x1A8, 0x1A0));
    draw_text_at_cursor(prompt[LAST_LINE]);
}
#pragma pop

/* A scroll bar: a knob of rows - steps blocks (at least one) at x, placed pos of the way down h from
   y.
   File 2 only. */
void Shop_DrawScrollBar(void *list, s16 x, s16 y, s32 rows, s32 steps, s32 pos, s32 h) {
    MenuText2 rec = gCollectionLayout[103];
    s32 i;
    s32 n;

    rec.x = x;
    n = (s16)rows - (s16)steps;
    if (n <= 0) {
        n = 1;
    }
    rec.y = (f32)pos * ((f32)((s16)h - n * 8) / (f32)steps);
    rec.y += y;
    for (i = 0; i < n; i++) {
        func_0054BDB0(&rec, gCollectionFonts, 1, -1);
        rec.y += 8;
    }
}

/* The yes/no window over the list (unk80 2: with the cursor and the three prompts).
   File 2 only. */
/* match: without these the original's prompt pointer (kept in a saved register) is folded away, and
   -1 is kept in one. */
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
void Shop_DrawLeavePrompt(ShopWork *w) {
    MenuText2 rec;
    char **msg;

    switch (w->unk80) {
    case 1:
        func_0054BDB0(D_00565F18, gCollectionFonts, 9, -1);
        break;
    case 2:
        func_0054BDB0(D_00565F18, gCollectionFonts, 9, -1);
        rec = gCollectionLayout[63];
        rec.y = 0xDC;
        if (w->cursor != 0) {
            rec.x += 0x80;
        }
        func_0054BDB0(&rec, gCollectionFonts, 1, -1);
        msg = SHOP_TEXT(D_00568488, 2);
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        set_active_font_cursor_xy((0x280 - measure_text_width(msg[0]) * 20 / 2) / 2, 0xC8);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(0xEE, 0xDC);
        draw_text_at_cursor(msg[1]);
#ifdef VERSION_F2_PAL
        msg += 2;
#endif
        set_active_font_cursor_xy(0x16E, 0xDC);
        draw_text_at_cursor(msg[LAST_LINE]);
        break;
    }
}
#pragma pop

/* The list tabs: all five dim, then the picked one's two pictures lit.
   File 2 only. */
void Shop_DrawTabs(ShopWork *w) {
    s8 i;

    for (i = 4; i >= 0; i--) {
        func_0054BDB0(&gCollectionLayout[D_00568870[0][i][0]], gCollectionFonts, 1, 0xFF808080);
        func_0054BDB0(&gCollectionLayout[D_00568870[0][i][1]], gCollectionFonts, 1, 0xFF808080);
    }
    func_0054BDB0(&gCollectionLayout[D_00568870[1][w->unk10][0]], gCollectionFonts, 1, -1);
    func_0054BDB0(&gCollectionLayout[D_00568870[1][w->unk10][1]], gCollectionFonts, 1, -1);
}

extern u16 D_00564938[];
extern u8 D_00565FE0[];
extern MenuText2 D_00567240;

/* The shop's list drawn: the window, the tabs, the list's title, the scroll bar, the cursor, and the page's sixteen
   entries in two rows of eight, each with its picture (blank until bought or opened), a mark when opened, its frame
   and its number.
   File 2 only. */
void func_0054B2A0(ShopWork *w) {
    MenuText2 icon;
    MenuText2 frame;
    MenuText2 digit;
    MenuText2 mark;
    MenuText2 cursor;
    s32 k;
    s32 row;
    s32 bought;
    s32 opened;
    s32 j;
    s32 i;
    s32 div;
    ShopItem *e;
    s16 x;

    func_0054BDB0(&gCollectionLayout[6], gCollectionFonts, 3, -1);
    Shop_DrawTabs(w);
    func_0054BDB0(&gCollectionLayout[9], gCollectionFonts, 4, -1);
    func_0054BDB0(&gCollectionLayout[w->unk10 + 0x11], gCollectionFonts, 1, -1);
    func_0054BDB0(&gCollectionLayout[13], gCollectionFonts, 4, -1);
    if ((s16)w->n > 0) {
        s32 c = (s16)w->n;
        s32 rows = (s16)(c / 8 + !!(c % 8) - 2);

        if (rows < 0) {
            rows = 0;
        }
        Shop_DrawScrollBar(w, 0x25C, 0x8E, 0xC, rows, (s16)(w->top / 8), 0x60);
    }
    if (D_00564938[w->unk10] > 0 && !(*(s32 *)w->unk2C & 1)) {
        cursor = gCollectionLayout[47];
        k = w->sel - w->top;
        if (k / 8 != 0) {
            cursor.y += 0x48;
        }
        cursor.x += (s16)(k % 8 * 0x48);
        func_0054BDB0(&cursor, gCollectionFonts, 1, -1);
    }
    icon = D_00567240;
    frame = gCollectionLayout[43];
    digit = gCollectionLayout[44];
    mark = gCollectionLayout[45];
    i = w->top;
    e = (ShopItem *)w->unkA4;
    e += i;
    for (row = 0; row < 16; row++, i++, e++) {
        if (!(i < w->n)) {
            break;
        }
        if (row == 8) {
            icon = D_00567240;
            icon.y += 0x48;
            frame = gCollectionLayout[43];
            frame.y += 0x48;
            digit = gCollectionLayout[44];
            digit.y += 0x48;
            mark = gCollectionLayout[45];
            mark.y += 0x48;
        }
        bought = CollectionFlagsA_IsSetByte(w->unk10, e->id);
        opened = CollectionFlagsB_IsSetByte(w->unk10, e->id);
        if (opened != 0 || bought != 0) {
            icon.id = e->picture;
            switch (w->unk10) {
            case 0:
                icon.id += 1;
                break;
            case 1:
                icon.id += 0x92;
                break;
            case 2:
                icon.id += 0xDA;
                break;
            case 3:
                icon.id += 0x16C;
                break;
            case 4:
                icon.id += 0x17A;
                break;
            }
            func_0054BDB0(&icon, D_00565FE0, 1, -1);
        } else {
            icon.id = 0;
            func_0054BDB0(&icon, D_00565FE0, 1, -1);
        }
        icon.x += 0x48;
        if (opened != 0) {
            func_0054BDB0(&mark, gCollectionFonts, 1, -1);
        }
        mark.x += 0x48;
        func_0054BDB0(&frame, gCollectionFonts, 1, -1);
        frame.x += 0x48;
        k = i + 1;          /* match: the cursor's offset variable holds the entry's number */
        if (k >= 999) {
            k = 999;
        }
        x = digit.x;
        for (div = 100, j = 0; j < 3; j++) {
            digit.id = k / div % 10 + 0x24;
            func_0054BDB0(&digit, gCollectionFonts, 1, -1);
            div /= 10;
            digit.x += 8;
        }
        digit.x = x + 0x48;
    }
}


/* The buying window: the yes/no question over the picked entry, its two lines and the cost (state 2),
   and the not-enough-points notice (unk84). */
/* match: without these the prompts' pointers (kept in saved registers) are folded away. */
/* @bug: y is set only when the first line shows (the original's delay slot sets it either way).
   File 2 only. */
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
void Shop_DrawBuyWindow(ShopWork *w) {
    char text[0x100];
#ifndef VERSION_F2_PAL
    char conv[0x100];
#endif
    MenuText2 rec;
    char **msg;
    s32 y;
    s32 cost;
    char *line;

    switch (w->unk80) {
    case 1:
        func_0054BDB0(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        break;
    case 2:
        func_0054BDB0(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        rec = gCollectionLayout[63];
        if (w->cursor != 0) {
            rec.x += 0x80;
        }
        func_0054BDB0(&rec, gCollectionFonts, 1, -1);
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        msg = SHOP_TEXT(D_00568498, 6);
        set_active_font_cursor_xy((0x280 - measure_text_width(msg[0]) * 20 / 2) / 2, 0xE6);
        draw_text_at_cursor(msg[0]);
        msg = SHOP_TEXT(D_0056848C, 3);
        set_active_font_cursor_xy(0xEE, 0xFA);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(0x16E, 0xFA);
        draw_text_at_cursor(msg[1]);
        set_font_square_size(0x10);
        line = w->text[0];
        if (measure_text_width(line) != 0) {
            y = 0xA8;
            set_active_font_packed_rgba(0x80008000);
            set_active_font_cursor_xy(0x6E, y);
            draw_text_at_cursor(line);
        }
        if (w->unk10 != 1) {
            line = w->text[1];
            if (measure_text_width(line) != 0) {
                set_active_font_packed_rgba(0x80008000);
                set_active_font_cursor_xy(0x6E, (s16)((s16)y + 0x10));
                draw_text_at_cursor(line);
            }
        }
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x1E0, 0xA8);
        draw_text_at_cursor(SHOP_TEXT(D_005684B4, 13)[0]);
        cost = w->cost;
        if (cost <= 0) {
            cost = 0;
        }
        sprintf(text, D_0056BF60, cost);
#ifndef VERSION_F2_PAL
        Text_WidenToDoubleByte(text, conv);
#endif
        set_active_font_cursor_xy(JP_PAL_F2(0x140, 0x186), 0xA8);
        draw_text_at_cursor(JP_PAL_F2(conv, text));
        break;
    }
    set_active_font_packed_rgba(0x80808080);
    if (w->unk84 != 0) {
        func_0054BDB0(&gCollectionLayout[57], gCollectionFonts, 6, -1);
        set_active_font_cursor_xy(JP_WEST_F2(0x148, 0x12A), 0x114);
        draw_text_at_cursor(SHOP_TEXT(D_00568484, 1)[0]);
    }
}
#pragma pop

/* One of the yes/no window's boxes (D_00568890[k]) growing open: across over unk70, down over
   unk74, faded by unk78.
   File 2 only. */
#pragma push
#pragma optimization_level 4
void func_0054BC60(ShopWork *w, s32 k) {
    u16 cw;
    s32 m;
    u16 ch;
    u16 x;
    u16 dw;
    MenuText2 t;
    u16 h;

    if (w->unk78 != 0) {
        cw = D_00568890[k].w;
        if (w->unk70 >= 4) {
            dw = 0;
        } else {
            dw = cw - (u16)(((u32)cw >> 2) * w->unk70);
        }
        x = (u16)(((u32)cw >> 1) + D_00568890[k].x) - ((u32)dw >> 1);
        ch = D_00568890[k].h;
        m = w->unk74;
        if (m >= 3) {
            h = 2;
        } else {
            h = ch - (u16)(ch / 3 * m);
        }
        t.y = (u16)(((u32)ch >> 1) + D_00568890[k].y) - ((u32)h >> 1);
        t.w = dw;
        t.x = x;
        t.h = h;
        t.id = 0;
        t.kind = 1;
        t.flip = 0;
        func_0054BDB0(&t, gCollectionFonts, 1, (w->unk78 << 24) | 0xFFFFFF);
    }
}
#pragma pop

/* Sorts the unlocked items of D_00564FC0 into the seven groups (by D_00567F00's group), keeping
   sel's item picked.
   File 2 only. */
/* match: i counts the first loop and the outer loop, k the last one, and slot holds the found group and later
   the group count; c points at the group's id in the group loop and at its count below. */
void func_0054C2F0(ShopWork *w) {
    ShopUnlock *u;
    u16 count;
    u16 i;
    u16 j;
    u16 k;
    ShopGroup *g;
    s16 slot;
    s16 *c;
    s16 n;

    for (i = 0; i < 7; i++) {
        w->groups[i].id = -1;
        w->groups[i].n = 0;
    }
    w->unk4C = 0;
    w->unk50 = 0;
    w->unk54 = 0;
    w->unk58 = 0;
    u = D_00564FC0;
    count = D_0056493C[0];
    for (i = 0; i < count; i++, u++) {
        if (Collection_IsFlagSet(2, u->id) != 0) {
            for (j = 0; j < 7; j++) {
                s8 grp;

                c = &w->groups[j].id;
                grp = D_00567F00[u->show].group;
                if (*c == grp || *c == -1) {
                    *c = grp;
                    break;
                }
            }
            slot = (s16)j;
            if (slot != 7) {
                c = &w->groups[(s16)j].n;
                n = *c;
                if (i == w->sel) {
                    w->unk4C = slot;
                    w->unk50 = n;
                }
                w->groups[slot].rows[n] = u->show;
                *c = n + 1;
            }
        }
    }
    g = w->groups;
    for (k = 0; k < 7; k++, g++) {
        if (g->id == -1) {
            break;
        }
    }
    slot = k;
    if (slot < 4) {
        w->unk54 = 0;
    } else if (slot - w->unk4C >= 4) {
        w->unk54 = w->unk4C;
    } else {
        w->unk54 = slot - 4;
    }
    w->unk5C = slot;
    if (w->groups[w->unk4C].n < 4) {
        w->unk58 = 0;
    } else if (w->groups[w->unk4C].n - w->unk50 >= 4) {
        w->unk58 = w->unk50;
    } else {
        w->unk58 = w->groups[w->unk4C].n - 4;
    }
}

/* The items' screen: opens, picks a group, then one of its rows, shows it, closes.
   File 2 only. */
void Shop_PicturesStep(ShopWork *w, u16 pad) {
    switch (w->sub) {
    case 0:
        w->sub++;
        w->subStep = 0;
        w->timer = 5;
        w->unk78 = 0;
        w->unk7C = 0;
        func_0054C2F0(w);
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub = 8;
            w->subStep = 0;
        }
        break;
    case 3:
        if (pad & 1) {
            if (w->unk4C > 0) {
                w->unk4C--;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->unk4C = 0;
            }
            if (w->unk54 > w->unk4C) {
                if (--w->unk54 < 0) {
                    w->unk54 = 0;
                }
            }
        } else if (pad & 2) {
            if (w->unk4C < w->unk5C - 1) {
                w->unk4C++;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->unk4C = w->unk5C - 1;
            }
            if (w->unk54 + 4 <= w->unk4C) {
                w->unk54++;
            }
        }
        if (gMenuPad[0] & PAD_OK) {
            w->sub = 8;
            w->unk58 = 0;
            w->unk50 = 0;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad[0] & PAD_BACK) {
            request_bank_twelve_sound_by_event(7);
            w->sub = 10;
            w->subStep = 0;
            w->timer = 5;
        }
        break;
    case 8:
        if (pad & 1) {
            if (w->unk50 > 0) {
                w->unk50--;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->unk50 = 0;
            }
            if (w->unk58 > w->unk50) {
                if (--w->unk58 < 0) {
                    w->unk58 = 0;
                }
            }
        } else if (pad & 2) {
            if (w->unk50 < w->groups[w->unk4C].n - 1) {
                w->unk50++;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->unk50 = w->groups[w->unk4C].n - 1;
            }
            if (w->unk58 + 4 <= w->unk50) {
                w->unk58++;
            }
        }
        if (gMenuPad[0] & PAD_OK) {
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(Shop_DrawScreen);
            w->sub++;
            w->subStep = 0;
            w->unk7C = 1;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad[0] & PAD_BACK) {
            w->sub = 3;
            w->subStep = 0;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 9:
        Shop_ShowItem(w, pad);
        break;
    case 10:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 11:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        w->text[0][0] = 0;
        w->text[1][0] = 0;
        if (Shop_AnimateWindow(w, 1) != 0) {
            func_005447C0(w);
        }
        break;
    }
}

/* Shows the picked row's item: its picture or movie (MovieSubtitles_Start, start_recorded_scene) until a button,
   0x30 or its end; then back to the list.
   File 2 only. */
/* match: with constant propagation the pointer to D_00249698 becomes gp offsets. */
#pragma push
#pragma opt_propagation off
void Shop_ShowItem(ShopWork *w, u16 pad) {
    ShopShow *e;

    switch (w->subStep) {
    case 0:
        Collection_FreeModels(0);
        D_0024B07C = w->groups[w->unk4C].rows[w->unk50];
        set_frame_wait_and_remember(1);
        stop_three_stream_channels();
        w->unk98 = 0;
        w->unk9C = 0;
        w->subStep++;
        w->timer = 10;
        gCollectionWork->unk22E0 = 0;
        e = &D_00567F00[D_0024B07C];
        MovieSubtitles_Start(e->a, e->b, e->c, e->d);
        break;
    case 1:
        if (--w->timer == 0) {
            w->subStep++;
        }
        break;
    case 2:
        if (start_recorded_scene(&D_00567F00[D_0024B07C].a) == -1) {
            w->subStep = 6;
        } else {
            w->subStep++;
            w->timer = 0;
        }
        break;
    case 3:
        if (wait_scene_stream_ready() != 0) {
            w->subStep++;
        } else {
            w->timer++;
            if (w->timer > 0x96) {
                func_0055C2F0();
                w->timer = 10;
                w->subStep = 4;
            }
        }
        break;
    case 4:
        MovieSubtitles_Tick();
        if (finish_scene_when_movie_ends() != 0) {
            w->timer = 10;
            w->subStep++;
        } else if ((D_0024B07C == 0 && gCollectionWork->unk22E0 / 60 * 30 >= 0x1848) || (gMenuPad[0] & (PAD_OK | PAD_BACK))) {
            clear_message_queue();
            unregister_render_callback(draw_queued_messages);
            func_0055C2F0();
            w->timer = 10;
            w->subStep++;
        }
        break;
    case 5:
        if (--w->timer == 0) {
            if (D_0024B07C == 0x89) {
                e = &D_00249698;
                MovieSubtitles_Start(e->a, e->b, e->c, e->d);
                if (start_recorded_scene(&D_00249698.a) == -1) {
                    w->subStep++;
                    w->timer = 0x10;
                } else {
                    w->subStep = 3;
                    w->timer = 0;
                }
                D_0024B07C = -1;
            } else {
                w->subStep++;
                w->timer = 0x10;
            }
        }
        break;
    case 6:
        if (--w->timer == 0) {
            clear_message_queue();
            unregister_render_callback(draw_queued_messages);
            load_font_and_start_text_list(7);
            register_unique_render_callback_up(draw_scrolling_menu_background);
            register_unique_render_callback_up(Shop_DrawScreen);
            gOptionsScenario[0] = 0xFFFF;
            select_room_archive(gOptionsScenario[0]);
            w->sub = 8;
            w->subStep = 0;
            set_frame_wait_and_remember(0);
            initialize_model_part_record_arena(0x400);
            gCollectionWork->unkE8 = 0;
            func_00547C50(0);
            gOptions.inGame = 0;
        }
        break;
    }
}
#pragma pop

/* Returns halfword i of a table.
   File 2 only. */
static inline s16 At16(s16 *p, s32 i) {
    return p[i];
}

/* The unlocked items' screen: picks one and its setting, and applies it (those below 6 after a
   fade).
   File 2 only. */
void Shop_SoundPlayerStep(ShopWork *w, u16 pad) {
    s16 *u;

    switch (w->sub) {
    case 0:
        w->sub++;
        w->subStep = 0;
        w->timer = 5;
        w->unk78 = 0;
        w->unk7C = 0;
        w->unk90 = 0;
        UnlockList_Build(w);
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 3:
        switch (w->subStep) {
        case 0:
            if (pad & 1) {
                if (w->pick > 0) {
                    w->pick--;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    w->pick = 0;
                }
                if (w->pickTop > w->pick) {
                    if (--w->pickTop < 0) {
                        w->pickTop = 0;
                    }
                }
            } else if (pad & 2) {
                if (w->pick < w->nShown - 1) {
                    w->pick++;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    w->pick = w->nShown - 1;
                }
                if (w->pickTop + 4 <= w->pick) {
                    w->pickTop++;
                }
            }
            u = D_00568440[w->shown[w->pick].id];
            if (pad & 4) {
                request_bank_twelve_sound_by_event(2);
                if (--w->shown[w->pick].unk2 < 0) {
                    w->shown[w->pick].unk2 = u[0] - 1;
                }
            } else if (pad & 8) {
                request_bank_twelve_sound_by_event(2);
                if (++w->shown[w->pick].unk2 >= u[0]) {
                    w->shown[w->pick].unk2 = 0;
                }
            }
            if (gMenuPad[0] & PAD_OK) {
                request_bank_twelve_sound_by_event(1);
                w->unk7C = 1;
                u = D_00568440[w->shown[w->pick].id];
                if (w->shown[w->pick].id < 6) {
                    w->subStep++;
                    w->unk90 = 1;
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                    w->timer = 0xF;
                } else {
                    play_sound_table_entry(u[1], At16(u, w->shown[w->pick].unk2 + 2));
                }
            } else if (gMenuPad[0] & PAD_BACK) {
                request_bank_twelve_sound_by_event(7);
                w->sub++;
                w->subStep = 0;
                w->timer = 5;
            }
            break;
        case 1:
            if (--w->timer <= 0) {
                w->subStep++;
                u = D_00568440[w->shown[w->pick].id];
                play_sound_table_entry(u[1], At16(u, w->shown[w->pick].unk2 + 2));
            }
            break;
        case 2:
            if (gMenuPad[0] & (PAD_OK | PAD_BACK)) {
                w->subStep++;
                w->timer = 0xF;
                configure_stream_channel_level_ramp(0, 0, 0x14);
            }
            break;
        case 3:
            if (--w->timer <= 0) {
                w->subStep = 0;
                w->unk90 = 0;
            }
            break;
        }
        break;
    case 4:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
            if (w->unk7C != 0) {
                play_sound_table_entry(-1, 0);
            }
        }
        break;
    case 5:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        w->text[0][0] = 0;
        w->text[1][0] = 0;
        if (Shop_AnimateWindow(w, 1) != 0) {
            func_005447C0(w);
        }
        break;
    }
}

/* The items' screen drawn: the window, and in state 2 the four items from pickTop with their
   settings, the cursor, scroll bar and prompts.
   File 2 only. */
/* match: width also holds the name's x. */
void Shop_DrawSoundPlayer(ShopWork *w) {
    char buf[0x100];
    MenuText2 rec;
    u32 i;
    s32 width;
    s32 n;
    s32 k;
    s32 idx;

    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x10);
    switch (w->unk80) {
    case 1:
        func_0054BDB0(&gCollectionLayout[88], gCollectionFonts, 0xB, -1);
        break;
    case 2:
        func_0054BDB0(&gCollectionLayout[88], gCollectionFonts, 3, -1);
        if (w->unk90 == 0) {
            rec = gCollectionLayout[105];
            rec.y += (s16)((w->pick - w->pickTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            rec = gCollectionLayout[125];
            rec.y += (s16)((w->pick - w->pickTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
        }
        func_0054BDB0(&gCollectionLayout[91], gCollectionFonts, 8, -1);
        n = w->nShown - 4;
        if (n < 0) {
            n = 0;
        }
        Shop_DrawScrollBar(w, 0x204, 0xB8, 7, (s16)n, (s16)w->pickTop, 0x38);
        for (i = 0; i < 4; i++) {
            idx = w->pickTop + i;
            if (idx >= w->nShown) {
                break;
            }
            func_0054D140(w, w->shown[idx].id);
            strcpy(buf, w->text[0]);
            width = measure_text_width(buf);
            if (width != 0) {
                width = (0x280 - width * 8) / 2;
                set_active_font_cursor_xy(width - 0x3C, i * 0x18 + 0xAA);
                draw_text_at_cursor(buf);
            }
            k = w->shown[idx].unk2;
            if (k < 0) {
                k = 0;
            }
            sprintf(buf, D_0056BFD8, k + 1);
            set_active_font_cursor_xy(0x186, i * 0x18 + 0xAA);
            draw_text_at_cursor(buf);
        }
        func_0054BDB0(PROMPT_BOXES(110, 0x84), gCollectionFonts, 4, -1);
        strcpy(buf, SHOP_TEXT(D_0056849C, 7)[0]);
        set_active_font_cursor_xy(0xA2, 0x108);
        draw_text_at_cursor(buf);
        strcpy(buf, SHOP_TEXT(D_005684A0, 8)[0]);
        set_active_font_cursor_xy(0x128, 0x108);
        draw_text_at_cursor(buf);
#ifdef VERSION_F2_PAL
        sprintf(buf, gShopTwoTexts, SHOP_TEXT(D_005684C8, 18)[0], SHOP_TEXT(D_005684A8, 10)[0]);
        set_active_font_cursor_xy(0x88, 0x118);
#else
        strcpy(buf, SHOP_TEXT(D_005684C8, 18)[0]);
        set_active_font_cursor_xy(0xAA, 0x118);
        draw_text_at_cursor(buf);
        strcpy(buf, SHOP_TEXT(D_005684A8, 10)[0]);
        set_active_font_cursor_xy(JP_US(0x154, 0x134), 0x118);
#endif
        draw_text_at_cursor(buf);
        break;
    }
}

/* The leaving prompt: yes fades out and leaves the shop, no goes back.
   File 2 only. */
void Shop_LeaveStep(ShopWork *w, u16 pad) {
    switch (w->sub) {
    case 0:
        w->sub++;
        w->subStep = 0;
        w->cursor = 1;
        w->timer = 5;
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 3:
        if (gMenuPad[0] & 0xC) {
            w->cursor ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        if (gMenuPad[0] & PAD_OK) {
            if (w->cursor != 0) {
                w->sub++;
                w->subStep = 0;
                w->timer = 5;
                request_bank_twelve_sound_by_event(7);
                return;
            }
            w->sub = 6;
            w->subStep = 0;
            w->timer = 0x1E;
            configure_stream_channel_level_ramp(0, 0, 0xA);
            request_bank_twelve_sound_by_event(1);
            AreaFade_Start(7);
        } else if (gMenuPad[0] & PAD_BACK) {
            w->sub++;
            w->subStep = 0;
            w->timer = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 5:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 1) != 0) {
            func_005447C0(w);
        }
        break;
    case 6:
        if (--w->timer <= 0) {
            w->next = 7;
            w->sub = 0;
            w->subStep = 0;
        }
        break;
    }
}

/* Leaving the shop: applies the bought items (rows 1 and 4), saves if anything changed, then fades
   out.
   File 2 only. */
void Shop_ApplyAndLeave(ShopWork *w, u16 pad) {
    s32 i;
    s32 j;

    switch (w->sub) {
    case 0:
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 32; j++) {
                if (Collection_IsFlagSet(1, j + i * 32)) {
                    if (j + i * 32 < 0x16) {
                        func_0054D770(j + i * 32);
                    } else {
                        CollectionEntry_MarkUnlockedFiles(j + i * 32);
                    }
                }
            }
        }
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 32; j++) {
                if (Collection_IsFlagSet(4, j + i * 32)) {
                    func_0054D970(j + i * 32);
                }
            }
        }
        if (w->done != 0) {
            w->sub++;
            unregister_render_callback(Shop_DrawScreen);
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(func_00544B50);
            register_unique_render_callback_up(draw_transition_panel_10);
            AreaFade_Start(8);
            w->timer = 0x10;
        } else {
            Collection_RequestExit();
        }
        break;
    case 1:
        if (--w->timer == 0) {
            load_font_and_start_text_list(6);
            func_001C2A50(1, 1);
            w->sub++;
        }
        break;
    case 2:
        if (func_001C2E20() == 0) {
            AreaFade_Start(7);
            w->timer = 0x14;
            w->sub++;
        }
        break;
    case 3:
        if (--w->timer <= 0) {
            unregister_render_callback(draw_transition_panel_10);
            Collection_RequestExit();
        }
        break;
    }
}

/* The picture list's window drawn: in state 3 or 10 the groups from unk54, in state 8 the picked group's rows from
   unk58, each with the cursor, scroll bar and prompts.
   File 2 only. */
/* match: level 4 for the delay slots */
#pragma push
#pragma optimization_level 4
void Shop_DrawPictures(ShopWork *w) {
    char buf[0x100];
    MenuText2 rec;
    s32 i;
    s32 width;
    s32 n;
    s32 top;
    s32 idx;

    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x10);
    switch (w->unk80) {
    case 1:
        func_0054BDB0(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        break;
    case 2:
        func_0054BDB0(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        if (w->sub == 3 || w->sub == 10) {
            n = w->unk5C - 4;
            if (n < 0) {
                n = 0;
            }
            Shop_DrawScrollBar(w, 0x204, 0xB8, 7, (s16)n, (s16)w->unk54, 0x38);
            top = w->unk54;
            for (i = 0; i < 4; i++) {
                idx = top + i;
                if (w->groups[idx].id == -1) {
                    break;
                }
                strcpy(buf, PICTURE_GROUP_NAMES[w->groups[idx].id]);
                width = measure_text_width(buf);
                if (width != 0) {
                    width = (0x280 - width * 8) / 2;
                    set_active_font_cursor_xy(width - 0x14, i * 0x18 + 0xAA);
                    draw_text_at_cursor(buf);
                }
            }
            rec = gCollectionLayout[105];
            rec.y += (s16)((w->unk4C - w->unk54) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            rec = gCollectionLayout[125];
            rec.y += (s16)((w->unk4C - w->unk54) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            func_0054BDB0(&gCollectionLayout[106], gCollectionFonts, 2, -1);
            strcpy(buf, SHOP_TEXT(D_005684AC, 11)[0]);
            set_active_font_cursor_xy(0xA2, 0x108);
            draw_text_at_cursor(buf);
            strcpy(buf, SHOP_TEXT(D_005684A0, 8)[0]);
            set_active_font_cursor_xy(JP_US_PAL_F2(0x128, 0x120, 0x13A), 0x108);
            draw_text_at_cursor(buf);
        } else if (w->sub == 8) {
            n = w->groups[w->unk4C].n - 4;
            if (n < 0) {
                n = 0;
            }
            Shop_DrawScrollBar(w, 0x204, 0xB8, 7, (s16)n, (s16)w->unk58, 0x38);
            top = w->unk58;
            for (i = 0; i < 4; i++) {
                idx = top + i;
                if (!(idx < w->groups[w->unk4C].n)) {
                    break;
                }
                func_0054DC70((u8 *)w, w->groups[w->unk4C].rows[idx]);
                strcpy(buf, w->text[1]);
                width = measure_text_width(buf);
                if (width != 0) {
                    width = (0x280 - width * 8) / 2;
                    set_active_font_cursor_xy(width - 0x14, i * 0x18 + 0xAA);
                    draw_text_at_cursor(buf);
                }
            }
            rec = gCollectionLayout[105];
            rec.y += (s16)((w->unk50 - w->unk58) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            rec = gCollectionLayout[125];
            rec.y += (s16)((w->unk50 - w->unk58) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            func_0054BDB0(PROMPT_BOXES(108, 0x82), gCollectionFonts, 4, -1);
            strcpy(buf, SHOP_TEXT(D_0056849C, 7)[0]);
            set_active_font_cursor_xy(0xA2, 0x108);
            draw_text_at_cursor(buf);
            strcpy(buf, SHOP_TEXT(D_005684B0, 12)[0]);
            set_active_font_cursor_xy(0x128, 0x108);
            draw_text_at_cursor(buf);
#ifdef VERSION_F2_PAL
            sprintf(buf, gShopTwoTexts, SHOP_TEXT(D_005684A4, 9)[0], SHOP_TEXT(D_005684A8, 10)[0]);
            set_active_font_cursor_xy(0x88, 0x118);
#else
            strcpy(buf, SHOP_TEXT(D_005684A4, 9)[0]);
            set_active_font_cursor_xy(JP_US(0xE0, 0xC0), 0x118);
            draw_text_at_cursor(buf);
            strcpy(buf, SHOP_TEXT(D_005684A8, 10)[0]);
            set_active_font_cursor_xy(JP_US(0x154, 0x134), 0x118);
#endif
            draw_text_at_cursor(buf);
        }
        break;
    }
}
#pragma pop

typedef struct {
    s16 kind;
    s16 arg;
} DemoRoomSoundF2;

extern u8 D_00565450[];
extern u8 D_0056BAC8[];
extern u8 D_0056BAD8[];
extern u8 D_0056BAE8[];
extern u8 D_0056BBD8[];
extern u8 D_0056BBE8[];

DemoRoomSoundF2 D_00564950[292] = {
    { 1, 0 }, { 0, 0 }, { 1, 1 }, { 1, 1 },
    { 1, 2 }, { 2, 2 }, { 1, 3 }, { 3, 3 },
    { 1, 4 }, { 4, 4 }, { 1, 5 }, { 5, 5 },
    { 1, 6 }, { 6, 6 }, { 1, 7 }, { 7, 7 },
    { 1, 8 }, { 8, 8 }, { 1, 9 }, { 9, 9 },
    { 1, 10 }, { 10, 10 }, { 1, 11 }, { 11, 11 },
    { 1, 12 }, { 12, 12 }, { 1, 13 }, { 13, 13 },
    { 1, 14 }, { 14, 14 }, { 1, 15 }, { 15, 15 },
    { 1, 16 }, { 16, 16 }, { 1, 17 }, { 17, 17 },
    { 1, 18 }, { 18, 18 }, { 1, 19 }, { 19, 19 },
    { 1, 20 }, { 20, 20 }, { 1, 21 }, { 21, 21 },
    { 1, 22 }, { 22, 22 }, { 1, 23 }, { 23, 23 },
    { 1, 24 }, { 24, 24 }, { 1, 25 }, { 25, 25 },
    { 1, 26 }, { 26, 26 }, { 1, 27 }, { 27, 27 },
    { 1, 28 }, { 28, 28 }, { 1, 29 }, { 29, 29 },
    { 1, 30 }, { 30, 30 }, { 1, 31 }, { 31, 31 },
    { 1, 32 }, { 32, 32 }, { 1, 33 }, { 33, 33 },
    { 1, 34 }, { 34, 34 }, { 1, 35 }, { 35, 35 },
    { 1, 36 }, { 36, 36 }, { 1, 37 }, { 37, 37 },
    { 1, 38 }, { 38, 38 }, { 1, 39 }, { 39, 39 },
    { 1, 40 }, { 40, 40 }, { 1, 41 }, { 41, 41 },
    { 1, 42 }, { 42, 42 }, { 1, 43 }, { 43, 43 },
    { 1, 44 }, { 44, 44 }, { 1, 45 }, { 45, 45 },
    { 1, 46 }, { 46, 46 }, { 1, 47 }, { 47, 47 },
    { 1, 48 }, { 48, 48 }, { 1, 49 }, { 49, 49 },
    { 1, 50 }, { 50, 50 }, { 1, 51 }, { 51, 51 },
    { 1, 52 }, { 52, 52 }, { 1, 53 }, { 53, 53 },
    { 1, 54 }, { 54, 54 }, { 1, 55 }, { 55, 55 },
    { 1, 56 }, { 56, 56 }, { 1, 57 }, { 57, 57 },
    { 1, 58 }, { 58, 58 }, { 1, 59 }, { 59, 59 },
    { 1, 60 }, { 60, 60 }, { 1, 61 }, { 61, 61 },
    { 1, 62 }, { 62, 62 }, { 1, 63 }, { 63, 63 },
    { 1, 64 }, { 64, 64 }, { 1, 65 }, { 65, 65 },
    { 1, 66 }, { 66, 66 }, { 1, 67 }, { 67, 67 },
    { 1, 68 }, { 68, 68 }, { 1, 69 }, { 69, 69 },
    { 1, 70 }, { 70, 70 }, { 1, 71 }, { 71, 71 },
    { 1, 72 }, { 72, 72 }, { 1, 73 }, { 73, 73 },
    { 1, 74 }, { 74, 74 }, { 1, 75 }, { 75, 75 },
    { 1, 76 }, { 76, 76 }, { 1, 77 }, { 77, 77 },
    { 1, 78 }, { 78, 78 }, { 1, 79 }, { 79, 79 },
    { 1, 80 }, { 80, 80 }, { 1, 81 }, { 81, 81 },
    { 1, 82 }, { 82, 82 }, { 1, 83 }, { 83, 83 },
    { 1, 84 }, { 84, 84 }, { 1, 85 }, { 85, 85 },
    { 1, 86 }, { 86, 86 }, { 1, 87 }, { 87, 87 },
    { 1, 88 }, { 88, 88 }, { 1, 89 }, { 89, 89 },
    { 1, 90 }, { 90, 90 }, { 1, 91 }, { 91, 91 },
    { 1, 92 }, { 92, 92 }, { 1, 93 }, { 93, 93 },
    { 1, 94 }, { 94, 94 }, { 1, 95 }, { 95, 95 },
    { 1, 96 }, { 96, 96 }, { 1, 97 }, { 97, 97 },
    { 1, 98 }, { 98, 98 }, { 1, 99 }, { 99, 99 },
    { 1, 100 }, { 100, 100 }, { 1, 101 }, { 101, 101 },
    { 1, 102 }, { 102, 102 }, { 1, 103 }, { 103, 103 },
    { 1, 104 }, { 104, 104 }, { 1, 105 }, { 105, 105 },
    { 1, 106 }, { 106, 106 }, { 1, 107 }, { 107, 107 },
    { 1, 108 }, { 108, 108 }, { 1, 109 }, { 109, 109 },
    { 1, 110 }, { 110, 110 }, { 1, 111 }, { 111, 111 },
    { 1, 112 }, { 112, 112 }, { 1, 113 }, { 113, 113 },
    { 1, 114 }, { 114, 114 }, { 1, 115 }, { 115, 115 },
    { 1, 116 }, { 116, 116 }, { 1, 117 }, { 117, 117 },
    { 1, 118 }, { 118, 118 }, { 1, 119 }, { 119, 119 },
    { 1, 120 }, { 120, 120 }, { 1, 121 }, { 121, 121 },
    { 1, 122 }, { 122, 122 }, { 1, 123 }, { 123, 123 },
    { 1, 124 }, { 124, 124 }, { 1, 125 }, { 125, 125 },
    { 1, 126 }, { 126, 126 }, { 1, 127 }, { 127, 127 },
    { 1, 128 }, { 128, 128 }, { 1, 129 }, { 129, 129 },
    { 1, 130 }, { 130, 130 }, { 1, 131 }, { 131, 131 },
    { 1, 132 }, { 132, 132 }, { 1, 133 }, { 133, 133 },
    { 1, 134 }, { 134, 134 }, { 1, 135 }, { 135, 135 },
    { 1, 136 }, { 136, 136 }, { 1, 137 }, { 137, 137 },
    { 1, 138 }, { 138, 138 }, { 1, 139 }, { 139, 139 },
    { 1, 140 }, { 140, 140 }, { 1, 141 }, { 141, 141 },
    { 1, 142 }, { 142, 142 }, { 1, 143 }, { 143, 143 },
    { 1, 144 }, { 144, 144 }, { 0, 0 }, { 0, 0 },
};

u32 D_00564DE0[120] = {
    0x0000FFFFU, 0x00000000U, 0x0001FFFFU, 0x00010001U, 0x0002FFFFU, 0x00020002U, 0x0003FFFFU, 0x00030003U,
    0x0004FFFFU, 0x00040004U, 0x0005FFFFU, 0x00050005U, 0x0006FFFFU, 0x00060006U, 0x0007FFFFU, 0x00070007U,
    0x0008FFFFU, 0x00080008U, 0x0009FFFFU, 0x00090009U, 0x000A0001U, 0x000A000AU, 0x000B0001U, 0x000B000BU,
    0x000C0001U, 0x000C000CU, 0x000D0001U, 0x000D000DU, 0x000E0001U, 0x000E000EU, 0x000F0001U, 0x000F000FU,
    0x00100001U, 0x00100010U, 0x00110001U, 0x00110011U, 0x00120001U, 0x00120012U, 0x00130001U, 0x00130013U,
    0x00140001U, 0x00140014U, 0x00150001U, 0x00150015U, 0x00160001U, 0x00160016U, 0x00170001U, 0x00170017U,
    0x00180001U, 0x00180018U, 0x00190001U, 0x00190019U, 0x001A0001U, 0x001A001AU, 0x001B0001U, 0x001B001BU,
    0x001C0001U, 0x001C001CU, 0x001D0001U, 0x001D001DU, 0x001E0001U, 0x001E001EU, 0x001F0001U, 0x001F001FU,
    0x00200001U, 0x00200020U, 0x00210001U, 0x00210021U, 0x00220001U, 0x00220022U, 0x00230001U, 0x00230023U,
    0x00240001U, 0x00240024U, 0x00250001U, 0x00250025U, 0x00260001U, 0x00260026U, 0x00270001U, 0x00270027U,
    0x00280001U, 0x00280028U, 0x00290001U, 0x00290029U, 0x002A0001U, 0x002A002AU, 0x002B0001U, 0x002B002BU,
    0x002C0001U, 0x002C002CU, 0x002D0001U, 0x002D002DU, 0x002E0001U, 0x002E002EU, 0x002F0001U, 0x002F002FU,
    0x00300001U, 0x00300030U, 0x00310001U, 0x00310031U, 0x00320001U, 0x00320032U, 0x00330001U, 0x00330033U,
    0x00340001U, 0x00340034U, 0x00350001U, 0x00350035U, 0x00360001U, 0x00360036U, 0x00370001U, 0x00370037U,
    0x00380001U, 0x00380038U, 0x00390001U, 0x00390039U, 0x003A0001U, 0x003A003AU, 0x003B0001U, 0x003B003BU,
};

u32 D_005654C0[24] = {
    0x00000001U, 0x00000000U, 0x00010001U, 0x00010001U, 0x00020001U, 0x00020002U, 0x00030001U, 0x00030003U,
    0x00040001U, 0x00040004U, 0x00050001U, 0x00050005U, 0x00060001U, 0x00060006U, 0x00070001U, 0x00070007U,
    0x00080001U, 0x00080008U, 0x00090001U, 0x00090009U, 0x000A0001U, 0x000A000AU, 0x00000000U, 0x00000000U,
};

s32 D_00565520[8] = {
    (s32)D_00564950, (s32)D_00564DE0, (s32)D_00564FC0, (s32)D_00565450, (s32)D_005654C0, 0, 0, 0,
};

u8 D_00565FE0[4704] = {
    1, 0, 0, 0, 0x50, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0,
    0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0, 0, 0x38, 0, 0x28, 0, 6,
    0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0, 0,
    0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0, 0, 0x38, 0, 0x28, 0, 6, 0,
    0, 0, 0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0x28,
    0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0x28, 0, 0x38, 0, 0x28,
    0, 6, 0, 0, 0, 0x18, 1, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0,
    0x88, 1, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0x28, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0x50, 0,
    0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0x50, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0x50, 0, 0x38, 0, 0x28, 0,
    6, 0, 0, 0, 0xA8, 0, 0x50, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0x50, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18,
    1, 0x50, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0x50, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0x50, 0, 0x38,
    0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0x50, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0,
    0, 0x38, 0, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0x78,
    0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0x78, 0, 0x38, 0, 0x28,
    0, 6, 0, 0, 0, 0x50, 1, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0,
    0xC0, 1, 0x78, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0xA0, 0,
    0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0xA0, 0, 0x38, 0, 0x28, 0,
    6, 0, 0, 0, 0xE0, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0xA0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50,
    1, 0xA0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0xA0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0xA0, 0, 0x38,
    0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0,
    0, 0x70, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0xC8,
    0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0xC8, 0, 0x38, 0, 0x28,
    0, 6, 0, 0, 0, 0x88, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0,
    0, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0xF0, 0, 0x38,
    0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0,
    0, 0, 0x18, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1,
    0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0x18, 1, 0x38, 0,
    0x28, 0, 6, 0, 0, 0, 0x38, 0, 0x18, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0x18, 1, 0x38, 0, 0x28, 0, 6, 0, 0,
    0, 0xA8, 0, 0x18, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0x18, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0x18,
    1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0x18, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0x18, 1, 0x38, 0, 0x28,
    0, 6, 0, 0, 0, 0xC0, 1, 0x18, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38,
    0, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0x40, 1, 0x38,
    0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0,
    0, 0, 0x50, 1, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1,
    0x40, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0x68, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0x68, 1, 0x38, 0,
    0x28, 0, 6, 0, 0, 0, 0x70, 0, 0x68, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0x68, 1, 0x38, 0, 0x28, 0, 6, 0, 0,
    0, 0xE0, 0, 0x68, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0x68, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0x68,
    1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0x68, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0x68, 1, 0x38, 0, 0x28,
    0, 6, 0, 0, 0, 0, 0, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70,
    0, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xA8, 0, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0x90, 1, 0x38,
    0, 0x28, 0, 6, 0, 0, 0, 0x18, 1, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0,
    0, 0, 0x88, 1, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0x90, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0, 0, 0xB8,
    1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x38, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x70, 0, 0xB8, 1, 0x38, 0, 0x28,
    0, 6, 0, 0, 0, 0xA8, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xE0, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0,
    0x18, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x50, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 6, 0, 0, 0, 0x88, 1, 0xB8, 1,
    0x38, 0, 0x28, 0, 6, 0, 0, 0, 0xC0, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0x38, 0, 0x28, 0, 7, 0,
    0, 0, 0x38, 0, 0, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x70, 0, 0, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xA8, 0, 0, 0,
    0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x18, 1, 0, 0, 0x38, 0, 0x28, 0, 7, 0,
    0, 0, 0x50, 1, 0, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x88, 1, 0, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xC0, 1, 0, 0,
    0x38, 0, 0x28, 0, 7, 0, 0, 0, 0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x38, 0, 0x28, 0, 0x38, 0, 0x28, 0, 7,
    0, 0, 0, 0x70, 0, 0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xA8, 0, 0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xE0, 0,
    0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x18, 1, 0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x50, 1, 0x28, 0, 0x38, 0,
    0x28, 0, 7, 0, 0, 0, 0x88, 1, 0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xC0, 1, 0x28, 0, 0x38, 0, 0x28, 0, 7, 0, 0,
    0, 0, 0, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x38, 0, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x70, 0, 0x50, 0,
    0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xA8, 0, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xE0, 0, 0x50, 0, 0x38, 0, 0x28, 0,
    7, 0, 0, 0, 0x18, 1, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x50, 1, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x88,
    1, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xC0, 1, 0x50, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0, 0, 0x78, 0, 0x38, 0,
    0x28, 0, 7, 0, 0, 0, 0x38, 0, 0x78, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x70, 0, 0x78, 0, 0x38, 0, 0x28, 0, 7, 0, 0,
    0, 0xA8, 0, 0x78, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0xE0, 0, 0x78, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x18, 1, 0x78,
    0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x50, 1, 0x78, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0x88, 1, 0x78, 0, 0x38, 0, 0x28,
    0, 7, 0, 0, 0, 0xC0, 1, 0x78, 0, 0x38, 0, 0x28, 0, 7, 0, 0, 0, 0, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0, 0,
    0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38, 0, 0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x70, 0, 0, 0, 0x38, 0, 0x28, 0,
    8, 0, 0, 0, 0xA8, 0, 0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0,
    0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x50, 1, 0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x88, 1, 0, 0, 0x38, 0, 0x28, 0, 8,
    0, 0, 0, 0xC0, 1, 0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38, 0, 0x28,
    0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x70, 0, 0x28, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xA8, 0, 0x28, 0, 0x38, 0, 0x28,
    0, 8, 0, 0, 0, 0xE0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0x28, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0,
    0x50, 1, 0x28, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x88, 1, 0x28, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xC0, 1, 0x28, 0,
    0x38, 0, 0x28, 0, 8, 0, 0, 0, 0, 0, 0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38, 0, 0x50, 0, 0x38, 0, 0x28, 0, 8,
    0, 0, 0, 0x70, 0, 0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xA8, 0, 0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xE0, 0,
    0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x50, 1, 0x50, 0, 0x38, 0,
    0x28, 0, 8, 0, 0, 0, 0x88, 1, 0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xC0, 1, 0x50, 0, 0x38, 0, 0x28, 0, 8, 0, 0,
    0, 0, 0, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38, 0, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x70, 0, 0x78, 0,
    0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xA8, 0, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xE0, 0, 0x78, 0, 0x38, 0, 0x28, 0,
    8, 0, 0, 0, 0x18, 1, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x50, 1, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x88,
    1, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xC0, 1, 0x78, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0, 0, 0xA0, 0, 0x38, 0,
    0x28, 0, 8, 0, 0, 0, 0x38, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x70, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0,
    0, 0xA8, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xE0, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0xA0,
    0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x50, 1, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x88, 1, 0xA0, 0, 0x38, 0, 0x28,
    0, 8, 0, 0, 0, 0xC0, 1, 0xA0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38,
    0, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x70, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xA8, 0, 0xC8, 0, 0x38,
    0, 0x28, 0, 8, 0, 0, 0, 0xE0, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0,
    0, 0, 0x50, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x88, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xC0, 1,
    0xC8, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38, 0, 0xF0, 0, 0x38, 0,
    0x28, 0, 8, 0, 0, 0, 0x70, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xA8, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 8, 0, 0,
    0, 0xE0, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x50, 1, 0xF0,
    0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x88, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xC0, 1, 0xF0, 0, 0x38, 0, 0x28,
    0, 8, 0, 0, 0, 0, 0, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x38, 0, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x70,
    0, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xA8, 0, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xE0, 0, 0x18, 1, 0x38,
    0, 0x28, 0, 8, 0, 0, 0, 0x18, 1, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0x50, 1, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0,
    0, 0, 0x88, 1, 0x18, 1, 0x38, 0, 0x28, 0, 8, 0, 0, 0, 0xC0, 1, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0, 0,
    0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0, 0, 0x38, 0, 0x28, 0, 9, 0,
    0, 0, 0xA8, 0, 0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0, 0,
    0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0, 0, 0x38, 0, 0x28, 0, 9, 0,
    0, 0, 0xC0, 1, 0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0x28, 0,
    0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0x28, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0x28, 0, 0x38, 0, 0x28, 0,
    9, 0, 0, 0, 0xE0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0x28, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50,
    1, 0x28, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0x28, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0x28, 0, 0x38,
    0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0,
    0, 0x70, 0, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0x50,
    0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0x50, 0, 0x38, 0, 0x28,
    0, 9, 0, 0, 0, 0x88, 1, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0x50, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0,
    0, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0x78, 0, 0x38,
    0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0,
    0, 0, 0x18, 1, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1,
    0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0x78, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0xA0, 0, 0x38, 0,
    0x28, 0, 9, 0, 0, 0, 0x38, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 9, 0, 0,
    0, 0xA8, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0xA0,
    0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0xA0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0xA0, 0, 0x38, 0, 0x28,
    0, 9, 0, 0, 0, 0xC0, 1, 0xA0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38,
    0, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0xC8, 0, 0x38,
    0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0,
    0, 0, 0x50, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1,
    0xC8, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0xF0, 0, 0x38, 0,
    0x28, 0, 9, 0, 0, 0, 0x70, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 9, 0, 0,
    0, 0xE0, 0, 0xF0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0xF0,
    0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0xF0, 0, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0xF0, 0, 0x38, 0, 0x28,
    0, 9, 0, 0, 0, 0, 0, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70,
    0, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0x18, 1, 0x38,
    0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0,
    0, 0, 0x88, 1, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0x18, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0x40,
    1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0x40, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0x40, 1, 0x38, 0, 0x28,
    0, 9, 0, 0, 0, 0xA8, 0, 0x40, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0x40, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0,
    0x18, 1, 0x40, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0x40, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0x40, 1,
    0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0x40, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0x68, 1, 0x38, 0, 0x28, 0, 9,
    0, 0, 0, 0x38, 0, 0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0,
    0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0x68, 1, 0x38, 0,
    0x28, 0, 9, 0, 0, 0, 0x50, 1, 0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0,
    0, 0xC0, 1, 0x68, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0x90, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0x90, 1,
    0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x70, 0, 0x90, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0x90, 1, 0x38, 0, 0x28, 0,
    9, 0, 0, 0, 0xE0, 0, 0x90, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0x90, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50,
    1, 0x90, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x88, 1, 0x90, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0x90, 1, 0x38,
    0, 0x28, 0, 9, 0, 0, 0, 0, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x38, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 9, 0, 0,
    0, 0x70, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xA8, 0, 0xB8, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xE0, 0, 0xB8,
    1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x18, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0x50, 1, 0xB8, 1, 0x38, 0, 0x28,
    0, 9, 0, 0, 0, 0x88, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 9, 0, 0, 0, 0xC0, 1, 0xB8, 1, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0,
    0, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x38, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x70, 0, 0, 0, 0x38,
    0, 0x28, 0, 0x0A, 0, 0, 0, 0xA8, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0A,
    0, 0, 0, 0x18, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x50, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x88, 1,
    0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xC0, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0, 0, 0x28, 0, 0x38, 0,
    0x28, 0, 0x0A, 0, 0, 0, 0x38, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x70, 0, 0x28, 0, 0x38, 0, 0x28, 0,
    0x0A, 0, 0, 0, 0xA8, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xE0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0,
    0, 0x18, 1, 0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x50, 1, 0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x88, 1,
    0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xC0, 1, 0x28, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0, 0, 0x50, 0, 0x38,
    0, 0x28, 0, 0x0A, 0, 0, 0, 0x38, 0, 0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x70, 0, 0x50, 0, 0x38, 0, 0x28, 0,
    0x0A, 0, 0, 0, 0xA8, 0, 0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xE0, 0, 0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0,
    0, 0x18, 1, 0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x50, 1, 0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x88, 1,
    0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xC0, 1, 0x50, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0, 0, 0x78, 0, 0x38,
    0, 0x28, 0, 0x0A, 0, 0, 0, 0x38, 0, 0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x70, 0, 0x78, 0, 0x38, 0, 0x28, 0,
    0x0A, 0, 0, 0, 0xA8, 0, 0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xE0, 0, 0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0,
    0, 0x18, 1, 0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x50, 1, 0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0x88, 1,
    0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0xC0, 1, 0x78, 0, 0x38, 0, 0x28, 0, 0x0A, 0, 0, 0, 0, 0, 0xA0, 0, 0x38,
    0, 0x28, 0, 0x0A, 0, 0, 0, 0x38, 0, 0xA0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0B,
    0, 0, 0, 0x38, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0x70, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0xA8, 0,
    0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0x18, 1, 0, 0, 0x38, 0,
    0x28, 0, 0x0B, 0, 0, 0, 0x50, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0x88, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0B, 0,
    0, 0, 0xC0, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0x38, 0,
    0x28, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0x70, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0xA8, 0, 0x28, 0,
    0x38, 0, 0x28, 0, 0x0B, 0, 0, 0, 0xE0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0, 0, 0, 0, 0x38, 0, 0x28, 0,
    0x0C, 0, 0, 0, 0x38, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0x70, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0,
    0xA8, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0xE0, 0, 0, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0x18, 1, 0, 0,
    0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0x50, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0x88, 1, 0, 0, 0x38, 0, 0x28, 0,
    0x0C, 0, 0, 0, 0xC0, 1, 0, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0,
    0x38, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0x70, 0, 0x28, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0xA8, 0,
    0x28, 0, 0x38, 0, 0x28, 0, 0x0C, 0, 0, 0, 0xE0, 0, 0x28, 0, 0x38, 0, 0x28, 0,
};

MenuText2 D_00567240 = {
    0, 0, 0, 0, 24, 136, 56, 40,
};

u32 D_005681E0[4] = {
    0x00000004U, 0x00010000U, 0x00030002U, 0x00000000U,
};

u32 D_005681F0[4] = {
    0x00010003U, 0x00010000U, 0x00000002U, 0x00000000U,
};

u32 D_00568200[4] = {
    0x00020005U, 0x00010000U, 0x00030002U, 0x00000004U,
};

u32 D_00568210[4] = {
    0x00030003U, 0x00010000U, 0x00000002U, 0x00000000U,
};

u32 D_00568220[4] = {
    0x00040006U, 0x00010000U, 0x00030002U, 0x00050004U,
};

u32 D_00568230[4] = {
    0x00050003U, 0x00010000U, 0x00000002U, 0x00000000U,
};

u32 D_00568240[16] = {
    0x00060014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_00568280[16] = {
    0x00070014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_005682C0[16] = {
    0x00080014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_00568300[16] = {
    0x00090014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_00568340[16] = {
    0x000A0014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_00568380[16] = {
    0x000B0014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_005683C0[16] = {
    0x000C0014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

u32 D_00568400[16] = {
    0x000D0014U, 0x00010000U, 0x00030002U, 0x00050004U, 0x00070006U, 0x00090008U, 0x000B000AU, 0x000D000CU,
    0x000F000EU, 0x00110010U, 0x00130012U, 0x00150014U, 0x00170016U, 0x00190018U, 0x001B001AU, 0x001D001CU,
};

s16 *D_00568440[16] = {
    (s16 *)D_005681E0, (s16 *)D_005681F0, (s16 *)D_00568200, (s16 *)D_00568210, (s16 *)D_00568220, (s16 *)D_00568230,
    (s16 *)D_00568240, (s16 *)D_00568280, (s16 *)D_005682C0, (s16 *)D_00568300, (s16 *)D_00568340, (s16 *)D_00568380,
    (s16 *)D_005683C0, (s16 *)D_00568400, NULL, NULL,
};

char D_0056BA60[24] = ": \203E\203B\203\223\203h\203E\202\360\217\301\202\267";

char D_0056BA78[] = "\215\304\220\266\222\206";    /* Playing */

char D_0056BA80[16] = "\202\305\202r\202s\202n\202o";

char D_0056BA90[16] = ": \214\210\222\350";

char *D_005684A0[4] = {
    (char *)D_0056BA60, (char *)D_0056BA78, (char *)D_0056BA80, (char *)D_0056BA90,
};

char D_0056BAA0[24] = ": \221O\202\314\215\200\226\332\202\311\226\337\202\351";

char D_0056BAB8[] = "Pts";

u32 D_0056BAC0[8] = {
    0x73745020U, 0x00000000U, 0xDA96808DU, 0xE882D890U, 0xA682D691U, 0x00000000U, 0xE892888CU, 0x00000000U,
};

u32 D_0056BAE0[12] = {
    0xE982DF96U, 0x00000000U, 0x66826182U, 0xC48D6C82U, 0x8692B690U, 0x00000000U, 0x4F91203AU, 0x829F8E2FU,
    0x00478ACCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

char *D_005684B0[8] = {
    (char *)D_0056BAA0, (char *)D_0056BAB8, (char *)D_0056BAC0, (char *)D_0056BAC8, (char *)D_0056BAD8,
    (char *)D_0056BAE0, (char *)D_0056BAE8, NULL,
};

char D_0056BBB8[] = "\203I\201[\203v\203j\203\223\203O";    /* Opening */

char D_0056BBC8[] = "\231\364\232K";    /* Roar */

u32 D_0056BBD0[4] = {
    0x458AD988U, 0x00000000U, 0xAF894C8BU, 0x00000000U,
};

u32 D_0056BBE0[4] = {
    0xE78E808EU, 0x00000000U, 0x6A94CB93U, 0x00000000U,
};

char D_0056BBF0[16] = "\203G\203s\203\215\201[\203O";

char *D_00568510[8] = {
    (char *)D_0056BBB8, (char *)D_0056BBC8, (char *)D_0056BBD0, (char *)D_0056BBD8, (char *)D_0056BBE0,
    (char *)D_0056BBE8, (char *)D_0056BBF0, NULL,
};

/* The five tabs each have two pictures, first dim and then lit. */
u8 D_00568870[2][5][2] = {
    { { 33, 38 }, { 34, 39 }, { 35, 40 }, { 36, 41 }, { 37, 42 } },
    { { 23, 28 }, { 24, 29 }, { 25, 30 }, { 26, 31 }, { 27, 32 } },
};

UiBox D_00568890[6] = {
    { 94, 160, 452, 128 },
    { 120, 192, 400, 56 },
    { 44, 96, 552, 296 },
    { 96, 144, 448, 160 },
    { 96, 144, 448, 160 },
    { 0, 0, 0, 0 },
};

char D_0056BC40[16] = "PRIZE.TEX";

char D_0056BF10[16] = "%7d%s";

char D_0056BF60[16] = "%7d";

char D_0056BFD8[] = "%3d";
