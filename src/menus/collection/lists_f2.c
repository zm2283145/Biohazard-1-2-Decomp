// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > lists_f2.c */
/* DEMO.BIN, File 2 only: helpers of its list screens (from 0x551FC0 on): picked lists, unlock files, saved
   options and music. */
#include "common.h"
#include "menu_ver.h"

/* The records list's button for the next page: the US and PAL builds use the confirm button. */
#if defined(MENU_BUTTONS_WEST)
#define RECORDS_NEXT PAD_OK
#else
#define RECORDS_NEXT PAD_THIRD
#endif
#include "collection.h"
#include "demopages.h"
#include "demoui.h"
#include "game.h"
#include "collection_f2.h"
#include "options.h"
#include "thing.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "src/menus/collection/f2_lists_decls.h"
#include "sdk/sif.h"
#include "libc/string_4.h"
#include "partner_ai_file2.h"
#include "cri/eeKernel_3.h"

/* Each of eight rows' ids picked so far. */
typedef struct {
    u8 unk0[0x8740];
    s32 list[8][0x20];      /* 0x8740 */
    s32 count[8];           /* 0x8B40 */
} PickWork;

typedef struct {
    u8 unk0[4];
    void *unk4;
    s8 step;                /* 0x8 */
    u8 unk9[0xC - 9];
    u16 held;               /* 0xC: the pad */
    u16 pressed;            /* 0xE */
    u16 nav;                /* 0x10: pressed or repeating */
    u8 unk12[0x14 - 0x12];
    s32 wait;               /* 0x14 */
    u8 unk18[0x24 - 0x18];
    s32 wait2;              /* 0x24 */
    u8 unk28[0x8F8 - 0x28];
    u8 unk8F8[0x871C - 0x8F8];  /* 0x8F8 */
    s32 unk871C;            /* 0x871C */
    s32 unk8720;            /* 0x8720 */
    u8 unk8724[0xAD00 - 0x8724];
} ScreenWork;                /* 0xAD00 */

