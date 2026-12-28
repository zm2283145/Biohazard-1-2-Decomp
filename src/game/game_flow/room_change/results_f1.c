/* FILE 1 ONLY | game > game flow > room change > results_f1.c */
/* File 1's results screen after a scenario (phase 13): its pictures, the list of events and the save notice. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "result_work.h"
#include "enemy.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
extern ResultWork *gResultWork;

extern u8 D_0030665B[];
extern GameState *D_0023AAD4;
void GamePhase_ShowResultsOnline(void);
void func_001CFC50(void);
void func_00836F70(void);
s32 func_00837040(void);
void SaveNotice_LoadPicture(void);
void func_001C0940(s32 a, s32 b);
void SaveNotice_Draw(void);
s32 func_001C0C20(void);
void SaveNotice_ReleasePicture(void);
s32 func_0034CA70(void);
s32 func_0034B0C0(s32 a);
extern s8 D_008B90A3[];
extern char *D_0023AAC8;
extern char *D_0023AACC;
extern s16 D_0023AAA0[4];
extern ScreenSprite D_006D98A8[];
extern u32 D_006D9524[];
extern GameState *D_0023AAD0;
void *memset(void *p, s32 c, u32 n);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 rescache_lookup_current(s32 id);
void flSetRenderState(int state, u32 value);
void flReloadTexture(s32 n, u32 *tex);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawTexRectScreen();
void set_font_square_size(s32 a);
s32 set_active_font_palette_index(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_packed_rgba(u32 a);
void draw_text_at_cursor(char *s);
void draw_menu_backdrop_and_border(void);
void set_active_font_draw_order(s32 a);
s32 ResultScreen_RunOnline(void);
void load_item_message_files(s32 a);
void func_001D6CF0(void);
void func_0034BBC0(s32 a);
void release_assets_by_key_range(s32 first, s32 n);
extern ScreenSprite D_006DA0BC[];
extern ScreenSprite D_006DA11C[];
extern ScreenSprite D_006DA29C[];
extern ScreenSprite D_006DA2A8[];
extern s16 D_006DA2C2[];
s32 func_0034D570(void);
void ResultScreen_DrawFrame(void);
u8 *ResultScreen_DecodeLine(s32 page, s32 line);
void ResultScreen_DrawCursor(void);
s32 sprintf(char *dst, const char *fmt, ...);

/* The picture GamePhase_ShowResults shows. SLES_515.89 has one function for it and for the error picture
   (ErrorPicture_Draw, screen_pictures.c); the Japanese disc has SaveNotice_Draw below. */
#ifdef VERSION_F1_PAL
void ErrorPicture_Draw(void);
void Frame_RunSystemFrames(s32 n);
#define SAVE_NOTICE_DRAW() ErrorPicture_Draw()
#else
#define SAVE_NOTICE_DRAW() SaveNotice_Draw()
#endif

extern u8 D_0070A8D8[];
extern u8 D_0070A8E8[];

u32 D_006D9520[4] = {
    0x80FFFFFFU,
    0x80FFCAB3U,
    0x8000FF1EU,
    0x80444444U,
};

u32 D_006D9530[4] = {
    0x80806542,
    0,
    0,
    0,
};

ScreenSprite D_006D9540[5] = {
    {0, 0, 0, 88, 24, 144, 24}, {1, 0, 0, 88, 24, 224, 24}, {2, 0, 0, 88, 24, 144, 24},
    {3, 0, 0, 88, 24, 144, 24}, {4, 0, 0, 88, 24, 224, 24},
};

