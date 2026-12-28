/* FILE 2 ONLY | menus > title screen > own1_f2.c */
/* DEMO.BIN, File 2 only: steps of its title, collection and shop screens, the unlock flags they test, and the drawing
   of their menu items. */
#include "common.h"
#include "collection.h"
#include "demoui.h"

/* A title menu item. */
typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;

/* A font's picture: its texture and its place in it. */
typedef struct {
    s32 tex;            /* 0x0 */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

/* A box in one colour. */
typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[1];
} Box2D;

/* A box with a colour per corner. */
typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;

/* The title menu's work, as far as its texture list. */
typedef struct {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    u8 unk0[0x28];
#else
    u8 unk0[0x20];
#endif
    s32 tex[1];         /* 0x20 */
} MenuWork2;

/* The start of the title screen's work (TitleWork in src/menus/title_screen/title.c). */
typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03 */
    u8 unk4[4];
    s16 unk8;           /* 0x08: timer */
    s16 unkA;           /* 0x0A */
    u8 unkC[0x5C - 0xC];
    s32 skip;           /* 0x5C: start was pressed */
    s32 unk60;          /* 0x60 */
} TitleHead;

/* The list screens' work (ScreenWork and RankWork in lists_f2.c), as far as the functions here use it. */
typedef struct {
    u8 unk0[8];
    s8 state;               /* 0x0008 */
    s8 unk9;
    s8 unkA;
    u8 unkB[0x998 - 0xB];
    UiElem elems[0x80];     /* 0x0998: the screen's own */
    UiElem choice[0x6B];    /* 0x2D98: the choice screen's */
} ListWork;

