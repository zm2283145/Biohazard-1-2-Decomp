/* FILE 2 ONLY | include > item_list_draw_f2.h */
#ifndef ITEM_LIST_DRAW_F2_H
#define ITEM_LIST_DRAW_F2_H

/* What the column of a player's items on File 2's item screen uses. */

#include "common.h"
#include "enums/character.h"
#include "inventory_screens_f2.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "game.h"
#include "ver.h"
#include "collection_f2.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "menus_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "inventory_map_and_files_f2_decls.h"
#include "item_msg_bg.h"

extern DrawObjFull gPlayers[];
extern s32 D_00723EB4[];
extern PickedCell D_0076A538;       /* the cell the cursor is on */
extern PickedCell D_0076A544;       /* the cell picked before */
extern u16 D_0024A228[4];           /* where each column's name goes */
extern s16 D_0024A218[4];           /* how far down each row is */
extern s16 D_0073FF60[];            /* and how far right each cell of a column */
extern u8 D_00740A31[][2];          /* per character: how many items fit */
extern u8 D_00720B81[];

void draw_local_extra_storage_icon();
void draw_item_icon_entry(s32 unused, s32 x, s32 y, IconEntry *e, s32 unused2, s32 mode);

#endif