/* Frame, border and title strip. Flip the right edge's three tiles. */
ScreenSprite D_006D9580[22] = {
    {57, 0, 0, 32, 46, 32, 32},    {58, 0, 0, 32, 369, 32, 32},  {59, 0, 0, 576, 46, 32, 32},
    {60, 0, 0, 576, 369, 32, 32},  {61, 0, 0, 64, 46, 512, 32},  {62, 0, 0, 64, 369, 512, 32},
    {63, 0, 0, 32, 78, 576, 291},  {49, 0, 0, 32, 46, 32, 32},   {50, 0, 0, 32, 369, 32, 32},
    {51, 0, 0, 576, 46, 32, 32},   {52, 0, 0, 576, 369, 32, 32}, {53, 0, 0, 32, 78, 32, 97},
    {53, 0, 0, 32, 175, 32, 97},   {53, 0, 0, 32, 272, 32, 97},  {53, 0, 1, 576, 78, 32, 97},
    {53, 0, 1, 576, 175, 32, 97},  {53, 0, 1, 576, 272, 32, 97}, {55, 0, 0, 64, 46, 512, 32},
    {56, 0, 0, 64, 369, 512, 32},  {106, 0, 0, 24, 21, 80, 32},  {107, 0, 0, 536, 21, 80, 32},
    {108, 0, 0, 104, 21, 432, 32},
};

ScreenSprite D_006D96A0[10] = {
    {26, 0, 0, 94, 60, 88, 24},  {26, 0, 0, 354, 60, 88, 24}, {70, 0, 0, 107, 64, 61, 16},  {64, 0, 0, 368, 64, 61, 16},
    {27, 0, 0, 174, 60, 16, 24}, {28, 0, 0, 322, 60, 16, 24}, {29, 0, 0, 190, 60, 132, 24}, {27, 0, 0, 434, 60, 16, 24},
    {28, 0, 0, 530, 60, 16, 24}, {29, 0, 0, 450, 60, 80, 24},
};

ScreenSprite D_006D9C50[4] = {
    {118, 0, 0, 63, 89, 78, 16},
    {118, 0, 0, 63, 235, 78, 16},
    {118, 0, 0, 63, 285, 78, 16},
    {118, 0, 0, 327, 89, 78, 16},
};

ScreenSprite D_006D9C80[8] = {
    {26, 0, 0, 56, 85, 88, 24}, {26, 0, 0, 56, 231, 88, 24}, {26, 0, 0, 56, 281, 88, 24}, {26, 0, 0, 320, 85, 88, 24},
    {72, 0, 0, 63, 89, 72, 16}, {66, 0, 0, 70, 236, 61, 16}, {73, 0, 0, 70, 286, 59, 16}, {74, 0, 0, 337, 89, 53, 16},
};