extern s32 D_0024B080;
extern s32 D_0024B084;                  /* the music's state */
extern s32 D_0024B08C;                  /* the title menu's work */
extern u8 *D_0031381C[];
extern u8 D_00311D53[];                 /* unlock flags */
extern u8 D_00311D55[];
extern u32 D_00312758[][0x964 / 4];
MenuFont gCollectionFonts[74] = {
    { 1, 0, 0, 512, 384 },
    { 0, 160, 16, 16, 40 },
    { 0, 176, 16, 48, 40 },
    { 0, 223, 16, 16, 40 },
    { 0, 0, 16, 104, 160 },
    { 0, 104, 16, 8, 160 },
    { 0, 112, 16, 24, 160 },
    { 0, 136, 16, 8, 104 },
    { 0, 144, 16, 8, 104 },
    { 0, 152, 16, 8, 104 },
    { 0, 0, 0, 104, 16 },
    { 0, 136, 0, 80, 12 },
    { 0, 136, 120, 200, 72 },
    { 0, 392, 0, 64, 16 },
    { 0, 256, 80, 128, 40 },
    { 0, 456, 0, 32, 16 },
    { 0, 320, 0, 72, 16 },
    { 0, 320, 16, 80, 16 },
    { 0, 320, 32, 60, 16 },
    { 0, 320, 48, 60, 16 },
    { 0, 320, 64, 60, 16 },
    { 0, 400, 16, 16, 24 },
    { 0, 416, 16, 16, 24 },
    { 0, 432, 16, 16, 24 },
    { 0, 448, 16, 16, 24 },
    { 0, 464, 16, 16, 24 },
    { 0, 480, 16, 16, 24 },
    { 0, 400, 40, 16, 24 },
    { 0, 416, 40, 16, 24 },
    { 0, 432, 40, 16, 24 },
    { 0, 448, 40, 16, 24 },
    { 0, 464, 40, 16, 24 },
    { 0, 384, 80, 16, 88 },
    { 0, 160, 56, 96, 32 },
    { 0, 160, 88, 96, 32 },
    { 0, 384, 48, 16, 16 },
    { 0, 384, 64, 8, 16 },
    { 0, 392, 64, 8, 16 },
    { 0, 400, 64, 8, 16 },
    { 0, 408, 64, 8, 16 },
    { 0, 416, 64, 8, 16 },
    { 0, 424, 64, 8, 16 },
    { 0, 432, 64, 8, 16 },
    { 0, 440, 64, 8, 16 },
    { 0, 448, 64, 8, 16 },
    { 0, 456, 64, 8, 16 },
    { 0, 464, 64, 8, 16 },
    { 0, 384, 48, 16, 16 },
    { 0, 456, 80, 40, 16 },
    { 0, 256, 0, 64, 64 },
    { 0, 400, 96, 16, 16 },
    { 0, 416, 96, 16, 16 },
    { 0, 432, 96, 16, 16 },
    { 0, 446, 96, 16, 16 },
    { 0, 464, 96, 16, 16 },
    { 0, 480, 96, 16, 16 },
    { 0, 496, 96, 16, 16 },
    { 0, 400, 112, 16, 16 },
    { 0, 416, 112, 16, 16 },
    { 0, 432, 112, 16, 16 },
    { 0, 446, 112, 16, 16 },
    { 0, 464, 112, 16, 16 },
    { 0, 480, 112, 16, 16 },
    { 0, 496, 112, 16, 16 },
    { 0, 496, 80, 16, 16 },
    { 0, 480, 40, 32, 32 },
    { 2, 0, 160, 232, 80 },
    { 2, 0, 0, 224, 160 },
    { 0, 448, 80, 8, 8 },
    { 0, 400, 80, 16, 16 },
    { 0, 416, 80, 16, 16 },
    { 0, 432, 80, 16, 16 },
    { 1, 336, 440, 56, 40 },
    { 0, 336, 136, 32, 17 },
};
extern MenuText2 D_005658CE[];
#ifdef VERSION_F2_PAL
#include "options.h"
extern Options gOptions;
extern char **gShopTextByLanguage[];
#define SHOP_TEXT(first, n) (&gShopTextByLanguage[gOptions.language][n])
#else
#define SHOP_TEXT(first, n) (first)
#endif
Sprite2D D_00568AC4 __attribute__((aligned(4))) = {
    16, 408, 140, 24, 0xFFFFFFFF, 0, 56, 128, 80,
};
MenuFont D_0056A160[72] = {
    { 0, 0, 0, 512, 384 },
    { 0, 336, 384, 176, 128 },
    { 1, 0, 0, 512, 384 },
    { 1, 0, 384, 16, 56 },
    { 1, 16, 384, 48, 56 },
    { 1, 64, 384, 16, 56 },
    { 1, 80, 384, 160, 40 },
    { 1, 80, 432, 16, 16 },
    { 1, 96, 432, 16, 16 },
    { 1, 112, 432, 16, 16 },
    { 1, 128, 432, 16, 16 },
    { 1, 144, 432, 48, 16 },
    { 1, 192, 432, 40, 16 },
    { 1, 248, 448, 8, 32 },
    { 1, 0, 448, 124, 32 },
    { 1, 128, 448, 48, 24 },
    { 1, 176, 448, 48, 24 },
    { 1, 0, 480, 128, 16 },
    { 1, 128, 472, 24, 24 },
    { 1, 0, 496, 16, 16 },
    { 1, 16, 496, 16, 16 },
    { 1, 32, 496, 16, 16 },
    { 1, 48, 496, 16, 16 },
    { 1, 144, 496, 15, 16 },
    { 1, 160, 496, 15, 16 },
    { 1, 176, 496, 15, 16 },
    { 1, 192, 496, 15, 16 },
    { 1, 208, 496, 15, 16 },
    { 1, 225, 496, 15, 16 },
    { 1, 241, 496, 14, 16 },
    { 0, 248, 464, 16, 16 },
    { 0, 264, 464, 16, 16 },
    { 0, 280, 464, 16, 8 },
    { 0, 296, 432, 16, 16 },
    { 0, 312, 432, 16, 16 },
    { 0, 297, 449, 16, 16 },
    { 0, 313, 449, 16, 16 },
    { 0, 297, 465, 16, 16 },
    { 0, 313, 465, 16, 16 },
    { 1, 224, 448, 24, 32 },
    { 1, 256, 408, 104, 24 },
    { 1, 360, 408, 16, 16 },
    { 1, 376, 408, 16, 16 },
    { 1, 392, 408, 16, 16 },
    { 1, 408, 408, 8, 16 },
    { 1, 424, 384, 88, 24 },
    { 1, 416, 408, 88, 24 },
    { 1, 256, 432, 72, 24 },
    { 1, 328, 432, 48, 24 },
    { 1, 376, 432, 112, 24 },
    { 1, 192, 472, 32, 16 },
    { 1, 232, 432, 16, 16 },
    { 1, 240, 416, 16, 16 },
    { 1, 152, 472, 40, 16 },
    { 1, 488, 432, 21, 21 },
    { 2, 0, 0, 256, 136 },
    { 1, 80, 432, 6, 16 },
    { 0, 280, 432, 16, 16 },
    { 2, 0, 144, 160, 30 },
    { 5, 0, 0, 512, 448 },
    { 3, 0, 0, 256, 32 },
    { 3, 0, 32, 256, 32 },
    { 3, 0, 96, 256, 32 },
    { 3, 0, 64, 256, 32 },
    { 3, 0, 128, 256, 32 },
    { 3, 0, 160, 256, 32 },
    { 3, 0, 192, 256, 32 },
    { 3, 0, 224, 256, 32 },
    { 4, 0, 0, 256, 32 },
    { 4, 0, 32, 256, 32 },
    { 4, 0, 64, 256, 32 },
    { 0, 0, 0, 0, 0 },
};

