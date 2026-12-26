#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > map_screen_control.h */
#ifndef MAP_SCREEN_CONTROL_H
#define MAP_SCREEN_CONTROL_H

#include "common.h"
#include "map_view.h"
#include "object.h"
#include "inventory_ui_screen.h"

extern MapView *gMapDefinition;
extern DrawObjFull gPlayers[8];

void close_status_menu(void);
void register_menu_draw(void);
void func_006B6490(MapView *view);
s32 find_npc_floor(Npc *n);
s32 find_next_map_view(void);
void play_bank_sound_default(s32 id, s32 bank);
#ifdef VERSION_F2
s32 is_jim_in_underbelly_room_4(void);
s32 map_view_differs_from_current(s32 id);
#endif

#endif

#else
/* BOTH GAMES | include > map_screen_control.h */
#ifndef MAP_SCREEN_CONTROL_H
#define MAP_SCREEN_CONTROL_H

#include "common.h"
#ifdef VERSION_F2
#define center_map_view_on_player func_006B6490
#define project_player_to_map_view func_006B6690
#endif

#include "menu_ver.h"
#include "map_view.h"
#include "inventory_ui_screen.h"
extern UiScreen *D_0023BFBC;
#include "object.h"

/* The menu's copy of the controls. */
typedef struct {
    u8 unk0[MENU_AT(0x32C0)];
    u16 pressed;        /* 0x32C0: buttons pressed this frame */
    u16 held;           /* 0x32C2 */
    u16 repeat;         /* 0x32C4 */
    s16 rx;             /* 0x32C6: the sticks */
    s16 lx;             /* 0x32C8 */
    s16 ry;             /* 0x32CA */
    s16 ly;             /* 0x32CC */
    u16 rmag;           /* 0x32CE */
    u16 lmag;           /* 0x32D0 */
} MenuPadView;

extern MenuPadView D_00720BE0;
extern MapView *gMapDefinition;
extern DrawObjFull gPlayers[8];

void close_status_menu(void);
void register_menu_draw(void);
void center_map_view_on_player(MapView *view);
s32 find_npc_floor(Npc *n);
s32 find_next_map_view(void);
void play_bank_sound_default(s32 id, s32 bank);
#ifdef VERSION_F2
s32 is_jim_in_underbelly_room_4(void);
s32 map_view_differs_from_current(s32 id);
#endif

#endif

#endif
