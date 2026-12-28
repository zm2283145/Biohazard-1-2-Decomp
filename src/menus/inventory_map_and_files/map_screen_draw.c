// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > map_screen_draw.c */
/* GAME.BIN: draws the map screen. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "system.h"
#include "sprite2d.h"
#include "vu0.h"
#include "map_floor_draw.h"
#include "map_doors_draw.h"
#include "map_screen_draw.h"

/* Sets the drawing state the map's sprites need.
   File 2 only. */
#define SET_UP_SPRITES()          \
    set_alpha_render_state_two();   \
    Loading_Request();              \
    flSetRenderState(0xD, 0);       \
    flSetRenderState(0x5F, 5);      \
    flSetRenderState(0x60, 0);      \
    set_blend_mode(4, 5);           \
    flSetRenderState(0x6C, 0)

/* Makes a sprite show an icon.
   Both games. */
#define SET_ICON(s, e)          \
    (s).w = (e)->w;             \
    (s).h = (e)->h;             \
    (s).u0 = (e)->u;            \
    (s).v0 = (e)->v;            \
    (s).u1 = (s).u0 + (s).w;    \
    (s).v1 = (s).v0 + (s).h

/* Makes a sprite larger or smaller.
   Both games. */
#define SCALE_ICON(s, by)       \
    (s).w = (s).w * (by);       \
    (s).h = (s).h * (by)

/* Puts a sprite with its middle on a place of the map.
   Both games. */
#define PLACE_ICON(s, at)                           \
    (at)[0] *= gMapDefinition->magnify;             \
    (at)[1] *= gMapDefinition->magnify;             \
    (s).x = (s16)(at)[0] + (s16)x;                  \
    (s).y = (s16)(at)[1] + (s16)y;                  \
    (s).x -= (s16)((s).w / 2);                      \
    (s).y -= (s16)((s).h / 2)

/* Draws a sprite when some of it is on the screen.
   Both games. */
#define DRAW_IF_ON_SCREEN(s)                                                                \
    if ((s).x < 640 && (s).x + (s).w > 0 && (s).y < 448 && (s).y + (s).h > 0) {             \
        Sprite2D_DrawTexRectScreen(&(s));                                                   \
    }

/* Draws the icons of the position records in the rooms drawn.
   Both games. */
#define DRAW_RECORD_ICONS(s, icon)                                                                \
    for (i = 0; i < 64; i++) {                                                              \
        n = gMapDefinition->records[i];                                                     \
        if (n == 0xFF) {                                                                    \
            break;                                                                          \
        }                                                                                   \
        rec = &gPositionRecords[n];                                                         \
        if (rec->flags & 0x80) {                                                            \
            icon = &D_006FE570[D_0023B230[rec->flags & 0x7F]];                            \
            set_blend_mode(4, 5);                                                           \
            flReloadTexture(1, &D_00720BE0.tex[icon->page]);                                \
            flSetRenderState(4, D_00720BE0.tex[icon->page]);                                \
            SET_ICON(s, icon);                                                              \
            if (gMapDefinition->sizeStep == 2) {                                                \
                SCALE_ICON(s, zoom);                                                        \
            }                                                                               \
            (s).color = -1;                                                                 \
            if (project_integer_world_xz(gMapDefinition, rec->b, rec->c, at) == 1) {        \
                PLACE_ICON(s, at);                                                          \
                DRAW_IF_ON_SCREEN(s);                                                       \
            }                                                                               \
        }                                                                                   \
    }

/* The width the room's name is centred in. */
#ifdef VERSION_F1_PAL
#define MAP_NAME_WIDTH 248
extern s16 gMapLegendX[];               /* 0x6F2F90: the ten legend pieces' x in each language */
extern s16 gMapLegendW[];               /* 0x6F3010: the five legend words' width in each language */
extern s16 gMapLegendPictureW[];        /* 0x6F3050: how much of the texture each word takes */
#else
#define MAP_NAME_WIDTH 208
#endif