void *memset(void *dst, s32 c, u32 n);
void flSetRenderState(s32 state, u32 value);
s32 flReloadTexture(s32 n, s32 *handles);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 Sprite2D_DrawGradientRect();
s32 Sprite2D_DrawRectScreen();
void stop_stream_channel(s32 n);
void stop_three_stream_channels(void);
void stop_stream_channel_after_backend_noop(s32 n);
void begin_render_pass_once(void);
void set_blend_mode(s32 a, s32 b);
void set_background_colour(s32 n);
void unregister_render_callback(void (*fn)(void));
void load_font_and_start_text_list(u32 mode);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_active_font_packed_rgba(u32 color);
s32 measure_text_width(char *s);
s32 rescache_lookup_current(s32 id);
s32 disabled_feature_query_zero(s32 id);
void AreaFade_ResetAndClearPause(void);
void func_001B5090(char *s);
void Frame_RunSystemFrames(s32 frames);
void func_001DAC60(void);
void func_0034E0C0(void);
void Movie_Destroy(void);
void return_to_main_menu();
void func_00542F70(void *w);
void CollectionChoice_Draw(void);
void draw_scrolling_menu_background(void);
void Collection_SetFlagBit(s32 row, s32 n);
void Collection_ClearFlag(s32 row, s32 n);
void func_0054BDB0(MenuText2 *t, MenuFont *font, s32 n, u32 color);
void func_0054D8C0(s32 n);
void func_0054D8F0(s32 n);
void func_0054D910(s32 n);
void draw_filled_rectangle();
void func_00553420(void);
void func_00554870(void);
void func_00557110(void);
void func_00557DC0(void);

extern u8 D_0056B9C8[];
extern u8 D_0056BA28[];

char D_0056B9E0[32] = "\203|\203C\203\223\203g\202\252\225s\221\253\202\265\202\304\202\242\202\334"
    "\202\267";

char D_0056BA00[32] = "\203^\203C\203g\203\213\211\346\226\312\202\311\226\337\202\350\202\334\202\267"
    "\202\251\201H";

u32 D_0056BA20[4] = {
    0xA282CD82U, 0x00000000U, 0xA282A282U, 0x0000A682U,
};

char D_0056BA30[16] = "(\223\374\216\350\215\317)";

