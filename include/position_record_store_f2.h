#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > position_record_store_f2.h */
#ifndef POSITION_RECORD_STORE_F2_H
#define POSITION_RECORD_STORE_F2_H

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "actord.h"
#include "vu0.h"
#include "options.h"
#include "effect.h"
#include "job.h"
#include "ctrl.h"
#include "sprite2d.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "item_msg_bg.h"
#include "engine_text_decls.h"
#include "game_items_inventory_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "enemy_splash.h"
#include "libgraph.h"
#include "capcom/lobby_a.h"
#include "menus_inventory_map_and_files_types.h"
#include "inventory_map_and_files_f2_decls.h"
#include "enums/scenario.h"

extern PosPoolEntry gPositionRecords[];



void store_position_record(PosPoolEntry *rec);

#endif
#endif