ScreenSprite D_006D9CE0[64] = {
    {101, 0, 0, 143, 89, 162, 90},  {101, 0, 0, 87, 187, 218, 16},  {101, 0, 0, 87, 211, 218, 16},
    {101, 0, 0, 143, 235, 162, 33}, {101, 0, 0, 327, 113, 242, 16}, {101, 0, 0, 327, 137, 242, 16},
    {101, 0, 0, 327, 161, 242, 16}, {101, 0, 0, 327, 185, 242, 16}, {101, 0, 0, 327, 209, 242, 16},
    {101, 0, 0, 63, 309, 506, 71},  {34, 0, 0, 136, 86, 176, 20},   {38, 0, 0, 136, 105, 176, 19},
    {38, 0, 0, 136, 124, 176, 19},  {38, 0, 0, 136, 143, 176, 19},  {42, 0, 0, 136, 162, 176, 19},
    {27, 0, 0, 80, 183, 16, 24},    {28, 0, 0, 296, 183, 16, 24},   {29, 0, 0, 96, 183, 200, 24},
    {27, 0, 0, 80, 207, 16, 24},    {28, 0, 0, 296, 207, 16, 24},   {29, 0, 0, 96, 207, 200, 24},
    {34, 0, 0, 136, 233, 176, 20},  {42, 0, 0, 136, 252, 176, 19},  {27, 0, 0, 320, 109, 16, 24},
    {28, 0, 0, 560, 109, 16, 24},   {29, 0, 0, 336, 109, 224, 24},  {27, 0, 0, 320, 133, 16, 24},
    {28, 0, 0, 560, 133, 16, 24},   {29, 0, 0, 336, 133, 224, 24},  {27, 0, 0, 320, 157, 16, 24},
    {28, 0, 0, 560, 157, 16, 24},   {29, 0, 0, 336, 157, 224, 24},  {27, 0, 0, 320, 181, 16, 24},
    {28, 0, 0, 560, 181, 16, 24},   {29, 0, 0, 336, 181, 224, 24},  {27, 0, 0, 320, 205, 16, 24},
    {28, 0, 0, 560, 205, 16, 24},   {29, 0, 0, 336, 205, 224, 24},  {35, 0, 0, 56, 307, 16, 20},
    {37, 0, 0, 72, 307, 232, 20},   {39, 0, 0, 56, 326, 16, 19},    {41, 0, 0, 72, 326, 232, 19},
    {39, 0, 0, 56, 345, 16, 19},    {41, 0, 0, 72, 345, 232, 19},   {43, 0, 0, 56, 364, 16, 19},
    {45, 0, 0, 72, 364, 232, 19},   {46, 0, 0, 304, 307, 24, 20},   {47, 0, 0, 304, 326, 24, 19},
    {47, 0, 0, 304, 345, 24, 19},   {48, 0, 0, 304, 364, 24, 19},   {37, 0, 0, 328, 307, 232, 20},
    {36, 0, 0, 560, 307, 16, 20},   {41, 0, 0, 328, 326, 232, 19},  {40, 0, 0, 560, 326, 16, 19},
    {41, 0, 0, 328, 345, 232, 19},  {40, 0, 0, 560, 345, 16, 19},   {45, 0, 0, 328, 364, 232, 19},
    {44, 0, 0, 560, 364, 16, 19},   {7, 0, 0, 48, 400, 191, 16},    {8, 0, 0, 256, 400, 70, 16},
    {5, 0, 0, 404, 27, 96, 24},     {12, 0, 0, 516, 26, 17, 24},    {15, 0, 0, 516, 26, 35, 24},
    {0, 0, 0, 0, 0, 0, 0},
};

s16 D_006D9FE0[32] = {
    146, 89,  146, 105, 146, 124, 146, 143, 146, 162, 156, 235, 156, 252, 88, 188,
    88,  212, 328, 113, 328, 137, 328, 161, 328, 187, 328, 209, 0,   0,   0,  0,
};

char D_0070A8D0[16] = "FINE\0\0\0\0"
                      "CAUTION";

char D_0070A8E0[16] = "DANGER\0\0"
                      "POISON";

char D_0070A8F0[16] = "BLEED";

char D_0070A900[16] = "NO WEAPON CLEAR";

char D_0070A910[16] = "NO DAMAGE CLEAR";

char D_0070A920[32] = "\217I\227\271\216\236\202\314\212\264\220\365\203Q\201[\203W";

char D_0070A940[32] = "\211\361\225\234\203A\203C\203e\203\200\216g\227p\211\361\220\224";

char D_0070A960[32] = "\225m\216\200\202\314\222\207\212\324\202\314\213~\217o\211\361\220\224";

char D_0070A980[32] = "\225m\216\200\202\251\202\347\213~\217o\202\263\202\352\202\275\211\361\220\224";

char D_0070A9A0[32] = "\203A\203C\203e\203\200\202\360\223n\202\265\202\275\211\361\220\224";

char D_0070A9C0[32] = "\203A\203C\203e\203\200\202\360\216\363\202\257\216\346\202\301\202\275\211\361"
                      "\220\224";

char D_0070A9E0[32] = "\217P\202\355\202\352\202\304\202\242\202\351\222\207\212\324\202\314\213~\217o";

char *D_006DA020[16] = {
    (char *)D_0070A8D0,
    (char *)D_0070A8D8,
    (char *)D_0070A8E0,
    (char *)D_0070A8E8,
    (char *)D_0070A8F0,
    (char *)D_0070A900,
    (char *)D_0070A910,
    (char *)D_0070A920,
    (char *)D_0070A940,
    (char *)D_0070A960,
    (char *)D_0070A980,
    (char *)D_0070A9A0,
    (char *)D_0070A9C0,
    (char *)D_0070A9E0,
    NULL,
    NULL,
};

