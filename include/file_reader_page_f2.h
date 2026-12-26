/* FILE 2 ONLY | include > file_reader_page_f2.h */
#ifndef FILE_READER_PAGE_F2_H
#define FILE_READER_PAGE_F2_H

/* What File 2's page of an open file uses. */

#include "common.h"
#include "inventory_screens_f2.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "menus_collection_decls.h"
#include "menus_collection_f2_decls.h"

extern u8 *D_0024B224;              /* the bank of the files' texts */
extern char D_00755248[];           /* how the title is written */
extern char D_00755250[];           /* and the page's number */
extern u32 D_00740AF0[];            /* the colours of <c0>, <c1>, ... */
extern UiSprite D_0073FF98[];       /* the arrow to the page before */
extern UiSprite D_0073FFA4[];       /* and to the next */

void decode_ff_xor_message_string();

#endif