char D_0056BA40[16] = "\223\374\216\350\202\265\202\334\202\267\202\251\201H";

char D_0056BA50[16] = ": \215\304\220\266";

char *D_00568480[8] = {
    (char *)D_0056B9C8, (char *)D_0056B9E0, (char *)D_0056BA00, (char *)D_0056BA20, (char *)D_0056BA28,
    (char *)D_0056BA30, (char *)D_0056BA40, (char *)D_0056BA50,
};

Sprite2D D_00568AB0 = { 480, 24, 140, 56, 0xFFFFFFFFU, 0, 0, 128, 56 };

u32 gCollectionLayout[456] = {
    0x00000000U, 0x00000000U, 0x02800020U, 0x00010180U, 0x00000000U, 0x00200000U, 0x00280090U, 0x00000002U,
    0x00900000U, 0x00300020U, 0x00030028U, 0x00000000U, 0x002000C0U, 0x00280100U, 0x01000002U, 0x01C00000U,
    0x00300020U, 0x00010028U, 0x00000100U, 0x002001F0U, 0x00280090U, 0x00000004U, 0x00100000U, 0x00680070U,
    0x000500A0U, 0x00000000U, 0x00700078U, 0x00A001E0U, 0x00000006U, 0x02580000U, 0x00180070U, 0x000700A0U,
    0x00000000U, 0x01280010U, 0x00680008U, 0x00000008U, 0x00180000U, 0x01680128U, 0x00090068U, 0x00000000U,
    0x01280180U, 0x00680008U, 0x0000000AU, 0x00100000U, 0x00680118U, 0x000C0010U, 0x00000000U, 0x014801A8U,
    0x004800C8U, 0x0000000DU, 0x01B00000U, 0x00400149U, 0x000E0010U, 0x00000000U, 0x016001C8U, 0x00280080U,
    0x0000000FU, 0x02400000U, 0x00200170U, 0x00100010U, 0x00000000U, 0x01190018U, 0x00100048U, 0x00000011U,
    0x00180000U, 0x00500119U, 0x00120010U, 0x00000000U, 0x01190018U, 0x00100038U, 0x00000013U, 0x00180000U,
    0x003C0119U, 0x00140010U, 0x00000000U, 0x01190018U, 0x00100030U, 0x00000000U, 0x02300000U, 0x00100168U,
    0x000A0018U, 0x00000000U, 0x00610010U, 0x00100068U, 0x0000000AU, 0x00600000U, 0x00680061U, 0x000A0010U,
    0x00000000U, 0x006100B0U, 0x00100068U, 0x0000000AU, 0x01000000U, 0x00680061U, 0x000A0010U, 0x00000000U,
    0x00610150U, 0x00100068U, 0x00000010U, 0x00160000U, 0x004E0061U, 0x00110010U, 0x00000000U, 0x00610066U,
    0x00100056U, 0x00000012U, 0x00B60000U, 0x003C0061U, 0x00130010U, 0x00000000U, 0x00610106U, 0x00100042U,
    0x00000014U, 0x01560000U, 0x00340061U, 0x000B0010U, 0x00000000U, 0x00650010U, 0x000C0050U, 0x0000000BU,
    0x00600000U, 0x00500065U, 0x000B000CU, 0x00000000U, 0x006500B0U, 0x000C0050U, 0x0000000BU, 0x01000000U,
    0x00500065U, 0x000B000CU, 0x00000000U, 0x00650150U, 0x000C0050U, 0x00000010U, 0x00180000U, 0x003A0065U,
    0x0011000CU, 0x00000000U, 0x00650068U, 0x000C0042U, 0x00000012U, 0x00B80000U, 0x002E0065U, 0x0013000CU,
    0x00000000U, 0x00650108U, 0x000C0032U, 0x00000014U, 0x01580000U, 0x00260065U, 0x002F000CU, 0x00000000U,
    0x00750018U, 0x00100010U, 0x00000000U, 0x00300000U, 0x00080076U, 0x00300010U, 0x00000000U, 0x00A00028U,
    0x00100028U, 0x00000000U, 0x00480000U, 0x000800B0U, 0x00310010U, 0x00000000U, 0x00860014U, 0x002C0040U,
    0x00000032U, 0x005E0000U, 0x001000A0U, 0x00320010U, 0x00000100U, 0x00A00212U, 0x00100010U, 0x00000034U,
    0x005E0000U, 0x00100110U, 0x00340010U, 0x00000100U, 0x01100212U, 0x00100010U, 0x00000033U, 0x006E0000U,
    0x01A400A0U, 0x00360010U, 0x00000000U, 0x00B0005EU, 0x00600010U, 0x00000037U, 0x02120000U, 0x001000B0U,
    0x00350060U, 0x00000000U, 0x0110006EU, 0x001001A4U, 0x00000038U, 0x006E0000U, 0x01A400B0U, 0x00390060U,
    0x00000000U, 0x01100140U, 0x00100010U, 0x01000039U, 0x02380000U, 0x00100110U, 0x003B0010U, 0x00000000U,
    0x01200140U, 0x00100010U, 0x0100003BU, 0x02380000U, 0x00100120U, 0x003A0010U, 0x00000000U, 0x01100150U,
    0x001000E8U, 0x0000003CU, 0x01500000U, 0x00E80120U, 0x00400010U, 0x00000000U, 0x00FE00DAU, 0x00100010U,
    0x00000032U, 0x002C0000U, 0x00100060U, 0x00320010U, 0x00000100U, 0x00600244U, 0x00100010U, 0x00000034U,
    0x002C0000U, 0x00100178U, 0x00340010U, 0x00000100U, 0x01780244U, 0x00100010U, 0x00000033U, 0x003C0000U,
    0x02080060U, 0x00360010U, 0x00000000U, 0x0068002CU, 0x01100010U, 0x00000037U, 0x02440000U, 0x00100068U,
    0x00350110U, 0x00000000U, 0x0178003CU, 0x00100208U, 0x00000038U, 0x003C0000U, 0x02080068U, 0x00420110U,
    0x00000000U, 0x00700150U, 0x006C00E4U, 0x00000042U, 0x01500000U, 0x00E400E6U, 0x00320044U, 0x00000000U,
    0x01300158U, 0x00100010U, 0x01000032U, 0x02480000U, 0x00100130U, 0x00340010U, 0x00000000U, 0x01880158U,
    0x00100010U, 0x01000034U, 0x02480000U, 0x00100188U, 0x00330010U, 0x00000000U, 0x01300168U, 0x001000E0U,
    0x00000036U, 0x01580000U, 0x00100140U, 0x00370048U, 0x00000000U, 0x01400248U, 0x00480010U, 0x00000035U,
    0x01680000U, 0x00E00188U, 0x00380010U, 0x00000000U, 0x01400168U, 0x004800E0U, 0x01000041U, 0x00180000U,
    0x0020003CU, 0x00410020U, 0x00000000U, 0x003C0248U, 0x00200020U, 0x00000022U, 0x01E80000U, 0x00600030U,
    0x001F0020U, 0x00000000U, 0x00340210U, 0x00180010U, 0x00000043U, 0x00600000U, 0x00E00090U, 0x004300A0U,
    0x00000100U, 0x00900140U, 0x00A000E0U, 0x00000020U, 0x02000000U, 0x001000A8U, 0x00400058U, 0x00000100U,
    0x00A90174U, 0x00100010U, 0x00000040U, 0x01A40000U, 0x001000A9U, 0x00400010U, 0x00000100U, 0x00C10174U,
    0x00100010U, 0x00000040U, 0x01A40000U, 0x001000C1U, 0x00400010U, 0x00000100U, 0x00D90174U, 0x00100010U,
    0x00000040U, 0x01A40000U, 0x001000D9U, 0x00400010U, 0x00000100U, 0x00F10174U, 0x00100010U, 0x00000040U,
    0x01A40000U, 0x001000F1U, 0x00430010U, 0x00000000U, 0x00900060U, 0x00A000E0U, 0x01000043U, 0x01400000U,
    0x00E00090U, 0x002000A0U, 0x00000000U, 0x00A80200U, 0x00580010U, 0x00000000U, 0x02300000U, 0x00100034U,
    0x00440018U, 0x00000000U, 0x00000000U, 0x00080008U, 0x00000040U, 0x01180000U, 0x001000A8U, 0x00000010U,
    0x00000001U, 0x00AA0090U, 0x001100B0U, 0x00000046U, 0x00880000U, 0x00100108U, 0x00470010U, 0x00000000U,
    0x01080110U, 0x00100010U, 0x00000046U, 0x00880000U, 0x00100108U, 0x00470010U, 0x00000000U, 0x01080110U,
    0x00100010U, 0x00000046U, 0x011E0000U, 0x00100118U, 0x00470010U, 0x00000000U, 0x01180136U, 0x00100010U,
    0x00000046U, 0x00880000U, 0x00100108U, 0x00470010U, 0x00000000U, 0x01080110U, 0x00100010U, 0x00000046U,
    0x01280000U, 0x00100118U, 0x00470010U, 0x00000000U, 0x01180140U, 0x00100010U, 0x00000032U, 0x00780000U,
    0x001000C0U, 0x00320010U, 0x00000100U, 0x00C001F8U, 0x00100010U, 0x00000034U, 0x00780000U, 0x001000E8U,
    0x00340010U, 0x00000100U, 0x00E801F8U, 0x00100010U, 0x00000033U, 0x00880000U, 0x017000C0U, 0x00360010U,
    0x00000000U, 0x00D00078U, 0x00180010U, 0x00000037U, 0x01F80000U, 0x001000D0U, 0x00350018U, 0x00000000U,
    0x00E80088U, 0x00100170U, 0x00000038U, 0x00880000U, 0x017000D0U, 0x00000018U, 0x00000001U, 0x00AA0140U,
    0x001100B0U, 0x00000049U, 0x009C0000U, 0x002401A8U, 0x00460010U, 0x00000000U, 0x01A8014CU, 0x00100012U,
    0x00000047U, 0x01A00000U, 0x001201A8U, 0x00420010U, 0x00000000U, 0x01340150U, 0x004400E4U, 0x00000000U,
};