s16 D_006DA060[24] = {
    264, 89,  264, 107, 264, 126, 264, 145, 264, 163, 264, 188,
    264, 212, 528, 113, 528, 137, 528, 161, 528, 187, 528, 209,
};

s16 D_006DA090[16] = {
    72, 309, 72, 327, 72, 346, 72, 364, 320, 309, 320, 327, 320, 346, 320, 364,
};

ScreenSprite D_006DA0B0[44] = {
    {118, 0, 0, 399, 93, 170, 22}, {101, 0, 0, 63, 133, 506, 22}, {101, 0, 0, 63, 165, 506, 22},
    {101, 0, 0, 63, 197, 506, 22}, {101, 0, 0, 63, 229, 506, 22}, {101, 0, 0, 63, 261, 506, 22},
    {101, 0, 0, 63, 293, 506, 22}, {101, 0, 0, 63, 325, 506, 22}, {101, 0, 0, 63, 357, 506, 22},
    {23, 0, 0, 392, 88, 16, 32},   {24, 0, 0, 560, 88, 16, 32},   {25, 0, 0, 408, 88, 152, 32},
    {23, 0, 0, 56, 128, 16, 32},   {24, 0, 0, 560, 128, 16, 32},  {25, 0, 0, 72, 128, 488, 32},
    {23, 0, 0, 56, 160, 16, 32},   {24, 0, 0, 560, 160, 16, 32},  {25, 0, 0, 72, 160, 488, 32},
    {23, 0, 0, 56, 192, 16, 32},   {24, 0, 0, 560, 192, 16, 32},  {25, 0, 0, 72, 192, 488, 32},
    {23, 0, 0, 56, 224, 16, 32},   {24, 0, 0, 560, 224, 16, 32},  {25, 0, 0, 72, 224, 488, 32},
    {23, 0, 0, 56, 256, 16, 32},   {24, 0, 0, 560, 256, 16, 32},  {25, 0, 0, 72, 256, 488, 32},
    {23, 0, 0, 56, 288, 16, 32},   {24, 0, 0, 560, 288, 16, 32},  {25, 0, 0, 72, 288, 488, 32},
    {23, 0, 0, 56, 320, 16, 32},   {24, 0, 0, 560, 320, 16, 32},  {25, 0, 0, 72, 320, 488, 32},
    {23, 0, 0, 56, 352, 16, 32},   {24, 0, 0, 560, 352, 16, 32},  {25, 0, 0, 72, 352, 488, 32},
    {9, 0, 0, 48, 400, 123, 16},   {8, 0, 0, 192, 400, 70, 16},   {6, 0, 0, 356, 27, 144, 24},
    {13, 0, 0, 516, 26, 17, 24},   {15, 0, 0, 516, 26, 35, 24},   {20, 0, 0, 568, 128, 32, 24},
    {21, 0, 0, 568, 360, 32, 24},  {0, 0, 0, 0, 0, 0, 0},
};

s16 D_006DA2C0[24] = {
    408, 95, 66, 135, 66, 167, 66, 199, 66, 231, 66, 263, 66, 295, 66, 327, 66, 359, 0, 0, 0, 0, 0, 0,
};

s32 D_006DA2F0[8] = {
    0, 66816, 133632, 200448, 218112, 284928, 0, 0,
};

