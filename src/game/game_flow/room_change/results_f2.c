/* FILE 2 ONLY | game > game flow > room change > results_f2.c */
/* File 2's results scene (phase 13): its text notes, pictures and save notice. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "gamecond.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "talkcond.h"
#include "job.h"
#include "task.h"
#include "tim2.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
extern u8 D_0048C007[];
extern u8 D_0048C006[];
extern ResultSceneWork *gResultWork;

extern ScreenSprite D_0071B8A8[];
extern ScreenSprite D_0071C28C[];
s32 Sprite2D_DrawTexRectScreen();
void func_001DAC80(void);
void func_0034F0B0(s32 x);
void ResultScreen_LoadPictures(void);
void ResultScreen_DrawPlayersDifficulty(void);
void func_005D2710(void);
void func_005D2B60(void);
void ResultScreen_DrawNote(void);
char *ResultScreen_DecodeNote(s32 n);
s32 get_first_screen_pack(void);
void func_006BA8C0(void);
void draw_menu_backdrop_and_border(void);

ScreenSprite D_0071C280[22] = {
    {104, 0, 0, 216, 128, 208, 176}, {57, 0, 0, 126, 64, 32, 32},   {58, 0, 0, 126, 336, 32, 32},
    {59, 0, 0, 482, 64, 32, 32},     {60, 0, 0, 482, 336, 32, 32},  {61, 0, 0, 158, 64, 326, 32},
    {62, 0, 0, 158, 336, 326, 32},   {63, 0, 0, 134, 96, 368, 240}, {49, 0, 0, 126, 64, 32, 32},
    {50, 0, 0, 126, 336, 32, 32},    {51, 0, 0, 482, 64, 32, 32},   {52, 0, 0, 482, 336, 32, 32},
    {54, 0, 0, 126, 96, 32, 80},     {54, 0, 0, 126, 176, 32, 80},  {54, 0, 0, 126, 256, 32, 80},
    {54, 0, 1, 482, 96, 32, 80},     {54, 0, 1, 482, 176, 32, 80},  {54, 0, 1, 482, 256, 32, 80},
    {55, 0, 0, 158, 64, 326, 32},    {56, 0, 0, 158, 336, 326, 32}, {103, 0, 0, 232, 96, 176, 32},
    {105, 0, 0, 408, 320, 72, 16},
};

u8 D_0071C390[32] = {
    96, 0, 0, 0, 160, 1, 128, 1, 255, 255, 255, 255, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00752520[48] = {"\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\160\151\164\137\164"
                       "\145\170\134\162\145\163\165\154\164\056\164\145\170"};

char D_00752550[48] = {"\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\151\164\145\155\137"
                       "\155\163\147\134\145\166\145\154\151\163\164\056\144\141\164"};

char D_00752580[48] = {
    100, 97,  116, 97,  92, 114, 111, 109, 92,  115, 99,  101, 110, 101, 92, 105, 116, 101, 109, 95, 109, 115, 103, 92,
    110, 101, 119, 102, 97, 99,  116, 46,  100, 97,  116, 0,   0,   0,   0,  0,   32,  0,   0,   0,  0,   0,   0,   0,
};

/* Sets up the results scene's work in the script buffer, decodes its two text files one after the other and loads
   its pictures.
   File 2 only. */
void ResultScreen_Init(void) {
    s32 size;

    gResultWork = (ResultSceneWork *)gOptions.script;
    memset(gResultWork, 0, 0x540);
    gResultWork->eventText = gOptions.unk6C;
    size = gfx_decode_image_dispatch(D_00752550, gResultWork->eventText, 1, 0);
    gResultWork->noteText = gResultWork->eventText + size;
    gfx_decode_image_dispatch(D_00752580, gResultWork->noteText, 1, 0);
    func_001DAC80();
    ResultScreen_LoadPictures();
    gResultWork->unk90 = get_first_screen_pack();
    func_0034F0B0(0);
}

/* Reads the results scene's picture archive and, for each picture, decompresses it and registers it in the resource
   cache.
   File 2 only. */
void ResultScreen_LoadPictures(void) {
    char name[0x100];
    s32 *slot;
    s32 i;
    u8 *piece;
    u8 *src;
    u8 *work;
    s32 *entry;
    s32 count;

    set_current_asset_registry_key(0x2600);
    src = (u8 *)gOptions.workMemory;
    work = (u8 *)(gOptions.workMemory + 0x100000);
    strcpy(name, D_00752520);
    if (gfx_decode_image_dispatch(name, src, 1, 0) != 0) {
        entry = (s32 *)(src + 8);
        count = *(s32 *)(src + 4);
        slot = &gResultWork->tex[0];
        for (i = 0; i < count; i++) {
            piece = src + *entry;
            entry += 2;
            lz_decompress_halfwords(piece, work);
            rescache_alloc_load_variantA(i + 0x2600, work);
            *slot = rescache_lookup_current(i + 0x2600);
            slot++;
        }
        func_006BA8C0();
        load_item_message_files(-1);
    }
}

