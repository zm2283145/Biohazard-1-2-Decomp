#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > item_menu_fill_cells_f2.h */
#ifndef ITEM_MENU_FILL_CELLS_F2_H
#define ITEM_MENU_FILL_CELLS_F2_H

#include "common.h"
#include "enums/character.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"
#include "options.h"
#include "actor_f2.h"
#include "game_setup.h"
#include "item_msg_bg.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "player_movement.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "inventory_map_and_files_f2_decls.h"
#include "inventory_map_and_files_f1_decls.h"

extern u8 gPlayerItemsHidden[];



void ItemMenu_FillCells(s32 who);

#endif
#endif