#ifdef VERSION_F2
UiSprite D_006FEE10[40] = {
    {87, 0, 0, 72, 24, 72, 32},    {88, 0, 0, 144, 24, 352, 32},  {87, 0, 1, 496, 24, 72, 32},
    {89, 0, 0, 48, 392, 80, 32},   {90, 0, 0, 128, 392, 384, 32}, {89, 0, 1, 512, 392, 80, 32},
    {91, 0, 0, 0, 64, 120, 24},    {92, 0, 0, 120, 64, 24, 24},   {93, 0, 0, 144, 64, 352, 24},
    {92, 0, 1, 496, 64, 24, 24},   {91, 0, 1, 520, 64, 120, 24},  {51, 0, 0, 32, 110, 88, 16},
    {50, 0, 0, 494, 110, 128, 16}, {24, 0, 0, 518, 126, 18, 16},  {130, 0, 0, 536, 126, 80, 16},
    {52, 0, 0, 60, 50, 16, 16},    {53, 0, 0, 60, 90, 16, 16},    {54, 0, 0, 40, 68, 16, 16},
    {54, 0, 1, 80, 68, 16, 16},    {52, 0, 0, 564, 50, 16, 16},   {53, 0, 0, 564, 90, 16, 16},
    {77, 0, 0, 48, 31, 40, 20},    {140, 0, 0, 60, 32, 16, 16},   {77, 0, 0, 552, 31, 40, 20},
    {139, 0, 0, 564, 32, 16, 16},  {94, 0, 0, 56, 60, 24, 32},    {86, 0, 0, 60, 68, 16, 16},
    {94, 0, 0, 560, 60, 24, 32},   {85, 0, 0, 564, 68, 16, 16},   {99, 0, 0, 123, 400, 16, 16},
    {96, 0, 0, 251, 400, 16, 16},  {98, 0, 0, 315, 400, 16, 16},  {95, 0, 0, 379, 400, 15, 16},
    {97, 0, 0, 459, 400, 16, 16},  {37, 0, 0, 141, 400, 104, 16}, {34, 0, 0, 269, 400, 40, 16},
    {36, 0, 0, 333, 400, 40, 16},  {33, 0, 0, 397, 400, 56, 16},  {35, 0, 0, 477, 400, 40, 16},
    {-1, 0, 0, 0, 0, 0, 0},
};
#else
UiSprite D_006FEE10[40] = {
    {87, 0, 0, 72, 24, 72, 32},    {88, 0, 0, 144, 24, 352, 32},  {87, 0, 1, 496, 24, 72, 32},
    {89, 0, 0, 48, 392, 80, 32},   {90, 0, 0, 128, 392, 384, 32}, {89, 0, 1, 512, 392, 80, 32},
    {91, 0, 0, 0, 64, 120, 24},    {92, 0, 0, 120, 64, 24, 24},   {93, 0, 0, 144, 64, 352, 24},
    {92, 0, 1, 496, 64, 24, 24},   {91, 0, 1, 520, 64, 120, 24},  {51, 0, 0, 32, 110, 88, 16},
    {50, 0, 0, 494, 110, 128, 16}, {24, 0, 0, 518, 126, 18, 16},  {130, 0, 0, 536, 126, 80, 16},
    {52, 0, 0, 60, 50, 16, 16},    {53, 0, 0, 60, 90, 16, 16},    {54, 0, 0, 40, 68, 16, 16},
    {54, 0, 1, 80, 68, 16, 16},    {52, 0, 0, 564, 50, 16, 16},   {53, 0, 0, 564, 90, 16, 16},
    {77, 0, 0, 48, 31, 40, 20},    {140, 0, 0, 60, 32, 16, 16},   {77, 0, 0, 552, 31, 40, 20},
    {139, 0, 0, 564, 32, 16, 16},  {94, 0, 0, 56, 60, 24, 32},    {86, 0, 0, 60, 68, 16, 16},
    {94, 0, 0, 560, 60, 24, 32},   {85, 0, 0, 564, 68, 16, 16},   {99, 0, 0, 123, 400, 16, 16},
    {96, 0, 0, 251, 400, 16, 16},  {98, 0, 0, 315, 400, 16, 16},  {95, 0, 0, 379, 400, 16, 16},
    {97, 0, 0, 459, 400, 16, 16},  {37, 0, 0, 141, 400, 104, 16}, {34, 0, 0, 269, 400, 40, 16},
    {36, 0, 0, 333, 400, 40, 16},  {33, 0, 0, 397, 400, 56, 16},  {35, 0, 0, 477, 400, 40, 16},
    {-1, 0, 0, 0, 0, 0, 0},
};
#endif

UiSprite D_006FEFF0[9] = {
    {133, 0, 0, 252, 368, 16, 24}, {134, 0, 0, 268, 368, 192, 24}, {135, 0, 0, 460, 368, 16, 24},
    {136, 0, 0, 252, 368, 16, 24}, {137, 0, 0, 268, 368, 192, 24}, {138, 0, 0, 460, 368, 16, 24},
    {23, 0, 0, 150, 372, 18, 16},  {132, 0, 0, 172, 372, 76, 16},  {-1, 0, 0, 0, 0, 0, 0},
};

TexTri2D D_006FFE60[2] = {
    {-8, -8, -8, 8, 8, -8, 184, 240, 184, 256, 200, 240},
    {8, -8, -8, 8, 8, 8, 200, 240, 184, 256, 200, 256},
};

/* Draws the map screen, a frame: the lines through its middle, the floor shown with its doors and the icons on it, our
   player's arrow when it is on that floor, the other players, the buttons, and the names of the floor and the room in
   the middle.
   Both games. */
