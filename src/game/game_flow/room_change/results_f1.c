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
extern u8 D_006DA330[];
extern char *D_0023AAC8;
extern char *D_0023AACC;
extern s16 D_0023AAA0[4];
extern ScreenSprite D_006D98A8[];
extern ScreenSprite D_006D9580[];
extern ScreenSprite D_006D9688[];
extern ScreenSprite D_006D96A0[];
extern ScreenSprite D_006D9540[];
extern u32 D_006D9524[];
extern GameState *D_0023AAD0;
extern const char D_0070AA00[];
extern const char D_0070AA30[];
extern const char D_0070AA60[];
extern const char D_0070AA90[];
extern s32 D_006DA2F0[];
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
extern u32 D_006D9520[];
extern ScreenSprite D_006DA0B0[];
extern ScreenSprite D_006DA0BC[];
extern ScreenSprite D_006DA11C[];
extern ScreenSprite D_006DA29C[];
extern ScreenSprite D_006DA2A8[];
extern s16 D_006DA2C0[];
extern s16 D_006DA2C2[];
extern char D_0070ABD0[];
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