/* Loads font 6, removes two draw callbacks, ends the profile fade and runs the exit step.
   File 2 only. */
void func_00544250(void *w) {
    load_font_and_start_text_list(6);
    func_001DAC60();
#ifndef VERSION_F2_PAL      /* PAL's screens take their own callbacks out */
    unregister_render_callback(draw_scrolling_menu_background);
    unregister_render_callback(CollectionChoice_Draw);
#endif
    AreaFade_ResetAndClearPause();
    return_to_main_menu(w);
}

/* Sends the shop to its state 4, at its first step.
   File 2 only. */
void func_00544650(ShopWork *w) {
    w->next = 4;
    w->sub = 0;
    w->subStep = 0;
}

/* Sends the shop to its state 5, at its first step.
   File 2 only. */
void func_00544670(ShopWork *w) {
    w->next = 5;
    w->sub = 0;
    w->subStep = 0;
}

/* Sends the shop to its state 2, at step 2.
   File 2 only. */
void func_005447C0(ShopWork *w) {
    w->next = 2;
    w->sub = 2;
    w->subStep = 0;
}

/* Sets bit n of a row of the second flag table when on is 1, else clears it.
   File 2 only. */
void Collection_SetFlag(s32 row, s32 n, s32 on) {
    if (on == 1) {
        Collection_SetFlagBit(row, n);
        return;
    }
    Collection_ClearFlag(row, n);
}