void Map_DrawScreen(void) {
    UiSprite ui;
    f32 at[3];
    Rect2D line;
    Sprite2D under;
    TexTri2D arrow;
    Sprite2D mark[4];
    u32 markTex[4];
    Sprite2D over;
    f32 turn;
    f32 sx;
    f32 zoom;
    s32 x;
    s32 y;
    s32 j;
    s32 py;
    s16 *out;
    s32 i;
    s32 px;
    AtlasEntry *last;
    s16 *in;
    UiSprite *list;
    PositionRecord *rec;
    AtlasEntry *icon;
    s32 p;
    s32 k;
    s32 n;
    AtlasEntry *e;
    AtlasEntry *f;
#ifdef VERSION_F1_PAL
    s16 *legendX;
    s16 *legendW;
    AtlasEntry *word;
    s32 wide;
    s32 col;
#endif

#ifdef VERSION_F2
    SET_UP_SPRITES();
#endif
    zoom = gMapDefinition->magnify;
    if (zoom < 1.0f) {
        zoom = 1.0f;
    }
    line.x0 = 0;
    line.y0 = 224;
    line.x1 = flPs2State.width;
    line.y1 = 224;
    line.color = 0xA0C00000;
    Sprite2D_DrawRectGame(&line);
    line.x0 = flPs2State.width / 2;
    line.y0 = 0;
    line.x1 = flPs2State.width / 2;
    line.y1 = 448;
    Sprite2D_DrawRectGame(&line);
    gMapDefinition->areaName[0] = 0;
    gMapDefinition->roomName[0] = 0;
    x = 320 - (s32)(gMapDefinition->panX * gMapDefinition->magnify) -
        (s32)(gMapDefinition->centreX * gMapDefinition->magnify);
    y = 224 - (s32)(gMapDefinition->panY * gMapDefinition->magnify) -
        (s32)(gMapDefinition->centreY * gMapDefinition->magnify);
    Map_DrawFloor(gMapDefinition->floor, x, y, gMapDefinition->zoom,
                  gMapDefinition->floorScale * gMapDefinition->magnify);
    send_item_icon_packets();
#ifndef VERSION_F2
    flSetRenderState(0x63, 0x10000);
    flSetRenderState(0x6C, 0);
    set_blend_mode(4, 5);
#endif
    Map_DrawDoors(gMapDefinition->floor, x, y, gMapDefinition->zoom,
                  gMapDefinition->floorScale * gMapDefinition->magnify);
#ifdef VERSION_F2
    SET_UP_SPRITES();
#endif
    DRAW_RECORD_ICONS(under, icon);
    if (gMapDefinition->floor == gMapDefinition->here) {
        sx = flPs2State.width / 640.0f;
        turn = 6.2831855f * ((gPlayers[gGame.playerNo].rot[1] + 0x4000) & 0xFFFF) / 65536.0f;
        flReloadTexture(1, &D_00723EB4[1]);
        flSetRenderState(4, D_00723EB4[1]);
        px = x + (s32)(gMapDefinition->centreX * gMapDefinition->magnify);
        py = (s16)(y + (s32)(gMapDefinition->centreY * gMapDefinition->magnify));
        for (i = 0; i < 2; i++) {
            arrow = D_006FFE60[i];
            in = &arrow.x0;
            if (gMapDefinition->sizeStep == 2) {
                arrow.x0 = arrow.x0 * zoom;
                arrow.y0 = arrow.y0 * zoom;
                arrow.x1 = arrow.x1 * zoom;
                arrow.y1 = arrow.y1 * zoom;
                arrow.x2 = arrow.x2 * zoom;
                arrow.y2 = arrow.y2 * zoom;
            }
            for (j = 0, out = in; j < 3; j++) {
                at[0] = in[0];
                at[1] = in[1];
                at[2] = 0.0f;
                in += 2;
                flvecRotZ(at, turn);
                flvecRotX(at, 3.1415927f);
                out[0] = sx * (px + at[0]);
                out[1] = py + (s16)at[1];
                out += 2;
            }
            if (arrow.x0 < -20 || arrow.x0 > 660 || arrow.y0 < -20 || arrow.y0 > 470) {
                break;
            }
            Sprite2D_DrawTexTriGame(&arrow);
        }
    }
    set_blend_mode(4, 5);
    e = &D_006FE570[((gMapDefinition->blink & 0xC) >> 2) + 62];
    markTex[3] = D_00723EB4[e->page];
    SET_ICON(mark[3], e);
    mark[3].color = -1;
    f = &D_006FE570[((gMapDefinition->blink & 0xC) >> 2) + 66];
    markTex[2] = D_00723EB4[f->page];
    SET_ICON(mark[2], f);
    mark[2].color = -1;
    f = &D_006FE570[66];
    markTex[1] = D_00723EB4[f->page];
    SET_ICON(mark[1], f);
    mark[1].color = -1;
    f = &D_006FE570[61];
    markTex[0] = D_00723EB4[f->page];
    SET_ICON(mark[0], f);
    mark[0].color = -1;
    if (gMapDefinition->sizeStep == 2) {
        SCALE_ICON(mark[0], zoom);
        SCALE_ICON(mark[1], zoom);
        SCALE_ICON(mark[2], zoom);
        SCALE_ICON(mark[3], zoom);
    }
    for (p = 0; p < 4; p++) {
        if (p != gGame.playerNo) {
            if (gMapDefinition->playerAt[p] == 0xFF) {
                if (gMapDefinition->markShown[p] != 0 && project_player_to_map_view(gMapDefinition, p, at) == 1) {
                    PLACE_ICON(mark[3], at);
                    flReloadTexture(1, &markTex[3]);
                    flSetRenderState(4, markTex[3]);
                    DRAW_IF_ON_SCREEN(mark[3]);
                }
            } else if (project_player_to_map_view(gMapDefinition, p, at) == 1) {
                k = gMapDefinition->playerAt[p] - 1;
                if (k == 1 && gMapDefinition->markShown[p] != 0) {
                    k = 2;
                }
                at[0] *= gMapDefinition->magnify;
                at[1] *= gMapDefinition->magnify;
                flReloadTexture(1, &markTex[k]);
                flSetRenderState(4, markTex[k]);
                mark[k].x = (s16)at[0] + (s16)x;
                mark[k].y = (s16)at[1] + (s16)y;
                mark[k].x -= (s16)(mark[k].w / 2);
                mark[k].y -= (s16)(mark[k].h / 2);
                DRAW_IF_ON_SCREEN(mark[k]);
            }
        }
    }
    list = D_006FEE10;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 places the last ten pieces, the legend, by language: all ten get their x, and the second five,
       the words, their width and the width of their picture, which must not pass the texture's edge. */
    n = count_sprites(D_006FEE10) - 10;
#else
    n = count_sprites(D_006FEE10);
#endif
    for (i = 0; i < n; i++, list++) {
        ui = *list;
        if (ui.id == 24) {
            ui.id = D_006FFE38[gOptions.buttonType];
        }
        draw_ui_sprites(&ui, 1, -1);
    }
#ifdef VERSION_F1_PAL
    legendX = &ui.x;
    legendW = &ui.w;
    for (; i < n + 10; i++) {
        ui = *list;
        *legendX = gMapLegendX[gOptions.unk3D * 10 + (i - n)];
        list++;
        if (i >= n + 5) {
            col = i - (n + 5);
            *legendW = gMapLegendW[gOptions.unk3D * 5 + col];
            wide = gMapLegendPictureW[gOptions.unk3D * 5 + col];
            word = &D_006FE570[ui.id];
            if (wide + word->u > 0x80) {
                wide = 0x80 - word->u;
            }
            word->w = wide;
        }
        draw_ui_sprites(&ui, 1, -1);
    }
#endif
    if (gMapDefinition->nused > 1) {
#ifdef VERSION_F2
        if (is_jim_in_underbelly_room_4() == 0)
#endif
        {
            list = D_006FEFF0;
            n = count_sprites(D_006FEFF0);
            for (i = 0; i < n; i++, list++) {
                ui = *list;
                if (ui.id == 23) {
                    ui.id = D_006FFE48[gOptions.buttonType];
                }
                draw_ui_sprites(&ui, 1, -1);
            }
            set_active_font_draw_order(-2);
            set_font_square_size(18);
            set_active_font_palette_index(0);
            set_active_font_packed_rgba(0x80808080);
            n = strlen(gMapDefinition->floorName);
            if (n != 0) {
                set_active_font_cursor_xy((MAP_NAME_WIDTH - n * 9) / 2 + 260, 372);
                draw_text_at_cursor((char *)gMapDefinition->floorName);
            }
        }
    }
    DRAW_RECORD_ICONS(over, last);
    set_active_font_draw_order(-2);
    set_font_square_size(24);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80508080);
    n = strlen(gMapDefinition->areaName);
    if (n != 0) {
        set_active_font_cursor_xy((352 - n * 12) / 2 + 144, 30);
        draw_text_at_cursor((char *)gMapDefinition->areaName);
    }
    set_font_square_size(20);
    set_active_font_packed_rgba(0x80808080);
    n = strlen(gMapDefinition->roomName);
    if (n != 0) {
        set_active_font_cursor_xy((212 - n * 10) / 2 + 214, 67);
        draw_text_at_cursor((char *)gMapDefinition->roomName);
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}