u8 D_006DA330[32] = {
    96, 0, 0, 0, 160, 1, 128, 1, 255, 255, 255, 255, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

const char D_0070AA00[48] = "data\\rom\\scene\\pit_tex\\result.tex";

const char D_0070AA30[48] = "data\\rom\\scene\\item_msg\\evelist.dat";

const char D_0070AA60[48] = "data\\rom\\scene\\item_msg\\spitem.dat";

const char D_0070AA90[48] = {
    100, 97,  116, 97,  92, 114, 111, 109, 92,  115, 99,  101, 110, 101, 92, 105, 116, 101, 109, 95, 109, 115, 103, 92,
    110, 101, 119, 102, 97, 99,  116, 46,  100, 97,  116, 0,   0,   0,   0,  0,   37,  115, 0,   0,  0,   0,   0,   0,
};

const char D_0070AB88[] = "%3d";

const char D_0070AB90[16] = {
    -119, -15, 0, 0, 0, 0, 0, 0, -127, -109, 0, 0, 0, 0, 0, 0,
};

char D_0070ABD0[112] = {
    0x92, 0x42, 0x90, 0xAC, 0x97, 0xA6, 0x81, 0x40, 0x20, 0x20, 0x25, 0x33, 0x64, 0x81, 0x93, 0x00, 0x8E, 0x9F, 0x89,
    0xF1, 0x81, 0x75, 0x82, 0x6B, 0x82, 0x6E, 0x82, 0x60, 0x82, 0x63, 0x20, 0x82, 0x66, 0x82, 0x60, 0x82, 0x6C, 0x82,
    0x64, 0x81, 0x76, 0x82, 0xE6, 0x82, 0xE8, 0x0A, 0x00, 0x00, 0x82, 0xB1, 0x82, 0xCC, 0x91, 0xB1, 0x82, 0xAB, 0x82,
    0xA9, 0x82, 0xE7, 0x83, 0x76, 0x83, 0x8C, 0x83, 0x43, 0x82, 0xB7, 0x82, 0xE9, 0x82, 0xB1, 0x82, 0xC6, 0x82, 0xAA,
    0x82, 0xC5, 0x82, 0xAB, 0x82, 0xE9, 0x82, 0xE6, 0x82, 0xA4, 0x82, 0xC9, 0x82, 0xC8, 0x82, 0xE8, 0x82, 0xDC, 0x82,
    0xB7, 0x81, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* The two tinted strips behind the labels. */
ScreenSprite D_006D9688[2] __attribute__((aligned(8))) = {
    { 118, 0, 0, 101, 64, 78, 16 },
    { 118, 0, 0, 361, 64, 78, 16 },
};

/* match: `p` is the step byte's address, taken before the switch (the original keeps it in a3) and used by case
   three's increment. */
/* Phase 13, after a scenario: in session mode 1 it hands over to GamePhase_ShowResultsOnline; otherwise it only
   fades the save picture in and out and goes to phase 15.
   File 1 only. */
void GamePhase_ShowResults(void) {
    GameState *g;
    s8 *p;

#ifndef VERSION_F1_PAL
    /* SLES_515.89 has no online play, so no hand-over. */
    if (get_session_mode_byte() == 1) {
        GamePhase_ShowResultsOnline();
        return;
    }
#endif
    g = D_0023AAD4;
    p = &g->step;
    switch (*p) {
    case 0:
        LevelFade_Stop();
        AreaFade_ResetAndClearPause();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        func_001CFC50();
        D_0023AAD4->step++;
        break;
    case 1:
        func_00836F70();
        D_0023AAD4->step++;
    case 2:
        if (func_00837040() != 0) {
            D_0023AAD4->step++;
        }
        break;
    case 3:
        (*p)++;
    case 4:
        D_0023AAD4->step++;
        D_0023AAD4->step2 = 1;
        break;
    case 5:
        if (--g->step2 == 0) {
            SaveNotice_LoadPicture();
            AreaFade_Start(0xA);
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        }
        break;
    case 6:
        if (--g->step2 == 0) {
            AreaFade_ResetAndClearPause();
            func_001C0940(2, 1);
            D_0023AAD4->step++;
        }
        SAVE_NOTICE_DRAW();
        break;
    case 7:
        if (func_001C0C20() == 0) {
            D_0023AAD4->step++;
            AreaFade_Start(9);
            D_0023AAD4->step2 = 0xA;
        }
        SAVE_NOTICE_DRAW();
        break;
    case 8:
        if (--g->step2 == 0) {
#ifdef VERSION_F1_PAL
            Frame_RunSystemFrames(3);
#endif
            AreaFade_ResetAndClearPause();
            SaveNotice_ReleasePicture();
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        } else {
            SAVE_NOTICE_DRAW();
        }
        break;
    case 9:
        if (func_0034CA70() == 0) {
            D_00306659[0] = 0;
            D_0030665B[0] = func_0034B0C0(0);
        } else {
            D_0030665B[0] = gOptions.scenario;
        }
        GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
        break;
    }
}

/* Releases the error picture (resource 0x4000).
   File 1 only. SLES_515.89 does not have it: the disc keeps the error picture under the save picture's key
   (ERROR_PICTURE), so SaveNotice_ReleasePicture releases both and the disc's code calls that. */
void ErrorPicture_Release(void) {
    release_assets_by_key_range(0x4000, 1);
    flCompact();
}

/* Loads the results screen's six pictures (result.tex) as resources 0x2600 to 0x2605 and clears the bytes that say
   what is loaded.
   File 1 only. */
void ResultScreen_LoadPictures(void) {
    u8 *buf;
    u8 *end;
    s32 *slot;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = (u8 *)gOptions.workMemory;
    end = (u8 *)((u32)buf + 0x100000);
    if (gfx_decode_image_dispatch(D_0070AA00, buf, 1, 0)) {
        lz_decompress_halfwords(buf, end);
        slot = gResultWork->tex;
        for (i = 0; i < 6; i++, slot++) {
            rescache_alloc_load_variantA(0x2600 + i, end + D_006DA2F0[i]);
            *slot = rescache_lookup_current(0x2600 + i);
        }
        gGame.filesScreenLoaded = 0;
        gGame.itemMessagesLoaded = 0;
        gGame.mapLoaded = 0;
        gGame.unk28 = 0;
        gGame.unkCA = 0;
        load_item_message_files(0);
    }
}

/* Sets up the results screen's work: its pictures, then the event list, the special items and the new facts files
   one after the other.
   File 1 only. */
void ResultScreen_Init(void) {
    s32 n;

    gResultWork = (ResultWork *)gOptions.script;
    memset(gResultWork, 0, 0x540);
    ResultScreen_LoadPictures();
    gResultWork->eventText = gOptions.unk6C;
    n = gfx_decode_image_dispatch(D_0070AA30, gResultWork->eventText, 1, 0);
    gResultWork->itemText = gResultWork->eventText + n;
    n = gfx_decode_image_dispatch(D_0070AA60, gResultWork->itemText, 1, 0);
    gResultWork->noteText = gResultWork->itemText + n;
    gfx_decode_image_dispatch(D_0070AA90, gResultWork->noteText, 1, 0);
    func_001D6CF0();
    func_0034BBC0(0);
}

/* Draws the results screen: its background and border, its sprites, the page mark and two lines of text.
   File 1 only. */
void ResultScreen_DrawFrame(void) {
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_006D98A8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_006D98A8, 1, 0, 0);
    ScreenSprites_Draw(D_006D9580, 0x16, -1, 0);
#ifdef VERSION_F1_US
    /* The US frame has no coloured pair and two sprites fewer. */
    ScreenSprites_Draw(D_006D96A0, 8, -1, 0);
#else
    ScreenSprites_Draw(D_006D9688, 2, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D96A0, 0xA, -1, 0);
#endif
    ScreenSprites_Draw(&D_006D9540[gResultWork->page], 1, -1, 1);
    set_active_font_draw_order(-2);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_006D9524[0]);
    set_active_font_cursor_xy(D_0023AAA0[0], D_0023AAA0[1]);
    draw_text_at_cursor(gResultWork->lineA);
    set_active_font_cursor_xy(D_0023AAA0[2], D_0023AAA0[3]);
    draw_text_at_cursor(gResultWork->lineB);
}