/* Runs the results scene once a frame: mode 1 calls the handler of the current step (0 to 2), mode 2 draws the note.
   File 2 only. */
void ResultScreen_Update(void) {
    ResultSceneWork *w = gResultWork;

    if (w != NULL) {
        if (w->mode == 1) {
            switch (w->step) {
            case 0:
                ResultScreen_DrawPlayersDifficulty();
                return;
            case 1:
                func_005D2710();
                return;
            case 2:
                func_005D2B60();
                return;
            default:
                return;
            }
        }
        if (w->mode == 2) {
            ResultScreen_DrawNote();
        }
    }
}

/* Draws the note line by line, each line centred on the 640 pixel wide screen from y = 144, with a dim backdrop
   behind it.
   File 2 only. */
void ResultScreen_DrawNote(void) {
    char line[0x100];
    s32 len;
    s32 y;
    s32 n;
    s32 x;
    char *text;
    s32 c;

    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_0071B8A8, 1, 0x30000060, 0);
    ScreenSprites_Draw(D_0071C280, 1, -1, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_0071B8A8, 1, 0, 0);
    ScreenSprites_Draw(D_0071C28C, 0x15, -1, 0);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x90;
    text = ResultScreen_DecodeNote(gResultWork->noteIndex);
    len = 0;
    while ((c = *text) != 0) {
        if (c == 0xA) {
            line[len] = 0;
#ifdef VERSION_F2_PAL
            { s32 measure_text_width(const char *s); n = measure_text_width(line); }
#else
            n = strlen(line);
#endif
            x = 0x280 - n * 10;
            set_active_font_cursor_xy(x / 2, y);
            draw_text_at_cursor(line);
            y += 0x18;
            len = 0;
        } else {
            line[len] = c;
            len++;
        }
        text++;
    }
}

/* Draws the picture in the cached texture 0x2600 (probably the save picture) with its render states.
   File 2 only. */
void SaveNotice_Draw(void) {
    s32 tex = rescache_lookup_current(0x2600);

    if (tex != 0) {
        set_background_colour(0);
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, (u32 *)&tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(D_0071C390);
        if (get_session_mode_byte() == 1 && (*(s8 *)D_0048C006 == 0 || *(s8 *)D_0048C007 == 0)) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            { extern volatile s8 D_0086BD53[]; (void)D_0086BD53[0]; }
#else
            (void)*(volatile s8 *)0x86BD53; /* match: the original reads this byte and drops it */
#endif
        }
    }
}

/* Decodes note `n` of the second text file (every byte inverted) into the note buffer and returns it.
   File 2 only. */
char *ResultScreen_DecodeNote(s32 n) {
    ResultSceneWork *w;
    char *src;
    char *dst;
    s32 len;
    s32 i;

    if (n < 0 || n > 0x10) {
        return NULL;
    }
    w = gResultWork;
    src = (char *)w->noteText;
    src += n << 8;   /* match: one statement leaves src and dst in the other registers */
    dst = w->noteLine;
    len = strlen(src);
    for (i = 0; i < len; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gResultWork->noteLine;
}

/* Releases the error picture (resource 0x4000).
   File 2 only. */
void ErrorPicture_Release(void) {
    release_assets_by_key_range(16384, 1);
    flCompact();
}

/* Releases the save picture (resource 0x2600).
   File 2 only. */
void SaveNotice_ReleasePicture(void) {
    release_assets_by_key_range(9728, 1);
    flCompact();
}

void AreaFade_ResetAndClearPause(void);
extern GameState *D_0023AAD0;
void Letterbox_Start(s32 a, s32 b);
void LevelFade_Stop(void);
void SaveNotice_LoadPicture(void);
void func_001C2A50(s32 mode, s32 kind);
s32 func_001C2E20();
void func_001CFC50(void);
s32 ResultScreen_RunOnline(void);

/* Phase 13 in session mode 1: loads the results files and pictures, shows the results screen and the save notice,
   fades and goes on to phase 15. File 2 also logs event 0xD while unk2A is set and starts the second fade with 5.
   File 2 only. */
void GamePhase_ShowResultsOnline(void) {
    switch (D_0023AAD0->step) {
    case 0:
        LevelFade_Stop();
        AreaFade_ResetAndClearPause();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        func_001CFC50();
        if (D_0023AAD0->unk2A != 0) {
            Log_EventRecordWithValues(0xD, 0, 0);
        }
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
            func_001C2A50(2, 5);
            D_0023AAD0->step++;
        }
        SaveNotice_Draw();
        break;
    case 6:
        if (func_001C2E20() == 0) {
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
        GamePhase_Enter(15);
        break;
    }
}