/* Draws five pictures and the shop's title text, centred at the top.
   File 2 only. */
void Shop_DrawTitle(void) {
    func_0054BDB0(D_005658CE, gCollectionFonts, 5, -1);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x18);
    set_active_font_cursor_xy((0x280 - measure_text_width(SHOP_TEXT(D_00568480, 0)[0]) * 0x18 / 2) / 2, 0x2A);
    func_001B5090(SHOP_TEXT(D_00568480, 0)[0]);
}

/* Passes the number that belongs to entry n (0 to 10) to the function for its group.
   File 2 only. */
void func_0054D970(u32 n) {
    switch (n) {
    case 0:
        func_0054D8C0(2);
        break;
    case 1:
        func_0054D8C0(3);
        break;
    case 2:
        func_0054D8F0(4);
        break;
    case 3:
        func_0054D8F0(1);
        break;
    case 4:
        func_0054D8F0(8);
        break;
    case 5:
        func_0054D910(6);
        break;
    case 6:
        func_0054D910(7);
        break;
    case 7:
        func_0054D910(8);
        break;
    case 8:
        func_0054D910(9);
        break;
    case 9:
        func_0054D910(0xA);
        break;
    case 10:
        func_0054D910(0xB);
        break;
    }
}


/* Sends the title screen to sub-state 2 and clears its steps and timers.
   File 2 only. */