/* Releases resource 0x2600, the picture SaveNotice_Draw shows.
   File 1 only. */
void SaveNotice_ReleasePicture(void) {
    release_assets_by_key_range(0x2600, 1);
    flCompact();
}

/* Draws the picture in resource 0x2600 (probably the save picture, or in session mode 1 results picture 0, as the
   results pictures are loaded first) and, in session mode 1 while saving is offered, the two lines that say the game
   can be continued from LOAD GAME.
   File 1 only. */
void SaveNotice_Draw(void) {
    u32 tex;

    tex = rescache_lookup_current(0x2600);
    if (tex != 0) {
        set_background_colour(0);
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(D_006DA330);
        if (get_session_mode_byte() == 1) {
            if (gGame.unkA6 == 0 || gGame.unkA7 == 0) {
                if (D_008B90A3[0] == 0) {
                    set_font_square_size(0x14);
                    set_active_font_palette_index(0);
                    set_active_font_cursor_xy(0x46, 0x168);
                    set_active_font_packed_rgba(0x80008000);
                    draw_text_at_cursor(D_0023AAC8);
                    draw_text_at_cursor(D_0023AACC);
                }
            }
        }
    }
}

/* Phase 13 in session mode 1: loads the results files and pictures, shows the results screen and the save notice,
   fades and goes on to phase 15.
   File 1 only. */
