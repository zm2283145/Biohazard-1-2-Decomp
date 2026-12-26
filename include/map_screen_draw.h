#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > map_screen_draw.h */
#ifndef MAP_SCREEN_DRAW_H
#define MAP_SCREEN_DRAW_H

#include "common.h"
#include "map_view.h"
#include "inventory_ui_screen.h"
#include "menus_inventory_map_and_files_types.h"
#include "sprite2d.h"

/* The menu's four pictures by themselves (the same memory as D_00720BE0.tex). */
extern u32 D_00723EB4[];
extern AtlasEntry D_006FE570[];

/* The icon of each kind of position record. */
extern u8 D_0023B230[8];

/* Our player's arrow: two triangles around the origin. */
extern TexTri2D D_006FFE60[2];

/* The map screen's sprites, and those shown when there are several floors; the pictures of a button in them by the
   button setting. */
extern UiSprite D_006FEE10[];
extern UiSprite D_006FEFF0[];
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];

s32 Map_DrawFloor(s32 floor, s32 x, s32 y, f32 size, f32 scale);
void Map_DrawDoors(s32 floor, s32 x, s32 y, f32 size, f32 scale);
s32 func_006B6690(MapView *view, s32 player, f32 *out);
s32 project_integer_world_xz(MapView *view, s32 x, s32 z, f32 *out);
s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *list, s32 count, u32 color);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawRectGame(Rect2D *r);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 Sprite2D_DrawTexTriGame(TexTri2D *t);
void send_item_icon_packets(void);
void draw_menu_border(void);
void set_active_font_draw_order(s32 z);
void set_font_square_size(s32 n);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);
#ifdef VERSION_F2
void set_alpha_render_state_two(void);
void Loading_Request(void);
s32 is_jim_in_underbelly_room_4(void);
#endif

#endif

#else
/* BOTH GAMES | include > map_screen_draw.h */
#ifndef MAP_SCREEN_DRAW_H
#define MAP_SCREEN_DRAW_H

#include "common.h"
#ifdef VERSION_F2
#define center_map_view_on_player func_006B6490
#define project_player_to_map_view func_006B6690
#endif

#include "menu_ver.h"
#include "map_view.h"
#include "menus_inventory_map_and_files_types.h"
#include "sprite2d.h"

/* The menu's state, as far as its four textures. */
typedef struct {
    u8 unk0[MENU_AT(0x32D4)];
    u32 tex[4];         /* 0x32D4 (D_00723EB4) */
} MenuTexView;

extern MenuTexView D_00720BE0;
/* Its textures, by themselves. */
extern u32 D_00723EB4[];
extern AtlasEntry D_006FE570[];

/* The icon of each kind of position record. */
extern u8 D_0023B230[8];

/* Our player's arrow: two triangles around the origin. */
extern TexTri2D D_006FFE60[2];

/* The map screen's sprites, and those shown when there are several floors; the pictures of a button in them by the
   button setting. */
extern UiSprite D_006FEE10[];
extern UiSprite D_006FEFF0[];
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];

s32 Map_DrawFloor(s32 floor, s32 x, s32 y, f32 size, f32 scale);
void Map_DrawDoors(s32 floor, s32 x, s32 y, f32 size, f32 scale);
s32 project_player_to_map_view(MapView *view, s32 player, f32 *out);
s32 project_integer_world_xz(MapView *view, s32 x, s32 z, f32 *out);
s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *list, s32 count, u32 color);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawRectGame(Rect2D *r);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 Sprite2D_DrawTexTriGame(TexTri2D *t);
void send_item_icon_packets(void);
void draw_menu_border(void);
void set_active_font_draw_order(s32 z);
void set_font_square_size(s32 n);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);
#ifdef VERSION_F2
void set_alpha_render_state_two(void);
void Loading_Request(void);
s32 is_jim_in_underbelly_room_4(void);
#endif

#endif

#endif