void func_0054F210(TitleHead *w) {
    w->sub = 2;
    w->step = 0;
    w->unk3 = 0;
    w->unk8 = 0;
    w->unkA = 0;
    w->unk60 = 0;
}

/* Draws two sprites of the picture loaded under key 0xB.
   File 2 only. */
void func_0054F3D0(void) {
    s32 tex;

    tex = rescache_lookup_current(0xB);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&D_00568AB0);
        Sprite2D_DrawTexRectScreen(&D_00568AC4);
    }
}

/* Runs func_0034E0C0 unless feature 0xE is on.
   File 2 only. */
void func_0054FAA0(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_0034E0C0();
    }
}

/* Returns bit n of the second unlock byte.
   File 2 only. */
s32 func_005516E0(s32 n) {
    return D_00311D55[0] & (1 << n);
}

/* Returns bit 0 of the first unlock byte.
   File 2 only. */
s32 func_00551810(void) {
    return D_00311D53[0] & 1;
}

/* Returns bit 2 of the first unlock byte.
   File 2 only. */
s32 func_00551830(void) {
    return D_00311D53[0] & 4;
}

/* Removes four draw callbacks, runs three system frames, cancels the profile fade and runs the exit step.
   File 2 only. */
void func_00552C80(void *w) {
    unregister_render_callback(func_00553420);
    unregister_render_callback(func_00554870);
    unregister_render_callback(func_00557110);
    unregister_render_callback(func_00557DC0);
    Frame_RunSystemFrames(3);
    AreaFade_ResetAndClearPause();
    func_00542F70(w);
}

/* Hides the screen's element 0x59.
   File 2 only. */
void func_0055ADA0(ListWork *w) {
    w->elems[89].visible = 0;
}

/* Shows the screen's element 0x59.
   File 2 only. */
void func_0055ADB0(ListWork *w) {
    w->elems[89].visible = 1;
}

/* Hides the choice screen's elements 0x39 to 0x5D and 0x6A.
   File 2 only. */
void func_0055ADC0(ListWork *w) {
    s32 i;
    UiElem *e = &w->choice[57];

    for (i = 57; i < 94; i++, e++) {
        e->visible = 0;
    }
    w->choice[106].visible = 0;
}

/* Hides the choice screen's element 0x54.
   File 2 only. */
void func_0055AF40(ListWork *w) {
    w->choice[84].visible = 0;
}

/* Clears palette entry 0 and the 0xAD00-byte work area at D_0031381C, and keeps the area's address.
   File 2 only. */
void func_0055BAE0(void) {
    u8 *work;

    set_background_colour(0);
    work = D_0031381C[0];
    memset(work, 0, 0xAD00);
    D_0024B080 = (s32)work;
}