extern ScreenWork *D_0024B080;
extern u8 gSystemSave[];         /* the system save */
void func_0054BDB0(void *items, void *font, s32 n, u32 color);
UiDef D_00569AC0[5] = {
    { 21, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 27, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 27, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 20, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
UiDef D_00569B30[2] = {
    { 27, 4, 0, 0, 160, 76, 106, 18, 0, 208, 96, 18 },
    { 27, 4, 0, 0, 160, 76, 106, 18, 0, 226, 96, 18 },
};

ProfileLine D_00568C20[5] = {
    { 64, 276, 36 },
    { 224, 291, 20 },
    { 64, 313, 20 },
    { 64, 333, 20 },
    { 64, 353, 20 },
};

char D_0056C1B0[24] = "\nR020 \203`\203\205\201[\203g\203\212\203A\203\213";

char D_0056C1C8[] = "\nR040 \223\256\225\250\211\200";    /* Zoo */

char D_0056C1D8[] = "\nR010 \222n\211\272\223S";    /* Subway */

char D_0056C1E8[] = "\nR026 \224p\225a\211@";    /* Abandoned hospital */

char D_0056C1F8[] = "\nR015 \214x\216@\217\220";    /* Police station */

char D_0056C208[] = "\nR006 \222n\227\213\214\264";    /* Minefield */

char D_0056C220[32] = "\nR030 \203U\203R\203\211\203b\203V\203\205\202P";

char D_0056C240[32] = "\nR029 \203U\203R\203\211\203b\203V\203\205\202Q";

char D_0056C260[32] = "\nR027 \203U\203R\203\211\203b\203V\203\205\202R";

char D_0056C280[32] = "\nR021 \203{\203X\203\211\203b\203V\203\205\202P";

char D_0056C2A0[32] = "\nR022 \203{\203X\203\211\203b\203V\203\205\202Q";

char D_0056C2C0[32] = "\nR023 \203{\203X\203\211\203b\203V\203\205\202R";

char *D_00568C40[12] = {
    (char *)D_0056C1B0, (char *)D_0056C1C8, (char *)D_0056C1D8, (char *)D_0056C1E8, (char *)D_0056C1F8,
    (char *)D_0056C208, (char *)D_0056C220, (char *)D_0056C240, (char *)D_0056C260, (char *)D_0056C280,
    (char *)D_0056C2A0, (char *)D_0056C2C0,
};

UiDef D_00568DB0[63] = {
    { 0, 0, 0, 0, 32, 404, 128, 24, 0, 416, 128, 24 },
    { 0, 0, 0, 0, 200, 404, 72, 24, 0, 488, 72, 24 },
    { 0, 0, 0, 0, 296, 404, 144, 24, 0, 368, 144, 24 },
    { 0, 0, 0, 0, 464, 404, 144, 24, 0, 392, 144, 24 },
    { 0, 0, 0, 0, 58, 264, 32, 32, 64, 192, 32, 32 },
    { 0, 0, 0, 0, 58, 360, 32, 32, 64, 256, 32, 32 },
    { 0, 0, 0, 0, 558, 264, 32, 32, 96, 192, 32, 32 },
    { 0, 0, 0, 0, 558, 360, 32, 32, 96, 256, 32, 32 },
    { 0, 0, 0, 0, 90, 275, 468, 106, 72, 224, 32, 32 },
    { 0, 0, 0, 0, 58, 296, 32, 64, 64, 216, 32, 32 },
    { 0, 0, 1, 0, 558, 296, 32, 64, 64, 216, 32, 32 },
    { 0, 0, 0, 0, 58, 264, 32, 32, 0, 192, 32, 32 },
    { 0, 0, 0, 0, 58, 360, 32, 32, 0, 256, 32, 32 },
    { 0, 0, 0, 0, 558, 264, 32, 32, 32, 192, 32, 32 },
    { 0, 0, 0, 0, 558, 360, 32, 32, 32, 256, 32, 32 },
    { 0, 0, 0, 0, 90, 264, 468, 32, 24, 192, 16, 32 },
    { 0, 0, 0, 1, 90, 360, 468, 32, 24, 192, 16, 32 },
    { 0, 0, 0, 1, 58, 296, 32, 32, 0, 224, 32, 32 },
    { 0, 0, 0, 1, 58, 328, 32, 32, 0, 224, 32, 32 },
    { 0, 0, 0, 1, 558, 296, 32, 32, 32, 224, 32, 32 },
    { 0, 0, 0, 1, 558, 328, 32, 32, 32, 224, 32, 32 },
    { 0, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 0, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 128, 404, 120, 24, 0, 0, 120, 24 },
    { 0, 0, 0, 0, 290, 404, 112, 24, 0, 320, 112, 24 },
    { 0, 0, 0, 0, 560, 136, 24, 24, 224, 418, 24, 24 },
    { 0, 0, 0, 0, 560, 348, 24, 24, 224, 488, 24, 24 },
    { 0, 0, 0, 0, 560, 160, 24, 188, 224, 442, 24, 46 },
    { 0, 0, 0, 0, 566, 154, 16, 64, 208, 448, 16, 64 },
    { 0, 0, 0, 0, 32, 48, 32, 32, 64, 192, 32, 32 },
    { 0, 0, 0, 0, 32, 368, 32, 32, 64, 246, 32, 32 },
    { 0, 0, 0, 0, 576, 48, 32, 32, 96, 192, 32, 32 },
    { 0, 0, 0, 0, 576, 368, 32, 32, 96, 256, 32, 32 },
    { 0, 0, 0, 0, 40, 80, 560, 292, 74, 224, 16, 32 },
    { 0, 0, 0, 0, 64, 48, 512, 32, 88, 192, 16, 32 },
    { 0, 0, 0, 0, 64, 360, 512, 32, 88, 192, 16, 32 },
    { 0, 0, 0, 0, 32, 48, 32, 32, 0, 192, 32, 32 },
    { 0, 0, 0, 0, 32, 368, 32, 32, 0, 256, 32, 32 },
    { 0, 0, 0, 0, 576, 48, 32, 32, 32, 192, 32, 32 },
    { 0, 0, 0, 0, 576, 368, 32, 32, 32, 256, 32, 32 },
    { 0, 0, 0, 0, 32, 80, 32, 288, 0, 224, 32, 16 },
    { 0, 0, 1, 0, 576, 80, 32, 288, 0, 224, 32, 16 },
    { 0, 0, 0, 0, 64, 48, 512, 32, 24, 192, 16, 32 },
    { 0, 0, 0, 1, 64, 368, 512, 32, 24, 192, 16, 32 },
    { 0, 0, 0, 0, 56, 72, 152, 24, 0, 0, 152, 24 },
    { 0, 0, 0, 0, 56, 72, 256, 24, 0, 24, 256, 24 },
    { 0, 0, 0, 0, 56, 72, 144, 24, 0, 48, 144, 24 },
    { 0, 0, 0, 0, 56, 72, 152, 24, 0, 72, 152, 24 },
    { 0, 0, 0, 0, 56, 72, 248, 24, 0, 96, 248, 24 },
    { 0, 0, 0, 0, 56, 102, 528, 32, 128, 464, 16, 16 },
    { 0, 0, 0, 0, 64, 108, 190, 24, 0, 122, 190, 24 },
    { 0, 0, 0, 0, 372, 66, 56, 16, 0, 144, 56, 16 },
    { 0, 0, 0, 0, 426, 66, 48, 16, 64, 144, 48, 16 },
    { 0, 0, 0, 0, 460, 66, 40, 16, 128, 144, 40, 16 },
    { 0, 0, 0, 0, 506, 66, 64, 16, 192, 144, 64, 16 },
    { 0, 0, 0, 0, 372, 82, 56, 16, 0, 160, 56, 16 },
    { 0, 0, 0, 0, 426, 82, 64, 16, 64, 160, 64, 16 },
    { 0, 0, 0, 0, 480, 82, 48, 16, 128, 160, 48, 16 },
    { 0, 0, 0, 0, 534, 82, 56, 16, 192, 160, 56, 16 },
    { 0, 0, 0, 0, 319, 66, 48, 32, 128, 432, 48, 32 },
    { 0, 0, 0, 0, 450, 404, 72, 24, 0, 464, 72, 24 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

UiDef D_00569B90[31] = {
    { 2, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 0, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 0, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0x17, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 0x19, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 0x0A, 0, 0, 0, 88, 112, 192, 32, 0, 0, 192, 32 },
    { 0x0A, 0, 0, 0, 88, 112, 192, 32, 0, 32, 192, 32 },
    { 0x0B, 0, 0, 0, 63, 180, 242, 24, 0, 0, 32, 32 },
    { 0x18, 0, 0, 0, 56, 176, 256, 32, 0, 224, 256, 32 },
    { 0x18, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 0x18, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 0x19, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 0x0A, 0, 0, 0, 104, 112, 160, 32, 0, 64, 160, 32 },
    { 0x0A, 0, 0, 0, 104, 108, 160, 32, 0, 92, 160, 32 },
    { 0x18, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 0x18, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 0x18, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 0x18, 0, 0, 0, 56, 272, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 280, 256, 32, 0, 0, 256, 32 },
    { 0x18, 0, 0, 0, 56, 320, 256, 32, 0, 192, 256, 32 },
    { 0x18, 0, 0, 0, 56, 328, 256, 32, 0, 0, 256, 32 },
    { 0x0A, 0, 0, 0, 118, 112, 132, 32, 0, 128, 132, 32 },
    { 0x0A, 0, 0, 0, 118, 112, 132, 32, 0, 160, 132, 32 },
    { 0x0A, 0, 0, 0, 110, 112, 148, 32, 0, 192, 148, 32 },
    { 0x0A, 0, 0, 0, 110, 112, 148, 32, 0, 224, 148, 32 },
};

UiDef D_00569E00[2] = {
    { 0x16, 0, 0, 0, 0, 0, 70, 128, 64, 0, 64, 128 },
    { 0x16, 0, 0, 0, 0, 0, 70, 128, 0, 0, 64, 128 },
};

s16 D_00569F70[12][2] = {
    { 75, 106 },
    { 147, 106 },
    { 219, 106 },
    { 291, 106 },
    { 363, 106 },
    { 435, 106 },
    { 507, 106 },
    { 579, 106 },
    { 675, 106 },
    { 675, 106 },
    { 0, 0 },
    { 0, 0 },
};

u8 D_0056A4C0[96] = {
    0x3B, 0, 0, 0, 0, 0, 0, 0, 0x80, 2, 0xC0, 1, 3, 0, 0, 0, 0, 0, 0x20, 0, 0x90, 0, 0x38, 0, 4, 0, 0, 0, 0x90, 0,
    0x20, 0, 0x30, 0, 0x38, 0, 5, 0, 0, 0, 0xC0, 0, 0x20, 0, 0, 1, 0x38, 0, 4, 0, 0, 1, 0xC0, 1, 0x20, 0, 0x30, 0,
    0x38, 0, 3, 0, 0, 0, 0xF0, 1, 0x20, 0, 0x90, 0, 0x38, 0, 0, 0, 1, 0, 0xF0, 1, 0x20, 0, 0x90, 0, 0x38, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s16 D_0056A560[8] = {
    50, 122, 162, 202, 242, 282, 322, 362,
};

s16 D_0056A5B0[16] = {
    50, 112, 152, 192, 232, 272, 312, 352, 392, 0, 0, 0,
    0, 0, 0, 0,
};

TextSpan D_0056A5D0[21] = {
    { 157, 92, 148 },
    { 21, 132, 148 },
    { 67, 196, 112 },
    { 93, 260, 148 },
    { 165, 292, 148 },
    { 333, 92, 148 },
    { 477, 132, 148 },
    { 461, 164, 112 },
    { 397, 196, 112 },
    { 521, 196, 112 },
    { 461, 228, 112 },
    { 397, 260, 148 },
    { 325, 292, 148 },
    { 208, 50, 146 },
    { 272, 336, 146 },
    { 352, 336, 146 },
    { 208, 368, 146 },
    { 396, 368, 146 },
    { 392, 368, 146 },
    { 130, 414, 146 },
    { 320, 414, 146 },
};

MenuText D_0056A650[52] = {
    { 59, 0, 0, 0, 0, 640, 448 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 0, 1, 0, 0, 88, 640, 208 },
    { 0, 1, 0, 248, 330, 144, 32 },
    { 0, 1, 0, 192, 362, 256, 32 },
    { 37, 0, 0, 112, 416, 16, 16 },
    { 53, 0, 0, 272, 416, 40, 16 },
    { 20, 0, 0, 248, 338, 16, 16 },
    { 21, 0, 0, 376, 338, 16, 16 },
    { 20, 0, 0, 376, 370, 16, 16 },
    { 21, 0, 0, 432, 370, 16, 16 },
    { 1, 0, 0, 224, 124, 192, 128 },
    { 55, 0, 0, 176, 120, 296, 158 },
    { 0, 1, 0, 157, 92, 148, 24 },
    { 0, 1, 0, 21, 132, 148, 24 },
    { 0, 1, 0, 67, 196, 112, 24 },
    { 0, 1, 0, 93, 260, 148, 24 },
    { 0, 1, 0, 165, 292, 148, 24 },
    { 0, 1, 0, 333, 92, 148, 24 },
    { 0, 1, 0, 477, 132, 148, 24 },
    { 0, 1, 0, 461, 164, 112, 24 },
    { 0, 1, 0, 397, 196, 112, 24 },
    { 0, 1, 0, 521, 196, 112, 24 },
    { 0, 1, 0, 461, 228, 112, 24 },
    { 0, 1, 0, 397, 260, 148, 24 },
    { 0, 1, 0, 325, 292, 148, 24 },
    { 6, 0, 0, 152, 88, 160, 40 },
    { 6, 0, 0, 16, 128, 160, 40 },
    { 14, 0, 0, 64, 192, 120, 32 },
    { 6, 0, 0, 88, 256, 160, 40 },
    { 6, 0, 0, 160, 288, 160, 40 },
    { 6, 0, 1, 328, 88, 160, 40 },
    { 6, 0, 1, 472, 128, 160, 40 },
    { 14, 0, 0, 456, 160, 120, 32 },
    { 14, 0, 0, 392, 192, 120, 32 },
    { 14, 0, 0, 516, 192, 120, 32 },
    { 14, 0, 0, 456, 224, 120, 32 },
    { 6, 0, 1, 392, 256, 160, 40 },
    { 6, 0, 1, 320, 288, 160, 40 },
    { 7, 0, 0, 28, 156, 20, 16 },
    { 8, 0, 0, 100, 284, 20, 16 },
    { 9, 0, 0, 600, 156, 20, 16 },
    { 10, 0, 0, 520, 284, 20, 16 },
    { 11, 0, 0, 166, 316, 60, 16 },
    { 12, 0, 0, 424, 316, 50, 16 },
    { 51, 0, 0, 164, 116, 20, 16 },
    { 52, 0, 0, 456, 116, 20, 16 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

u32 D_0056A8C0[8] = {
    0x80000080U, 0x80800000U, 0x80008000U, 0x80008080U, 0x80808000U, 0x80800080U, 0x00000000U, 0x00000000U,
};

u8 D_0056AB10[272] = {
    59, 0, 0, 0, 0, 0, 0, 0, 128, 2, 192, 1,
    3, 0, 0, 0, 0, 0, 32, 0, 144, 0, 56, 0,
    4, 0, 0, 0, 144, 0, 32, 0, 48, 0, 56, 0,
    5, 0, 0, 0, 192, 0, 32, 0, 0, 1, 56, 0,
    4, 0, 0, 1, 192, 1, 32, 0, 48, 0, 56, 0,
    3, 0, 0, 0, 240, 1, 32, 0, 144, 0, 56, 0,
    0, 0, 1, 0, 0, 0, 88, 0, 128, 2, 208, 0,
    0, 0, 1, 0, 88, 1, 128, 0, 104, 0, 32, 0,
    0, 0, 1, 0, 184, 0, 128, 0, 104, 0, 32, 0,
    0, 0, 1, 0, 124, 0, 176, 0, 188, 0, 32, 0,
    0, 0, 1, 0, 124, 0, 224, 0, 188, 0, 32, 0,
    20, 0, 0, 0, 72, 1, 136, 0, 16, 0, 16, 0,
    21, 0, 0, 0, 192, 1, 136, 0, 16, 0, 16, 0,
    13, 0, 0, 0, 112, 1, 200, 0, 8, 0, 8, 0,
    13, 0, 0, 0, 128, 1, 196, 0, 8, 0, 12, 0,
    13, 0, 0, 0, 144, 1, 192, 0, 8, 0, 16, 0,
    13, 0, 0, 0, 160, 1, 188, 0, 8, 0, 20, 0,
    13, 0, 0, 0, 176, 1, 184, 0, 8, 0, 24, 0,
    13, 0, 0, 0, 192, 1, 180, 0, 8, 0, 28, 0,
    13, 0, 0, 0, 208, 1, 176, 0, 8, 0, 32, 0,
    37, 0, 0, 0, 112, 0, 162, 1, 16, 0, 16, 0,
    53, 0, 0, 0, 16, 1, 162, 1, 40, 0, 16, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

s16 D_0056AC20[12][2] = {
    { 242, 50 },
    { 184, 134 },
    { 344, 134 },
    { 344, 134 },
    { 122, 182 },
    { 122, 230 },
    { 320, 188 },
    { 480, 188 },
    { 320, 236 },
    { 480, 236 },
    { 130, 414 },
    { 320, 414 },
};

u8 D_0056AC50[144] = {
    0x3B, 0, 0, 0, 0, 0, 0, 0, 0x80, 2, 0xC0, 1, 3, 0, 0, 0, 0, 0, 0x20, 0, 0x90, 0, 0x38, 0, 4, 0, 0, 0, 0x90, 0,
    0x20, 0, 0x30, 0, 0x38, 0, 5, 0, 0, 0, 0xC0, 0, 0x20, 0, 0, 1, 0x38, 0, 4, 0, 0, 1, 0xC0, 1, 0x20, 0, 0x30, 0,
    0x38, 0, 3, 0, 0, 0, 0xF0, 1, 0x20, 0, 0x90, 0, 0x38, 0, 0, 0, 1, 0, 0xF0, 0, 0x88, 0, 0xA0, 0, 0x20, 0, 0, 0, 1,
    0, 0xF0, 0, 0xC8, 0, 0xA0, 0, 0x20, 0, 0, 0, 1, 0, 0xC8, 0, 8, 1, 0xF0, 0, 0x20, 0, 0x14, 0, 0, 0, 0x68, 1, 0x10,
    1, 0x10, 0, 0x10, 0, 0x15, 0, 0, 0, 0xA8, 1, 0x10, 1, 0x10, 0, 0x10, 0, 0x25, 0, 0, 0, 0x10, 1, 0xA2, 1, 0x10, 0,
    0x10, 0,
};

u8 D_0056ACE0[192] = {
    0x3B, 0, 0, 0, 0, 0, 0, 0, 0x80, 2, 0xC0, 1, 3, 0, 0, 0, 0, 0, 0x20, 0, 0x90, 0, 0x38, 0, 4, 0, 0, 0,
    0x90, 0, 0x20, 0, 0x30, 0, 0x38, 0, 5, 0, 0, 0, 0xC0, 0, 0x20, 0, 0, 1, 0x38, 0, 4, 0, 0, 1, 0xC0, 1,
    0x20, 0, 0x30, 0, 0x38, 0, 3, 0, 0, 0, 0xF0, 1, 0x20, 0, 0x90, 0, 0x38, 0, 0x17, 0, 0, 0, 0x48, 0, 0x80,
    0, 0x10, 0, 0x10, 0, 0x17, 0, 0, 1, 0x28, 2, 0x80, 0, 0x10, 0, 0x10, 0, 0x19, 0, 0, 0, 0x48, 0, 0x40, 1,
    0x10, 0, 0x10, 0, 0x19, 0, 0, 1, 0x28, 2, 0x40, 1, 0x10, 0, 0x10, 0, 0x18, 0, 0, 0, 0x58, 0, 0x80, 0,
    0xD0, 1, 0x10, 0, 0x1B, 0, 0, 0, 0x48, 0, 0x90, 0, 0x10, 0, 0xB0, 0, 0x1C, 0, 0, 0, 0x28, 2, 0x90, 0,
    0x10, 0, 0xB0, 0, 0x1A, 0, 0, 0, 0x58, 0, 0x40, 1, 0xD0, 1, 0x10, 0, 0x1D, 0, 0, 0, 0x58, 0, 0x90, 0,
    0xD0, 1, 0xB0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s16 D_0056ADA0[8][2] = {
    { 266, 50 },
    { 266, 142 },
    { 266, 206 },
    { 212, 270 },
    { 380, 270 },
    { 388, 270 },
    { 290, 414 },
    { 0, 0 },
};

s16 D_0056B010[4][2] = {
    { 254, 50 },
    { 276, 142 },
    { 300, 142 },
    { 290, 414 },
};

u8 D_0056B020[72] = {
    59, 0, 0, 0, 0, 0, 0, 0, 128, 2, 192, 1,
    3, 0, 0, 0, 0, 0, 32, 0, 144, 0, 56, 0,
    4, 0, 0, 0, 144, 0, 32, 0, 48, 0, 56, 0,
    5, 0, 0, 0, 192, 0, 32, 0, 0, 1, 56, 0,
    4, 0, 0, 1, 192, 1, 32, 0, 48, 0, 56, 0,
    3, 0, 0, 0, 240, 1, 32, 0, 144, 0, 56, 0,
};

u8 D_0056B068[12] = {
    0, 0, 1, 0, 0xDC, 0, 0x88, 0, 0xC8, 0, 0x20, 0,
};

u8 D_0056B080[160] = {
    0x15, 0, 0, 0, 0x88, 1, 0x90, 0, 0x10, 0, 0x10, 0, 0x25, 0, 0, 0, 0x10, 1, 0xA2, 1, 0x10, 0, 0x10, 0, 0x17, 0, 0,
    0, 0x60, 0, 0xC4, 0, 0x10, 0, 0x10, 0, 0x17, 0, 0, 1, 0x10, 2, 0xC4, 0, 0x10, 0, 0x10, 0, 0x19, 0, 0, 0, 0x60, 0,
    0x14, 1, 0x10, 0, 0x10, 0, 0x19, 0, 0, 1, 0x10, 2, 0x14, 1, 0x10, 0, 0x10, 0, 0x18, 0, 0, 0, 0x70, 0, 0xC4, 0,
    0xA0, 1, 0x10, 0, 0x1B, 0, 0, 0, 0x60, 0, 0xD4, 0, 0x10, 0, 0x40, 0, 0x1C, 0, 0, 0, 0x10, 2, 0xD4, 0, 0x10, 0,
    0x40, 0, 0x1A, 0, 0, 0, 0x70, 0, 0x14, 1, 0xA0, 1, 0x10, 0, 0x1D, 0, 0, 0, 0x70, 0, 0xD4, 0, 0xA0, 1, 0x40, 0, 0,
    0, 0, 0, 0x98, 0, 0x63, 0, 0x0A, 1, 0x63, 0, 0x7C, 1, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s16 D_0056B120[4][2] = {
    { 99, 99 },
    { 213, 99 },
    { 327, 99 },
    { 441, 99 },
};

s16 D_0056B130[8][2] = {
    { 242, 50 },
    { 192, 182 },
    { 192, 222 },
    { 164, 260 },
    { 228, 412 },
    { 386, 412 },
    { 292, 414 },
    { 0, 0 },
};

u32 D_0056B150[8] = {
    0x019C0050U, 0x019C012CU, 0x019C01F4U, 0x00000000U, 0x003200E0U, 0x003200DAU, 0x003200C2U, 0x00000000U,
};

u32 D_0056B2A0[48] = {
    0x00000028U, 0x00600096U, 0x00180068U, 0x00000028U, 0x00600108U, 0x00180068U, 0x00000028U, 0x0060017AU,
    0x00180068U, 0x00000028U, 0x006001ECU, 0x00180068U, 0x00010000U, 0x00610025U, 0x00140064U, 0x00010000U,
    0x00610097U, 0x00140064U, 0x00010000U, 0x00610109U, 0x00140064U, 0x00010000U, 0x0061017BU, 0x00140064U,
    0x00010000U, 0x006101EDU, 0x00140064U, 0x00000030U, 0x0060003EU, 0x00180034U, 0x0000002EU, 0x00600095U,
    0x00180060U, 0x0000002FU, 0x00600116U, 0x0018004FU, 0x0000002DU, 0x0060017DU, 0x00180060U, 0x00000031U,
    0x006001E6U, 0x0018007BU, 0x00000032U, 0x019E00C0U, 0x00100024U, 0x00000025U, 0x019E0170U, 0x00100012U,
};

u32 D_0056B360[56] = {
    0x00000029U, 0x00880248U, 0x00100010U, 0x0000002AU, 0x00980248U, 0x00D80010U, 0x0000002BU, 0x01700248U,
    0x00100010U, 0x0000002CU, 0x0099024CU, 0x00100008U, 0x0000003CU, 0x009800C0U, 0x00200102U, 0x0000003DU,
    0x00C800C0U, 0x00200102U, 0x0000003EU, 0x00F800C0U, 0x00200102U, 0x0000003FU, 0x012800C0U, 0x00200102U,
    0x00000040U, 0x015800C0U, 0x00200102U, 0x00000041U, 0x016A00C0U, 0x00200102U, 0x00000028U, 0x00600061U,
    0x00180068U, 0x00000028U, 0x006000D3U, 0x00180068U, 0x00000028U, 0x00600145U, 0x00180068U, 0x00000028U,
    0x006001B7U, 0x00180068U, 0x00010000U, 0x00610062U, 0x00140064U, 0x00010000U, 0x006100D4U, 0x00140064U,
    0x00010000U, 0x00610146U, 0x00140064U, 0x00010000U, 0x006101B8U, 0x00140064U, 0x00000000U, 0x00000000U,
};

u32 D_0056B560[12] = {
    0x00000026U, 0x01A00070U, 0x00100012U, 0x00000029U, 0x00880248U, 0x00100010U, 0x0000002AU, 0x00980248U,
    0x00880010U, 0x0000002BU, 0x01200248U, 0x00100010U,
};

u32 D_0056B590[4] = {
    0x0000002CU, 0x0099024CU, 0x00100008U, 0x00000000U,
};

u32 D_0056B5A0[36] = {
    0x00000002U, 0x00000007U, 0x0000000BU, 0x00000013U, 0x00000017U, 0x00000019U, 0x00000020U, 0x00000022U,
    0x0000002CU, 0x00000034U, 0x00000039U, 0x0000003AU, 0x0000003CU, 0x00000041U, 0x00000045U, 0x0000004AU,
    0x00000052U, 0x00000059U, 0x0000005BU, 0x0000005EU, 0x00000067U, 0x00000071U, 0x00000076U, 0x00000077U,
    0x0000007CU, 0x00000084U, 0x0000008AU, 0x0000008BU, 0x0000008CU, 0x00000091U, 0x00000092U, 0x00000093U,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0056B630[36] = {
    0x00000004U, 0x00000008U, 0x0000000CU, 0x00000010U, 0x00000014U, 0x0000001AU, 0x0000001DU, 0x00000021U,
    0x00000029U, 0x00000031U, 0x00000033U, 0x00000035U, 0x0000003FU, 0x0000004BU, 0x0000004CU, 0x0000004FU,
    0x00000054U, 0x00000057U, 0x0000005CU, 0x00000060U, 0x00000064U, 0x00000069U, 0x00000073U, 0x00000074U,
    0x00000079U, 0x0000007FU, 0x00000083U, 0x00000088U, 0x0000008EU, 0x00000095U, 0x00000099U, 0x0000009CU,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0056B6C0[36] = {
    0x00000001U, 0x00000006U, 0x0000000EU, 0x00000011U, 0x00000016U, 0x0000001CU, 0x0000001FU, 0x00000027U,
    0x0000002BU, 0x0000002FU, 0x00000038U, 0x0000003BU, 0x0000003DU, 0x00000044U, 0x00000048U, 0x00000049U,
    0x00000051U, 0x00000058U, 0x00000061U, 0x00000063U, 0x00000066U, 0x0000006BU, 0x0000006EU, 0x00000072U,
    0x0000007BU, 0x0000007DU, 0x00000081U, 0x00000085U, 0x00000090U, 0x00000094U, 0x00000098U, 0x0000009FU,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0056B750[36] = {
    0x00000003U, 0x0000000AU, 0x0000000DU, 0x00000012U, 0x00000018U, 0x0000001BU, 0x00000024U, 0x00000025U,
    0x00000028U, 0x0000002DU, 0x0000002EU, 0x00000036U, 0x0000003EU, 0x00000042U, 0x00000043U, 0x00000046U,
    0x00000053U, 0x00000056U, 0x0000005DU, 0x00000062U, 0x00000068U, 0x0000006DU, 0x0000006FU, 0x00000075U,
    0x00000078U, 0x0000007EU, 0x00000080U, 0x00000082U, 0x0000008DU, 0x00000096U, 0x0000009AU, 0x0000009BU,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0056B7E0[36] = {
    0x00000000U, 0x00000005U, 0x00000009U, 0x0000000FU, 0x00000015U, 0x0000001EU, 0x00000023U, 0x00000026U,
    0x0000002AU, 0x00000030U, 0x00000032U, 0x00000037U, 0x00000040U, 0x00000047U, 0x0000004DU, 0x0000004EU,
    0x00000050U, 0x00000055U, 0x0000005AU, 0x0000005FU, 0x00000065U, 0x0000006AU, 0x0000006CU, 0x00000070U,
    0x0000007AU, 0x00000086U, 0x00000087U, 0x00000089U, 0x0000008FU, 0x00000097U, 0x0000009DU, 0x0000009EU,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

s32 *D_0056B870[8] = {
    NULL, (s32 *)D_0056B5A0, (s32 *)D_0056B630, (s32 *)D_0056B750, (s32 *)D_0056B6C0, (s32 *)D_0056B7E0, NULL, NULL,
};

char D_0056C360[16] = {
    32, 0, 0, 0, 0, 0, 0, 0, 37, 51, 100, -127, -109, 0, 0, 0,
};

char D_0056C6C0[48] = {
    37, 115, 47, 37, 115, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 0, 99, 100, 114, 111, 109, 48, 58, 92, 83, 76, 80, 77, 95,
    54, 53, 54, 46, 57, 50, 59, 49, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 0,
};

char D_0056CA10[16] = {
    37, 115, 0, 0, 0, 0, 0, 0, 37, 52, 100, 37, 115, 0, 0, 0,
};

/* Sets element e up from picture d, kept as its starting place too. Static in the original (its callers keep
   registers over it); the callers still in asm reach it at its address.
   File 2 only. */
static void func_005518F0(UiElem *e, const UiDef *d, u32 color) {
    e->page = d->page;
    e->b = d->b;
    e->c = d->c;
    e->d = d->d;
    e->x = d->x;
    e->y = d->y;
    e->w = d->w;
    e->h = d->h;
    e->u0 = d->u0;
    e->v0 = d->v0;
    e->u1 = d->u1;
    e->v1 = d->v1;
    e->bx = e->x;
    e->by = e->y;
    e->bw = e->w;
    e->bh = e->h;
    e->color = color;
}
void copy_options_from_screen(void);
void draw_install_prompt(void);
void draw_install_progress(void);

s32 load_event_list(u8 *p);
void load_select_pictures(s32 a, void *p, s32 n);

/* Returns the masked word of bit n of a flag array: non-zero when the bit is set. Static in the original:
   build_extra_item_lists keeps values in registers over it.
   File 2 only. */
static u32 CollectionFlagsD_Test(s32 n) {
    u32 w = D_00311D58[n / 32];

    return w & (1 << (n % 32));
}

/* Makes the screen's work (0xAD00 bytes, 64-byte aligned past the loaded file), with task's pointer
   and two saved values, and starts its textures.
   File 2 only. */
void func_00551840(void *task) {
    u8 *p;

    set_background_colour(0);
    p = D_0031381C[0];
    p += load_event_list(p);
    p = (u8 *)(((u32)p + 0x3F) & ~0x3F);
    memset(p, 0, sizeof(ScreenWork));
    D_0024B080 = (ScreenWork *)p;
    ((ScreenWork *)p)->unk4 = task;
    load_select_pictures(0, ((ScreenWork *)p)->unk8F8, 0x23);
    ((ScreenWork *)p)->unk871C = D_0030809A[0];
    ((ScreenWork *)p)->unk8720 = D_00308071[0];
    set_current_asset_registry_key(0x4200);
}


static void func_00552160(PickWork *w);
static void build_row_entry_lists(SelectWork *s);
void build_extra_item_lists(SelectWork *s);

extern u8 D_00312758[];             /* per player (0x964 apart): the entries' opened bits */
/* A row's records (0x964 bytes): sixteen blocks of 0x90 bytes. */
typedef union {
    u16 v[0x48];
    struct {
        u16 unk0[0x14];
        u16 entry[13][4];   /* 0x28 */
    } e;
} RecordBlock;

typedef struct {
    RecordBlock block[16];
    u8 unk900[0x964 - 0x900];
} FlagsRecordRow;

extern FlagsRecordRow D_00311E20[];

/* Bit `bit` of row `row` of a bit table (0x964 bytes a row). Static in the original, as the three after it: only the
   set-up below calls them, and it keeps values in registers over the calls.
   File 2 only. */
static s32 func_00551690(s32 row, s32 bit) {
    u32 w = ((u32 (*)[0x259])D_00312758)[row][bit >> 5];

    return w & (1 << (bit % 32));
}

/* Returns the masked word of bit n of a row of the third flag table: non-zero when the bit is set.
   File 2 only. */
static u32 CollectionFlagsC_Test(s32 row, s32 n) {
    u32 w = D_00311D80[row][n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Returns a halfword from a record, picked by row, block, entry and index.
   File 2 only. */
static s32 CollectionRecord_GetEntryValue(s32 row, s32 block, s32 i, s32 k) {
    return D_00311E20[row].block[block].e.entry[i][k];
}

/* Returns a value from a record, picked by row, block and index.
   File 2 only. */
static s32 CollectionRecord_GetValue(s32 row, s32 block, s32 i) {
    return D_00311E20[row].block[block].v[i];
}

/* Sets the select screen up: clears the picks in gBootInfo, reads three unlock bits, builds the pick, costume and
   item lists, sets the screen's elements up from their tables, and lists the twelve scenarios the save has opened
   with their scores, items and item scroll bars. File 2's build_select_lists. It sits before the list builders it
   calls, as in the original (it sets their argument again after each call).
   File 2 only. */
void func_00551980(TitleWork *w) {
    SelectWork *s;
    BootInfo *opt;
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 j;
    SelectWork *list;
    s32 k;
    s32 n;
    s32 m;
    s32 c;
    s32 v;
    f32 f;
    s32 cnt;
    /* match: file, score and count are local pointers to the place's entries (ordinary C); the original keeps
       those addresses in registers */
    s32 *file;
    SelectWork *col;
    s32 *score;
    s32 *count;

    gBootInfo.scenario = 0;
    opt = &gBootInfo;
    s = (SelectWork *)D_0024B080;
    for (i = 0; i < 4; i++) {
        opt->playerCharacter[i] = 0;
        opt->playerModel[i] = 0;
        opt->playerCostume[i] = 0;
    }
    opt->playerCount = 1;
    opt->partnerCount = 0;
    opt->extraChoice[0] = 0;
    opt->extraChoice[1] = 0;
    if (func_00551830() != 0) {
        s->f2_unk759C = 1;
    } else {
        s->f2_unk759C = 0;
    }
    if (func_00551810() == 0) {
        s->f2_unkACEC = 0;
    } else {
        s->f2_unkACEC = 1;
    }
    if (func_00551820() == 0) {
        s->f2_unkACF0 = 0;
    } else {
        s->f2_unkACF0 = 1;
    }
    func_00552160((PickWork *)s);
    build_row_entry_lists(s);
    build_extra_item_lists(s);
    e = &s->elems[35];
    d = D_00568D74;
    for (i = 12; i < 128; e++, d++, i++) {
        if (d->page == 0xFF) {
            break;
        }
        e->used = 1;
        func_005518F0(e, d, -1);
    }
    e = &s->elems[128];
    d = D_005692A0;
    for (i = 0; i < 94; e++, d++, i++) {
        if (d->page == 0xFF) {
            break;
        }
        e->used = 1;
        func_005518F0(e, d, -1);
    }
    d = D_00569AC0;
    for (i = 0; i < 4; e++, d++, i++) {
        if (d->page == 0xFF) {
            break;
        }
        e->used = 1;
        func_005518F0(e, d, -1);
    }
    e = &s->elems[234];
    /* match: the table is read through a cast from another declared type (const here; which type the original's
       declaration had is not known). With the plain UiDef type the address is not kept in a register and the
       function is 402 for 400 instructions; as a one-pass loop like its neighbours, 405 to 407 */
    d = (UiDef *)D_00569A98;
    if (d->page != 0xFF) {
        e->used = 1;
        func_005518F0(e, d, -1);
    }
    e = &s->elems[256];
    d = D_00569B90;
    for (i = 0; i < 27; e++, d++, i++) {
        if (d->page == 0xFF) {
            break;
        }
        e->used = 1;
        func_005518F0(e, d, -1);
    }
    for (i = 0; i < 35; i++) {
        s->file[i] = -1;
        s->score[i] = 0;
        s->unk1D0[i] = -1;
    }
    n = 0;
    m = 0;
    for (i = 0; i <= 11; i++, m++) {
        if (func_00551690(1, i) != 0) {
            /* match: col views place n's entries as the first column of a SelectWork moved n words on (File 1's matched
               build_select_lists reaches them the same way, through its SelectColumn view) */
            col = (SelectWork *)((s32 *)s + n);
            col->file[0] = i;
            file = &col->file[0];
            col->unk1D0[0] = func_34E4F0(i);
            col->score[0] = 0;
            score = &col->score[0];
            count = &s->itemCount[m];
            *count = 0;
            v = 0;
            for (j = 0; j < 4; j++) {
                v += CollectionRecord_GetValue(1, i, j);
            }
            if (v > 9999) {
                v = 9999;
            }
            *score = v;
            *count = 0;
            k = 0;
            /* match: the scenario's item row reached from a pointer of its own, set in the loop's first part */
            for (j = 0, list = (SelectWork *)((u8 *)s + m * 64); j < 64; j++) {
                if (CollectionFlagsC_Test(i, j) != 0) {
                    list->items[0][k] = j;
                    k++;
                    (*count)++;
                }
            }
            c = *file;
            cnt = s->itemCount[c];
            if (cnt < 13) {
                f = 0.0f;
            } else {
                f = 12.0f / (f32)*count;
            }
            if (cnt - 12 <= 0) {
                s->itemBarStep[c] = 0;
                s->itemBarHeight[col->file[0]] = 0;
            } else {
                s->itemBarHeight[c] = 200.0f * f;
                s->itemBarStep[col->file[0]] =
                    (200 - s->itemBarHeight[col->file[0]]) / (s16)(s->itemCount[col->file[0]] - 12);
                s->itemBarHeight[col->file[0]] +=
                    (s16)(200 - (s->itemBarHeight[col->file[0]]
                                 + s->itemBarStep[col->file[0]] * (s->itemCount[col->file[0]] - 12)));
            }
            n++;
        }
        s->unk83AC[i] = func_00350CE0(i) & 0xFF;
        for (j = 0; j < 8; j++) {
            if (CollectionRecord_GetEntryValue(1, i, j, 0) != 0
                    || CollectionRecord_GetEntryValue(1, i, j, 1) != 0
                    || CollectionRecord_GetEntryValue(1, i, j, 2) != 0
                    || CollectionRecord_GetEntryValue(1, i, j, 3) != 0) {
                s->unk8438[i][j] = 1;
            } else {
                s->unk8438[i][j] = 0;
            }
        }
    }
    s->files = n;
    s->cur = 0;
    m = 0;
    for (j = 0; j < 35; j++) {
        col = (SelectWork *)((s32 *)s + j);
        c = col->file[0];
        if (c != -1 && c < 12) {
            d = &D_00568C70[c];
            e = &s->elems[m];
            e->used = 1;
            if (m == 0) {
                func_005518F0(e, d, -1);
            } else {
                func_005518F0(e, d, 0xFF808080);
            }
            m++;
            col->shown[0] = 1;
        }
    }
}


/* The wheel screen's view of the screen work: its step direction, the ten entries' places and moves
   and each row's pick count. */

/* The sum of the eight counters at 0x8B40. Static in the original (its callers keep registers over it); the
   callers still in asm reach it at its address.
   File 2 only. */
static s32 func_00552060(u8 *w) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        sum += ((PickWork *)w)->count[i];
    }
    return sum;
}

/* Adds id to row's picked list unless it is there; full lists stay.
   File 2 only. */
static void func_005520A0(PickWork *w, s32 row, s32 id) {
    s32 i;
    s32 *p;

    p = w->list[row];
    for (i = 0; i < 32; p++, i++) {
        if (*p == id) {
            return;
        }
        if (*p == -1) {
            *p = id;
            w->count[row]++;
            return;
        }
    }
}

/* The list screen's record of what is open (as func_00552160 reads PickWork's start). */
typedef struct {
    u8 unk0[8];
    s8 step;                /* 0x0008 */
    u8 unk9[0x7598 - 9];
    s32 nOpen;              /* 0x7598 */
    s32 unk759C;
    s32 open[0x80];         /* 0x75A0 */
} UnlockWork;

/* Flag n of D_00311D40. Static, as func_005520A0: func_00552160 keeps values in registers over both.
   File 2 only. */
static u32 func_00552120(s32 n) {
    u32 w = D_00311D40[n >> 5];

    return w & (1 << (n % 32));
}

/* Empties the pick lists and, unless step 0xA with nothing, lists the opened entries. Static: rebuild_pick_lists
   keeps its mode in t4 over it.
   File 2 only. */
static void func_00552160(PickWork *w) {
    UnlockWork *u = (UnlockWork *)w;
    s32 i;
    s32 j;
    s32 n;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 32; j++) {
            w->list[0][i * 0x20 + j] = -1;   /* match: the lists indexed as one array */
        }
        w->count[i] = 0;
    }
    u->nOpen = 0;
    if (u->step != 0xA || u->unk759C != 0) {
        UnlockFile *files = D_0035A080;

        for (i = 0; i < 128; i++) {
            if (func_00552120(i) != 0) {
                n = files[i].unk2[0];            /* match: read before the stores */
                u->open[u->nOpen] = i;
                u->nOpen++;
                func_005520A0(w, n, i);
            }
        }
    }
}

/* Lists each character's costumes: 0 always, then 1 to 7 for the bits the system save's byte 8 + character has; all
   lists are first emptied, and state 10 keeps them so until f2_unk759C is set. Static in the original: the steps
   that call it keep a register over it.
   File 2 only. */
static void build_row_entry_lists(SelectWork *s) {
    s32 i;
    s32 k;
    s32 n;
    u8 bits;

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 8; k++) {
            s->costume[i][k] = -1;
        }
        s->costumes[i] = 1;
    }
    if (s->state != 10 || s->f2_unk759C != 0) {
        for (i = 0; i < 8; i++) {
            n = 0;
            s->costume[i][n++] = 0;
            bits = gSystemSave[i + 8];
            for (k = 1; k < 8; k++) {
                if (bits & (1 << (k - 1))) {
                    s->costume[i][n] = k;
                    n++;
                }
            }
            s->costumes[i] = n;
        }
    }
}

/* Fills each file's second item list: for files 1 to 11 the opened ones of its own twenty messages (from id 0xA0),
   then for files 1 to 5 every opened message of the first 160 that the file's table D_0056B870 names; and works
   out that list's scroll bar (height and step) for files 1 to 5.
   @bug: the loop that should empty the first list never moves its pointer, so only the list's first entry gets -1.
   File 2 only. */
void build_extra_item_lists(SelectWork *s) {
    s32 *out;
    s32 file;
    s32 id;
    s32 j;
    s32 *list;
    f32 f;
    s32 i;
    s32 *cnt;
    s32 *p;

    out = s->extraItems[0];
    /* match: a counted loop round this store: form proven, original spelling unknown. The store is the same every
       pass, so the compiler lifts it into a block at the function's end (where the game has it) and drops the
       empty loop. Counts of 1, 2, 3, 16, 20, 60 and 240 all give the game's code, so the count cannot be told;
       60 is one list's length. A store that moves (`*out++`, `out[i]`) or a plain statement gives no such block.
       As compiled, only the list's first entry is set. DrawCb_Reset (engine/drawing/pool.c) has a loop of the
       same kind. */
    for (i = 0; i < 60; i++) {
        *out = -1;
    }
    for (i = 0; i < 16; i++) {
        s->extraItemCount[i] = 0;
    }
    for (file = 1; file <= 11; file++) {
        out = s->extraItems[file];
        j = (file - 1) * 20 + 0xA0;     /* match: j holds the file's first id here and counts the twenties below */
        for (id = j; id < j + 20; id++) {
            if (CollectionFlagsD_Test(id)) {
                *out++ = id;
                s->extraItemCount[file]++;
            }
        }
    }
    for (file = 1; file <= 5; file++) {
        s32 *q;     /* match: this loop's own pointer; with `out` the inner locals swap registers */

        list = D_0056B870[file];
        cnt = &s->extraItemCount[file];
        q = s->extraItems[file];
        q += *cnt;
        for (j = 0; j < 8; j++) {
            s32 first = j * 20;

            for (id = first; id < first + 20; id++) {
                if (CollectionFlagsD_Test(id)) {
                    for (p = list; *p != -1; p++) {
                        if (*p == id) {
                            *q++ = id;
                            (*cnt)++;
                            break;
                        }
                    }
                }
            }
        }
    }
    for (file = 1; file <= 5; file++) {
        cnt = &s->extraItemCount[file];
        if (*cnt < 13) {
            f = 0.0f;
        } else {
            f = 12.0f / *cnt;
        }
        if (*cnt - 12 <= 0) {
            s->extraBarStep[file] = 0;
            s->extraBarHeight[file] = 0;
        } else {
            s->extraBarHeight[file] = 200.0f * f;
            s->extraBarStep[file] = (200 - s->extraBarHeight[file]) / (s16)(*cnt - 12);
            s->extraBarHeight[file] += (s16)(200 - (s->extraBarHeight[file] + s->extraBarStep[file] * (*cnt - 12)));
        }
    }
}


/* The choice screen's view of the screen work. */
typedef struct {
    u8 unk0[0xBC];
    s32 rank[0x6A];         /* 0x00BC: per entry; 6 and up hides entry 0x39 and shifts two others */
    s32 cur;                /* 0x0264 */
    u8 unk268[0x998 - 0x268];
    UiElem elems[0x80];     /* 0x0998: the screen's own */
    UiElem choice[0x6B];    /* 0x2D98: the choice screen's */
    u8 unk4BB0[0x845C - 0x4BB0];
    s16 height[0x8C];       /* 0x845C: element 0x3E's start height by rank */
    s32 unk8574;            /* 0x8574 */
} RankWork;

void rebuild_pick_lists(PickWork *w, s32 mode);
void setup_wheel_element(UiElem *e, s32 n);
void place_wheel_entries(WheelState *s, WheelListWork *w);
void move_wheel_entries(WheelState *s, WheelListWork *w);
void set_choice_picture(RankWork *w, s32 k);
void setup_choice_rank_elements(RankWork *w);
void func_00554870(void);
void func_00545A70(WheelListWork *w);
void func_0055B3B0(WheelState *s, WheelListWork *w);

/* Sends the select screen to state 8, the scenario step, at its first step. Static, as File 1's go_to_scenario_step
   is: only this file's steps call it.
   File 2 only. */
static void func_00552B50(SelectWork *w) {
    w->state = 8;
    w->sel = 0;
    w->sub = 0;
}

/* Sets a menu entry's step to 9 and clears its two counters.
   File 2 only. */
static void func_00552B70(void *w) {
    *(s8 *)((u8 *)w + 8) = 9;
    *(s8 *)((u8 *)w + 9) = 0;
    *(s8 *)((u8 *)w + 0xA) = 0;
}

/* Sets a menu entry's step to 10 and clears its two counters.
   File 2 only. */
static void func_00552B90(void *w) {
    *(s8 *)((u8 *)w + 8) = 0xA;
    *(s8 *)((u8 *)w + 9) = 0;
    *(s8 *)((u8 *)w + 0xA) = 0;
}

/* Sends the select screen to state 0xB, the mode list, at its first step. Static, as the setters beside it: only
   this file's steps call it.
   File 2 only. */
static void func_00552BB0(SelectWork *w) {
    w->state = 0xB;
    w->sel = 0;
    w->sub = 0;
}

/* Sets a menu entry's step to 12 and clears its two counters.
   File 2 only. */
static void func_00552BD0(void *w) {
    *(s8 *)((u8 *)w + 8) = 0xC;
    *(s8 *)((u8 *)w + 9) = 0;
    *(s8 *)((u8 *)w + 0xA) = 0;
}

/* Puts the actor in action 13, substate 0.
   File 2 only. */
static void func_00552BF0(void *w) {
    Thing *t = w;

    t->act[0] = 0xD;
    t->act[1] = 0;
    t->act[2] = 0;
}

/* Sends the list screen to state 0xF, at its first step. Static in the original: the character step sets its
   argument before the last store, not in the call's delay slot.
   File 2 only. */
static void func_00552C60(SelectWork *w) {
    w->state = 0xF;
    w->sel = 0;
    w->sub = 0;
}

/* Which item list the scenario step shows: 1 for the first (select step 3), 2 for the second (step 6), else 0.
   File 2 only. */
static s32 func_005533E0(SelectWork *w) {
    if (w->sel == 3) {
        return 1;
    }
    if (w->sel == 6) {
        return 2;
    }
    return 0;
}

/* Draws the scenario step (a render callback): the wheel of files, and either the picked file's description or one
   of its two item lists with their scroll bars. File 2's twin of draw_scenario_step.
   File 2 only. */
void func_00553420(void) {
    UiElem tmp;
    char buf[16];
    SelectWork *s;
    UiElem *e;
    char **lines;
    s32 mode;
    s32 file;
    s32 t;
    s32 i;
    s32 y;
    s32 c;
    s32 id;
    UiDef *d;
    s16 *x;

    s = *(SelectWork **)&D_0024B080;
    if ((mode = func_005533E0(s)) != 0) {
        if (mode == 1) {
            s->elems[67].visible = 1;
            s->elems[67].bh = s->itemBarHeight[s->file[s->cur]];
            e = &s->elems[67];
            /* match: a goto, not an if around the two lines below; the original's bh == 0 branch jumps past
               the second list's test (an if, a switch or an else-if do not) */
            if (s->elems[67].bh == 0) {
                goto bar_done;
            }
            e->by = s->itemBarStep[s->file[s->cur]] * s->scroll + 0x9A;
            draw_select_pictures(s, e, 1);
        }
        if (mode == 2) {
            s->elems[67].visible = 1;
            s->elems[67].bh = s->extraBarHeight[s->file[s->cur]];
            e = &s->elems[67];
            if (s->elems[67].bh != 0) {
                e->by = s->extraBarStep[s->file[s->cur]] * s->extraScroll + 0x9A;
                draw_select_pictures(s, e, 1);
            }
        }
    bar_done:
        s->elems[67].visible = 0;
        for (e = &s->elems[90], i = 0; i < 8; i++, e++) {
            if (s->unk8438[s->file[s->cur]][i] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
        }
        draw_select_pictures(s, &s->elems[99], 1);
    }
    t = s->cur - 2;
    if (t < 0) {
        t += 35;
    }
    for (i = 0; i < 6; i++) {
        e = &s->elems[t];
        if (func_005533E0(s) != 0) {
            e->visible = 0;
        } else {
            if (e->page == 0) {
                e->frame = (e->frame + 1) & 7;
                tmp = *e;
                tmp.page = e->frame + 0xC;
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
            if (++t == 35) {
                t = 0;
            }
        }
    }
    if (func_005533E0(s) == 0) {
        if (s->file[s->cur] == 0) {
            x = D_00569FBE;
            for (e = &s->elems[38], d = D_00568DB0, i = 0; i < 4; i++, x++, e++, d++) {
                func_005518F0(e, d, -1);
                e->used = 1;
                if (*x != 0) {
                    e->bx = *x;
                    e->visible = 1;
                } else {
                    e->visible = 0;
                }
            }
        } else {
            for (e = &s->elems[38], d = D_00568DB0, i = 0; i < 4; i++, e++, d++) {
                func_005518F0(e, d, -1);
                e->used = 1;
                e->visible = 1;
            }
        }
    }
    draw_select_pictures(s, &s->elems[35], 0x41);
    if (s->cur < 12) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        if (func_005533E0(s) != 0) {
            set_active_font_packed_rgba(0x80806080);
            set_font_square_size(0x20);
            set_active_font_cursor_xy(0x38, 0x48);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)   /* the English names have no reading beside them */
            draw_text_at_cursor(func_1C1EC0(s->file[s->cur]));
#else
            file = s->file[s->cur];
            draw_text_at_cursor(func_1C1EC0(file));
            draw_text_at_cursor(D_0056C360);
            set_font_square_size(0x14);
            set_active_font_cursor_xy(measure_text_width(func_1C1EC0(file)) * 16 + 0x42, 0x50);
            draw_text_at_cursor(func_1C1EF0(file));
#endif
            set_font_square_size(0x14);
            set_active_font_packed_rgba(0x80808080);
            if (s->sel == 3) {
                if (s->itemCount[s->file[s->cur]] == 0) {
                    set_font_square_size(0x14);
                    set_active_font_cursor_xy(0x90, 0xEA);
                    draw_text_at_cursor(get_achievement_list_text()[0]);
                } else {
                    set_font_square_size(0x14);
                    for (i = s->scroll, y = 0x90; i < s->itemCount[s->file[s->cur]]; i++) {
                        if (i - s->scroll > 11) {
                            break;
                        }
                        set_active_font_cursor_xy(JP_WEST_F2(0x90, 0x38), y);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                        set_text_no_shadow(1);
#endif
                        file = s->file[s->cur];
                        draw_text_at_cursor(decode_event_list_text(file, (u8)s->items[file][i]));
                        y += 0x14;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                        set_text_no_shadow(0);
#endif
                    }
                    set_active_font_cursor_xy(0x1F4, 0x6E);
                    sprintf(buf, D_0056C368, s->unk83AC[s->file[s->cur]]);
                    draw_text_at_cursor(buf);
                }
            } else {
                set_font_square_size(0x16);
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(0x40, 0x6C);
                draw_text_at_cursor(get_achievement_list_text()[1]);
                set_font_square_size(0x14);
                if (s->extraItemCount[s->file[s->cur]] == 0) {
                    set_active_font_cursor_xy(0x90, 0xEA);
                    draw_text_at_cursor(get_achievement_list_text()[2]);
                } else {
                    for (i = s->extraScroll, y = 0x90; i < s->extraItemCount[s->file[s->cur]]; y += 0x14, i++) {
                        if (i - s->extraScroll > 11) {
                            break;
                        }
                        id = s->extraItems[s->file[s->cur]][i];
                        if (id == -1) {
                            break;
                        }
                        set_active_font_cursor_xy(0x90, y);
                        draw_text_at_cursor(get_message_table_entry_text(id));
                    }
                }
            }
            return;
        }
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x54, 0x12A);
        lines = func_1C1A40(s->file[s->cur]);
        if (lines != NULL) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            set_active_font_packed_rgba(D_00569FC8[0]);
            while (*lines != NULL) {
                draw_text_at_cursor(*lines++);
            }
#else
            file = s->file[s->cur];
            if (file > 0 && file < 6) {
                c = 0;
            } else {
                c = 1;
            }
            set_active_font_packed_rgba(D_00569FC8[c]);
            while (*lines != NULL) {
                draw_text_at_cursor(*lines++);
                if (c) {
                    set_active_font_packed_rgba(D_00569FC8[0]);
                }
            }
#endif
            set_active_font_packed_rgba(0x80808080);
        }
        if (disabled_feature_query_zero(0) != 0) {
            draw_text_at_cursor(D_00568C40[s->file[s->cur]]);
        }
    }
}



#pragma push
#pragma optimization_level 4
/* The select screen's character step (state 9): turns the character wheel, picks a costume, shows the scenario's two
   item lists, goes on with the picked character and back to the scenario step on cancel. File 2's run_character_step.
   Built at optimization level 4.
   File 2 only. */
void func_00553C30(TitleWork *w, SelectWork *s) {
    s32 c;
    s32 v;
    s32 n;
    UiElem *e;
    UiDef *d;
    s32 i;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    switch (s->sel) {
    case 0:
        s->f2_unkACF4 = 0;
        build_row_entry_lists(s);
        rebuild_pick_lists((PickWork *)s, 0);
        if (gBootInfo.file == 0) {
            s->wheelCount = 8;
            s->extraEntry = -1;
        } else {
            s->wheelCount = 8;
            if (func_00552060((u8 *)s) != 0) {
                s->extraEntry = s->wheelCount;
                s->wheelCount++;
            } else {
                s->extraEntry = -1;
            }
        }
        gBootInfo.playerCount = 1;
        s->unk24 = 0;
        w->cursor = 0;
        w->subSel = 0;
        if (s->back != 0) {
            if (gBootInfo.playerModel[0] != 0) {
                gBootInfo.playerModel[0] = 0;
            }
            func_00545A70((WheelListWork *)s);
            for (e = &s->elems[137], d = D_00569354, i = 9; i <= 18; i++, e++, d++) {
                func_005518F0(e, d, -1);
                e->visible = 0;
            }
            for (e = &s->elems[137], i = 9; i < 57; i++, e++) {
                setup_wheel_element(e, i);
            }
            /* never runs: i is 57 here; File 1's step shows these elements at this point */
            for (; i < 57; i++, e++) {
                e->visible = 1;
            }
            gBootInfo.playerModel[0] = 0;
            gBootInfo.partnerCount = 0;
            s->back = 0;
            fill_wheel_pictures((WheelState *)w, (WheelListWork *)s);
            place_wheel_entries((WheelState *)w, (WheelListWork *)s);
            s->timer2 = 4;
            s->frames = 0;
            s->sel++;
        } else {
            for (e = &s->elems[128], i = 0; i < 57; i++, e++) {
                setup_wheel_element(e, i);
            }
            fill_wheel_pictures((WheelState *)w, (WheelListWork *)s);
            place_wheel_entries((WheelState *)w, (WheelListWork *)s);
            s->sel++;
            s->frames = 0;
            func_34C200();
            s->timer2 = 0x14;
            AreaFade_Start(8);
        }
        set_choice_picture((RankWork *)s, 0);
        unregister_render_callback(func_00557110);
        register_unique_render_callback_up(func_00554870);
        return;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
            return;
        }
        s->f2_unkACF8 = 0;
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 6;
            setup_choice_rank_elements((RankWork *)s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        n = s->wheelCount;
        c = w->cursor;
        if (s->nav & 4) {
            c++;
            if (n - 1 < c) {
                c = 0;
            }
            s->sub = 0;
        } else if (s->nav & 8) {
            c--;
            if (c < 0) {
                c = n - 1;
            }
            s->sub = 1;
        }
        if (c != w->cursor) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(5);
            s->unk7 = 0;
            func_0055B3B0((WheelState *)w, (WheelListWork *)s);
            s->timer = 8;
            s->sel++;
            s->frames = 0;
            return;
        }
        if (gBootInfo.file != 0 && (s->extraEntry == -1 || w->cursor != s->extraEntry) && w->cursor != s->wheelCount) {
            v = s->costumes[w->cursor];
            if (v != 1) {
                if (s->nav & 1) {
                    if (w->subSel != 0) {
                        w->subSel--;
                    } else {
                        w->subSel = v - 1;
                    }
                    request_bank_twelve_sound_by_event(2);
                }
                if (s->nav & 2) {
                    if (w->subSel != v - 1) {
                        w->subSel++;
                    } else {
                        w->subSel = 0;
                    }
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        if (s->pressed & PAD_BACK) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            return;
        }
        if (s->pressed & PAD_OK) {
            func_00545A70((WheelListWork *)s);
            if (s->extraEntry != -1 && w->cursor == s->extraEntry) {
                request_bank_twelve_sound_by_event(7);
                s->sel = 5;
                AreaFade_Start(4);
                s->timer2 = 1;
                return;
            }
            if (w->cursor < 8) {
                request_bank_twelve_sound_by_event(w->cursor + 8);
            }
            s->sel = 3;
            AreaFade_Start(4);
            s->timer2 = 1;
            return;
        }
        if (s->sel == 1) {
            func_0055B870(&s->elems[152], 0x18);
            func_0055B870(&s->elems[153], 0x19);
            s->elems[152].visible = 1;
            s->elems[153].visible = 1;
            /* match: indexed from element 128's address, as File 1's step does; elems[128 + n] comes out longer */
            for (n = 0; n < 8; n++) {
                func_0055B870(&(&s->elems[128])[n], n);
                (&s->elems[128])[n].visible = 1;
            }
            return;
        }
        break;
    case 2: {
        /* match: this step's own locals, declared in its block, and the place reached through a pointer */
        s32 *wp;
        s32 places;
        s32 to;
        s32 k;

        places = s->wheelCount;
        if (--s->timer == 0) {
            if (s->sub == 0) {
                to = w->cursor - 1;
                if (to < 0) {
                    to += places;
                }
                w->cursor = to;
                for (k = 0; k < places; k++) {
                    wp = &s->wheel[k];
                    (*wp)++;
                    if (places - 1 < *wp) {
                        *wp = 0;
                    }
                }
            } else {
                to = w->cursor + 1;
                if (to >= places) {
                    to = 0;
                }
                w->cursor = to;
                for (k = 0; k < places; k++) {
                    s->wheel[k]--;
                    if (s->wheel[k] < 0) {
                        s->wheel[k] += places;
                    }
                }
            }
            w->subSel = 0;
            s->sel--;
            return;
        }
        move_wheel_entries((WheelState *)w, (WheelListWork *)s);
        return;
    }
    case 3:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 0x14;
                AreaFade_Start(7);
                s->sel++;
                return;
            }
            s->timer2 = 1;
            s->sel = 5;
            return;
        }
        if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 19:
                    break;
                case 20:
                case 21:
                case 22:
                case 23:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
            return;
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 1;
            } else if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                Movie_Destroy();
                s->timer2 = 10;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                func_00552B50(s);
                unregister_render_callback(func_00554870);
            } else {
                if (s->extraEntry != -1 && w->cursor == s->extraEntry) {
                    s->f2_unk8B64 = 0;
                    func_00552C60(s);
                    return;
                }
                gBootInfo.playerCharacter[0] = w->cursor;
                v = s->costume[w->cursor][w->subSel];
                if (v < 0) {
                    v = 0;
                }
                gBootInfo.playerCostume[0] = v;
                s->pickPlace[0] = w->cursor;
                s->pickRow[0] = w->subSel;
                if (gBootInfo.playerCharacter[0] == 6) {
                    s->f2_unkACF4 = 1;
                }
                gBootInfo.partnerCount = 0;
                for (i = 0; i < 4; i++) {
                    gBootInfo.partnerCharacter[i] = 0;
                    gBootInfo.partnerCostume[i] = 0;
                    gBootInfo.partnerModel[i] = 0;
                }
                if (func_34E530(gBootInfo.scenario) == 1) {
                    func_00552BB0(s);
                } else {
                    func_00552B90(s);
                }
                return;
            }
        }
        return;
    case 6:
        v = func_34E4F0(s->file[s->cur]);
        if ((s->pressed & PAD_THIRD) && s->cur != 0 && func_34E530(v) == 0) {
            s->sel = 7;
            s->extraScroll = 0;
            func_0055AF40(s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055ADC0(s);
            request_bank_twelve_sound_by_event(1);
            return;
        }
        if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        break;
    case 7:
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 6;
            func_0055AF50(s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055ADC0(s);
            request_bank_twelve_sound_by_event(1);
            return;
        }
        if (s->nav & 1) {
            if (s->extraScroll > 0) {
                s->extraScroll--;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        } else if (s->nav & 2) {
            if (s->extraScroll + 12 < s->extraItemCount[s->file[s->cur]]) {
                s->extraScroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    default:
        return;
    }
}
#pragma pop

/* Which item list the character and partner steps show: 1 for the first (select step 6), 2 for the second
   (step 7), else 0. Static in the original: the draw steps keep a register over it.
   File 2 only. */
static s32 func_00554830(SelectWork *s) {
    if (s->sel == 6) {
        return 1;
    }
    if (s->sel == 7) {
        return 2;
    }
    return 0;
}

/* Runs the list screen's draw step when it is at step 9, 10 or 15; both steps take the task and the screen work.
   File 2 only. */
void func_00554870(void) {
    ScreenWork *s = D_0024B080;
    void *w = s->unk4;
    s8 step = s->step;

    if (step == 9 || step == 10 || step == 15) {
        if (s->step == 15) {
            func_00555450(w, (SelectWork *)s);
        } else {
            func_005548E0(w, (SelectWork *)s);
        }
    }
}

/* Draws the character step and the partner step (select states 9 and 10): the wheel with the entry at the cursor lit,
   that character's profile lines and costume name, or one of the scenario's two item lists.
   File 2 only. */
void func_005548E0(TitleWork *w, SelectWork *s) {
    char buf[16];
    s32 mode;
    s32 file;
    s32 y;
    s32 id;
    s16 *x;
    s32 t;
    UiDef *d;
    s32 n;
    s32 many;
    s32 row;
    s32 i;
    u32 white;
    UiElem *e;

    white = -1;
    if (s->state != 10) {
        func_005518F0(&s->elems[151], &D_00569B60, white);
    } else {
        func_005518F0(&s->elems[151], &D_00569B74, white);
    }
    if ((mode = func_00554830(s)) != 0) {
        s->elems[190].visible = 1;
        e = &s->elems[190];
        if (mode == 1) {
            e->bh = s->itemBarHeight[s->file[s->cur]];
            /* match: a goto, as in func_00553420: both lists' empty bars jump past the bar's drawing */
            if (e->bh == 0) {
                goto bar_done;
            }
            e->by = s->itemBarStep[s->file[s->cur]] * s->scroll + 0x9A;
        }
        if (mode == 2) {
            e->bh = s->extraBarHeight[s->file[s->cur]];
            if (e->bh == 0) {
                goto bar_done;
            }
            e->by = s->extraBarStep[s->file[s->cur]] * s->extraScroll + 0x9A;
        }
        draw_select_pictures(s, e, 1);
    bar_done:
        s->elems[190].visible = 0;
        for (e = &s->elems[185], i = 57; i < 94; i++, e++) {
            if (i < 85 || i > 92) {
                draw_select_pictures(s, e, 1);
            }
        }
        /* match: the list mode's variable counts this loop (a counter of its own puts the twin's registers wrong) */
        for (e = &s->elems[213], mode = 0; mode < 8; mode++, e++) {
            if (s->unk8438[s->cur][mode] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
            draw_select_pictures(s, e, 1);
        }
        draw_select_pictures(s, &s->elems[234], 1);
        set_active_font_packed_rgba(0x80806080);
        set_font_square_size(0x20);
        set_active_font_cursor_xy(0x38, 0x48);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)   /* the English names have no reading beside them */
        draw_text_at_cursor(func_1C1EC0(s->file[s->cur]));
#else
        file = s->file[s->cur];
        draw_text_at_cursor(func_1C1EC0(file));
        draw_text_at_cursor(D_0056C360);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(measure_text_width(func_1C1EC0(file)) * 16 + 0x42, 0x50);
        draw_text_at_cursor(func_1C1EF0(file));
#endif
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        if (s->sel == 6) {
            if (s->itemCount[s->file[s->cur]] == 0) {
                set_font_square_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor(get_achievement_list_text()[0]);
            } else {
                set_font_square_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->file[s->cur]]; i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(JP_WEST_F2(0x90, 0x38), y);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    set_text_no_shadow(1);
#endif
                    file = s->file[s->cur];
                    draw_text_at_cursor(decode_event_list_text(file, (u8)s->items[file][i]));
                    y += 0x14;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    set_text_no_shadow(0);
#endif
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, D_0056C368, s->unk83AC[s->file[s->cur]]);
                draw_text_at_cursor(buf);
            }
        } else {
            set_font_square_size(0x16);
            set_active_font_packed_rgba(0x80808080);
            set_active_font_cursor_xy(0x40, 0x6C);
            draw_text_at_cursor(get_achievement_list_text()[1]);
            set_font_square_size(0x14);
            if (s->extraItemCount[s->file[s->cur]] == 0) {
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor(get_achievement_list_text()[2]);
            } else {
                for (i = s->extraScroll, y = 0x90; i < s->extraItemCount[s->file[s->cur]]; y += 0x14, i++) {
                    if (i - s->extraScroll > 11) {
                        break;
                    }
                    id = s->extraItems[s->file[s->cur]][i];
                    if (id == -1) {
                        break;
                    }
                    set_active_font_cursor_xy(0x90, y);
                    draw_text_at_cursor(get_message_table_entry_text(id));
                }
            }
        }
        return;
    }
    for (i = 0, many = 0; i < 8; i++) {
        if (s->costumes[i] > 1) {
            many = 1;
            break;
        }
    }
    if (func_00552060((u8 *)s) > 1) {
        many = 1;
    }
    {
        s32 j;
        UiElem *el;

        el = &s->elems[154];
        if (gBootInfo.file == 0) {
            x = D_00569FB4;
        } else if (many == 0) {
            x = D_00569FA0;
        } else {
            x = D_00569FAA;
        }
        for (j = 0; j < 5; j++, el++, x++) {
            if (*x == 0) {
                el->visible = 0;
            } else {
                el->bx = *x;
            }
        }
    }
    if ((s->unk24 != 1 && s->sel >= 3) || s->sel == 0) {
        e = &s->elems[147];
        if (s->f2_unkACF8 == 0) {
            draw_select_pictures(s, e, 1);
        }
        draw_select_pictures(s, &s->elems[148], 1);
        draw_select_pictures(s, &s->elems[149], 1);
        draw_select_pictures(s, &s->elems[150], 1);
        draw_select_pictures(s, &s->elems[151], 1);
        return;
    }
    n = s->wheelCount;
    e = &s->elems[147];
    if (w->cursor < 8) {
        e->page = D_0056941C[0];
        e->page += w->cursor;
        e->visible = 1;
    } else {
        e->visible = 0;
    }
    if (s->f2_unkACF8 != 0) {
        e->visible = 0;
    }
    {
        s32 j;
        UiElem *el;

        for (el = &s->elems[128], j = 0; j < 9; j++, el++) {
            el->visible = 0;
        }
    }
    {
        s32 j;
        UiElem *el;

        for (el = &s->elems[137], j = 0; j < n; j++, el++) {
            el->bx = (s16)s->cshown[j] - 0x23;
            el->visible = 1;
            if (el->bx >= 0x2A8) {
                el->visible = 0;
            }
            if (el->bx < -0x27) {
                el->visible = 0;
            }
            if (s->sel == 2) {
                el->color = 0xFF808080;
            } else {
                t = j - 2;
                if (t < 0) {
                    t += n;
                }
                if (t == w->cursor) {
                    el->color = white;
                    if (w->cursor < 9) {
                        s->elems[128 + w->cursor].visible = 1;
                    }
                    if (el->page == 0x16) {
                        if (w->cursor < 9) {
                            s->elems[128 + w->cursor].visible = 0;
                        }
                        d = &D_00569E00[1];
                        if (s->f2_unk873C != 0) {
                            el->u0 = d->u0;
                            el->v0 = d->v0;
                        }
                    }
                } else {
                    el->color = 0xFF808080;
                }
            }
        }
    }
    draw_select_pictures(s, &s->elems[128], 0x37);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    row = w->cursor;
    {
        char **lines;
        s32 k;
        s32 px;
        ProfileLine *p;
        s32 py;
        s32 size;

        p = D_00568C20;
        if (row == 8 && func_00552060((u8 *)s) == 0) {
            row = 9;
        }
        for (k = 0; k < 5; k++) {
            px = p->x;
            py = p->y;
            size = p->size;
            p++;
            set_font_square_size(size);
            lines = get_character_profile_text();
            set_active_font_packed_rgba(0x80000000);
            set_active_font_cursor_xy(px + 2, py + 2);
            lines += row * 5 + k;
            draw_text_at_cursor(*lines);
            set_active_font_packed_rgba(0x80808080);
            set_active_font_cursor_xy(px, py);
            draw_text_at_cursor(*lines);
        }
    }
    s->elems[222].visible = 1;
    s->elems[225].visible = 1;
    draw_select_pictures(s, &s->elems[222], 1);
    e = &s->elems[225];
    e->v0 = s->blink;
    draw_select_pictures(s, e, 1);
    s->elems[223].visible = 1;
    draw_select_pictures(s, &s->elems[223], 1);
    flSetRenderState(0x6C, 0);
    if (s->sel != 2 && gBootInfo.file != 0) {
        /* match: the original makes the first test twice */
        if ((s->extraEntry == -1 || w->cursor < s->extraEntry) && (s->extraEntry == -1 || w->cursor < s->extraEntry)
            && w->cursor < (s->extraEntry != -1 ? s->extraEntry + 1 : 8) && s->costumes[w->cursor] > 1) {
            draw_select_pictures(s, &s->elems[183], 2);
            set_active_font_cursor_xy(D_002496A8[0], D_002496A8[1]);
            set_font_square_size(0x12);
            id = s->costume[w->cursor][w->subSel];
            if (id >= 0) {
                draw_text_at_cursor(get_costume_names()[id]);
            }
        }
    }
}

/* Returns entry i of a row of the picked lists. Static in the original: the steps that call it keep registers over it.
   File 2 only. */
static s32 get_pick_list_entry(SelectWork *s, s32 row, s32 i) {
    return s->pickList[0][row * 32 + i];    /* match: the index is formed in one piece */
}

/* Which unlock file's id is n - 1 (-1: none).
   File 2 only. */
s32 find_unlock_file_index(void *unused, s32 n) {
    UnlockFile *f;
    s32 k;
    u16 id;

    n--;
    if (n < 0) {
        return -1;
    }
    for (f = D_0035A080, k = 0; (id = f->id) != 999; f++, k++) {
        if (id == n) {
            return k;
        }
    }
    return -1;
}

/* Draws select step 15 (the extra characters): the wheel, the picked character's name over the profile lines and
   under the wheel, or one of the scenario's two item lists. A near twin of func_005548E0.
   File 2 only. */
void func_00555450(TitleWork *w, SelectWork *s) {
    char buf[16];
    s32 mode;
    s32 file;
    s32 y;
    s32 id;
    s16 *x;
    s32 many;
    s32 i;
    u32 white;
    UiElem *e;

    white = -1;
    if (s->state != 10) {
        func_005518F0(&s->elems[151], &D_00569B60, white);
    } else {
        func_005518F0(&s->elems[151], &D_00569B74, white);
    }
    if ((mode = func_00554830(s)) != 0) {
        s->elems[190].visible = 1;
        e = &s->elems[190];
        if (mode == 1) {
            e->bh = s->itemBarHeight[s->file[s->cur]];
            /* match: a goto, as in func_00553420 */
            if (e->bh == 0) {
                goto bar_done;
            }
            e->by = s->itemBarStep[s->file[s->cur]] * s->scroll + 0x9A;
        }
        if (mode == 2) {
            e->bh = s->extraBarHeight[s->file[s->cur]];
            if (e->bh == 0) {
                goto bar_done;
            }
            e->by = s->extraBarStep[s->file[s->cur]] * s->extraScroll + 0x9A;
        }
        draw_select_pictures(s, e, 1);
    bar_done:
        s->elems[190].visible = 0;
        for (e = &s->elems[185], i = 57; i < 94; i++, e++) {
            if (i < 85 || i > 92) {
                draw_select_pictures(s, e, 1);
            }
        }
        /* match: the list mode's variable counts this loop; with a counter of its own, white and the counters
           swap registers */
        for (e = &s->elems[213], mode = 0; mode < 8; mode++, e++) {
            if (s->unk8438[s->cur][mode] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
            draw_select_pictures(s, e, 1);
        }
        draw_select_pictures(s, &s->elems[234], 1);
        set_active_font_packed_rgba(0x80806080);
        set_font_square_size(0x20);
        set_active_font_cursor_xy(0x38, 0x48);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)   /* the English names have no reading beside them */
        draw_text_at_cursor(func_1C1EC0(s->file[s->cur]));
#else
        file = s->file[s->cur];
        draw_text_at_cursor(func_1C1EC0(file));
        draw_text_at_cursor(D_0056C360);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(measure_text_width(func_1C1EC0(file)) * 16 + 0x42, 0x50);
        draw_text_at_cursor(func_1C1EF0(file));
#endif
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        if (s->sel == 6) {
            if (s->itemCount[s->file[s->cur]] == 0) {
                set_font_square_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor(get_achievement_list_text()[0]);
            } else {
                set_font_square_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->file[s->cur]]; i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(JP_WEST_F2(0x90, 0x38), y);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    set_text_no_shadow(1);
#endif
                    file = s->file[s->cur];
                    draw_text_at_cursor(decode_event_list_text(file, (u8)s->items[file][i]));
                    y += 0x14;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    set_text_no_shadow(0);
#endif
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, D_0056C368, s->unk83AC[s->file[s->cur]]);
                draw_text_at_cursor(buf);
            }
        } else {
            set_font_square_size(0x16);
            set_active_font_packed_rgba(0x80808080);
            set_active_font_cursor_xy(0x40, 0x6C);
            draw_text_at_cursor(get_achievement_list_text()[1]);
            set_font_square_size(0x14);
            if (s->extraItemCount[s->file[s->cur]] == 0) {
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor(get_achievement_list_text()[2]);
            } else {
                for (i = s->extraScroll, y = 0x90; i < s->extraItemCount[s->file[s->cur]]; y += 0x14, i++) {
                    if (i - s->extraScroll > 11) {
                        break;
                    }
                    id = s->extraItems[s->file[s->cur]][i];
                    if (id == -1) {
                        break;
                    }
                    set_active_font_cursor_xy(0x90, y);
                    draw_text_at_cursor(get_message_table_entry_text(id));
                }
            }
        }
        return;
    }
    for (i = 0, many = 0; i < 8; i++) {
        if (s->costumes[i] > 1) {
            many = 1;
            break;
        }
    }
    if (func_00552060((u8 *)s) > 1) {
        many = 1;
    }
    {
        s32 j;
        UiElem *el;

        el = &s->elems[154];
        if (gBootInfo.file == 0) {
            x = D_00569FB4;
        } else if (many == 0) {
            x = D_00569FA0;
        } else {
            x = D_00569FAA;
        }
        for (j = 0; j < 5; j++, el++, x++) {
            if (*x == 0) {
                el->visible = 0;
            } else {
                el->bx = *x;
            }
        }
    }
    if ((s->unk24 != 1 && s->sel >= 3) || s->sel == 0) {
        draw_select_pictures(s, &s->elems[148], 1);
        draw_select_pictures(s, &s->elems[149], 1);
        draw_select_pictures(s, &s->elems[150], 1);
        draw_select_pictures(s, &s->elems[151], 1);
        return;
    }
    s->elems[147].visible = 0;
    {
        s32 j;
        UiElem *el;

        for (el = &s->elems[128], j = 0; j < 9; j++, el++) {
            el->visible = 0;
        }
    }
    {
        s32 j;
        UiElem *el;
        s32 t;

        for (el = &s->elems[137], j = 0; j < 8; j++, el++) {
            el->bx = (s16)s->cshown[j] - 0x23;
            el->visible = 1;
            if (el->bx >= 0x2A8) {
                el->visible = 0;
            }
            if (el->bx < -0x27) {
                el->visible = 0;
            }
            /* every entry gets the same black here; func_005548E0 lights the one at the cursor */
            if (s->sel == 2) {
                el->color = 0xFF000000;
            } else {
                t = j - 2;
                if (t < 0) {
                    t += 8;
                }
                if (t == w->cursor) {
                    el->color = 0xFF000000;
                    if (w->cursor < 9) {
                        s->elems[128 + w->cursor].visible = 1;
                    }
                } else {
                    el->color = 0xFF000000;
                }
            }
        }
    }
    draw_select_pictures(s, &s->elems[128], 0x37);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    {
        char **lines;
        s32 k;
        s32 px;
        s32 py;
        ProfileLine *p;
        s32 size;

        p = D_00568C20;
        id = get_pick_list_entry(s, w->cursor, w->subSel);
        if (id != -1) {
            for (k = 0; k < 5; k++) {
                px = p->x;
                py = p->y;
                size = p->size;
                p++;
                set_font_square_size(size);
                lines = get_character_profile_text();
                if (k == 0) {
                    set_active_font_packed_rgba(0x80000000);
                    set_active_font_cursor_xy(px + 2, py + 2);
                    draw_text_at_cursor(get_alternate_character_name(id));
                    set_active_font_packed_rgba(0x80808080);
                    set_active_font_cursor_xy(px, py);
                    draw_text_at_cursor(get_alternate_character_name(id));
                }
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(px + 2, py + 2);
                draw_text_at_cursor(lines[50 + k]);
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(px, py);
                draw_text_at_cursor(lines[50 + k]);
            }
        }
    }
    s->elems[222].visible = 1;
    s->elems[225].visible = 1;
    draw_select_pictures(s, &s->elems[222], 1);
    e = &s->elems[225];
    e->v0 = s->blink;
    draw_select_pictures(s, e, 1);
    s->elems[223].visible = 1;
    draw_select_pictures(s, &s->elems[223], 1);
    flSetRenderState(0x6C, 0);
    if (s->sel != 2 && gBootInfo.file != 0) {
        s32 tx;
        s32 ty;

        id = get_pick_list_entry(s, w->cursor, w->subSel);
        if (s->pickCount[w->cursor] > 1) {
            draw_select_pictures(s, &s->elems[183], 2);
        }
        tx = D_002496A8[0];
        ty = D_002496A8[1];
        i = measure_text_width(get_alternate_character_name(id));
        tx -= 9;
        i = (0x48 - i * 9) / 2;
        tx += i;
        set_active_font_cursor_xy(tx, ty);
        set_font_square_size(0x12);
        draw_text_at_cursor(get_alternate_character_name(id));
    }
}

s32 step_wheel_off_entry(WheelState *s, WheelListWork *w);
void f2_func_00552C10(void *w);

/* Runs select state 10, the partners' step: the character step's wheel again, once for the second character and once
   for the third (gBootInfo.partnerCount counts the partners picked). It builds the wheel without the characters already
   taken, turns it, changes costume, shows the item lists, and on a pick stores the partner and goes on; cancel goes
   back one pick. File 2's run_partner_step.
   File 2 only. */
void func_005562C0(TitleWork *w, SelectWork *s) {
    s32 c;
    s32 n;
    s32 v;
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 costume;
    s16 id;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    switch (s->sel) {
    case 0:
        build_row_entry_lists(s);
        s->f2_unk873C = 0;
        if (gBootInfo.file != 0) {
            s->wheelCount = 8;
            if (func_00552060((u8 *)s) != 0 && s->f2_unk759C != 0) {
                s->extraEntry = s->wheelCount;
                s->wheelCount++;
            } else {
                s->extraEntry = -1;
            }
            if (s->f2_unk759C != 0) {
                s->wheelCount++;
            }
        } else {
            s->wheelCount = 8;
            s->extraEntry = -1;
        }
        s->unk24 = 0;
        w->cursor = 0;
        w->subSel = 0;
        if (s->back2 == 0 && s->back3 == 0) {
            func_00545A70((WheelListWork *)s);
            for (e = &s->elems[137], d = D_00569354, i = 9; i <= 18; i++, e++, d++) {
                func_005518F0(e, d, -1);
                e->visible = 0;
            }
            for (e = &s->elems[137], i = 9; i < 57; i++, e++) {
                setup_wheel_element(e, i);
            }
            for (e = &s->elems[128], i = 0; i < 57; i++, e++) {
                setup_wheel_element(e, i);
            }
            s->back2 = 0;
            s->back3 = 0;
            fill_wheel_pictures((WheelState *)w, (WheelListWork *)s);
            place_wheel_entries((WheelState *)w, (WheelListWork *)s);
            s->timer2 = 4;
            s->frames = 0;
            func_34C200();
            rebuild_pick_lists((PickWork *)s, gBootInfo.partnerCount + 1);
        } else {
            func_00545A70((WheelListWork *)s);
            for (e = &s->elems[137], i = 9; i < 57; i++, e++) {
                e->visible = 1;
            }
            if (s->back2 != 0) {
                s->back2 = 0;
                gBootInfo.partnerCount = 0;
                if (gBootInfo.partnerCharacter[0] == 6) {
                    s->f2_unkACF4 = 0;
                }
            }
            if (s->back3 != 0) {
                s->back3 = 0;
                gBootInfo.partnerCount = 1;
                if (gBootInfo.partnerCharacter[1] == 6) {
                    s->f2_unkACF4 = 0;
                }
            }
            rebuild_pick_lists((PickWork *)s, gBootInfo.partnerCount + 1);
            id = D_0030808C[gBootInfo.partnerCount];
            if (id != 0) {
                if (id == 0x5B) {
                    s->f2_unkACF4 = 0;
                }
                D_0030808C[gBootInfo.partnerCount] = 0;
            }
            fill_wheel_pictures((WheelState *)w, (WheelListWork *)s);
            place_wheel_entries((WheelState *)w, (WheelListWork *)s);
            s->timer2 = 4;
            s->frames = 0;
        }
        s->sub = 1;
        s->sel++;
        if (step_wheel_off_entry((WheelState *)w, (WheelListWork *)s) != 0) {
            s->sel++;
        }
        set_choice_picture((RankWork *)s, gBootInfo.partnerCount + 1);
        unregister_render_callback(func_00557110);
        register_unique_render_callback_up(func_00554870);
        return;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
            return;
        }
        s->f2_unkACF8 = 0;
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 6;
            setup_choice_rank_elements((RankWork *)s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        n = s->wheelCount;
        c = w->cursor;
        if (s->nav & 4) {
            c++;
            if (n - 1 < c) {
                c = 0;
            }
            s->sub = 0;
        } else if (s->nav & 8) {
            c--;
            if (c < 0) {
                c = n - 1;
            }
            s->sub = 1;
        }
        if (c != w->cursor) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(5);
            s->unk7 = 0;
            func_0055B3B0((WheelState *)w, (WheelListWork *)s);
            s->timer = 8;
            s->sel++;
            s->frames = 0;
            return;
        }
        if (gBootInfo.file != 0 && (s->extraEntry == -1 || w->cursor != s->extraEntry)) {
            if (w->cursor < (s->extraEntry != -1 ? s->extraEntry + 1 : 8) && w->cursor != s->wheelCount) {
                i = s->costumes[w->cursor];
                if (i != 1) {
                    if (s->nav & 1) {
                        if (w->subSel != 0) {
                            w->subSel--;
                        } else {
                            w->subSel = i - 1;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                    if (s->nav & 2) {
                        if (w->subSel != i - 1) {
                            w->subSel++;
                        } else {
                            w->subSel = 0;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                }
            }
        }
        if (s->pressed & PAD_BACK) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 8;
            return;
        }
        if (s->pressed & PAD_OK) {
            func_00545A70((WheelListWork *)s);
            if (w->cursor == 9 || (w->cursor == 8 && s->extraEntry == -1)) {
                request_bank_twelve_sound_by_event(0x18);
                s->unk24 = 1;
                s->sel = 4;
                s->f2_unk873C = 1;
                s->timer2 = 8;
                return;
            }
            if (s->extraEntry != -1 && w->cursor == s->extraEntry) {
                request_bank_twelve_sound_by_event(7);
                AreaFade_Start(4);
                s->sel = 5;
                s->timer2 = 1;
                return;
            }
            request_bank_twelve_sound_by_event(w->cursor + 8);
            s->sel = 3;
            AreaFade_Start(4);
            s->timer2 = 1;
            return;
        }
        if (s->sel == 1) {
            func_0055B870(&s->elems[152], 0x18);
            func_0055B870(&s->elems[153], 0x19);
            s->elems[152].visible = 1;
            s->elems[153].visible = 1;
            for (i = 0; i < 8; i++) {
                func_0055B870(&(&s->elems[128])[i], i);
                (&s->elems[128])[i].visible = 1;
            }
            return;
        }
        break;
    case 2:
        n = s->wheelCount;
        if (--s->timer == 0) {
            if (s->sub == 0) {
                v = w->cursor - 1;
                if (v < 0) {
                    v += n;
                }
                w->cursor = v;
                for (i = 0; i < n; i++) {
                    s32 *place = &s->wheel[i];    /* match: each loop's own pointer to the place */

                    (*place)++;
                    if (n - 1 < *place) {
                        *place = 0;
                    }
                }
            } else {
                v = w->cursor + 1;
                if (v >= n) {
                    v = 0;
                }
                w->cursor = v;
                for (i = 0; i < n; i++) {
                    s32 *place = &s->wheel[i];

                    (*place)--;
                    if (*place < 0) {
                        *place += n;
                    }
                }
            }
            if (step_wheel_off_entry((WheelState *)w, (WheelListWork *)s) == 0) {
                s->sel--;
                return;
            }
        } else {
            move_wheel_entries((WheelState *)w, (WheelListWork *)s);
            return;
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 0x14;
                AreaFade_Start(7);
                s->sel++;
                return;
            }
            s->timer2 = 1;
            s->sel = 5;
            return;
        }
        if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
            return;
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 1;
            } else if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                Movie_Destroy();
                s->timer2 = 10;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                if (s->f2_unk873C == 1) {
                    func_00552BB0(s);
                    return;
                }
                if (gBootInfo.partnerCount == 0) {
                    s->back = 1;
                    func_00552B70(s);
                } else {
                    s->back2 = 1;
                    func_00552B90(s);
                }
            } else {
                if (s->extraEntry != -1 && w->cursor == s->extraEntry) {
                    s->f2_unk8B64 = gBootInfo.partnerCount + 1;
                    func_00552C60(s);
                    return;
                }
                gBootInfo.partnerCount++;
                n = gBootInfo.partnerCount - 1;
                gBootInfo.partnerCharacter[n] = w->cursor;
                costume = s->costume[w->cursor][w->subSel];
                if (costume < 0) {
                    costume = 0;
                }
                gBootInfo.partnerCostume[n] = costume;
                if (gBootInfo.partnerCharacter[n] == 6) {
                    s->f2_unkACF4 = 1;
                }
                s->pickPlace[n + 1] = w->cursor;
                s->pickRow[n + 1] = w->subSel;
                if (gBootInfo.partnerCount == 2) {
                    if (gBootInfo.file == 0) {
                        s->timer2 = 0x14;
                        AreaFade_Start(7);
                        s->sel = 10;
                    } else {
                        func_00552BB0(s);
                        return;
                    }
                } else {
                    func_00552B90(s);
                }
            }
        }
        return;
    case 6:
        v = func_34E4F0(s->file[s->cur]);
        if ((s->pressed & PAD_THIRD) && s->cur != 0 && func_34E530(v) == 0) {
            s->sel = 7;
            s->extraScroll = 0;
            func_0055AF40(s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055ADC0(s);
            request_bank_twelve_sound_by_event(1);
            return;
        }
        if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        break;
    case 7:
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 6;
            func_0055AF50(s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055ADC0(s);
            request_bank_twelve_sound_by_event(1);
            return;
        }
        if (s->nav & 1) {
            if (s->extraScroll > 0) {
                s->extraScroll--;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        } else if (s->nav & 2) {
            if (s->extraScroll + 12 < s->extraItemCount[s->file[s->cur]]) {
                s->extraScroll++;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        break;
    case 10:
        if (--s->timer2 == 0) {
            Movie_Destroy();
            s->timer2 = 5;
            s->sel++;
            return;
        }
        break;
    case 11:
        if (--s->timer2 == 0) {
            f2_func_00552C10(w);
        }
        break;
    default:
        return;
    }
}

s32 Movie_GetState(void);

/* Waits until the scene's music or movie has loaded and can start, by D_0024B084 (0 or 1: until Movie_GetState
   gives 2; 2: until the stream's start is ready, then releases the held start); 1 once it can.
   File 2 only. */
s32 wait_scene_stream_ready(void) {
    switch (D_0024B084) {
    case 0:
    case 1:
        if (Movie_GetState() == 2) {
            if (D_0024B084 != 0) {
                restore_channel_level_and_unpause(0);
            }
            return 1;
        }
        break;
    case 2:
        switch (D_0024B088) {
        case 0:
            if (!query_stream_channel_start_ready(0)) {
                break;
            }
            D_0024B088++;
        case 1:
            if (Movie_GetState() == 2) {
                conditionally_release_stream_start_wait(0);
                D_0024B088++;
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}

/* Saves the options for the screen (File 2's Title_RestoreDemoOptions puts them back), keeping them in range,
   then puts them back.
   File 2 only. */
void func_0055C590(void) {
    D_0023BE40->saved.unk2C = gOptions.buttonType;
    D_0023BE40->saved.vibration = gOptions.vibration;
    D_0023BE40->saved.sound = gOptions.sound;
    D_0023BE40->saved.seVol = gOptions.seVol;
    D_0023BE40->saved.bgmVol = gOptions.bgmVol;
    D_0023BE40->saved.adjustX = gOptions.adjustX;
    D_0023BE40->saved.adjustY = gOptions.adjustY;
    D_0023BE40->saved.brightness = gOptions.brightness;
#ifdef F2_WEST_SCREEN
    D_0023BE40->saved.unkEC = gOptions.unkEC;
#endif
    D_0023BE40->saved.unk3D = gOptions.unk3D;
    if (D_0023BE40->saved.unk2C > 5) {
        D_0023BE40->saved.unk2C = 0;
    }
    D_0023BE40->saved.vibration &= 1;
    D_0023BE40->saved.sound &= 1;
    if (D_0023BE40->saved.bgmVol > 7) {
        D_0023BE40->saved.bgmVol = 7;
    }
    if (D_0023BE40->saved.seVol > 7) {
        D_0023BE40->saved.seVol = 7;
    }
    if (D_0023BE40->saved.adjustX < -JP_PAL_F2(10, 16) || D_0023BE40->saved.adjustX > JP_PAL_F2(10, 16)) {
        D_0023BE40->saved.adjustX = 0;
    }
    if (D_0023BE40->saved.adjustY < -JP_PAL_F2(10, 16) || D_0023BE40->saved.adjustY > JP_PAL_F2(10, 16)) {
        D_0023BE40->saved.adjustY = 0;
    }
    if (D_0023BE40->saved.brightness < 0x38 || D_0023BE40->saved.brightness > 0xA4) {
        D_0023BE40->saved.brightness = 0x80;
    }
#ifdef VERSION_F2_PAL
    {
        Options *o = &gOptions;

        D_0023BE40->data.unk190 = o->unk3D;
    }
#endif
    copy_options_from_screen();
}

/* Puts the options the screen saved back (File 2's Title_RestoreDemoOptions).
   File 2 only. */
void copy_options_from_screen(void) {
    gOptions.buttonType = D_0023BE40->saved.unk2C;
    gOptions.vibration = D_0023BE40->saved.vibration;
    gOptions.sound = D_0023BE40->saved.sound;
    gOptions.seVol = D_0023BE40->saved.seVol;
    gOptions.bgmVol = D_0023BE40->saved.bgmVol;
    gOptions.adjustX = D_0023BE40->saved.adjustX;
    gOptions.adjustY = D_0023BE40->saved.adjustY;
    gOptions.brightness = D_0023BE40->saved.brightness;
    gOptions.unk3D = D_0023BE40->saved.unk3D;
}

/* Draws the hard disk install screens: runs one of two draw steps, by the list's page, when the title screen is past
   its first step.
   File 2 only. */
void draw_install_overlay(void) {
    if ((s8)D_0023BE34[1] >= 2) {
        if (D_0024B090->page >= 3 && D_0024B090->page < 11) {
            draw_install_progress();
        } else {
            draw_install_prompt();
        }
    }
}

/* The install page screens' task, with its menu work after it. */
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
    u8 unk2[0x18 - 2];
    s32 tex;            /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28[8];
    s32 unk30;
    u8 unk34[0x58 - 0x34];
    u16 pressed;        /* 0x58: buttons pressed */
    u8 unk5A[0x228 - 0x5A];
    u8 menu[0x624 + SCREEN_MORE * 3];   /* 0x228: D_0023BE40 */
} PageTask;

extern f32 D_002491EC;
void flSndAllStop(void);

/* The options screen's task and its work (at 0x228, D_0023BE40). */
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
    u8 unk2[0x18 - 2];
    s32 tex;            /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 unk34[0x58 - 0x34];
    u16 pressed;        /* 0x58: buttons pressed */
    u16 held;           /* 0x5A */
    u8 unk5C[0x228 - 0x5C];
    u8 menu[0x624 + SCREEN_MORE * 3];   /* 0x228 */
} OptionTask;


#define OPT (&D_0023BE40->optionMenu)

s32 disabled_feature_query_zero(s32 id);
s32 func_001C2E20(void);
void func_0055C590(void);
void step_options_menu(OptionTask *w, u16 pressed, u16 held);

/* File 2's options screen: sets its work up from the task (keeping the option language and picking itemCount and
   extended by flag 0x52 and D_003137B1), runs it (step_options_menu), then leaves, through func_001C2A50 when
      gOptionsUnsaved
   is set; the background scrolls meanwhile.
   File 2 only. */
void func_00549690(OptionTask *w) {
    u16 pressed = w->pressed;
    u16 held = w->held;

    D_0024B098 += D_00249198;
    if (D_0024B098 >= 512.0f) {
        D_0024B098 -= 512.0f;
    }
    D_0024B09C += D_002491EC;
    if (D_0024B09C >= 512.0f) {
        D_0024B09C -= 512.0f;
    }
    switch (w->sub) {
    default:
        return;
    case 0:
        D_0023BE40 = (DemoScreenWork *)w->menu;
        gOptionsUnsaved[0] = 0;
        memset(D_0023BE40, 0, sizeof(w->menu));
        func_0055C590();
        OPT->unk20 = w->tex;
        OPT->unk24 = w->unk1C;
        OPT->unk28 = w->unk24;
        OPT->unk2C = w->unk28;
        OPT->unk30 = w->unk2C;
        OPT->unk34 = w->unk30;
        OPT->unk194 = gOptions.unk3D;
#ifndef VERSION_F2_PAL
        OPT->unk190 = gOptions.unk3D;
        load_font_and_start_text_list(7);
#endif
        if (disabled_feature_query_zero(0x52) != 0) {
            OPT->itemCount = 6;
        } else
#ifndef VERSION_F2_PAL
            if (D_003137B1[0] >= 2)
#endif
        {
            OPT->itemCount = 8;
            OPT->extended = 1;
        }
#ifndef VERSION_F2_PAL
        else {
            OPT->itemCount = 7;
            OPT->extended = 0;
        }
#endif
        w->sub++;
        break;
    case 1:
        step_options_menu(w, pressed, held);
        if (disabled_feature_query_zero(0x52) == 0) {
            OPT->unk184 = 0;
            OPT->unk188 = 0;
        }
        break;
    case 2:
        if (gOptionsUnsaved[0] != 0) {
            w->sub++;
            func_001C2A50(1, 1);
        } else {
#ifdef VERSION_F2_PAL
            release_assets_by_key_range(0, 10);
            flCompact();
            w->sub = 4;
#else
            func_0055F720();
            return_to_main_menu(w);
#endif
        }
        break;
    case 3:
        if (func_001C2E20() == 0) {
#ifdef VERSION_F2_PAL
            release_assets_by_key_range(0, 10);
            flCompact();
            w->sub++;
#else
            func_0055F720();
            return_to_main_menu(w);
#endif
        }
        break;
#ifdef VERSION_F2_PAL
    case 4:         /* the pictures again, in the language picked */
        rescache2_release_by_handle(rescache_lookup_current(0));
        release_common_ui_keys_1_to_6();
        flCompact();
        load_demo_common_texture();
        load_demo_common_pictures((s32 *)&w->tex);
        func_0055F720();
        return_to_main_menu(w);
        break;
#endif
    }
}

/* File 2's demo screen pages: sets its work up, runs the pages (func_0054C370) until page 100, then
   goes back to the title; the background scrolls meanwhile.
   File 2 only. */
void func_0054CBB0(PageTask *w) {
    u16 pressed = w->pressed;

    D_0024B098 += D_00249198;
    if (D_0024B098 >= 512.0f) {
        D_0024B098 -= 512.0f;
    }
    D_0024B09C += D_002491EC;
    if (D_0024B09C >= 512.0f) {
        D_0024B09C -= 512.0f;
    }
    switch (w->sub) {
    case 0:
        load_font_and_start_text_list(7);
#ifdef VERSION_F2_US
        set_text_no_shadow(1);
#endif
        D_0023BE40 = (DemoScreenWork *)w->menu;
        memset(D_0023BE40, 0, sizeof(PageMenu));
        D_0023BE40->page.unk20 = w->tex;
        D_0023BE40->page.unk24 = w->unk1C;
        D_0023BE40->page.unk28 = w->unk20;
        D_0023BE40->page.unk2C = w->unk24;
        D_0023BE40->page.unk34 = w->unk30;
        D_0023BE40->page.unk60 = 0;
        D_0023BE40->page.unk68 = 0;
        register_unique_render_callback_up(draw_scrolling_menu_background);
        register_unique_render_callback_up(draw_install_overlay);
        AreaFade_Start(10);
        D_0023BE40->page.wait = 10;
        w->sub++;
        break;
    case 1:
        if (--D_0023BE40->page.wait == 0) {
            func_1DAC70();
            request_bank_twelve_sound_by_event(0);
            D_0024B090 = (DemoPages *)D_003137FC[0];
            memset(D_0024B090, 0, sizeof(DemoPages));
            w->sub++;
        }
        break;
    case 2:
        D_0024B090->pressed = pressed;
        func_0054C370(D_0024B090, w);
        if (D_0024B090->page == 100) {
            w->sub++;
        }
        break;
    case 3:
        AreaFade_Start(9);
        D_0023BE40->page.wait = 10;
        w->sub++;
        break;
    case 4:
        if (--D_0023BE40->page.wait == 0) {
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(draw_install_overlay);
            load_font_and_start_text_list(6);
#ifdef VERSION_F2_US
            set_text_no_shadow(0);
#endif
            flSndAllStop();
            AreaFade_ResetAndClearPause();
            func_001DAC60();
            func_1AEDF0();
            return_to_main_menu(w);
            func_0055F720();
            return;
        }
        break;
    }
    /* match: File 1 draws the page here once set up; File 2 draws from draw_install_overlay, and only the
       early return is left. */
    if (w->sub < 2) {
        return;
    }
}

void draw_options_menu(void);
void step_brightness_screen(void *unused, u16 pressed, u16 held);
void func_0055D0C0(void);
void step_pad_settings_screen(void *unused, u16 pressed, u16 held);
void step_sound_screen(void *unused, u16 pressed, u16 held);
void step_screen_position_screen(void *unused, u16 pressed, u16 held);
void step_data_screen(void *unused, u16 pressed, u16 held);
void func_0055EF20(void *unused, u16 pressed);
void step_quit_confirm_screen(void *unused, u16 pad);

#pragma push
#pragma optimization_level 4
/* File 2's options screen step: fades in and registers the drawing, lets the player pick a line
   (0x20 opens the picked line, 0x10 jumps to the last line, Exit, and leaves from there, up and down move), fades
   out, then runs the picked line's own screen.
   File 2 only. */
/* match: level 4 for the delay slots; the empty last cases make the jump tables one entry longer. */
void step_options_menu(OptionTask *w, u16 pressed, u16 held) {
    switch (OPT->step) {
    case 0:
        AreaFade_Start(8);
        OPT->timer = 20;
        OPT->step += 2;
        register_unique_render_callback_up(draw_scrolling_menu_background_part);
        register_unique_render_callback_up(draw_options_menu);
        return;
    case 1:
        if (--OPT->timer == 0) {
            OPT->timer = 20;
            OPT->step++;
        }
        AreaFade_Start(8);
        return;
    case 2:
        if (--OPT->timer == 0) {
            OPT->step++;
            return;
        }
        break;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            if (OPT->cursor != OPT->itemCount - 1) {
                OPT->cursor = OPT->itemCount - 1;
            } else {
                OPT->timer = 20;
                AreaFade_Start(7);
                OPT->step++;
                OPT->unk2 = 0;
                return;
            }
        }
        if (pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            OPT->timer = 10;
            AreaFade_Start(9);
            OPT->step++;
            OPT->unk2 = 0;
            return;
        } else {
            s32 keys = pressed | held;
            if ((keys & 1) && OPT->cursor != 0) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor--;
                return;
            } else if ((keys & 2) && OPT->cursor != OPT->itemCount - 1) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor++;
                return;
            }
        }
        break;
    case 4:
        if (--OPT->timer == 0) {
            unregister_render_callback(draw_options_menu);
            if (OPT->cursor == OPT->itemCount - 1) {
                unregister_render_callback(draw_scrolling_menu_background_part);
                Frame_RunSystemFrames(3);
                AreaFade_ResetAndClearPause();
                w->sub++;
                return;
            }
            OPT->step++;
            return;
        }
        break;
    case 5:
#ifndef VERSION_F2_PAL
        if (OPT->extended == 0) {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_screen_position_screen(w, pressed, held);
                break;
            case 4:
                step_data_screen(w, pressed, held);
                break;
            case 5:
                step_quit_confirm_screen(w, pressed);
                break;
            case 6:
                break;
            }
        } else
#endif
        {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_screen_position_screen(w, pressed, held);
                break;
            case 4:
                step_data_screen(w, pressed, held);
                break;
            case 5:
                step_quit_confirm_screen(w, pressed);
                break;
            case 6:
                func_0055EF20(w, pressed);
                break;
            case 7:
                break;
            }
        }
        break;
    }
}

#pragma pop

Item12 D_0056ADC0[16] = {
    { { 59, 0, 0, 0, 640, 448 } },
    { { 3, 0, 0, 32, 144, 56 } },
    { { 4, 0, 144, 32, 48, 56 } },
    { { 5, 0, 192, 32, 256, 56 } },
    { { 4, 256, 448, 32, 48, 56 } },
    { { 3, 0, 496, 32, 144, 56 } },
    { { 23, 0, 64, 96, 16, 16 } },
    { { 23, 256, 560, 96, 16, 16 } },
    { { 25, 0, 64, 296, 16, 16 } },
    { { 25, 256, 560, 296, 16, 16 } },
    { { 24, 0, 80, 96, 480, 16 } },
    { { 27, 0, 64, 112, 16, 184 } },
    { { 28, 0, 560, 112, 16, 184 } },
    { { 26, 0, 80, 296, 480, 16 } },
    { { 29, 0, 80, 112, 480, 184 } },
    { { 0, 0, 0, 0, 0, 0 } },
};
void func_0054BFF0(Item12 *t, s32 n, u32 color);
s32 measure_text_width(char *s);
char **get_hdd_install_msg_group(s32 a);



#define CW (&D_0023BE40->confirm)

Item12 D_0056B074[] __attribute__((aligned(4))) = {
    { { 20, 0, 236, 144, 16, 16 } },
};
char **get_hdd_settings_text(void);
void stop_three_stream_channels(void);

/* Clears the screen work's counters (the same function as in the shared title.c, which File 2 leaves out). It is
 * static and defined before its callers, as in the original unit: the compiler then knows it only writes v1, and
 * the callers keep v0 free of their own temporaries (a call to an unknown function would take v0 for them).
 * File 2 only. */
static void func_00549AC0(void) {
    CW->yes = 0;
    CW->step = 0;
    CW->unk1 = 0;
    CW->unkA = 0;
    CW->unk8 = 0;
    CW->unk6 = 0;
}

void yn_scecom_reboot(void);
void draw_quit_confirm_screen(void);

#define CHW (&D_0023BE40->choice)

typedef struct {
    s16 a, b;
} ChoicePair;
typedef struct {
    ChoicePair p[3];
} ChoiceBox;
typedef struct {
    s16 x, y, w, h;
} ChoicePos;
ChoicePos D_0056A520[8] = {
    { 192, 116, 256, 32 },
    { 208, 156, 224, 32 },
    { 192, 196, 256, 32 },
    { 208, 236, 224, 32 },
    { 240, 276, 160, 32 },
    { 214, 316, 208, 32 },
    { 240, 356, 160, 32 },
    { 0, 0, 0, 0 },
};
ChoicePos D_0056A570[8] = {
    { 192, 106, 256, 32 },
    { 208, 146, 224, 32 },
    { 192, 186, 256, 32 },
    { 208, 226, 224, 32 },
    { 240, 266, 160, 32 },
    { 214, 306, 208, 32 },
    { 240, 346, 160, 32 },
    { 240, 386, 160, 32 },
};
char **get_options_menu_text(void);

#pragma push
#pragma optimization_level 4
/* Draws the options menu: its frame, then the title and under it each option's line in a box (sel's lit while
   chosen). In the first layout the question has an extra line before it when there are no choices.
   File 2 only. */
/* match: level 4 for the loop bound's register order */
void draw_options_menu(void) {
    s16 *at;
    ChoiceBox box;
    s32 i;
    char **msg;
    s32 w;
    s32 size;
    s32 y;

    func_0054BFF0((Item12 *)D_0056A4C0, 6, -1);
    box = *(ChoiceBox *)D_0056A508;
    if (CHW->other == 0) {
        at = (s16 *)D_0056A520;
    } else {
        at = (s16 *)D_0056A570;
    }
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    msg = get_options_menu_text();
    for (i = 0; i < CHW->nChoices + 1; i++) {
        if (CHW->other == 0) {
            if (i == CHW->nChoices) {
                msg++;
            }
        }
        size = i == 0 ? 0x18 : 0x14;
        set_font_square_size(size);
        {
            s32 chars = measure_text_width(*msg);       /* match: a local, for the multiply's operand order */

            w = chars * (size / 2);
        }
        if (i != 0) {
            at++;
            box.p[1].b = *at++;
            at++;
            box.p[2].b = *at++;
            box.p[1].a = (0x280 - (w + 0x28)) / 2;
            box.p[2].a = w + 0x28;
            if (i - 1 == CHW->sel && CHW->chosen != 0) {
                func_0054BFF0((Item12 *)&box, 1, D_002496B4);
            } else {
                func_0054BFF0((Item12 *)&box, 1, D_002496B0);
            }
        }
        if (CHW->other == 0) {
            y = D_0056A560[i];
        } else {
            y = D_0056A5B0[i];
        }
        set_active_font_cursor_xy((0x280 - w) / 2, y);
        draw_text_at_cursor(*msg++);
    }
}
#pragma pop


#define AW (&D_0023BE40->adjust)

void set_screen_adjust(s32 x, s32 y);
void draw_screen_position_screen(void);

/* How far the picture moves, and in what steps across. */
#ifdef VERSION_F2_PAL
#define ADJUST_MAX 16
#define ADJUST_X_STEP 2
#else
#define ADJUST_MAX 10
#define ADJUST_X_STEP 1
#endif

/* The screen position screen: Circle (0x10) accepts, 0x4000 centres; held left and right (4, 8) move it across,
   up and down (1, 2) down in twos; on leaving, a changed position is kept and applied.
   File 2 only. */
void step_screen_position_screen(void *unused, u16 pressed, u16 held) {
    switch (AW->step) {
    default:
        return;
    case 0:
        AW->unk164 = 0;
        AW->timer = 10;
        AreaFade_Start(10);
        register_unique_render_callback_up(draw_screen_position_screen);
        AW->step++;
        break;
    case 1:
        if (--AW->timer == 0) {
            AW->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            AW->step++;
        } else {
            if (pressed & 0x4000) {
                request_bank_twelve_sound_by_event(4);
                AW->adjustX = 0;
                AW->adjustY = 0;
            }
            if (held & 8) {
                if (AW->adjustX < ADJUST_MAX) {
                    AW->adjustX += ADJUST_X_STEP;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 4) {
                if (AW->adjustX > -ADJUST_MAX) {
                    AW->adjustX -= ADJUST_X_STEP;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 2) {
                if (AW->adjustY < ADJUST_MAX) {
                    AW->adjustY += 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 1) {
                if (AW->adjustY > -ADJUST_MAX) {
                    AW->adjustY -= 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            set_screen_adjust(AW->adjustX, AW->adjustY);
        }
        break;
    case 3:
        AW->timer = 10;
        AreaFade_Start(9);
        AW->step++;
        break;
    case 4:
        if (--AW->timer == 0) {
            s8 x;
            AdjustWork *w;

            unregister_render_callback(draw_screen_position_screen);
            w = AW;
            x = w->adjustX;
            if (x != gOptions.adjustX || w->adjustY != gOptions.adjustY) {
                gOptions.adjustX = x;
                gOptions.adjustY = w->adjustY;
                func_0054A0C0();
                gOptionsUnsaved[0] = 1;
                func_00549AC0();
            } else {
                func_00549AC0();
            }
        }
        break;
    }
}


#define SW_ (&D_0023BE40->setting)

#define SND (&D_0023BE40->sound)

s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void stop_three_stream_channels(void);
void apply_stereo_mono_option(s32 sound);
void func_0055DF80(void);

/* The sound screen: Circle (0x10) accepts, 0x4000 restores the defaults; up and down pick output, music and
   effect volume, left and right change them (applied at once); on leaving, changes are kept.
   File 2 only. */
void step_sound_screen(void *unused, u16 pressed, u16 held) {
    switch (SND->step) {
    case 0:
        SND->timer = 0x14;
        AreaFade_Start(8);
        SND->step++;
        register_unique_render_callback_up(func_0055DF80);
        break;
    case 1:
        if (--SND->timer == 0) {
            SND->step++;
        }
        break;
    case 2:
        request_stream_or_prior_transition(0, 1, 0);
        SND->step++;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            stop_three_stream_channels();
            SND->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SND->sound = 0;
            SND->seVol = 7;
            SND->bgmVol = 7;
            apply_stereo_mono_option(SND->sound);
            apply_bgm_volume(SND->bgmVol);
            apply_se_volume(SND->seVol);
        } else {
            s32 pad = held | pressed;
            s32 v = func_0055D3C0(pad, SND->line, 3, 1);

            if (v != SND->line) {
                SND->line = v;
            } else {
                switch (SND->line) {
                default:
                    return;
                case 0:
                    v = func_0054A680(pad, SND->sound, 2, 1);
                    if (v != SND->sound) {
                        SND->sound = v;
                        apply_stereo_mono_option(SND->sound);
                    }
                    break;
                case 1:
                    v = func_0055D4B0(pad, SND->bgmVol, 8, 1);
                    if (SND->bgmVol != v) {
                        SND->bgmVol = v;
                        apply_bgm_volume(SND->bgmVol);
                    }
                    break;
                case 2:
                    v = func_0055D4B0(pad, SND->seVol, 8, 1);
                    if (SND->seVol != v) {
                        start_voice_member_5_stream(0, 0);
                        SND->seVol = v;
                        apply_se_volume(SND->seVol);
                    }
                    break;
                case 3:
                    break;
                }
            }
        }
        break;
    case 4:
        SND->timer = 10;
        AreaFade_Start(9);
        SND->step++;
        break;
    case 5:
        if (--SND->timer == 0) {
            u8 x;
            SoundWork *w;

            unregister_render_callback(func_0055DF80);
            stop_three_stream_channels();
            w = SND;
            x = w->sound;
            if (gOptions.sound != x || gOptions.seVol != w->seVol || gOptions.bgmVol != w->bgmVol) {
                gOptions.sound = x;
                gOptions.seVol = SND->seVol;
                gOptions.bgmVol = SND->bgmVol;
                func_0054A0C0();
                gOptionsUnsaved[0] = 1;
                func_00549AC0();
            } else {
                func_00549AC0();
            }
        }
        break;
    }
}

/* step_pad_settings_screen: step controller settings screen.
   The two-line settings screen: Circle (0x10) accepts, 0x4000 restores the defaults, up and down pick a line,
   left and right change it (turning vibration on rumbles the pad); on leaving, changes are kept and applied.
   File 2 only. */
void step_pad_settings_screen(void *unused, u16 pressed, u16 held) {
    switch (SW_->step) {
    default:
        return;
    case 0:
        SW_->timer = 10;
        AreaFade_Start(10);
        SW_->step++;
        register_unique_render_callback_up(func_0055D7A0);
        break;
    case 1:
        if (--SW_->timer == 0) {
            SW_->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SW_->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SW_->unk17 = 0;
            SW_->vibration = 1;
        } else {
            s32 pad = held | pressed;
            s32 v = func_0055D3C0(pad, SW_->line, 2, 1);

            if (v != SW_->line) {
                SW_->line = v;
            } else {
                switch (SW_->line) {
                case 0:
                    v = func_0054A680(pad, SW_->unk17, 6, 1);
                    if (v != SW_->unk17) {
                        SW_->unk17 = v;
                    }
                    break;
                case 1:
                    v = func_0055D4B0(pad, SW_->vibration, 2, 1);
                    if (v != SW_->vibration) {
                        SW_->vibration = v;
                        if (SW_->vibration == 1) {
                            start_vibration_pattern_ungated(0, 2);
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        SW_->timer = 10;
        AreaFade_Start(9);
        SW_->step++;
        break;
    case 4:
        if (--SW_->timer == 0) {
            u8 x;
            SettingWork *w;

            unregister_render_callback(func_0055D7A0);
            w = SW_;
            x = w->unk17;
            if (gOptions.buttonType != x || gOptions.vibration != w->vibration) {
                gOptions.buttonType = x;
                gOptions.vibration = w->vibration;
                func_0054A0C0();
                gOptionsUnsaved[0] = 1;
                func_00549AC0();
            } else {
                func_00549AC0();
            }
        }
        break;
    }
}

/* A box of the adjust screen (0xC bytes), lit (D_002496B0) or plain. */
typedef struct {
    s16 id;
    s8 lit;                 /* 0x2 */
    s8 flip;
    s16 x, y, w, h;
} LitBox;

LitBox D_0056A9F0[22] = {
    { 2, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 64, 32, 512, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 256, 192, 16, 16 },
    { 23, 0, 1, 368, 192, 16, 16 },
    { 25, 0, 0, 256, 304, 16, 16 },
    { 25, 0, 1, 368, 304, 16, 16 },
    { 24, 0, 0, 272, 192, 96, 16 },
    { 27, 0, 0, 256, 208, 16, 96 },
    { 28, 0, 0, 368, 208, 16, 96 },
    { 26, 0, 0, 272, 304, 96, 16 },
    { 29, 0, 0, 272, 208, 96, 96 },
    { 19, 0, 0, 312, 200, 16, 16 },
    { 20, 0, 0, 264, 248, 16, 16 },
    { 21, 0, 0, 360, 248, 16, 16 },
    { 22, 0, 0, 312, 296, 16, 16 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};
/* Positions of the three title lines. */
s16 D_0056AAF8[][2] = { { 242, 50 }, { 130, 414 }, { 320, 414 } };
char **get_screen_adjust_text(void);

/* func_0055D7A0: draw controller settings screen.
   Draws the controller settings screen (a render callback): its boxes (the picked line lit, the button rows in the
   layout's colour, the vibration on or off picture), the action names, the picked layout's three button lines, and
   the layout's letter. File 2's twin of the drawing in File 1's step_pad_settings_screen.
   File 2 only. */
/* match: the declaration order and the width temporary in the last loop give the original registers. */
void func_0055D7A0(void) {
    s32 k;
    s32 x;
    s32 y;
    s32 width;
    char **names;
    MenuText *t;
    char *s;
    s32 i;
    char **buttons;
    char **line;
    s32 off;
    s32 size;
    char ***layouts;
    char letter[8];

    for (k = 0, t = D_0056A650; k < 52; k++, t++) {
        if (k == 0x2C || k == 0x2E || (k == 0xD && SW_->vibration == 0) || (k == 0xE && SW_->vibration == 1)) {
            continue;
        }
        if (t->kind == 0) {
            func_0054BFF0((Item12 *)t, 1, -1);
        } else if (k >= 7 && k < 9) {
            if (k - 7 == SW_->line) {
                func_0054BFF0((Item12 *)t, 1, D_002496B4);
            } else {
                func_0054BFF0((Item12 *)t, 1, D_002496B0);
            }
        } else if (k >= 0x11 && k < 0x1E) {
            func_0054BFF0((Item12 *)t, 1, D_0056A8C0[SW_->unk17]);
        } else {
            func_0054BFF0((Item12 *)t, 1, D_002496B0);
        }
    }
    names = get_button_action_names();
    layouts = get_button_layout_lists();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 8; i++) {
        s = names[i];
        x = D_0056A5D0[i].x;
        y = D_0056A5D0[i].y;
        width = D_0056A5D0[i].w;
        off = (width - measure_text_width(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    buttons = layouts[SW_->unk17];
    for (; i < 11; i++) {
        x = D_0056A5D0[i].x;
        y = D_0056A5D0[i].y;
        width = D_0056A5D0[i].w;
        line = &buttons[i] - 8;   /* match: entry i - 8, with the offset applied after the index */
        off = (width - measure_text_width(*line) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(*line);
    }
    for (; i < 13; i++) {
        s = names[i - 3];
        x = D_0056A5D0[i].x;
        y = D_0056A5D0[i].y;
        width = D_0056A5D0[i].w;
        off = (width - measure_text_width(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    for (; i < 21; i++) {
        s = names[i - 3];
        if (i == 0x11 && SW_->vibration == 0) {
            continue;
        }
        if (i == 0x12 && SW_->vibration == 1) {
            continue;
        }
        x = D_0056A5D0[i].x;
        y = D_0056A5D0[i].y;
        if (i - 3 == 10) {
            size = 0x18;
            width = measure_text_width(s);
            x = (0x280 - width * 12) / 2;
        } else {
            size = 0x14;
        }
        set_font_square_size(size);
        set_active_font_cursor_xy(x, y);
        if (i == 0xF) {
            letter[0] = (s8)SW_->unk17 + 'A';
            letter[1] = '\0';
            draw_text_at_cursor(letter);
        } else {
            draw_text_at_cursor(s);
        }
    }
}

/* The numbers shown for the two directions. */
#ifdef VERSION_F2_PAL
#define SHOWN_X(v) (-((v) / 2))
#define SHOWN_Y(v) (-((v) / 2))
#else
#define SHOWN_X(v) (v)
#define SHOWN_Y(v) ((v) / 2)
#endif

/* The screen position screen: its boxes, a centred title and two lines, then the position across and down (down
   shown halved).
   File 2 only. */
void draw_screen_position_screen(void) {
    char buf[16];
    s32 i;
    LitBox *b;
    s32 size;
    char **msg;
    s32 x;
    s32 y;
    s32 v;

    msg = get_screen_adjust_text();
    for (b = D_0056A9F0, i = 0; i < 22; i++, b++) {
        if (b->lit == 0) {
            func_0054BFF0((Item12 *)b, 1, -1);
        } else {
            func_0054BFF0((Item12 *)b, 1, D_002496B0);
        }
    }
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 3; i++) {
        size = i == 0 ? 0x18 : 0x14;
        x = D_0056AAF8[i][0];
        y = D_0056AAF8[i][1];
        if (i == 0) {
            s32 chars = measure_text_width(msg[i]);

            chars *= size / 2;
            x = (0x280 - chars) / 2;
        }
        set_font_square_size(size);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[i]);
    }
    set_active_font_cursor_xy(0x120, 0xE8);
    v = D_0023BE40->saved.adjustX;
    if (v == 0) {
        strcpy(buf, D_0056C608);
    } else if (v > 0) {
        sprintf(buf, D_0056C610, SHOWN_X(v));
    } else {
        sprintf(buf, D_0056C618, SHOWN_X(v));
    }
    draw_text_at_cursor(buf);
    set_active_font_cursor_xy(0x120, 0x108);
    v = D_0023BE40->saved.adjustY;
    if (v == 0) {
        strcpy(buf, D_0056C620);
    } else if (v > 0) {
        sprintf(buf, D_0056C628, SHOWN_Y(v));
    } else {
        sprintf(buf, D_0056C630, SHOWN_Y(v));
    }
    draw_text_at_cursor(buf);
}


#define BW (&D_0023BE40->brightness)

/* One step down or up for a value off (its distance from 0x80), kept within 0x39..0xA3: below the centre a step is
   two, above it one; at the centre down is two and up one.
   File 2 only. */
static inline void LowerBrightness(u8 *v, s32 off) {
    if (off == 0) {
        *v -= 2;
    } else if (off > 0) {
        if (*v - 1 > 0x38) {
            *v -= 1;
        }
    } else {
        if (*v - 2 > 0x38) {
            *v -= 2;
        }
    }
}

/* Raises the brightness in *v by 1, or by 2 when off is negative, never going past 0xA4 unless off is 0.
   File 2 only. */
static inline void RaiseBrightness(u8 *v, s32 off) {
    if (off == 0) {
        *v += 1;
    } else if (off > 0) {
        if (*v + 1 < 0xA4) {
            *v += 1;
        }
    } else {
        if (*v + 2 < 0xA4) {
            *v += 2;
        }
    }
}

/* The brightness screen: Circle (0x10) accepts, 0x4000 centres; left and right (4, 8) move the value; on leaving,
   a changed brightness is kept and applied.
   File 2 only. */
void step_brightness_screen(void *unused, u16 pressed, u16 held) {
    switch (BW->step) {
    case 0:
        BW->unk164 = 0;
        BW->timer = 10;
        AreaFade_Start(10);
        BW->step++;
        register_unique_render_callback_up(func_0055D0C0);
        return;
    case 1:
        if (--BW->timer == 0) {
            BW->step++;
        }
        break;
    case 2:
        BW->unk1E = 0;
        BW->previous = gOptions.brightness;
        BW->step++;
        break;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            BW->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            BW->brightness = 0x80;
        } else {
            s32 pad = held | pressed;

            if (pad & 4) {
                s32 off = BW->brightness - 0x80;

                LowerBrightness(&BW->brightness, off);
                if (off != BW->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            } else if (pad & 8) {
                u8 *value = &BW->brightness;    /* match: held before the side is read */
                s32 off = *value - 0x80;

                RaiseBrightness(value, off);
                if (off != BW->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 4:
        BW->timer = 10;
        AreaFade_Start(9);
        BW->step++;
        break;
    case 5:
        if (--BW->timer == 0) {
            u8 previous;
            BrightnessWork *w;

            unregister_render_callback(func_0055D0C0);
            w = BW;
            previous = w->previous;
            if (previous != gOptions.brightness) {
                gOptions.brightness = w->brightness;
                func_0054A0C0();
                gOptionsUnsaved[0] = 1;
                func_00549AC0();
            } else {
                gOptions.brightness = previous;
                func_00549AC0();
            }
        }
        break;
    default:
        return;
    }
}

LitBox D_0056A8E0[20] = {
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 122, 240, 16, 16 },
    { 23, 0, 1, 504, 240, 16, 16 },
    { 25, 0, 0, 122, 288, 16, 16 },
    { 25, 0, 1, 504, 288, 16, 16 },
    { 24, 0, 0, 136, 240, 368, 16 },
    { 27, 0, 0, 122, 256, 16, 32 },
    { 28, 0, 0, 504, 256, 16, 32 },
    { 26, 0, 0, 136, 288, 368, 16 },
    { 29, 0, 0, 136, 256, 368, 32 },
    { 17, 0, 0, 128, 352, 128, 16 },
    { 17, 0, 0, 256, 352, 128, 16 },
    { 17, 0, 0, 384, 352, 128, 16 },
    { 18, 0, 0, 310, 320, 24, 24 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};       /* the brightness screen's boxes */


#define BRIGHT (&D_0023BE40->brightMenu)

extern s16 D_0056A9D0[][2];     /* the text lines' places */
extern f32 D_00249220;          /* the marker's travel per step */
extern char D_0056C5B8[], D_0056C5C0[], D_0056C5C8[];
char **get_brightness_screen_text(void);
void draw_brightness_overlay(void);

/* How far the brightness marker moves for v steps.
   File 2 only. */
static inline s32 Travel(s32 v) {
    return D_00249220 * v;
}

/* The brightness screen: its boxes (the sixth lit brighter), the marker moved by the brightness being set (shown
   as it goes), seven lines of text (the first centred and bigger) and the value from 0x80 (halved below it).
   File 2 only. */
void func_0055D0C0(void) {
    LitBox *b;
    s32 i;
    Item12 box;
    s32 v;
    char **msg;
    char buf[16];

    msg = get_brightness_screen_text();
    gOptions.brightness = BRIGHT->brightness;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    func_0054C240();
#endif
    for (b = D_0056A8E0, i = 0; i < 17; i++, b++) {
        if (b->lit == 0) {
            func_0054BFF0((Item12 *)b, 1, -1);
        } else if (i == 5) {
            func_0054BFF0((Item12 *)b, 1, D_002496B4);
        } else {
            func_0054BFF0((Item12 *)b, 1, D_002496B0);
        }
    }
    box = *(Item12 *)b;
    b++;
    v = BRIGHT->brightness - 0x80;
    if (v != 0) {
        if (v > 0) {
            s32 d = Travel(v);

            box.v[2] += d;
        } else {
            s32 d = Travel(-v / 2);

            box.v[2] -= d;
        }
    }
    func_0054BFF0(&box, 1, -1);
    for (i = 0; i < 2; i++, b++) {
        func_0054BFF0((Item12 *)b, 1, -1);
    }
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    func_0054C240();
#endif
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 7; i++) {
        s32 size = i == 0 ? 0x18 : 0x14;
        s32 x = D_0056A9D0[i][0];
        s32 y = D_0056A9D0[i][1];

        if (i == 0) {
            s32 chars = measure_text_width(msg[i]);

            chars *= size / 2;
            x = (0x280 - chars) / 2;
        }
        set_font_square_size(size);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[i]);
    }
    if (v == 0) {
        sprintf(buf, D_0056C5B8, v);
    } else if (v > 0) {
        sprintf(buf, D_0056C5C0, v);
    } else {
        sprintf(buf, D_0056C5C8, v / 2);
    }
    set_active_font_cursor_xy(0x20C, 0x158);
    draw_text_at_cursor(buf);
    draw_brightness_overlay();
}
#undef BRIGHT


#define DW (&D_0023BE40->data)

extern s32 gCurrentUpdatePatch[], gCurrentUpdatePatchWork[], gCurrentUpdatePatchInfo[];
s32 func_001C2E20(void);
void func_0055C590(void);
void draw_data_screen(void);
s32 step_dnas_data_check(s32 a, s32 b, s32 c);

/* The three-line data screen: Circle (0x10) leaves; 0x20 on line 0 or 1 asks about it (func_001C2A50), up and
   down move, and line 2 is a switch (gAutosaveOn) that 8 and 4 turn.
   File 2 only. */
void step_data_screen(void *unused, u16 pressed, u16 held) {
    switch (DW->step) {
    case 0:
        DW->unk164 = 0;
        DW->timer = 10;
        AreaFade_Start(10);
        DW->step++;
        register_unique_render_callback_up(draw_data_screen);
        break;
    case 1:
        if (--DW->timer == 0) {
            DW->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            DW->step = 8;
        } else if (pressed & PAD_OK) {
            switch (DW->line) {
            case 0:
                request_bank_twelve_sound_by_event(4);
                DW->step = 3;
                DW->yes = 0;
                break;
            case 1:
                request_bank_twelve_sound_by_event(4);
                DW->step = 4;
                DW->yes = 1;
                break;
            case 2:
                break;
            }
        } else if (held & 1) {
            DataWork *w = DW;

            if (w->line != 0) {
                w->line--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (held & 2) {
            if (DW->line <= 0) {
                request_bank_twelve_sound_by_event(2);
                DW->line++;
            }
        } else if (DW->line == 2) {
            if (pressed & 8) {
                if (gAutosaveOn[0] == 0) {
                    gAutosaveOn[0] = 1;
                    request_bank_twelve_sound_by_event(2);
                    DW->step = 6;
                }
            } else if (pressed & 4) {
                if (gAutosaveOn[0] == 1) {
                    gOptionsUnsaved[0] = 1;
                    gAutosaveOn[0] = 0;
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 3:
        func_001C2A50(1, 1);
        DW->step = 5;
        break;
    case 4:
        func_001C2A50(1, 2);
        DW->step = 7;
        break;
    case 5:
        if (func_001C2E20() == 0) {
            func_0055C590();
            DW->step = 2;
        }
        break;
    case 6:
        func_001C2A50(1, 3);
        DW->step = 5;
        break;
    case 7:
        if (func_001C2E20() == 0) {
            func_0055C590();
#ifndef VERSION_F2_PAL
            DW->unk190 = D_003137DD[0];
#endif
            DW->step = 10;
            reset_data_check_state();
        }
        break;
    case 8:
        DW->timer = 10;
        AreaFade_Start(9);
        DW->step++;
        break;
    case 9:
        if (--DW->timer == 0) {
            unregister_render_callback(draw_data_screen);
            func_00549AC0();
        }
        break;
    case 10:
        if (step_dnas_data_check(gCurrentUpdatePatch[0], gCurrentUpdatePatchWork[0], gCurrentUpdatePatchInfo[0]) != 0) {
            DW->step = 2;
            reset_update_patch_pointers();
        }
        break;
    }
}

/* The sound screen: its boxes (the picked line's lit), the two volume bars (lit up to each volume), the last
   two boxes, then the lines (mono or stereo, as sound says).
   File 2 only. */
void func_0055DF80(void) {
    s32 x;
    s32 y;
    s32 i;
    ChoiceBox box;
    s32 w;
    s32 size;
    char **msg;
    u8 *p;
    char **line;

    msg = get_sound_settings_text();
    for (p = D_0056AB10, i = 0; i < 13; i++, p += 0xC) {
        if (((LitBox *)p)->lit == 0) {
            func_0054BFF0((Item12 *)p, 1, -1);
        } else if (i >= 8 && i < 11) {
            if (i - 8 == SND->line) {
                func_0054BFF0((Item12 *)p, 1, D_002496B4);
            } else {
                func_0054BFF0((Item12 *)p, 1, D_002496B0);
            }
        } else {
            func_0054BFF0((Item12 *)p, 1, D_002496B0);
        }
    }
    for (; i < 20; i++, p += 0xC) {
        box = *(ChoiceBox *)p;
        if (i - 13 < SND->bgmVol) {
            func_0054BFF0((Item12 *)&box, 1, -1);
        } else {
            func_0054BFF0((Item12 *)&box, 1, 0xFF404040);
        }
        box.p[1].b += 0x30;
        func_0054BFF0((Item12 *)&box, 1, 0xFF404040);
        if (i - 13 < SND->seVol) {
            func_0054BFF0((Item12 *)&box, 1, -1);
        } else {
            func_0054BFF0((Item12 *)&box, 1, 0xFF404040);
        }
    }
    for (; i < 22; i++, p += 0xC) {
        box = *(ChoiceBox *)p;
        func_0054BFF0((Item12 *)&box, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 12; i++) {
        /* match: an if / else (a ?: makes a new temporary that takes its register after msg), and size and
           msg declared before p and line: saved registers go to the last declared first. */
        if (i == 0) {
            size = 0x18;
        } else {
            size = 0x14;
        }
        if (i == 2 && SND->sound != 0) {
            continue;
        }
        if (i == 3 && SND->sound == 0) {
            continue;
        }
        x = D_0056AC20[i][0];
        y = D_0056AC20[i][1];
        line = &msg[i];
        w = measure_text_width(*line);
        w *= size / 2;
        switch (i) {
        case 0:
            x = (0x280 - w) / 2;
            break;
        case 1:
        case 2:
        case 3:
            x += (0x68 - w) / 2;
            break;
        case 4:
        case 5:
            x += (0xBC - w) / 2;
            break;
        }
        set_font_square_size(size);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*line);
    }
}

char **get_save_load_settings_text(void);

/* The data screen: in the menu steps its two answer boxes (the picked line's lit) and lines 0-2 and 6; in the
   asking steps the frame and the question for the picked line. The lines 3-5 and the third box the code allows
   for never come up.
   File 2 only. */
void draw_data_screen(void) {
    s32 size;
    s32 i;
    s32 x;
    char **msg;
    s32 right;
    s32 w;
    ChoiceBox box;
    u8 *p;
    s32 y;

    msg = get_save_load_settings_text();
    switch (DW->step) {
    case 0:
    case 1:
    case 2:
    case 8:
    case 9:
        func_0054BFF0((Item12 *)D_0056AC50, 6, -1);
        for (i = 6, p = D_0056AC98; i < 8; i++) {
            box = *(ChoiceBox *)p;
            p += 0xC;
            w = measure_text_width(msg[i - 5]);
            if (i == 8) {
                right = w;
                w += 6;
            }
            w = w * 10 + 0x28;
            box.p[2].a = w;
            box.p[1].a = (0x280 - w) / 2;
            if (i == 8) {
                right = box.p[1].a + ((right + 2) * 12 + 0xC);
            }
            if (i - 6 == DW->line) {
                func_0054BFF0((Item12 *)&box, 1, D_002496B4);
            } else {
                func_0054BFF0((Item12 *)&box, 1, D_002496B0);
            }
        }
        func_0054BFF0((Item12 *)D_0056ACD4, 1, -1);
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0; i < 7; i++) {
            size = i == 0 ? 0x18 : 0x14;
            if (i < 3 || i > 5) {
                x = D_0056ADA0[i][0];
                y = D_0056ADA0[i][1];
                w = measure_text_width(msg[i]);
                switch (i) {
                case 0:
                case 1:
                case 2:
                    x = (0x280 - w * (size / 2)) / 2;
                    break;
                case 3:
                    x = (0x280 - (w + 6) * (size / 2)) / 2;
                    right = x + (w + 2) * (size / 2);
                    break;
                case 4:
                case 5:
                    x = right;
                    x += (0x30 - w * (size / 2)) / 2;
                    break;
                case 6:
                    break;
                }
                set_font_square_size(size);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(msg[i]);
            }
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        func_0054BFF0((Item12 *)D_0056ACE0, 0xF, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        /* match: by its own name, so the build finds this function's jump tables */
        y = D_0056ADA2[0];
        w = measure_text_width(msg[DW->line + 1]);
        set_active_font_cursor_xy((0x280 - w * 24 / 2) / 2, y);
        draw_text_at_cursor(msg[DW->line + 1]);
        break;
    }
}

void draw_file_source_prompt(void);

/* The confirmation prompt: draws it (draw_file_source_prompt) once faded in, picks with left and right
   (gFilesFromHddOption),
   Circle (0x10) accepts; then fades out and leaves (func_00549AC0).
   File 2 only. */
void func_0055EF20(void *unused, u16 pressed) {
    switch (CW->step) {
    default:
        return;
    case 0:
        stop_three_stream_channels();
        CW->unk164 = 0;
        CW->timer = 10;
        AreaFade_Start(10);
        CW->step++;
        register_unique_render_callback_up(draw_file_source_prompt);
        return;
    case 1:
        if (--CW->timer == 0) {
            CW->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            switch_file_source_hdd_or_disc(gFilesFromHddOption[0]);
            CW->step = 3;
        } else if (pressed & 8) {
            if (gFilesFromHddOption[0] == 1) {
                request_bank_twelve_sound_by_event(2);
                gFilesFromHddOption[0] = 0;
            }
        } else if (pressed & 4) {
            if (gFilesFromHddOption[0] == 0) {
                request_bank_twelve_sound_by_event(2);
                gFilesFromHddOption[0] = 1;
            }
        }
        break;
    case 3:
        CW->timer = 10;
        AreaFade_Start(9);
        CW->step++;
        break;
    case 4:
        if (--CW->timer == 0) {
            unregister_render_callback(draw_file_source_prompt);
            func_00549AC0();
        }
        break;
    }
}

/* A confirmation prompt's boxes and lines (gFilesFromHddOption picks the second set).
   File 2 only. */
void draw_file_source_prompt(void) {
    s32 i;
    char **msg;

    msg = get_hdd_settings_text();
    func_0054BFF0((Item12 *)D_0056B020, 6, -1);
    func_0054BFF0((Item12 *)D_0056B068, 1, D_002496B4);
    if (gFilesFromHddOption[0] == 0) {
        func_0054BFF0(D_0056B074, 1, -1);
    } else {
        func_0054BFF0((Item12 *)D_0056B080, 1, -1);
    }
    func_0054BFF0((Item12 *)D_0056B08C, 0xA, -1);
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 4; i++) {
        if (gFilesFromHddOption[0] == 1) {
            if (i == 1) {
                continue;
            }
        } else if (i == 2) {
            continue;
        }
        set_active_font_cursor_xy(D_0056B010[i][0], D_0056B010[i][1]);
        draw_text_at_cursor(msg[i]);
    }
    set_font_square_size(0x14);
    set_active_font_cursor_xy(0x88, 0xD4);
    draw_text_at_cursor(msg[gFilesFromHddOption[0] * 2 + 4]);
    draw_text_at_cursor(msg[gFilesFromHddOption[0] * 2 + 5]);
}

/* Where msg starts to stand centred, 10 pixels a character.
   File 2 only. */
static inline s32 CentreX(char *msg) {
    s32 w = measure_text_width(msg);

    return (0x280 - w * 10) / 2;
}

/* The question screen: three title lines, the two answers (the picked one by yes) and four lines under them.
   @bug: the answers are also formatted into line, which is never drawn.
   File 2 only. */
void draw_quit_confirm_screen(void) {
    char line[128];
    u32 x;
    char **msg;
    s32 y;
    s32 i;
    char *a;

    func_0054BFF0((Item12 *)D_0056B020, 6, -1);
    msg = get_hdd_settings_text();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_cursor_xy(CentreX(msg[8]), D_0056B010[0][1]);
    draw_text_at_cursor(msg[8]);
    set_font_square_size(0x14);
    x = CentreX(msg[9]);
    y = D_0056B010[1][1];
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(msg[9]);
    set_active_font_cursor_xy(x, y + 0x14);
    draw_text_at_cursor(msg[10]);
    a = get_plain_yes_no_label_unchecked(0);
    sprintf(line, D_0056C6C0, a, get_plain_yes_no_label_unchecked(1));
    set_active_font_cursor_xy(x + 0xA0, y + 0x28);
    if (CW->yes == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80000080);
    }
    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
    set_active_font_packed_rgba(0x80808080);
    draw_text_at_cursor(D_00560F68);
    if (CW->yes == 0) {
        set_active_font_packed_rgba(0x80000080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
    set_active_font_packed_rgba(0x80008080);
    set_font_square_size(0x14);
    x = CentreX(msg[11]);
    y = D_0056B010[2][1] + 0x50;
    for (i = 11; i < 15; i++, y += 0x14) {
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[i]);
    }
}

/* The yes/no steps of the quit screen: fade in, choose (8 and 4 switch, 0x20 takes it), fade out, then act: Yes
   runs yn_scecom_reboot, which leaves the game for the disc's guide program; No goes back.
   File 2 only. */
void step_quit_confirm_screen(void *unused, u16 pad) {
    switch (CW->step) {
    case 0:
        stop_three_stream_channels();
        CW->unk164 = 0;
        CW->timer = 10;
        AreaFade_Start(10);
        CW->step++;
        CW->yes = 0;
        register_unique_render_callback_up(draw_quit_confirm_screen);
        break;
    case 1:
        if (--CW->timer == 0) {
            CW->step++;
        }
        break;
    case 2:
        if ((pad & 8) || (pad & 4)) {
            CW->yes ^= 1;
            request_bank_twelve_sound_by_event(2);
        } else if (pad & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            CW->step++;
        }
        break;
    case 3:
        CW->timer = 10;
        AreaFade_Start(9);
        CW->step++;
        break;
    case 4:
        if (--CW->timer == 0) {
            unregister_render_callback(draw_quit_confirm_screen);
            if (CW->yes == 0) {
                func_00549AC0();
            } else {
                yn_scecom_reboot();
            }
        }
        break;
    }
}

extern s32 flPs2VIF1Control[];            /* the DMA channel and handler to remove */
char D_0056C6F0[] = "cdrom0:\\NTGUI2\\YN_FILEJ.BIN;1";           /* the program to load */
s32 flPS2DmaWait(void);
void RemoveIntcHandler(s32 ch, s32 id);
s32 sceGsSyncVCallback(s32 fn);

/* Leaves the game: shuts the machine's services down and loads another program (the disc's guide,
   cdrom0:\NTGUI2\YN_FILEJ).
   File 2 only. */
void yn_scecom_reboot(void) {
    stop_three_stream_channels();
    func_001A83F0();
    flPS2DmaWait();
    sceGsSyncPath(0, 0);
    close_card_sockets();
    flPADDestroy();
    end_power_off_thread();
    DIntr();
    DisableDmac(flPs2VIF1Control[0]);
    RemoveDmacHandler(flPs2VIF1Control[0], D_0028FCB8[0]);
    DisableIntc(0);
    RemoveIntcHandler(0, D_0024AC78);
    EIntr();
    end_movie_playback();
    sceGsSyncVCallback(0);
    sceCdInit(5);
    sceSifExitCmd();
    LoadExecPS2(D_0056C6F0, 2, &D_002496D0);
}

/* An install page's boxes (six past page 10, else fifteen) and its title (get_hdd_install_msg_group 0x10).
   File 2 only. */
void draw_install_prompt(void) {
    Item12 *t = D_0056ADC0;
    char **msg;
    s32 i;
    s32 width;

    if (D_0024B090->page > 10) {
        for (i = 0; i < 6; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    } else {
        for (i = 0; i < 15; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    msg = get_hdd_install_msg_group(0x10);
    width = measure_text_width(msg[0]);
    set_active_font_cursor_xy((0x280 - width * 10) / 2, 0x32);
    draw_text_at_cursor(msg[0]);
}

Item12 D_0056AE80[16] = {
    { { 59, 0, 0, 0, 640, 448 } },
    { { 3, 0, 0, 32, 144, 56 } },
    { { 4, 0, 144, 32, 48, 56 } },
    { { 5, 0, 192, 32, 256, 56 } },
    { { 4, 256, 448, 32, 48, 56 } },
    { { 3, 0, 496, 32, 144, 56 } },
    { { 23, 0, 64, 96, 16, 16 } },
    { { 23, 256, 560, 96, 16, 16 } },
    { { 25, 0, 64, 176, 16, 16 } },
    { { 25, 256, 560, 176, 16, 16 } },
    { { 24, 0, 80, 96, 480, 16 } },
    { { 27, 0, 64, 112, 16, 64 } },
    { { 28, 0, 560, 112, 16, 64 } },
    { { 26, 0, 80, 176, 480, 16 } },
    { { 29, 0, 80, 112, 480, 64 } },
    { { 0, 0, 0, 0, 0, 0 } },
};
Item12 D_0056AF40[4] = {
    { { 30, 0, 64, 200, 16, 16 } },
    { { 31, 0, 80, 200, 480, 16 } },
    { { 30, 256, 560, 200, 16, 16 } },
    { { 32, 0, 68, 204, 0, 8 } },
};

/* An install page: its boxes, the progress bar (page 10 has none), the two prompts and the heading (as File 1's
   HddInstall_DrawProgress).
   File 2 only. */
void draw_install_progress(void) {
    Item12 bar;
    Item12 *t;
    f32 len;
    s32 i;
    s32 width;
    char **msg;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    func_0054BFF0(D_0056AE80, 0xF, -1);
    if (D_0024B090->page != 10) {
        len = D_0024B090->percent;
        if (len < 0.0f) {
            len = 0.0f;
        }
        for (t = D_0056AF40, i = 0; i < 3; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
        bar = *t;
        bar.v[4] = D_00249224 * len;
        func_0054BFF0(&bar, 1, -1);
        func_0054D050();
        set_font_square_size(0x12);
        msg = get_hdd_install_msg_group(9);
        set_active_font_cursor_xy(D_002496B8[0][0], D_002496B8[0][1]);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(D_002496B8[1][0], D_002496B8[1][1]);
        draw_text_at_cursor(msg[1]);
    }
    set_font_square_size(0x14);
    msg = get_hdd_install_msg_group(0x10);
    width = measure_text_width(msg[0]);
    set_active_font_cursor_xy((0x280 - width * 10) / 2, 0x32);
    draw_text_at_cursor(msg[0]);
}


typedef struct {
    u8 unk0[0x24];
    s32 value;              /* 0x24 */
} ValueWork;

/* Draws value in digits (gCollectionLayout[22]'s picture ids from 0x15), right to left.
   File 2 only. */
void Shop_DrawPoints(ValueWork *w) {
    MenuText2 item = gCollectionLayout[22];
    s32 v;

    v = w->value;
    if (v < 0) {
        v = 0;
    }
    do {
        item.id = v % 10 + 0x15;
        func_0054BDB0(&item, gCollectionFonts, 1, -1);
        item.x -= 0x10;
        v /= 10;
    } while (v > 0);
}

/* Starts the wheel moving to the new entry.
   File 2 only. */
static inline void StartWheelMove(WheelState *s, WheelListWork *w) {
    func_00545A70(w);
    request_bank_twelve_sound_by_event(5);
    w->wrapped = 0;
    func_0055B3B0(s, w);
    w->unk14 = 8;
    w->unk7910 = 0;
}

/* When the wheel's row has no picks, steps to the next row (back: the previous one) and, if it moved,
   switches to it: 1 then. Otherwise shows the row's count: 0.
   File 2 only. */
s32 skip_empty_wheel_row(WheelState *s, WheelListWork *w) {
    s32 n;
    s32 cur;

    s->unkD = 0;
    cur = s->first;
    n = cur;
    if (w->count[cur] == 0) {
        do {
            if (w->back == 0) {
                if (++n > 7) {
                    n = 0;
                }
            } else {
                if (--n < 0) {
                    n = 7;
                }
            }
            if (cur == n) {
                return 0;
            }
        } while (n == cur);
        if (n != cur) {
            StartWheelMove(s, w);
            return 1;
        }
    }
    w->shown = w->count[(u8)cur];   /* match: cur masked again; a u8 cur re-extends it in the loop too */
    return 0;
}

/* Takes id out of row's picked list, closing the gap.
   File 2 only. */
static void remove_picked_id(PickWork *w, s32 row, s32 unused, s32 id) {
    s32 n = w->count[row];
    s32 *p;
    s32 i;

    if (n > 0) {
        p = w->list[row];
        for (i = 0; i < n; p++, i++) {
            if (*p == id) {
                break;
            }
        }
        if (i == n) {
            return;
        }
        for (; i < n - 1; p++, i++) {
            p[0] = p[1];
        }
        *p = -1;
        w->count[row]--;
    }
}

#pragma push
#pragma optimization_level 4
/* Moves each wheel entry a frame, eased by a sine: past the end it comes back round (forward at 680 to -40,
   back the other way); entries stop on their new place.
   File 2 only. */
/* match: level 4, or the entry's element addresses are not kept in registers */
void move_wheel_entries(WheelState *s, WheelListWork *w) {
    s32 i;
    s32 n;
    s32 last;

    n = w->n;
    last = n - 1;
    for (i = 0; i < n; i++) {
        w->phase[i] = (w->phase[i] + w->phaseStep[i]) & 0x7FFF;
        w->from[i] += w->step[i] * flSin(D_002491B4 * (f32)(u32)(u16)w->phase[i] / 65536.0f);
        if (w->back == 0) {
            if (w->place[i] == last) {
                if (680.0f <= w->from[i]) {
                    w->from[i] = -40.0f;
                    w->wrapped = 0;
                }
                if (w->wrapped == 0) {
                    if (!(w->from[i] < w->to[i])) {
                        w->from[i] = w->to[i];
                        w->step[i] = 0.0f;
                        w->phaseStep[i] = 0;
                    }
                }
            } else if (!(w->from[i] < w->to[i])) {
                if (w->near[i] != 0) {
                    w->from[i] = w->to[i];
                    w->step[i] = 0.0f;
                    w->phaseStep[i] = 0;
                }
            }
        } else {
            if (w->place[i] == 0) {
                if (!(-40.0f < w->from[i])) {
                    w->from[i] = 680.0f;
                    w->wrapped = 0;
                }
                if (w->wrapped == 0) {
                    if (w->from[i] <= w->to[i]) {
                        w->from[i] = w->to[i];
                        w->step[i] = 0.0f;
                        w->phaseStep[i] = 0;
                    }
                }
            } else if (w->from[i] <= w->to[i]) {
                if (w->near[i] != 0) {
                    w->from[i] = w->to[i];
                    w->step[i] = 0.0f;
                    w->phaseStep[i] = 0;
                }
            }
        }
        w->angle[i] = (s32)w->from[i];
    }
}
#pragma pop

/* Sets wheel element n up (as CharScreen_PlacePictures for File 2's list screen): entries 0-8 hidden off the wheel's
   third place, 9-0x12 hidden on their own places, and the rest of its pieces shown or sized.
   File 2 only. */
void setup_wheel_element(UiElem *e, s32 n) {
    switch (n) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        e->visible = 0;
        e->bx = D_00569F70[2][0] - 0x23;
        e->by = D_00569F70[2][1];
        break;
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
        n -= 9;
        e->visible = 0;
        e->bx = D_00569F70[n][0];
        e->by = D_00569F72[n][0];
        break;
    case 0x13:
        e->visible = 1;
        break;
    case 0x18:
    case 0x19:
        e->bw = 0x1E;
        e->bh = 0x1E;
        break;
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x37:
    case 0x38:
    case 0x61:
        e->visible = 1;
        break;
    default:
        e->visible = 0;
        break;
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
/* Puts the wheel's n entries at their places from entry 0.
   File 2 only. */
/* match: level 4 with lifetimes off gives the original's registers in the two loops */
void place_wheel_entries(WheelState *s, WheelListWork *w) {
    s32 i;
    s32 j;
    s32 last;
    s32 n = w->n;
    s32 k;

    s->first = 0;
    s->unkD = 0;
    k = s->first;
    last = n - 1;
    for (i = 0; i < n; i++) {
        w->place[i] = i - k;
        if (w->place[i] < 0) {
            w->place[i] += n;
        }
    }
    /* The original keeps a wrapping index here and does not use it. */
    k = s->first;
    for (j = 0; j < n; j++) {
        w->angle[j] = D_00569F70[j][0];
        if (++k > last) {
            k = 0;
        }
    }
}
#pragma pop

UiDef D_005692A0[9] = {
    { 1, 0, 0, 0, 0, 0, 60, 128, 0, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 56, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 112, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 168, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 224, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 280, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 336, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 392, 128, 56, 128 },
    { 1, 0, 0, 0, 0, 0, 60, 128, 448, 128, 56, 128 },
};
SpriteBox D_0056A030[15] = {
    { 68, 76, 32, 32, 0xFFFFFFFFU, 64, 192, 32, 32 },
    { 540, 76, 32, 32, 0xFFFFFFFFU, 96, 192, 32, 32 },
    { 68, 340, 32, 32, 0xFFFFFFFFU, 64, 256, 32, 32 },
    { 540, 340, 32, 32, 0xFFFFFFFFU, 96, 256, 32, 32 },
    { 76, 108, 488, 232, 0xFFFFFFFFU, 74, 224, 16, 32 },
    { 100, 76, 440, 32, 0xFFFFFFFFU, 88, 192, 16, 32 },
    { 100, 340, 440, 32, 0xFFFFFFFFU, 88, 256, 16, 32 },
    { 68, 76, 32, 32, 0xFFFFFFFFU, 0, 192, 32, 32 },
    { 540, 76, 32, 32, 0xFFFFFFFFU, 32, 192, 32, 32 },
    { 68, 340, 32, 32, 0xFFFFFFFFU, 0, 256, 32, 32 },
    { 540, 340, 32, 32, 0xFFFFFFFFU, 32, 256, 32, 32 },
    { 68, 108, 32, 232, 0xFFFFFFFFU, 0, 224, 32, 16 },
    { 540, 108, 32, 232, 0xFFFFFFFFU, 32, 224, 32, 16 },
    { 100, 76, 440, 32, 0xFFFFFFFFU, 24, 192, 16, 32 },
    { 100, 340, 440, 32, 0xFFFFFFFFU, 24, 256, 16, 32 },
};

/* Sets choice element 0x5F's picture for kind k from its definition, when that element is in use.
   File 2 only. */
void set_choice_picture(RankWork *w, s32 k) {
    UiDef *d;
    UiElem *e;

    switch (k) {
    case 0:
        d = D_00569AC0;
        d++;
        break;
    case 1:
        d = D_00569B30;
        break;
    case 2:
        d = D_00569B30;
        d++;
        break;
    default:
        return;
    }
    if (d->page != 0xFF) {
        /* match: the element's address in two steps, as the original forms it. */
        e = w->choice;
        e += 0x5F;
        if (e->used == 1) {
            func_005518F0(e, d, -1);
        }
    }
}

UiDef D_00568C70[13] = {
    { 34, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 25, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 27, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 26, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 23, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 24, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 28, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 29, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 30, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 31, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 32, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 33, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 0, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
};

/* As setup_choice_rank_elements, for the screen's own elements (from D_00568C70): hides 0x23-0x3D, 0-0xC and
   0x24-0x3A, then sets 0x3E-0x62 and 0x63 up for the picked entry's rank.
   File 2 only. */
void setup_rank_elements(SelectWork *w) {
    UiElem *e;
    s32 i;
    s32 k;
    UiElem *first;
    UiDef *d = D_00568C70;

    /* match: the first loop's own counter and pointer; sharing the others' swaps their registers. */
    for (first = &w->elems[35], k = 35; k < 62; k++, first++) {
        first->visible = 0;
    }
    for (e = &w->elems[0], i = 0; i < 13; i++, e++) {
        e->visible = 0;
    }
    for (e = &w->elems[36], i = 36; i < 59; i++, e++) {
        e->visible = 0;
    }
    for (e = &w->elems[62], i = 62; i < 99; i++, e++) {
        if (i == 0x3F) {
            func_005518F0(e, &d[0x29], -1);
            e->used = 1;
        }
        if (w->file[w->cur] >= 6) {
            if (i == 0x3E) {
                e->visible = 0;
            } else if (i == 0x3F) {
                e->visible = 1;
                e->bx -= 0x50;
            } else {
                e->visible = 1;
            }
        } else {
            e->visible = 1;
        }
    }
    e = &w->elems[99];
    func_005518F0(e, &d[0x4D], -1);
    e->used = 1;
    e->visible = 1;
    if (w->file[w->cur] >= 6) {
        e->bx -= 0x50;
    }
    for (e = &w->elems[83], i = 83; i < 88; i++, e++) {
        e->visible = 0;
    }
    w->elems[67].bh = w->itemBarHeight[w->file[w->cur]];
    w->scroll = 0;
}

/* Sets the choice screen's elements 0x39-0x5D and 0x6A up for the picked entry's rank, and hides
   0x4E-0x52.
   File 2 only. */
void setup_choice_rank_elements(RankWork *w) {
    UiElem *e;
    s32 i;
    UiDef *d = D_005692A0;

    for (e = &w->choice[57], i = 57; i < 94; i++, e++) {
        if (i == 0x3A) {
            func_005518F0(e, &d[0x3A], -1);
            e->used = 1;
        }
        if (w->rank[w->cur] >= 6) {
            if (i == 0x39) {
                e->visible = 0;
            } else if (i == 0x3A) {
                e->visible = 1;
                e->bx -= 0x50;
            } else {
                e->visible = 1;
            }
        } else {
            e->visible = 1;
        }
    }
    e = &w->choice[106];
    func_005518F0(e, &d[0x66], -1);
    e->used = 1;
    e->visible = 1;
    if (w->rank[w->cur] >= 6) {
        e->bx -= 0x50;
    }
    for (e = &w->choice[78], i = 78; i < 83; i++, e++) {
        e->visible = 0;
    }
    w->choice[62].bh = w->height[w->rank[w->cur]];
    w->unk8574 = 0;
}

/* match: only -O4 hoists this function's constants and its last index as the original does. */
#pragma push
#pragma optimization_level 4
/* Starts each wheel entry's move to the next place (back: the previous one): from and to on the wheel
   (680 around, entries 40 apart past the end), the step per frame, and whether it's a short one.
   File 2 only. */
void func_0055B3B0(WheelState *s, WheelListWork *w) {
    s32 next;
    s32 i;
    s32 last;
    s32 n;
    f32 d;

    n = w->n;
    last = n - 1;
    for (i = 0; i < n; i++) {
        if (w->back == 0) {
            next = w->place[i] + 1;
            if (next > last) {
                next = 0;
            }
        } else {
            next = w->place[i] - 1;
            if (next < 0) {
                next = last;
            }
        }
        w->from[i] = D_00569F70[w->place[i]][0];
        w->to[i] = D_00569F70[next][0];
        w->phase[i] = 0;
        if (w->back == 0) {
            if (w->place[i] == last) {
                d = (680.0f - w->from[i]) + (40.0f + w->to[i]);
                w->wrapped = 1;
            } else {
                d = w->to[i] - w->from[i];
            }
            w->step[i] = 2.0f * (d / 8.0f);
        } else {
            if (w->place[i] == 0) {
                d = w->from[i] + (40.0f + (680.0f - w->to[i]));
                w->wrapped = 1;
            } else {
                d = w->from[i] - w->to[i];
            }
            w->step[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        if (d >= 100.0f) {
            w->near[i] = 0;
        } else {
            w->near[i] = 1;
        }
        w->phaseStep[i] = 0x1000;
    }
    w->elems[24].visible = 0;
    w->elems[25].visible = 0;
}
#pragma pop

/* Steps the wheel off an entry that shouldn't stay picked (9 never moves; 8 only with picks): off one of
   the two entries the options name once their ids are gone, and off 6 while unkACF4 is set. 1 when it moved.
   File 2 only. */
s32 step_wheel_off_entry(WheelState *s, WheelListWork *w) {
    s32 i;
    s32 n;
    s32 start;

    n = w->n;
    s->unkD = 0;
    i = s->first;
    if (i == 9) {
        return 0;
    }
    if (i == 8 && func_00552060((u8 *)w) == 0) {
        return 0;
    }
    if ((i == D_00308078[0] && D_00308080[0] == 0) ||
        (i == D_00308088[0] && D_0030808C[0] == 0 && D_00308075[0] != 0)) {
        start = i;
        do {
            if (w->back == 0) {
                if (++i > n - 1) {
                    i = 0;
                }
            } else {
                if (--i < 0) {
                    i = n - 1;
                }
            }
            if (start == i) {
                return 0;
            }
        } while (i == s->first);
        if (i != s->first) {
            StartWheelMove(s, w);
            return 1;
        }
    } else if (w->unkACF4 != 0) {
        if (i == 6) {
            StartWheelMove(s, w);
            return 1;
        }
    }
    return 0;
}

s32 flReloadTexture(s32 n, s32 *handles);

/* Draws D_0056A030's pieces (u1 and v1 given as sizes) with the resource cache's picture 0xC.
   File 2 only. */
void draw_screen_pieces(void) {
    s32 tex;
    SpriteBox s;
    s32 i;
    SpriteBox *p;

    draw_transition_panel_10();
    tex = rescache_lookup_current(0xC);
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
        for (p = D_0056A030, i = 0; i < 15; i++) {
            s = *p;
            p++;
            s.u1 += s.u0;
            s.v1 += s.v0;
            Sprite2D_DrawTexRectScreen(&s);
        }
    }
}

extern void *gAdxt[];      /* ADXT handles */
char D_0056C4A0[] = "demo/opening.adx";       /* the music's file names */
char D_0056C4C0[] = "demo/Staffroll.adx";
char D_0056C4E0[] = "demo\\s400000a.adx";
char D_0056C500[] = "demo\\s060103a.adx";
void ADXT_EntryAfs(void *adxt, s32 patid, s32 fid);

/* Starts the music for kind (0 and 1 under the movie, 2 an ADX file picked by pick[1]'s language) and notes
   how in D_0024B084 (for finish_scene_when_movie_ends).
   File 2 only. */
void start_scene_music(s32 kind, s8 *pick) {
    char path[128];
    s32 id;

    gOptionsMovieKind[0] = 2;
    switch (kind) {
    case 0:
        prepare_stream_channel_afs_start(0, 0, (s32)D_0056C4A0, 0);
        func_0034E310();
        D_0024B084 = 2;
        break;
    case 1:
        if (pick[1] == 1) {
            prepare_stream_channel_afs_start(0, 0, (s32)D_0056C4C0, 0);
            func_34DC50(0);
        } else {
            func_34DC50(pick[3] + 1);
        }
        D_0024B084 = 2;
        break;
    case 2:
        if (pick[1] == 0) {
            Movie_PlayOpening(0);
            strcpy(path, D_0056C4E0);
        } else {
            Movie_PlayOpening(1);
            strcpy(path, D_0056C500);
        }
        D_0024B084 = 0;
        id = lookup_sound_archive_name(path);
        if (id >= 0) {
            ADXT_EntryAfs(gAdxt[0], 3, id);
            restart_stream_backend(0);
            pause_ADXT_channel(0);
            D_0024B084 = 1;
        }
        break;
    }
}

s32 func_001C2E20(void);
void draw_screen_pieces(void);

/* The pick screen's task step: fades in, runs func_001C2A50 until func_001C2E20 is done, then leaves (or, with
   gSaveJustLoaded set, sets D_00308092 and the task's launch flag, as the select screen does to start a game).
   File 2 only. */
void func_0055BC70(u8 *task) {
    ScreenWork *w = D_0024B080;

    w->held = D_003063E8[0];
    w->pressed = gMenuPad.pressed;
    /* match: the repeat word is read as 16 bits */
    w->nav = (u16)D_003063F8[0] | w->pressed;
    switch (w->step) {
    default:
        return;
    case 0:
        gSaveJustLoaded[0] = 0;
        AreaFade_Start(10);
        w->wait = 10;
        w->step++;
        register_unique_render_callback_up(draw_screen_pieces);
        break;
    case 1:
        if (--w->wait == 0) {
            func_001C2A50(3, 2);
            w->step++;
        }
        break;
    case 2:
        if (func_001C2E20() == 0) {
            w->step = 0xC;
        }
        break;
    case 3:
        break;
    case 0xC:
        w->step++;
        w->wait2 = 0x14;
        AreaFade_Start(7);
        break;
    case 0xD:
        if (--w->wait2 == 0) {
            unregister_render_callback(draw_screen_pieces);
            AreaFade_ResetAndClearPause();
            if (gSaveJustLoaded[0] == 0) {
                return_to_main_menu(task);
            } else {
                gSaveJustLoaded[0] = 0;
                D_00308092[0] = 1;
                ((TitleWork *)task)->launch = 1;
            }
        }
        break;
    }
}

/* Starts a recorded scene (rec: stage, two numbers, a letter; stage -1: none, -1): early stages play their
   music (start_scene_music), later ones show the line's message (stage 6's 9-2 and 10 add a second) and its voice
   file.
   File 2 only. */
s32 start_recorded_scene(s8 *rec) {
    char path[128];
    s32 id;

    D_0024B088 = 0;
    if (rec[0] == -1) {
        return -1;
    }
    D_003137BA[0] = rec[0];
    if (func_0034E4B0(D_003137BA[0]) == -1 || D_003137BA[0] < 6) {
        start_scene_music(D_003137BA[0], rec);
        return 0;
    }
    load_scenario_movie_archive();
    load_scenario_env_archive(D_003137BA[0]);
    if (D_003137BA[0] == 6 && rec[1] == 9 && rec[2] == 2) {
        gGame.msgCount = 2;
        gGame.msgs[0][0] = rec[1];
        gGame.msgs[0][1] = rec[2];
        gGame.msgs[0][2] = rec[3];
        gGame.msgs[1][0] = 0x17;
        gGame.msgs[1][1] = 0;
        gGame.msgs[1][2] = rec[3];
    } else if (D_003137BA[0] == 6 && rec[1] == 10) {
        gGame.msgCount = 2;
        gGame.msgs[0][0] = rec[1];
        gGame.msgs[0][1] = rec[2];
        gGame.msgs[0][2] = 0;
        gGame.msgs[1][0] = 0x17;
        gGame.msgs[1][1] = 0;
        gGame.msgs[1][2] = rec[3];
    } else {
        gGame.msgCount = 1;
        gGame.msgs[0][0] = rec[1];
        gGame.msgs[0][1] = rec[2];
        gGame.msgs[0][2] = rec[3];
    }
    gOptions.inGame = 1;
    gOptionsMovieKind[0] = 1;
    func_34D220();
    D_0024B084 = 0;
    sprintf(path, D_0056C520, rec[0], rec[1], rec[2]);
    {
        s32 letter = rec[3];
        u32 n = strlen(path);

        path[n] = letter + 'a';
        path[n + 1] = 0;
    }
    strcat(path, D_0056C538);
    id = lookup_sound_archive_name(path);
    if (id >= 0) {
        ADXT_EntryAfs(gAdxt[0], 3, id);
        restart_stream_backend(0);
        pause_ADXT_channel(0);
        D_0024B084 = 1;
    }
    return 0;
}

/* 1 once the screen's movie is over (Movie_IsRunning is 0); it stops the screen's music then.
   File 2 only. */
s32 finish_scene_when_movie_ends(void) {
    switch (D_0024B084) {
    case 0:
    case 1:
        if (Movie_IsRunning() == 0) {
            D_0024B084 = 0;
            stop_stream_channel_after_backend_noop(0);
            return 1;
        }
        break;
    case 2:
        if (Movie_IsRunning() == 0) {
            D_0024B084 = 0;
            stop_stream_channel(0);
            return 1;
        }
        break;
    }
    return 0;
}

/* The list screen's rows and counts (views of the screen work). */
typedef struct {
    u8 unk0[0x759C];
    s32 unk759C;            /* 0x759C */
    u8 unk75A0[0x790C - 0x75A0];
    s32 unk790C;            /* 0x790C */
    u8 unk7910[0x8B80 - 0x7910];
    s32 unk8B80;            /* 0x8B80 */
    u8 unk8B84[0xACF4 - 0x8B84];
    s32 unkACF4;            /* 0xACF4 */
} RowsWork;

/* Eight rows, and one more for the picked entries' total when there are any.
   File 2 only. */
static inline void CountRows(PickWork *w) {
    ((RowsWork *)w)->unk790C = 8;
    if (func_00552060((u8 *)w) != 0) {
        ((RowsWork *)w)->unk8B80 = ((RowsWork *)w)->unk790C;
        ((RowsWork *)w)->unk790C++;
    } else {
        ((RowsWork *)w)->unk8B80 = -1;
    }
}

/* Rebuilds the pick lists for mode (0 a plain count; 1-3 also take out the ids the options name, and id
   0x5B from row 6 while unkACF4 is set), then counts the rows.
   File 2 only. */
void rebuild_pick_lists(PickWork *w, s32 mode) {
    RowsWork *r = (RowsWork *)w;

    func_00552160(w);
    switch (mode) {
    case 0:
        r->unkACF4 = 0;
        if (D_00308076[0] == 0) {
            r->unk790C = 8;
            r->unk8B80 = -1;
        } else {
            CountRows(w);
        }
        return;
    case 1:
        if (D_0030808C[0] == 0x5B) {
            r->unkACF4 = 0;
        }
        if (D_00308080[0] != 0) {
            remove_picked_id(w, D_00308078[0], 0, find_unlock_file_index(w, D_00308080[0]));
        }
        if (r->unkACF4 != 0) {
            remove_picked_id(w, 6, 0, find_unlock_file_index(w, 0x5B));
        }
        break;
    case 2:
    case 3:
        if (D_0030808E[0] == 0x5B) {
            r->unkACF4 = 0;
        }
        if (D_00308080[0] != 0) {
            remove_picked_id(w, D_00308078[0], 0, find_unlock_file_index(w, D_00308080[0]));
        }
        if (D_0030808C[0] != 0) {
            remove_picked_id(w, D_00308088[0], 0, find_unlock_file_index(w, D_0030808C[0]));
        }
        if (r->unkACF4 != 0) {
            remove_picked_id(w, 6, 0, find_unlock_file_index(w, 0x5B));
        }
        break;
    }
    if (D_00308076[0] != 0) {
        CountRows(w);
        if (r->unk759C != 0) {
            r->unk790C++;
        }
    } else {
        r->unk790C = 8;
        r->unk8B80 = -1;
    }
}


#define RW (&D_0023BE40->record)

/* A player's entries in the system save: bits from 0xA28. */
typedef struct {
    u8 unk0[0xA28];
    u32 got[1];
} RecordBits;

Item12 D_0056B170[9] = {
    { { 59, 0, 0, 0, 640, 448 } },
    { { 3, 0, 0, 32, 144, 56 } },
    { { 4, 0, 144, 32, 48, 56 } },
    { { 5, 0, 192, 32, 256, 56 } },
    { { 4, 256, 448, 32, 48, 56 } },
    { { 3, 0, 496, 32, 144, 56 } },
    { { 37, 0, 272, 418, 18, 16 } },
    { { 0, 1, 160, 176, 320, 32 } },
    { { 0, 1, 160, 216, 320, 32 } },
};
char **get_character_log_menu_text(void);
s32 fill_player_records_menu(s32 a);
s32 fill_character_records_menu(s32 id, s32 entry, s32 player);
s32 fill_character_entries_menu(s32 id, s32 player);
s32 func_00561E20(s32 id, s32 player);
s32 list_opened_entries(s32 player);
void fill_picked_list(RecordWork *w, u32 kind, s32 b);
void draw_records_menu(void);

char D_0056C8D8[] = "<c3>%s %s<c0>";
char D_0056C8F0[] = "    %4d%s/%4d%s";
char D_0056C900[] = "KEVIN =%4d%s  MARK  =%4d%s  JIM   =%4d%s";
char D_0056C930[] = "GEORGE=%4d%s  DAVID =%4d%s  ALYSSA=%4d%s";
char D_0056C960[] = "YOKO  =%4d%s  CINDY =%4d%s  %s=%4d%s";
char D_0056C990[] = "    %4d%s%2d%s%2d%s";
char D_0056C9A8[] = "    %7d%s";
char D_0056C9B8[] = "    %d%s";
char D_0056C9D0[] = "<c3>%s %s<c0>\x81@\x81@\x81@\x81@%d\x81\x93";
char D_0056C9F0[] = "<c3>%s %s<c0>        %d%%";
char **get_character_log_scenario_text(void);
char **get_character_log_battle_text(void);
char **get_character_log_achievement_text(void);

/* The system save keeps a block per player (0x964 apart) with a table per character (0x90 apart); each
   column of it has its own symbol. */

/* A column's value for the function's player, id and entry. */
#define PERCHAR(type, base) (((type *)((base) + player * 0x964 + id * 0x90))[entry])

/* Nine more counts per character and entry, 0x118 into a player's block. */
typedef struct {
    u8 unk0[0x118];
    u16 count[9][4];
} CharTable;

#define CAP9999(n) ((n) > 9999 ? 9999 : (n))

/* A character's opened bits, 0x50 into its 8-byte slot of the system save. */
typedef struct {
    u8 unk0[0x50];
    u32 got[2];
} EntryBits;

/* The items' bits in the system save. */
typedef struct {
    u8 unk0[0x28];
    u32 got[8];
} SaveBits;

/* Returns bit i of a word.
   File 2 only. */
static inline u32 HasBit(u32 w, s32 i) {
    return w & (1 << (i % 32));
}

/* Fills the menu with the player's play time, the points held, nine shares of the counts, the distance, two values
   the records screen keeps and five shares of the shots; how many lines.
   File 2 only. */
s32 func_00561230(s32 player) {
    u8 pct[9];
    s32 line;
    char **msg;
    u32 t;
    s32 h;
    s32 m;
    u32 money;
    f32 dist;

    msg = get_character_log_basic_text();
    memset(D_0056CA90, 0, 0x40000);
    line = 0;
    strcpy(D_0056CA90[line], msg[0]);
    strcpy(D_0056CA90[line + 1], msg[1]);
    t = *(u32 *)(D_00311E10 + player * 0x964);
    t = t > 0x405F7DFFU ? 0x405F7DFF : t;
    h = (s32)t / 108000;
    m = (s32)(t - h * 108000) / 1800;
    sprintf(D_0056CA90[line + 2], D_0056C730, h, msg[8], m, msg[9]);
    strcpy(D_0056CA90[line + 4], msg[2]);
    money = *(u32 *)gSystemSave;
    money = money > 999999999U ? 999999999 : money;
    sprintf(D_0056CA90[line + 5], D_0056C740, money, msg[10]);
    strcpy(D_0056CA90[line + 7], msg[3]);
    func_350920(player, pct);
    if (D_003137DD[0] == 0) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[line + 8], D_0056C750, get_character_first_name(0), pct[0], get_character_first_name(1), pct[1],
                get_character_first_name(2), pct[2]);
#else
        sprintf(D_0056CA90[line + 8], D_0056C750, pct[0], pct[1], pct[2]);
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[line + 9], D_0056C790, get_character_first_name(3), pct[3], get_character_first_name(4), pct[4],
                get_character_first_name(5), pct[5]);
#else
        sprintf(D_0056CA90[line + 9], D_0056C790, pct[3], pct[4], pct[5]);
#endif
        line += 10;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[line], D_0056C7D0, get_character_first_name(6), pct[6], get_character_first_name(7), pct[7], msg[17],
                pct[8]);
#else
        sprintf(D_0056CA90[line], D_0056C7D0, pct[6], pct[7], msg[17], pct[8]);
#endif
    } else {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[line + 8], D_0056C800, get_character_first_name(0), pct[0], get_character_first_name(1), pct[1],
                get_character_first_name(2), pct[2]);
#else
        sprintf(D_0056CA90[line + 8], D_0056C800, pct[0], pct[1], pct[2]);
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[line + 9], D_0056C840, get_character_first_name(3), pct[3], get_character_first_name(4), pct[4],
                get_character_first_name(5), pct[5]);
#else
        sprintf(D_0056CA90[line + 9], D_0056C840, pct[3], pct[4], pct[5]);
#endif
        line += 10;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[line], D_0056C880, get_character_first_name(6), pct[6], get_character_first_name(7), pct[7], msg[17],
                pct[8]);
#else
        sprintf(D_0056CA90[line], D_0056C880, pct[6], pct[7], msg[17], pct[8]);
#endif
    }
    strcpy(D_0056CA90[line + 2], msg[4]);
#ifdef VERSION_F2_US
    dist = 0.62f * ((f32)*(s32 *)(D_00311E14 + player * 0x964) / (f32)100000);     /* in miles */
#else
    dist = (f32)*(s32 *)(D_00311E14 + player * 0x964) / (f32)100000;
#endif
    if (dist > 9999.999f) {
        dist = 9999.999f;
    }
    sprintf(D_0056CA90[line + 3], D_0056C8B0, dist, msg[11]);
    strcpy(D_0056CA90[line + 5], msg[5]);
    if (D_003137DD[0] == 0) {
        sprintf(D_0056CA90[line + 6], D_0056C8B8, RW->unk198[player]);
    } else {
        sprintf(D_0056CA90[line + 6], D_0056C8C0, RW->unk198[player]);
    }
    strcpy(D_0056CA90[line + 8], msg[6]);
    func_350770(player, pct);
    if (D_003137DD[0] == 0) {
        sprintf(D_0056CA90[line + 9], D_0056C8C8, msg[12], pct[0]);
        sprintf(D_0056CA90[line + 10], D_0056C8C8, msg[13], pct[1]);
        sprintf(D_0056CA90[line + 11], D_0056C8C8, msg[14], pct[2]);
        sprintf(D_0056CA90[line + 12], D_0056C8C8, msg[15], pct[3]);
        line += 13;
        sprintf(D_0056CA90[line], D_0056C8C8, msg[16], pct[4]);
    } else {
        sprintf(D_0056CA90[line + 9], D_0056C8D0, msg[12], pct[0]);
        sprintf(D_0056CA90[line + 10], D_0056C8D0, msg[13], pct[1]);
        sprintf(D_0056CA90[line + 11], D_0056C8D0, msg[14], pct[2]);
        sprintf(D_0056CA90[line + 12], D_0056C8D0, msg[15], pct[3]);
        line += 13;
        sprintf(D_0056CA90[line], D_0056C8D0, msg[16], pct[4]);
    }
    strcpy(D_0056CA90[line + 2], msg[7]);
    if (D_003137DD[0] == 0) {
        sprintf(D_0056CA90[line + 3], D_0056C8B8, RW->unk1A0[player]);
    } else {
        sprintf(D_0056CA90[line + 3], D_0056C8C0, RW->unk1A0[player]);
    }
    return line + 5;
}

/* match: the records menu functions down to the reset below are compiled at level 4 to match. */
#pragma optimization_level 4

/* Fills the menu with the player's records for character id, entry; how many lines.
   File 2 only. */
s32 fill_character_records_menu(s32 id, s32 entry, s32 player) {
    char **msg;
    s32 v[9];
    s32 i;
    s32 t;
    s32 h;
    s32 m;

    msg = get_character_log_scenario_text();
    memset(D_0056CA90, 0, 0x40000);
    strcpy(D_0056CA90[0], msg[0]);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    sprintf(D_0056CA90[1], D_0056C8D8, func_1C1EC0(id));
#else
    sprintf(D_0056CA90[1], D_0056C8D8, func_1C1EC0(id), func_1C1EF0(id));
#endif
    strcpy(D_0056CA90[2], msg[1]);
    h = CAP9999(PERCHAR(u16, (u8 *)D_00311E20));
    m = CAP9999(PERCHAR(u16, D_00311E18));
    sprintf(D_0056CA90[3], D_0056C8F0, h, msg[7], m, msg[7]);
    strcpy(D_0056CA90[5], msg[2]);
    for (i = 0; i < 9; i++) {
        v[i] = CAP9999(((CharTable *)(gSystemSave + player * 0x964 + id * 0x90))->count[i][entry]);
    }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    sprintf(D_0056CA90[6], D_0056C900, get_character_first_name(0), v[0], msg[7], get_character_first_name(1), v[1], msg[7],
            get_character_first_name(2), v[2], msg[7]);
#else
    sprintf(D_0056CA90[6], D_0056C900, v[0], msg[7], v[1], msg[7], v[2], msg[7]);
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    sprintf(D_0056CA90[7], D_0056C930, get_character_first_name(3), v[3], msg[7], get_character_first_name(4), v[4], msg[7],
            get_character_first_name(5), v[5], msg[7]);
#else
    sprintf(D_0056CA90[7], D_0056C930, v[3], msg[7], v[4], msg[7], v[5], msg[7]);
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    sprintf(D_0056CA90[8], D_0056C960, get_character_first_name(6), v[6], msg[7], get_character_first_name(7), v[7], msg[7], msg[8],
            v[8], msg[7]);
#else
    sprintf(D_0056CA90[8], D_0056C960, v[6], msg[7], v[7], msg[7], msg[8], v[8], msg[7]);
#endif
    strcpy(D_0056CA90[10], msg[3]);
    t = PERCHAR(u32, D_00311E28);
    t = (u32)t > 100 * 108000 - 1 ? 100 * 108000 - 1 : t;
    h = t / 108000;
    t -= h * 108000;
    m = t / 1800;
    t -= m * 1800;
    sprintf(D_0056CA90[11], D_0056C990, h, msg[9], m, msg[10], t / 30, msg[11]);
    strcpy(D_0056CA90[13], msg[4]);
    t = PERCHAR(u32, D_00311E38);
    if ((u32)t > 999999999) {
        t = 999999999;
    }
    sprintf(D_0056CA90[14], D_0056C9A8, t, msg[12]);
    strcpy(D_0056CA90[16], msg[5]);
    sprintf(D_0056CA90[17], D_0056C9B8, PERCHAR(u16, D_00311EA0), msg[7]);
    strcpy(D_0056CA90[19], msg[6]);
    sprintf(D_0056CA90[20], D_0056C9B8, PERCHAR(u16, D_00311E98), msg[7]);
    return 22;
}

#pragma optimization_level reset

/* Fills the menu with character id's name line and the entry titles the player has opened; how many lines.
   File 2 only. */
s32 fill_character_entries_menu(s32 id, s32 player) {
    char **title;
    char *a;
    char *b;
    s32 n;
    s32 i;
    EntryBits *got;

    memset(D_0056CA90, 0, 0x40000);
    title = get_character_log_achievement_text();
    n = 0;
    strcpy(D_0056CA90[0], title[0]);
    n++;
    if (D_003137DD[0] == 0) {
        a = func_1C1EC0(id);
        b = func_1C1EF0(id);
        sprintf(D_0056CA90[n], D_0056C9D0, a, b, func_00350CE0(id));
    } else {
        a = func_1C1EC0(id);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        sprintf(D_0056CA90[n], D_0056C9F0, a, func_00350CE0(id));
#else
        b = func_1C1EF0(id);
        sprintf(D_0056CA90[n], D_0056C9F0, a, b, func_00350CE0(id));
#endif
    }
    if (HasBit(((u32 (*)[0x259])D_00312758)[player][id >> 5], id)) {
        n++;
        got = (EntryBits *)(gSystemSave + id * 8);
        for (i = 0; i < 64; i++) {
            if (got->got[i >> 5] & (1 << (i & 0x1F))) {
                sprintf(D_0056CA90[n], D_0056CA10, decode_event_list_text(id, i));
                n++;
            }
        }
    }
    return n + 1;
}

/* Fills the menu with the opened items of character id's range and those listed under it, and picks them
   into the work's rows; how many lines.
   File 2 only. */
s32 func_00561E20(s32 id, s32 player) {
    s32 first;
    s32 i;
    s32 *only;
    s32 **row;
    s32 n;
    char **title;
    s32 k;
    s32 g;
    char *a;
    s32 *p;
    s32 base;

    memset(D_0056CA90, 0, 0x40000);
    title = get_character_log_sp_item_text();
    RW->nRows = 0;
    for (i = 0; i < 260; i++) {
        RW->rows[i] = -1;
    }
    n = 0;
    strcpy(D_0056CA90[0], title[0]);
    a = func_1C1EC0(id);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)    /* no second name: the English names have no reading beside them */
    sprintf(D_0056CB90, D_0056C8D8, a);
#else
    sprintf(D_0056CB90, D_0056C8D8, a, func_1C1EF0(id));
#endif
    k = id - 1;
    if (k < 0) {
        k = 0;
    }
    n += 2;
    first = k * 20 + 0xA0;
    for (i = first; i < first + 20; i++) {
        if (((SaveBits *)gSystemSave)->got[i / 32] & (1 << (i % 32))) {
            sprintf(D_0056CA90[n], D_0056CA10, get_message_table_entry_text(i));
            n++;
            RW->rows[RW->nRows++] = i;
        }
    }
    row = &D_0056B870[id];  /* match: a local, and this order of declarations: together they give the saved registers */
    for (g = 0; g < 8; g++) {
        only = *row;
        base = g * 20;
        for (i = base; i < base + 20; i++) {
            if (((SaveBits *)gSystemSave)->got[i / 32] & (1 << (i % 32))) {
                for (p = only; *p != -1; p++) {
                    if (*p == i) {
                        sprintf(D_0056CA90[n], D_0056CA10, get_message_table_entry_text(i));
                        n++;
                        RW->rows[RW->nRows++] = i;
                        break;
                    }
                }
            }
        }
    }
    return n;
}

/* Fills the menu with the player's record counts and the four values of func_350A70; how many lines.
   File 2 only. */
s32 fill_player_records_menu(s32 player) {
    u8 got[4];
    s32 line;
    char **msg;

    msg = get_character_log_battle_text();
    memset(D_0056CA90, 0, 0x40000);
    line = 0;
    strcpy(D_0056CA90[line], msg[0]);
    strcpy(D_0056CA90[line + 1], msg[1]);
    sprintf(D_0056CA90[line + 2], D_0056CA18, CAP9999(D_0031274C[player].count[0]), msg[7]);
    strcpy(D_0056CA90[line + 4], msg[2]);
    func_350A70(player, got);
    if (D_003137DD[0] == 0) {
        sprintf(D_0056CA90[line + 5], D_0056C8C8, msg[8], got[0]);
        sprintf(D_0056CA90[line + 6], D_0056C8C8, msg[9], got[1]);
        sprintf(D_0056CA90[line + 7], D_0056C8C8, msg[10], got[2]);
        line += 8;
        sprintf(D_0056CA90[line], D_0056C8C8, msg[11], got[3]);
    } else {
        sprintf(D_0056CA90[line + 5], D_0056C8D0, msg[8], got[0]);
        sprintf(D_0056CA90[line + 6], D_0056C8D0, msg[9], got[1]);
        sprintf(D_0056CA90[line + 7], D_0056C8D0, msg[10], got[2]);
        line += 8;
        sprintf(D_0056CA90[line], D_0056C8D0, msg[11], got[3]);
    }
    strcpy(D_0056CA90[line + 2], msg[3]);
    sprintf(D_0056CA90[line + 3], D_0056CA18, CAP9999(D_0031274C[player].count[1]), msg[7]);
    strcpy(D_0056CA90[line + 5], msg[4]);
    sprintf(D_0056CA90[line + 6], D_0056CA18, CAP9999(D_0031274C[player].count[2]), msg[7]);
    strcpy(D_0056CA90[line + 8], msg[5]);
    sprintf(D_0056CA90[line + 9], D_0056CA20, msg[12], CAP9999(D_0031274C[player].count[3]), msg[7]);
    sprintf(D_0056CA90[line + 10], D_0056CA20, msg[13], CAP9999(D_0031274C[player].count[4]), msg[7]);
    strcpy(D_0056CA90[line + 12], msg[6]);
    sprintf(D_0056CA90[line + 13], D_0056CA18, CAP9999(D_0031274C[player].count[5]), msg[7]);
    return line + 15;
}

/* Lists player's opened entries (1-0xB) into the work's list; how many.
   File 2 only. */
s32 list_opened_entries(s32 player) {
    RecordBits *bits;
    s32 i;

    RW->nList = 0;
    for (i = 0; i < 11; i++) {
        RW->list[i] = -1;
    }
    i = 1;
    bits = (RecordBits *)((u8 (*)[0x964])gSystemSave)[player];
    for (; i <= 11; i++) {
        if (bits->got[i >> 5] & (1 << (i % 32))) {
            RW->list[RW->nList] = i;
            RW->nList++;
        }
    }
    return RW->nList;
}

/* A scroll bar's knob (len long) and step for n entries, rows shown (most without scrolling).
   File 2 only. */
static inline void SetScroll(RecordWork *w, s32 n, s32 most, s32 rows, f32 len) {
    f32 share;

    if (n <= most) {
        share = 0.0f;
    } else {
        share = (f32)rows / (f32)n;
    }
    if (n - rows <= 0) {
        w->knob = len;
        w->per = 0.0f;
    } else {
        w->knob = len * share;
        w->per = (len - w->knob) / ((f32)(n - 1) - (f32)(rows - 1));
    }
}

/* Fills the picked list (kind) and sets its scroll bar.
   File 2 only. */
void fill_picked_list(RecordWork *w, u32 kind, s32 b) {
    s32 n;

    switch (kind) {
    case 0:
        kind = func_00561230(b);
        break;
    case 1:
        kind = fill_player_records_menu(b);
        break;
    case 2:
        kind = RW->nList;
        SetScroll(w, kind, 4, 5, 200.0f);
        return;
    case 3:
        kind = fill_character_records_menu(w->unk1A8, w->unk1AC, b);
        break;
    case 4:
        w->unk610 = 0;
        w->unk614 = 0;
        kind = fill_character_entries_menu(w->unk1A8, b);
        break;
    case 5:
        w->unk1F0 = 0;
        w->unk1F4 = 0;
        n = func_00561E20(w->unk1A8, b);
        SetScroll(w, n, 8, 8, 120.0f);
        w->count = (s16)n;
        return;
    }
    SetScroll(w, kind, 13, 13, 200.0f);
    w->count = (s16)kind;
}

/* The records menu: back, or one of the two lists (0x20), picked with 1 and 2.
   File 2 only. */
void func_005627B0(void *p, u16 pad, u16 hold) {
    switch (RW->step) {
    case 0:
        RW->step++;
        register_unique_render_callback_up(draw_scrolling_menu_background);
        register_unique_render_callback_up(draw_records_menu);
    case 1:
        if (pad & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
#ifdef VERSION_F2_PAL
            AreaFade_Start(9);
            RW->timer = 10;
            RW->step = 0x5A;
#else
            set_text_no_shadow(0);
            load_font_and_start_text_list(6);
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(draw_records_menu);
            return_to_main_menu(p);
#endif
        } else if (pad & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            RW->unk6 = 0;
            RW->unk8 = 0;
            switch (RW->pick) {
            case 0:
                list_opened_entries(1);
                RW->unk1E0 = 0;
                RW->unk1E4 = 0;
                RW->step = 2;
                fill_picked_list(&D_0023BE40->record, RW->unk6, 1);
                unregister_render_callback(draw_records_menu);
                register_unique_render_callback_up(func_005638A0);
                break;
            case 1:
                list_opened_entries(0);
                RW->unk1E0 = 0;
                RW->unk1E4 = 0;
                RW->step = 3;
                fill_picked_list(&D_0023BE40->record, RW->unk6, 0);
                unregister_render_callback(draw_records_menu);
                register_unique_render_callback_up(func_005638A0);
                break;
            case 2:
                break;
            }
        } else if ((hold & 1) && RW->pick != 0) {
            RW->pick--;
            request_bank_twelve_sound_by_event(2);
        } else if ((hold & 2) && RW->pick != 1) {
            request_bank_twelve_sound_by_event(2);
            RW->pick++;
        }
        break;
    case 2:
        func_00562A20(p, pad, hold, 1);
        break;
    case 3:
        func_00562A20(p, pad, hold, 0);
        break;
    case 4:
        break;
#ifdef VERSION_F2_PAL
    case 0x5A:
        if (--RW->timer <= 0) {
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(draw_records_menu);
            RW->step++;
        }
        break;
    case 0x5B:
        set_text_no_shadow(0);
        return_to_main_menu(p);
        break;
#endif
    }
}

/* match: level 4, as func_0055B3B0 above. At level 3 the work pointer read for the switch takes v1 (at level 4 the
   optimiser shares it in its second pass, so it is numbered after the cases' own values and takes a2). */
#pragma push
#pragma optimization_level 4
/* A records list's controls, by the page it is on (RW->unk6): pages 0 to 2 are the lists (left and right change the
   page, up and down scroll or move the cursor, the confirm button opens the picked character's pages), pages 3 and 4
   are a character's records and entries, page 5 the entries' own list. Cancel goes back a level.
   File 2 only. */
void func_00562A20(void *p, u16 pad, u16 hold, s32 how) {
    s32 *at;
    s32 cursor;
    s32 top;
    s32 keys;

    switch (RW->unk6) {
    case 0:
    case 1:
    case 2:
        if (pad & PAD_BACK) {
            RW->step = 1;
            request_bank_twelve_sound_by_event(1);
            unregister_render_callback(func_005638A0);
            register_unique_render_callback_up(draw_records_menu);
        }
        if (pad & PAD_OK) {
            if (RW->unk6 == 2) {
                RW->unk1A8 = RW->list[RW->unk1E4 + RW->unk1E0];
                if (RW->unk1A8 != -1) {
                    request_bank_twelve_sound_by_event(4);
                    RW->unk6 = 3;
                    RW->unk1AC = 1;
                    goto refill;
                }
            }
        }
        if (pad & 0x400) {
            request_bank_twelve_sound_by_event(2);
            RW->unk6++;
            if (RW->unk6 >= 3) {
                RW->unk6 = 0;
            }
        } else if (pad & 0x800) {
            request_bank_twelve_sound_by_event(2);
            if (RW->unk6 == 0) {
                RW->unk6 = 2;
            } else {
                RW->unk6--;
            }
        } else {
            if (RW->unk6 == 2) {
                if ((pad | hold) & 1) {
                    if (RW->unk1E0 > 0) {
                        RW->unk1E0--;
                        request_bank_twelve_sound_by_event(2);
                        return;
                    }
                    if (RW->unk1E4 != 0 && RW->unk1E0 == 0) {
                        RW->unk1E4--;
                        request_bank_twelve_sound_by_event(2);
                        return;
                    }
                }
                if ((pad | hold) & 2) {
                    if (RW->unk1E4 + RW->unk1E0 < RW->nList - 1) {
                        if (RW->unk1E0 == 4) {
                            RW->unk1E4++;
                        } else {
                            RW->unk1E0++;
                        }
                        request_bank_twelve_sound_by_event(2);
                        return;
                    }
                }
            } else {
                if (((pad | hold) & 1) && RW->unk8 > 0) {
                    request_bank_twelve_sound_by_event(2);
                    RW->unk8--;
                    return;
                }
                if (((pad | hold) & 2) && RW->unk8 + 0xD < RW->count) {
                    request_bank_twelve_sound_by_event(2);
                    RW->unk8++;
                    return;
                }
            }
            break;
        }
    refill:
        fill_picked_list(RW, RW->unk6, how);
        RW->unk8 = 0;
        break;
    case 3:
        if (pad & 0x400) {
            request_bank_twelve_sound_by_event(2);
            RW->unk1AC++;
            RW->unk1AC &= 3;
            goto refill2;
        }
        if (pad & 0x800) {
            request_bank_twelve_sound_by_event(2);
            RW->unk1AC--;
            RW->unk1AC &= 3;
            goto refill2;
        }
    case 4:
        if (pad & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            RW->unk6 = 2;
            goto refill2;
        }
        if (pad & RECORDS_NEXT) {
            request_bank_twelve_sound_by_event(4);
            if (RW->unk6 == 5) {
                RW->unk6 = 3;
            } else if (RW->unk1A8 >= 6) {
                if (RW->unk6 == 4) {
                    RW->unk6 = 3;
                } else {
                    RW->unk6 = 4;
                }
            } else {
                RW->unk6++;
            }
            goto refill2;
        }
        if (((pad | hold) & 1) && RW->unk8 > 0) {
            request_bank_twelve_sound_by_event(2);
            RW->unk8--;
            return;
        }
        if (((pad | hold) & 2) && RW->unk8 + 0xD < RW->count) {
            request_bank_twelve_sound_by_event(2);
            RW->unk8++;
            return;
        }
        break;
    refill2:
        fill_picked_list(RW, RW->unk6, how);
        RW->unk8 = 0;
        break;
    case 5:
        if (pad & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            RW->unk6 = 2;
            goto refill2;
        }
        if (pad & RECORDS_NEXT) {
            request_bank_twelve_sound_by_event(4);
            if (RW->unk6 == 5) {
                RW->unk6 = 3;
            } else {
                RW->unk6++;
            }
            goto refill2;
        }
        /* match: page 5 keeps the keys in a local and steps the cursor through a pointer; the other pages test
           `pad | hold` in place. Any other mix moves this block's registers or the work pointer's. */
        keys = pad | hold;
        if (keys & 1) {
            at = &RW->unk1F0;
            cursor = *at;
            top = RW->unk1F4;
            if (cursor != 0) {
                *at = cursor - 1;
            } else if (top != 0) {
                RW->unk1F4 = top - 1;
            }
            if (cursor != RW->unk1F0 || top != RW->unk1F4) {
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        if (keys & 2) {
            cursor = RW->unk1F0;
            top = RW->unk1F4;
            if (RW->unk1F0 + RW->unk1F4 < RW->nRows - 1) {
                if (RW->unk1F0 < 5) {
                    RW->unk1F0++;
                } else {
                    RW->unk1F4++;
                }
            }
            if (cursor != RW->unk1F0 || top != RW->unk1F4) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
}
#pragma pop

/* The records menu drawn: its boxes, the picked line lit, title and prompts.
   File 2 only. */
void draw_records_menu(void) {
    Item12 box;
    s32 i;
    s32 y;
    char **msg;
    s32 width;

    func_0054BFF0(D_0056B170, 7, -1);
    for (i = 0; i < 2; i++) {
        box = D_0056B170[i + 7];
        if (i == RW->pick) {
            func_0054BFF0(&box, 1, D_002496B4);
        } else {
            func_0054BFF0(&box, 1, D_002496B0);
        }
    }
    msg = get_character_log_menu_text();
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    width = measure_text_width(msg[0]);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, D_0056B130[0][1]);
    draw_text_at_cursor(msg[0]);
    set_font_square_size(0x14);
    for (i = 1; i < 3; i++) {
        y = D_0056B130[i][1];
        width = measure_text_width(msg[i]);
        set_active_font_cursor_xy((0x280 - width * 10) / 2, y);
        draw_text_at_cursor(msg[i]);
    }
    set_font_square_size(0x14);
    set_active_font_cursor_xy(D_0056B148[0], D_0056B14A[0]);
    draw_text_at_cursor(msg[6]);
}

/* The records list's last page drawn: its boxes, the title, the two prompts, six lines of the list from the top shown,
   the picked entry's text and the scroll knob.
   File 2 only. */
void func_00563450(RecordWork *w) {
    MenuText box;
    char **msg;
    s32 i;
    s32 x;
    s32 y;
    s32 first;
    s32 n;
    s32 id;
    s32 width;
    s32 down;

    func_0054BFF0((Item12 *)D_0056B440, 24, -1);
    func_0054BFF0((Item12 *)&D_0056B440[25], 3, -1);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    msg = get_character_log_menu_text();
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    i = RW->pick;
    width = measure_text_width(msg[i + 1]);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, D_0056B130[i + 12][1]);
    draw_text_at_cursor(msg[i + 1]);
    set_font_square_size(0x12);
    x = D_002496C8[0][0];
    y = D_002496C8[0][1];
    box = D_0056B440[24];
    box.x = x - 0x14;
    box.y = y + 1;
    func_0054BFF0((Item12 *)&box, 1, -1);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(msg[10]);
    x = D_002496C8[1][0];
    y = D_002496C8[1][1];
    box = D_0056B1E0[31];
    box.x = x - 0x14;
    box.y = y + 1;
    func_0054BFF0((Item12 *)&box, 1, -1);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(msg[5]);
    set_font_square_size(0x14);
    y = 0x86;
    set_active_font_cursor_xy(0x28, y);
    set_active_font_packed_rgba(0x80808080);
    draw_text_with_colour_tags(D_0056CA90[0], 0x28, y, 0x14);
    set_active_font_cursor_xy(0x28, 0x9A);
    draw_text_with_colour_tags(D_0056CA90[1], 0x28, 0x9A, 0x14);
    y += 0x28;
    first = w->unk1F4 + 2;
    for (n = 0; n < 6; n++) {
        i = first + n;
        if (!(i < w->count)) {
            break;
        }
        set_active_font_cursor_xy(0x28, y);
        if (n == w->unk1F0) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_with_colour_tags(D_0056CA90[i], 0x28, y, 0x14);
        y += 0x14;
    }
    /* match: the missing lines are counted with i, started from n; counting on with n itself drops the second
       `lui` the original keeps for the grey colour in the loop above */
    for (i = n; i < 6; i++) {
        y += 0x14;
    }
    set_active_font_packed_rgba(0x80808080);
    n = w->unk1F4 + w->unk1F0;
    if (n < w->nRows) {
        id = RW->rows[n];
        if (id != -1) {
            set_active_font_cursor_xy(0x28, y + 0x1E);
            draw_text_at_cursor(get_message_string_second(id));
        }
    }
    box = D_0056B440[28];
    n = (s32)RW->knob;
    if (n >= 0) {
        down = (s16)((f32)RW->unk1F4 * RW->per);
        box.y += down;
        box.h = 0x10;
        for (;;) {
            func_0054BFF0((Item12 *)&box, 1, -1);
            if (n - 0x10 <= 0) {
                if (n <= 0) {
                    break;
                }
                box.h = n;
                n = 0;
            } else {
                n -= 0x10;
            }
            box.y += 0x10;
        }
    }
}


/* The record lists drawn: the frame, the tabs with the picked one lit, the scroll bar, the title, the prompts for
   the page, then the page's lines (the character list as pictures, the other pages as text) and the tabs' names.
   File 2 only. */
void func_005638A0(void) {
    MenuText box;
    RecordWork *w;
    char **msg;
    s32 i;
    s32 x;
    s32 y;
    s32 first;
    s32 width;
    s32 page;
    s32 top;
    s32 *entry;

    w = RW;
    if (w->unk6 == 5) {
        func_00563450(w);
        return;
    }
    func_0054BFF0((Item12 *)D_0056B1E0, 15, -1);
    if (!((w->step == 2 || w->step == 3) && w->unk6 >= 4)) {
        if ((w->step == 2 || w->step == 3) && w->unk6 == 3) {
            func_0054BFF0((Item12 *)&D_0056B1E0[42], 4, -1);
            first = RW->unk1AC;
            if (first >= 4) {
                first = 3;
            }
            for (i = 0; i < 4; i++) {
                if (i == first) {
                    box = D_0056B1E0[46 + i];
                    func_0054BFF0((Item12 *)&box, 1, D_002496B4);
                }
            }
        } else {
            func_0054BFF0((Item12 *)&D_0056B1E0[16], 3, -1);
            first = RW->unk6;
            if (first >= 3) {
                first = 2;
            }
            for (i = 0; i < 3; i++) {
                if (i == first) {
                    box = D_0056B1E0[21 + i];
                    func_0054BFF0((Item12 *)&box, 1, D_002496B4);
                }
            }
        }
    }
    if (RW->unk6 < 3) {
        func_0054BFF0((Item12 *)&D_0056B1E0[30], 5, -1);
    } else {
        func_0054BFF0((Item12 *)&D_0056B1E0[32], 3, -1);
    }
    box = D_0056B1E0[35];
    page = (s32)RW->knob;
    if (page >= 0) {
        if (RW->unk6 == 2) {
            box.y = box.y + (s16)((f32)RW->unk1E4 * RW->per);
        } else {
            box.y = box.y + (s16)((f32)(u32)RW->unk8 * RW->per);
        }
        box.h = 0x10;
        for (;;) {
            func_0054BFF0((Item12 *)&box, 1, -1);
            if (page - 0x10 <= 0) {
                if (page <= 0) {
                    break;
                }
                box.h = page;
                page = 0;
            } else {
                page -= 0x10;
            }
            box.y += 0x10;
        }
    }
    msg = get_character_log_menu_text();
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    i = RW->pick;
    width = measure_text_width(msg[i + 1]);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, D_0056B130[i + 12][1]);
    draw_text_at_cursor(msg[i + 1]);
    set_font_square_size(0x12);
    page = RW->unk6;
    if (page < 3) {
        for (i = 4; i < 6; i++) {
            set_active_font_cursor_xy(D_0056B130[i][0], D_0056B130[i][1]);
            draw_text_at_cursor(msg[i]);
        }
    } else if (page == 3) {
        x = D_0056B130[8][0];
        y = D_0056B130[8][1];
        box = D_0056B440[24];
        box.x = x - 0x14;
        box.y = y + 1;
        func_0054BFF0((Item12 *)&box, 1, -1);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[8]);
        x = D_0056B130[9][0];
        y = D_0056B130[9][1];
        box = D_0056B1E0[30];
        box.x = x - JP_WEST_F2(0x26, 0x2E);
        box.y = y + 1;
        func_0054BFF0((Item12 *)&box, 1, -1);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[7]);
        x = D_0056B130[10][0];
        y = D_0056B130[10][1];
        box = D_0056B1E0[31];
        box.x = x - 0x14;
        box.y = y + 1;
        func_0054BFF0((Item12 *)&box, 1, -1);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[5]);
    } else if (page == 4) {
        x = D_002496C8[0][0];
        y = D_002496C8[0][1];
        box = D_0056B440[24];
        box.x = x - 0x14;
        box.y = y + 1;
        func_0054BFF0((Item12 *)&box, 1, -1);
        set_active_font_cursor_xy(x, y);
        if (RW->unk1A8 > 5) {
            draw_text_at_cursor(msg[10]);
        } else {
            draw_text_at_cursor(msg[9]);
        }
        x = D_002496C8[1][0];
        y = D_002496C8[1][1];
        box = D_0056B1E0[31];
        box.x = x - 0x14;
        box.y = y + 1;
        func_0054BFF0((Item12 *)&box, 1, -1);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(msg[5]);
    }
    set_font_square_size(0x18);
    if (RW->unk6 == 2) {
        /* match: the list's top in a local of its own, set in the test, and the entry through a pointer: the
           loop's registers follow from both (first reused for the top, or RW->list[i] written twice, swaps them) */
        for (i = RW->unk1E4; i < (top = RW->unk1E4) + 5; i++) {
            entry = &RW->list[i];
            if (*entry == -1) {
                break;
            }
            box = D_0056B1E0[36 + (i - top)];
            box.id = *entry + 0x3B;
            if (RW->unk1E0 == i - RW->unk1E4) {
                func_0054BFF0((Item12 *)&box, 1, -1);
            } else {
                func_0054BFF0((Item12 *)&box, 1, 0xFF404040);
            }
        }
    } else {
        set_font_square_size(0x14);
        y = 0x86;
        set_active_font_cursor_xy(0x28, y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_with_colour_tags(D_0056CA90[0], 0x28, y, 0x14);
        y += 0x14;
        if (w->unk6 == 3 || w->unk6 == 4) {
            set_active_font_cursor_xy(0x28, y);
            draw_text_with_colour_tags(D_0056CA90[1], 0x28, y, 0x14);
            y += 0x14;
            page = RW->unk8;
            for (i = 2; i < 13; i++) {
                x = page + i;
                if (!(x < w->count)) {
                    break;
                }
                set_active_font_cursor_xy(0x28, y);
                set_active_font_packed_rgba(0x80808080);
                draw_text_with_colour_tags(D_0056CA90[x], 0x28, y, 0x14);
                y += 0x14;
            }
        } else {
            page = RW->unk8;
            for (i = 1; i < 13; i++) {
                x = page + i;
                if (!(x < w->count)) {
                    break;
                }
                set_active_font_cursor_xy(0x28, y);
                set_active_font_packed_rgba(0x80808080);
                draw_text_with_colour_tags(D_0056CA90[x], 0x28, y, 0x14);
                y += 0x14;
            }
        }
    }
    if (!((w->step == 2 || w->step == 3) && w->unk6 >= 4)) {
        if ((w->step == 2 || w->step == 3) && w->unk6 == 3) {
            msg = get_difficulty_names();
            set_font_square_size(0x12);
            set_active_font_packed_rgba(0x80808080);
            for (i = 0; i < 4; i++) {
                x = D_0056B120[i][0];
                y = D_0056B120[i][1];
                width = (0x68 - measure_text_width(msg[i]) * 9) / 2;
                set_active_font_cursor_xy(x + width, y);
                draw_text_at_cursor(msg[i]);
            }
            return;
        }
        msg = get_character_log_tab_text();
        set_font_square_size(0x12);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0; i < 3; i++) {
            x = D_0056B108[i][0];
            y = D_0056B108[i][1];
            width = (0x68 - measure_text_width(msg[i]) * 9) / 2;
            set_active_font_cursor_xy(x + width, y);
            draw_text_at_cursor(msg[i]);
        }
    }
}


void func_00554870(void);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);

/* Starts the entries sliding out: the last entry first, as many as the list has.
   File 2 only. */
static inline void LeaveList(ModeListTask *list, ModeListWork *w) {
    switch (list->count) {
    case 2:
        w->anim[4] = 2;
        w->anim[2] = 2;
        w->anim[1] = 2;
        w->wait = 3;
        w->step = 8;
        break;
    case 3:
        w->anim[5] = 2;
        w->anim[2] = 2;
        w->anim[1] = 2;
        w->wait = 3;
        w->step = 7;
        break;
    default:
        w->anim[6] = 2;
        w->anim[2] = 2;
        w->anim[1] = 2;
        w->wait = 3;
        w->step++;
        break;
    }
}

/* 204 words, 18 by shape: registers only (the tmp field addresses kept in s4/s5/s7 and 1.0f in f3) */
/* Draws the difficulty step (a render callback): its pictures opening and closing, the rows, the cursor, and the
   difficulty names. File 2's twin of draw_difficulty_step; the third row's name skips to the fourth when only the
   second unlock (bit 3 of D_00311D55) added it.
   File 2 only. */
/* match: the copy's members are written through pointers set up once, as the original keeps their addresses in saved
   registers; the declarations' order gives each its register. */
void func_00557110(void) {
    UiElem tmp;
    TitleWork *w;
    SelectWork *s;
    UiElem *e;
    s32 y;
    char **names;
    char **p;
    s32 i;
    s32 x;
    UiDef *d;
    s32 *page;
    s16 *vis;
    u32 *color;
    s16 *bw;
    s32 len;
    s32 *an;

    s = *(SelectWork **)&D_0024B080;
    w = s->title;
    for (i = 0; i < 8; i++) {
        an = &s->anim[i];
        if (*an == 1 && s->open[i] < 1.0f) {
            if (!((s->open[i] += D_002491B0) < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (*an == 2 && s->open[i] > 0.0f) {
            if ((s->open[i] -= D_002491B0) <= 0.0f) {
                s->open[i] = 0.0f;
            }
        }
    }
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0, page = &tmp.page; i < 5; i++, e++) {
        if ((gBootInfo.playerModel[0] == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                *page += gBootInfo.playerCharacter[0];
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
        }
    }
    e = &s->elems[270];
    d = D_00569CBC;
    for (i = 14, vis = &tmp.visible, color = &tmp.color, bw = &tmp.bw; i < 17; i++, e++) {
        if (i - 14 == 1 || i - 14 == 2) {
            func_005518F0(e, d++, -1);
            tmp = *e;
            *vis = 1;
            *color = ((u32)(255.0f * s->open[i - 14]) << 24) | 0xFFFFFF;
        } else {
            tmp = *e;
            *vis = 1;
            *bw = (f32)*bw * s->open[i - 14];
        }
        draw_select_pictures(s, &tmp, 1);
    }
    if (s->sel == 5) {
        tmp = s->elems[264];
        *vis = 1;
        tmp.by = s->elems[275 + w->rowSel * 2].by + 4;
        *color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        draw_select_pictures(s, &tmp, 1);
    }
    tmp = s->elems[275];
    *vis = 1;
    *bw = (f32)*bw * s->open[3];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[277];
    *vis = 1;
    *bw = (f32)*bw * s->open[4];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[279];
    *vis = 1;
    *bw = (f32)*bw * s->open[5];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[281];
    *vis = 1;
    *bw = (f32)*bw * s->open[6];
    draw_select_pictures(s, &tmp, 1);
    if (s->sel == 5) {
        tmp = s->elems[265];
        *vis = 1;
        tmp.by = s->elems[275 + w->rowSel * 2].by;
        draw_select_pictures(s, &tmp, 1);
    }
    names = get_difficulty_names();
    if (s->sel == 5) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        for (y = 0xB0, i = 0; i < w->rows; y += 0x30, i++) {
            if (i == w->rows - 1 && w->rows == 3 && (D_00311D55[0] & 8)) {
                i++;
            }
            p = &names[i];
            len = measure_text_width(*p);
            x = (0x100 - len * 12) / 2;
            set_active_font_cursor_xy(x + 0x38, y + 6);
            draw_text_at_cursor(*p);
        }
    }
}

/* Runs the main menu's list screen for one frame: the entries slide in one by one, up and down move the cursor,
   and a button slides them out and picks the next screen.
   File 2 only. */
void step_main_menu_list(ModeListTask *list, ModeListWork *w) {
    UiElem *e;
    s32 i;

    switch (w->step) {
    case 0:
        w->confirmed = 0;
        list->cursor = 1;
        list->count = 2;
        if (func_005516E0(2) != 0) {
            list->count++;
        }
        if (func_005516E0(3) != 0) {
            list->count++;
        }
        e = &w->elems[256];
        for (i = 0; i < 8; i++) {
            e->visible = 1;
            e++;
        }
        for (i = 0; i < 8; i++) {
            w->anim[i] = 0;
            w->anim[i + 8] = 0;
        }
        w->anim[0] = 1;
        w->wait = 3;
        w->step++;
        unregister_render_callback(func_00554870);
        register_unique_render_callback_up(func_00557110);
        return;
    case 1:
        if (--w->wait == 0) {
            w->anim[3] = 1;
            w->wait = 3;
            w->step++;
            w->unkACF8 = 0;
        }
        break;
    case 2:
        if (--w->wait == 0) {
            w->anim[4] = 1;
            w->anim[1] = 1;
            w->anim[2] = 1;
            w->wait = 3;
            w->step++;
            if (list->count < 3) {
                w->step = 5;
            }
        }
        break;
    case 3:
        if (--w->wait == 0) {
            w->anim[5] = 1;
            w->wait = 3;
            w->step++;
            if (list->count < 4) {
                w->step = 5;
            }
        }
        break;
    case 4:
        if (--w->wait == 0) {
            w->anim[6] = 1;
            w->step++;
        }
        break;
    case 5:
        if (w->nav & 1) {
            if (list->cursor != 0) {
                list->cursor--;
                request_bank_twelve_sound_by_event(2);
                break;
            }
        }
        if (w->nav & 2) {
            if (list->cursor != list->count - 1) {
                list->cursor++;
                request_bank_twelve_sound_by_event(2);
                break;
            }
        }
        if (w->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            LeaveList(list, w);
        } else if (w->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            w->confirmed = 1;
            LeaveList(list, w);
        }
        break;
    case 6:
        if (--w->wait == 0) {
            w->anim[5] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 7:
        if (--w->wait == 0) {
            w->anim[4] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 8:
        if (--w->wait == 0) {
            w->anim[3] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 9:
        if (--w->wait == 0) {
            w->anim[0] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 10:
        if (--w->wait == 0) {
            if (w->confirmed != 0) {
                if (D_00308075[0] == 0) {
                    w->anim[17] = 1;
                    func_00552B70(w);
                } else {
                    if (D_00308075[0] == 2) {
                        w->anim[19] = 1;
                    } else {
                        w->anim[18] = 1;
                    }
                    func_00552B90(w);
                }
            } else {
                D_00308072[0] = list->cursor;
                if (list->cursor == 2) {
                    if (list->count == 3 && (D_00311D55[0] & 8)) {
                        D_00308072[0]++;
                    }
                }
                if (w->unkACEC == 0 && w->unkACF0 == 0) {
                    configure_stream_channel_level_ramp(0, 0, 0x1C);
                    w->wait = 0x14;
                    AreaFade_Start(7);
                    w->step = 0xB;
                } else if (w->unkACEC != 0) {
                    func_00552BD0(w);
                } else {
                    func_00552BF0(w);
                }
            }
        }
        break;
    case 11:
        if (--w->wait == 0) {
            unregister_render_callback(func_00557110);
            Movie_Destroy();
            w->wait = 5;
            w->step++;
        }
        break;
    case 12:
        if (--w->wait == 0) {
            f2_func_00552C10(list);
        }
        break;
    default:
        return;
    }
}

/* draft */
/* Draws the partner or extra step (a render callback): like func_00557110, with the two rows' names from the text
   table and the fading pictures' definitions picked by the select state (0xC or not).
   File 2 only. */
/* match: the copy's members are written through pointers set up once, as the original keeps their addresses in saved
   registers; the declarations' order gives each its register. */
void func_00557DC0(void) {
    s32 y;
    UiElem *e;
    s32 i;
    UiElem tmp;
    u32 *color;
    UiDef *d;
    s32 *page;
    s32 x;
    SelectWork *s;
    s16 *vis;
    char *name;
    s16 *bw;
    TitleWork *w;
    s32 len;
    s32 *an;

    s = *(SelectWork **)&D_0024B080;
    w = s->title;
    for (i = 0; i < 8; i++) {
        an = &s->anim[i];
        if (*an == 1 && s->open[i] < 1.0f) {
            if (!((s->open[i] += D_002491B0) < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (*an == 2 && s->open[i] > 0.0f) {
            if ((s->open[i] -= D_002491B0) <= 0.0f) {
                s->open[i] = 0.0f;
            }
        }
    }
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0, page = &tmp.page; i < 5; i++, e++) {
        if ((gBootInfo.playerModel[0] == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                *page += gBootInfo.playerCharacter[0];
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
        }
    }
    e = &s->elems[270];
    if (s->state == 0xC) {
        d = D_00569DAC;
    } else {
        d = D_00569DD4;
    }
    for (i = 14, vis = &tmp.visible, color = &tmp.color, bw = &tmp.bw; i < 17; i++, e++) {
        if (i - 14 == 1 || i - 14 == 2) {
            func_005518F0(e, d++, -1);
            tmp = *e;
            *vis = 1;
            *color = ((u32)(255.0f * s->open[i - 14]) << 24) | 0xFFFFFF;
        } else {
            tmp = *e;
            *vis = 1;
            *bw = (f32)*bw * s->open[i - 14];
        }
        draw_select_pictures(s, &tmp, 1);
    }
    if (s->sel == 5) {
        tmp = s->elems[264];
        *vis = 1;
        tmp.by = s->elems[275 + w->rowSel * 2].by + 4;
        *color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        draw_select_pictures(s, &tmp, 1);
    }
    tmp = s->elems[275];
    *vis = 1;
    *bw = (f32)*bw * s->open[3];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[277];
    *vis = 1;
    *bw = (f32)*bw * s->open[4];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[279];
    *vis = 1;
    *bw = (f32)*bw * s->open[5];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[281];
    *vis = 1;
    *bw = (f32)*bw * s->open[6];
    draw_select_pictures(s, &tmp, 1);
    if (s->sel == 5) {
        tmp = s->elems[265];
        *vis = 1;
        tmp.by = s->elems[275 + w->rowSel * 2].by;
        draw_select_pictures(s, &tmp, 1);
    }
    if (s->sel == 5) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        for (y = 0xB0, i = 0; i < w->rows; y += 0x30, i++) {
            name = func_1C17A0(i);
            len = measure_text_width(name);
            x = (0x100 - len * 12) / 2;
            set_active_font_cursor_xy(x + 0x38, y + 6);
            draw_text_at_cursor(name);
        }
    }
}

/* Runs the partner step's two-row list for one frame (with a partner or without): the rows slide in, up and down move
   the cursor, cancel goes back to the difficulty step and a choice sets gBootInfo.extraChoice[0], then fades out to the
   game or, when unkACF0 is set, goes on to action 13. Drawn by func_00557DC0.
   File 2 only. */
/* match: the switch ends with `default: return;`, as step_main_menu_list's does; without it the compiler fills
   the delay slots after the count tests. */
void func_00558430(ModeListTask *list, ModeListWork *w) {
    UiElem *e;
    s32 i;

    switch (w->step) {
    case 0:
        w->confirmed = 0;
        list->cursor = 1;
        list->count = 2;
        e = &w->elems[256];
        for (i = 0; i < 8; i++) {
            e->visible = 1;
            e++;
        }
        for (i = 0; i < 8; i++) {
            w->anim[i] = 0;
            w->anim[i + 8] = 0;
        }
        w->anim[0] = 1;
        w->wait = 3;
        w->step++;
        unregister_render_callback(func_00557110);
        register_unique_render_callback_up(func_00557DC0);
        return;
    case 1:
        if (--w->wait == 0) {
            w->anim[3] = 1;
            w->wait = 3;
            w->step++;
        }
        break;
    case 2:
        if (--w->wait == 0) {
            w->anim[4] = 1;
            w->anim[1] = 1;
            w->anim[2] = 1;
            w->wait = 3;
            w->step++;
            if (list->count < 3) {
                w->step = 5;
            }
        }
        break;
    case 3:
        if (--w->wait == 0) {
            w->anim[5] = 1;
            w->wait = 3;
            w->step++;
            if (list->count < 4) {
                w->step = 5;
            }
        }
        break;
    case 4:
        if (--w->wait == 0) {
            w->anim[6] = 1;
            w->step++;
        }
        break;
    case 5:
        if ((w->nav & 1) && list->cursor != 0) {
            list->cursor--;
            request_bank_twelve_sound_by_event(2);
        } else if ((w->nav & 2) && list->cursor != list->count - 1) {
            list->cursor++;
            request_bank_twelve_sound_by_event(2);
        } else if (w->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            LeaveList(list, w);
        } else if (w->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            w->confirmed = 1;
            LeaveList(list, w);
        }
        break;
    case 6:
        if (--w->wait == 0) {
            w->anim[5] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 7:
        if (--w->wait == 0) {
            w->anim[4] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 8:
        if (--w->wait == 0) {
            w->anim[3] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 9:
        if (--w->wait == 0) {
            w->anim[0] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 10:
        if (--w->wait == 0) {
            if (w->confirmed != 0) {
                func_00552BB0((SelectWork *)w);
                unregister_render_callback(func_00557DC0);
                register_unique_render_callback_up(func_00557110);
            } else {
                gBootInfo.extraChoice[0] = list->cursor ^ 1;
                if (w->unkACF0 == 0) {
                    configure_stream_channel_level_ramp(0, 0, 0x1C);
                    w->wait = 0x14;
                    AreaFade_Start(7);
                    w->step = 0xB;
                } else {
                    func_00552BF0(w);
                }
            }
        }
        break;
    case 11:
        if (--w->wait == 0) {
            unregister_render_callback(func_00557DC0);
            Movie_Destroy();
            w->wait = 5;
            w->step++;
        }
        break;
    case 12:
        if (--w->wait == 0) {
            f2_func_00552C10(list);
        }
        break;
    default:
        return;
    }
}

/* Runs the second two-row list like func_00558430 for one frame: its choice goes to gBootInfo.extraChoice[1] and always
   fades out to the game; cancel goes back to the difficulty step, or to step 12 when unkACEC is set.
   File 2 only. */
/* match: `default: return;`, as in func_00558430. */
void func_00558970(ModeListTask *list, ModeListWork *w) {
    UiElem *e;
    s32 i;

    switch (w->step) {
    case 0:
        w->confirmed = 0;
        list->cursor = 1;
        list->count = 2;
        e = &w->elems[256];
        for (i = 0; i < 8; i++) {
            e->visible = 1;
            e++;
        }
        for (i = 0; i < 8; i++) {
            w->anim[i] = 0;
            w->anim[i + 8] = 0;
        }
        w->anim[0] = 1;
        w->wait = 3;
        w->step++;
        unregister_render_callback(func_00557110);
        register_unique_render_callback_up(func_00557DC0);
        return;
    case 1:
        if (--w->wait == 0) {
            w->anim[3] = 1;
            w->wait = 3;
            w->step++;
        }
        break;
    case 2:
        if (--w->wait == 0) {
            w->anim[4] = 1;
            w->anim[1] = 1;
            w->anim[2] = 1;
            w->wait = 3;
            w->step++;
            if (list->count < 3) {
                w->step = 5;
            }
        }
        break;
    case 3:
        if (--w->wait == 0) {
            w->anim[5] = 1;
            w->wait = 3;
            w->step++;
            if (list->count < 4) {
                w->step = 5;
            }
        }
        break;
    case 4:
        if (--w->wait == 0) {
            w->anim[6] = 1;
            w->step++;
        }
        break;
    case 5:
        if ((w->nav & 1) && list->cursor != 0) {
            list->cursor--;
            request_bank_twelve_sound_by_event(2);
        } else if ((w->nav & 2) && list->cursor != list->count - 1) {
            list->cursor++;
            request_bank_twelve_sound_by_event(2);
        } else if (w->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            configure_stream_channel_level_ramp(0, 0, 0x1C);
            LeaveList(list, w);
        } else if (w->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            w->confirmed = 1;
            LeaveList(list, w);
        }
        break;
    case 6:
        if (--w->wait == 0) {
            w->anim[5] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 7:
        if (--w->wait == 0) {
            w->anim[4] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 8:
        if (--w->wait == 0) {
            w->anim[3] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 9:
        if (--w->wait == 0) {
            w->anim[0] = 2;
            w->wait = 3;
            w->step++;
        }
        break;
    case 10:
        if (--w->wait == 0) {
            if (w->confirmed != 0) {
                if (w->unkACEC == 0) {
                    func_00552BB0((SelectWork *)w);
                    unregister_render_callback(func_00557DC0);
                    register_unique_render_callback_up(func_00557110);
                } else {
                    func_00552BD0(w);
                }
            } else {
                gBootInfo.extraChoice[1] = list->cursor ^ 1;
                w->wait = 0x14;
                AreaFade_Start(7);
                w->step++;
            }
        }
        break;
    case 11:
        if (--w->wait == 0) {
            unregister_render_callback(func_00557DC0);
            Movie_Destroy();
            w->wait = 5;
            w->step++;
        }
        break;
    case 12:
        if (--w->wait == 0) {
            f2_func_00552C10(list);
        }
        break;
    default:
        return;
    }
}

/* Select step 15: the wheel of the extra entries (eight places, each with a row of opened entries): turns it, moves
   along the row, and on confirm takes the picked entry as this pick's character, then goes on by which pick it was.
   File 2 only. */
void func_00559050(TitleWork *w, SelectWork *s) {
    s32 row;
    s32 v;
    s32 c;
    s32 i;
    s32 which;
    s32 id;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    switch (s->sel) {
    case 0:
        s->wheelCount = 8;
        s->extraEntry = -1;
        s->unk24 = 0;
        w->cursor = 0;
        w->subSel = 0;
        func_00545A70((WheelListWork *)s);
        {
            /* match: this loop's own locals, declared in its block */
            s32 j;
            UiElem *e;

            for (e = &s->elems[137], j = 9; j <= 18; j++, e++) {
                e->visible = 0;
            }
            for (; j < 57; j++, e++) {
                e->visible = 1;
            }
        }
        s->back = 0;
        fill_wheel_pictures((WheelState *)w, (WheelListWork *)s);
        place_wheel_entries((WheelState *)w, (WheelListWork *)s);
        s->timer2 = 8;
        s->frames = 0;
        s->sub = 1;
        s->sel++;
        if (skip_empty_wheel_row((WheelState *)w, (WheelListWork *)s) != 0) {
            s->sel++;
            return;
        }
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
            return;
        }
        if (s->pressed & PAD_THIRD) {
            s->sel = 6;
            setup_choice_rank_elements((RankWork *)s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        c = w->cursor;
        if (s->nav & 4) {
            c++;
            if (c > 7) {
                c = 0;
            }
            s->sub = 0;
        } else if (s->nav & 8) {
            c--;
            if (c < 0) {
                c = 7;
            }
            s->sub = 1;
        }
        if (c != w->cursor) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(5);
            s->unk7 = 0;
            func_0055B3B0((WheelState *)w, (WheelListWork *)s);
            s->timer = 8;
            s->sel++;
            s->frames = 0;
            return;
        }
        v = s->f2_unk8B60;
        if (s->nav & 1) {
            row = w->subSel;
            if (row != 0) {
                w->subSel = row - 1;
            } else {
                w->subSel = v - 1;
            }
            if (row != w->subSel) {
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        if (s->nav & 2) {
            row = w->subSel;
            if (row != v - 1) {
                w->subSel = row + 1;
            } else {
                w->subSel = 0;
            }
            if (row != w->subSel) {
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        if (s->pressed & PAD_BACK) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 1;
            return;
        }
        if (s->pressed & PAD_OK) {
            func_00545A70((WheelListWork *)s);
            request_bank_twelve_sound_by_event(0x19);
            s->sel = 4;
            AreaFade_Start(4);
            s->timer2 = 1;
            return;
        }
        if (s->sel == 1) {
            func_0055B870(&s->elems[152], 0x18);
            func_0055B870(&s->elems[153], 0x19);
            s->elems[152].visible = 1;
            s->elems[153].visible = 1;
            for (i = 0; i < 8; i++) {
                func_0055B870(&(&s->elems[128])[i], i);
                (&s->elems[128])[i].visible = 1;
            }
            return;
        }
        break;
    case 2: {
        s32 places;
        s32 to;

        places = s->wheelCount;
        if (--s->timer == 0) {
            if (s->sub == 0) {
                to = w->cursor - 1;
                if (to < 0) {
                    to += places;
                }
                w->cursor = to;
                for (i = 0; i < places; i++) {
                    s32 *place = &s->wheel[i];

                    (*place)++;
                    if (places - 1 < *place) {
                        *place = 0;
                    }
                }
            } else {
                to = w->cursor + 1;
                if (to >= places) {
                    to = 0;
                }
                w->cursor = to;
                for (i = 0; i < places; i++) {
                    s32 *place = &s->wheel[i];

                    (*place)--;
                    if (*place < 0) {
                        *place += places;
                    }
                }
            }
            if (skip_empty_wheel_row((WheelState *)w, (WheelListWork *)s) == 0) {
                s->sel--;
                return;
            }
        } else {
            move_wheel_entries((WheelState *)w, (WheelListWork *)s);
            return;
        }
        break;
    }
    case 3:
    case 4:
        s->f2_unkACF8 = 1;
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                switch (s->f2_unk8B64) {
                case 0:
                    s->back = 1;
                    func_00552B70(s);
                    break;
                case 1:
                    s->back2 = 1;
                    func_00552B90(s);
                    break;
                case 2:
                    s->back3 = 1;
                    func_00552B90(s);
                    break;
                }
            } else {
                which = s->f2_unk8B64;
                id = get_pick_list_entry(s, w->cursor, w->subSel);
                remove_picked_id((PickWork *)s, w->cursor, w->subSel, id);
                if (which == 0) {
                    gBootInfo.playerCharacter[which] = D_0035A080[id].unk2[0];
                    gBootInfo.playerCostume[which] = 0;
                    D_00308080[which] = D_0035A080[id].id + 1;
                    gBootInfo.partnerCount = 0;
                    if (D_00308080[which] == 0x5B) {
                        s->f2_unkACF4 = 1;
                    }
                    for (i = 0; i < 4; i++) {
                        gBootInfo.partnerCharacter[i] = 0;
                        gBootInfo.partnerCostume[i] = 0;
                        gBootInfo.partnerModel[i] = 0;
                    }
                } else {
                    gBootInfo.partnerCount++;
                    D_00308088[which - 1] = D_0035A080[id].unk2[0];
                    gBootInfo.partnerCostume[which - 1] = 0;
                    D_0030808C[which - 1] = D_0035A080[id].id + 1;
                    if (D_0030808C[which - 1] == 0x5B) {
                        s->f2_unkACF4 = 1;
                    }
                }
                s->pickPlace[which] = w->cursor;
                s->pickRow[which] = w->subSel;
                switch (which) {
                case 0:
                    if (func_34E530(gBootInfo.scenario) == 1) {
                        func_00552BB0(s);
                    } else {
                        func_00552B90(s);
                    }
                    break;
                case 1:
                    func_00552B90(s);
                    break;
                case 2:
                    func_00552BB0(s);
                    break;
                }
                return;
            }
        }
        return;
    case 6:
        v = func_34E4F0(s->file[s->cur]);
        if ((s->pressed & PAD_THIRD) && s->cur != 0 && func_34E530(v) == 0) {
            s->sel = 7;
            s->extraScroll = 0;
            func_0055AF40(s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055ADC0(s);
            request_bank_twelve_sound_by_event(1);
            return;
        }
        if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        }
        break;
    case 7:
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 6;
            func_0055AF50(s);
            request_bank_twelve_sound_by_event(2);
            return;
        }
        if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055ADC0(s);
            request_bank_twelve_sound_by_event(1);
            return;
        }
        if (s->nav & 1) {
            if (s->extraScroll > 0) {
                s->extraScroll--;
                request_bank_twelve_sound_by_event(2);
                return;
            }
        } else if (s->nav & 2) {
            if (s->extraScroll + 12 < s->extraItemCount[s->file[s->cur]]) {
                s->extraScroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    default:
        return;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

s16 D_0056A9D0[8][2] = {
    { 218, 50 },
    { 128, 248 },
    { 128, 272 },
    { 0, 0 },
    { 0, 0 },
    { 130, 414 },
    { 320, 414 },
    { 0, 0 },
};

char D_0056C520[24] = "demo\\s%02d%02d%02d";

char D_0056C538[] = ".adx";

char D_0056C5B8[] = " %d";

char D_0056C5C0[16] = {
    43, 37, 100, 0, 0, 0, 0, 0, 37, 100, 0, 0, 0, 0, 0, 0,
};

/* (func_0055DF80's switch table, 0x56C5F0, comes from its C; this is the string after it) */
char D_0056C608[8] = "X: 00";

char D_0056C610[16] =
    "X: +%d\0\0"
    "X: %d";

char D_0056C620[16] =
    "Y: 00\0\0\0"
    "Y: +%d";

char D_0056C630[16] = "Y: %d";

char D_0056C730[16] = "%4d%s%2d%s";

char D_0056C740[16] = "%7d%s";

char D_0056C750[64] = "KEVIN =%3d\201\223       MARK  =%3d\201\223       JIM   =%3d\201\223";

char D_0056C790[64] = "GEORGE=%3d\201\223       DAVID =%3d\201\223       ALYSSA=%3d\201\223";

char D_0056C7D0[48] = "YOKO  =%3d\201\223       CINDY =%3d\201\223       %s=%3d\201\223";

char D_0056C800[64] = "KEVIN =%3d%%       MARK  =%3d%%       JIM   =%3d%%";

char D_0056C840[64] = "GEORGE=%3d%%       DAVID =%3d%%       ALYSSA=%3d%%";

char D_0056C880[48] = "YOKO  =%3d%%       CINDY =%3d%%       %s=%3d%%";

char D_0056C8B0[16] = {
    37, 52, 46, 51, 102, 37, 115, 0, 37, 51, 100, -127, -109, 0, 0, 0,
};

char D_0056C8C0[16] = {
    37, 51, 100, 37, 37, 0, 0, 0, 37, 115, 37, 51, 100, -127, -109, 0,
};

char D_0056C8D0[] = "%s%3d%%";

char D_0056CA20[16] = "%s%4d%s";