void GamePhase_ShowResultsOnline(void) {
    switch (D_0023AAD0->step) {
    case 0:
        LevelFade_Stop();
        AreaFade_ResetAndClearPause();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        func_001CFC50();
        D_0023AAD0->step++;
        break;
    case 1:
        ResultScreen_Init();
        D_0023AAD0->step++;
    case 2:
        if (ResultScreen_RunOnline() != 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 3:
        if (--D_0023AAD0->step2 == 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 4:
        if (--D_0023AAD0->step2 == 0) {
            SaveNotice_LoadPicture();
            AreaFade_Start(0xA);
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step++;
        }
        break;
    case 5:
        if (--D_0023AAD0->step2 == 0) {
            func_001C0940(2, 1);
            D_0023AAD0->step++;
        }
        SaveNotice_Draw();
        break;
    case 6:
        if (func_001C0C20() == 0) {
            D_0023AAD0->step++;
            AreaFade_Start(9);
            D_0023AAD0->step2 = 0xA;
        }
        SaveNotice_Draw();
        break;
    case 7:
        if (--D_0023AAD0->step2 == 0) {
            AreaFade_ResetAndClearPause();
            SaveNotice_ReleasePicture();
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step++;
        } else {
            SaveNotice_Draw();
        }
        break;
    case 8:
        GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
        break;
    }
}

extern ScreenSprite D_006D9C50[];
extern ScreenSprite D_006D9C80[];
extern ScreenSprite D_006D9CE0[];
extern ScreenSprite D_006D9D58[];
extern u32 D_006D9530[];
extern s16 D_006D9FE0[];
extern char *D_006DA020[];
extern s16 D_006DA060[];
extern s16 D_006DA090[];
extern u8 D_0023BEA8[5];
extern u8 D_00389694[];
extern u16 D_00389688[];
extern u8 D_0048AEA9[];
extern const char D_0070AB88[];
extern const char D_0070AB90[];
extern const char D_0070AB98[];
void func_0034CE90(u8 *out);
f32 Player_GetVirusPercent(void);
char *func_006AB9D0(u16 id);
char *strcat(char *dst, const char *src);

/* Draws the stats page: its panels, fourteen headings (the fifth and sixth only while their flag is clear), twelve
   values (five counts func_0034CE90 fills in, the virus percent and six totals) and the names of the special items found.
   match: each loop has its own pointer and counter, which keeps the compiler's register choices.
   File 1 only. */
void ResultScreen_DrawStatsPage(void) {
    char text[64];
    s32 k;
    s16 *p;
    s16 *q;
    char **name;
    s16 *pos;
    s32 i;
    s32 x;
    s32 y;
    s32 v;

    ResultScreen_DrawFrame();
#ifdef VERSION_F1_US
    /* The US page has one more panel and seven more sprites, and no unit after the six totals. */
    ScreenSprites_Draw(D_006D9C50, 5, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D9C80, 0xF, -1, 0);
#else
    ScreenSprites_Draw(D_006D9C50, 4, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D9C80, 8, -1, 0);
#endif
    ScreenSprites_Draw(D_006D9CE0, 10, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006D9D58, 0x35, -1, 0);
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    pos = D_006D9FE0;
    name = D_006DA020;
    for (i = 0; i < 14; i++, name++) {
        set_active_font_packed_rgba(D_006D9530[0]);
        x = pos[0];
        y = pos[1];
        pos += 2;
        if (i == 5) {
            set_active_font_packed_rgba(D_006D9520[0]);
            if (D_00389694[1] == 0) {
                set_font_square_size(0x12);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(*name);
            }
        } else if (i == 6) {
            set_active_font_packed_rgba(D_006D9520[0]);
            if (D_00389694[0] == 0) {
                set_font_square_size(0x12);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(*name);
            }
        } else {
            if (i < 7) {
                set_font_square_size(0x12);
            } else {
                set_font_square_size(0x10);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(*name);
        }
    }
    set_active_font_packed_rgba(D_006D9520[0]);
    q = D_006DA060;
    v = 0;
    func_0034CE90(D_0023BEA8);
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 0:
            v = D_0023BEA8[0];
            break;
        case 1:
            v = D_0023BEA8[1];
            break;
        case 2:
            v = D_0023BEA8[2];
            break;
        case 3:
            v = D_0023BEA8[3];
            break;
        case 4:
            v = D_0023BEA8[4];
            break;
        case 5:
            v = Player_GetVirusPercent();
            break;
        case 6:
            v = D_00389688[0];
            break;
        case 7:
            v = D_00389688[1];
            break;
        case 8:
            v = D_00389688[2];
            break;
        case 9:
            v = D_00389688[3];
            break;
        case 10:
            v = D_00389688[4];
            break;
        case 11:
            v = D_00389688[5];
            break;
        }
        sprintf(text, D_0070AB88, v);
#ifdef VERSION_F1_US
        if (i < 6) {
            strcat(text, D_0070AB98);
        }
#else
        if (i >= 6) {
            strcat(text, D_0070AB90);
        } else {
            strcat(text, D_0070AB98);
        }
#endif
        x = q[0];
        y = q[1];
        q += 2;
        set_font_square_size(0x10);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_font_square_size(0x10);
    p = D_006DA090;
    for (k = 0; k < D_0048AEA9[0]; k++) {
        x = p[0];
        y = p[1];
        p += 2;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(func_006AB9D0(((u16 *)&D_0048AC10)[k + 0x8F9]));
    }
    flSetRenderState(0x6C, 1);
}

/* Draws a page of the events list: its panels, a heading with the completion rate, and up to eight event names from
   the first one shown.
   File 1 only. */
void ResultScreen_DrawEventList(void) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    s16 *pos;
    s32 item;
    s32 i;
    s32 x;
    s32 y;
    s32 end;
    u8 *name;
    char text[64];
    s32 page;
#else
    char text[64];
    s32 item;
    s32 i;
    s32 x;
    s32 y;
    s32 end;
    u8 *name;
    s16 *pos;
    s32 page;
#endif

    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006DA0B0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006DA0BC, 8, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006DA11C, 0x20, -1, 0);
    if (gResultWork->first > 0) {
        ScreenSprites_Draw(D_006DA29C, 1, -1, 0);
    }
    if (gResultWork->first + 8 < gResultWork->count) {
        ScreenSprites_Draw(D_006DA2A8, 1, -1, 0);
    }
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_font_square_size(0x14);
    set_active_font_packed_rgba(D_006D9520[0]);
    pos = D_006DA2C0;
    sprintf(text, D_0070ABD0, func_0034D570() & 0xFF);
    pos += 2;
    set_active_font_cursor_xy(D_006DA2C0[0], D_006DA2C2[0]);
    draw_text_at_cursor(text);
    set_font_square_size(0x12);
    i = gResultWork->first;
    page = gResultWork->page;
    end = i + 8;
    while (i < end) {
        item = gResultWork->items[i];
        if (item == -1) {
            break;
        }
        x = pos[0];
        y = pos[1];
        pos += 2;
        name = ResultScreen_DecodeLine(page, item);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((char *)name);
        i++;
    }
    flSetRenderState(0x6C, 1);
}