/* Stops stream channel 0 in the way the music's state asks for, then runs Movie_Destroy.
   File 2 only. */
void func_0055C2F0(void) {
    s32 state = D_0024B084;

    if (state == 2) {
        stop_stream_channel(0);
    } else if (state != 0) {
        D_0024B084 = 0;
        stop_stream_channel_after_backend_noop(0);
    }
    Movie_Destroy();
}

/* Drops the title menu's work, stops the three stream channels and loads font 6.
   File 2 only. */
void func_0055F720(void) {
    D_0024B08C = 0;
    stop_three_stream_channels();
    load_font_and_start_text_list(6);
}

/* Draws n boxes (the items' places) shaded with four corner colours.
   File 2 only. */
void draw_shaded_boxes(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
#ifndef VERSION_F2_PAL
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;
#endif

#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
#endif
#ifdef VERSION_F2_PAL
        b.r[0] = t->x;
        b.r[1] = t->y;
        b.r[2] = b.r[0] + t->w;
        b.r[3] = b.r[1] + t->h;
        b.c[0] = c0;
        b.c[1] = c1;
        b.c[2] = c2;
        b.c[3] = c3;
#else
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
#endif
        Sprite2D_DrawGradientRect(&b);
    }
}

/* File 2's take on File 1's title menu drawing (collection_f1.c func_0054BFF0): fonts D_0056A160, textures from
   the demo work's list at 0x20, entry 0x3B left out, and bilinear filtering (state 0x63) only for pictures
   drawn at their own width (the id ranges the test names can never all hold).
   File 2 only. */
void func_0054BFF0(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
#ifndef VERSION_F2_PAL     /* match: PAL's compiler keeps the corners' addresses itself */
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;
#endif

    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
#endif
        if (t->kind == 0) {
            f = &D_0056A160[t->id];
            sp = &s;
            if (t->id == 0x3B) {
                continue;
            }
            tex = ((MenuWork2 *)D_0024B08C)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            if (t->w != f->w && t->id < 3 && t->id > 5 && t->id < 0x17 && t->id > 0x1D) {
                flSetRenderState(0x63, 0);
            } else {
                flSetRenderState(0x63, 0x10000);
            }
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
        } else {
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* File 2's draw_collection_layout_sprites: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes
   drawn by draw_filled_rectangle (kind 2), then bilinear filtering back on.
   File 2 only. */
void func_0054BDB0(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
#ifndef VERSION_F2_PAL     /* match: PAL's compiler keeps the corners' addresses itself */
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;
#endif

#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
#endif
        switch (t->kind) {
        case 0:
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                break;
            }
            set_blend_mode(4, 5);
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
            break;
        case 1:
            set_blend_mode(4, 5);
            flSetRenderState(0x6C, 0);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            Sprite2D_DrawRectScreen(&b);
            break;
        case 2:
            set_blend_mode(4, 1);
            flSetRenderState(0x6C, 1);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            draw_filled_rectangle(&b, -16);
            break;
        }
    }
    flSetRenderState(0x63, 0x10000);
}

/* func_0054BDB0 with the font's texture ids as given (not from 0x2600).
   File 2 only. */
void func_0054C050(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
#ifndef VERSION_F2_PAL     /* match: PAL's compiler keeps the corners' addresses itself */
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;
#endif

#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
#endif
        switch (t->kind) {
        case 0:
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex);
            if (tex == 0) {
                break;
            }
            set_blend_mode(4, 5);
            flSetRenderState(0x6C, 0);
            flSetRenderState(0x63, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
            break;
        case 1:
            set_blend_mode(4, 5);
            flSetRenderState(0x6C, 0);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            Sprite2D_DrawRectScreen(&b);
            break;
        case 2:
            set_blend_mode(4, 1);
            flSetRenderState(0x6C, 1);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            draw_filled_rectangle(&b, -16);
            break;
        }
    }
    flSetRenderState(0x63, 0x10000);
}
