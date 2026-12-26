#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > map_init_texture_f2.h */
#ifndef MAP_INIT_TEXTURE_F2_H
#define MAP_INIT_TEXTURE_F2_H

#include "common.h"
#include "ctrl_bits.h"
#include "capcom/render_state.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"
#include "map_view.h"
#include "files_background.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "item_msg_bg.h"
#include "prompt_wait_step.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_types.h"
#include "capcom/draw_helpers.h"
#include "menus_collection_decls.h"
#include "cri/string_2.h"
#include "enums/scenario.h"
#include "files_and_map_decls.h"

extern MapState gMapScreen;
extern s32 D_0076A714[];
extern u32 D_00740450[];



s32 Map_InitTexture(s32 a, u8 *p, u32 tbp, MapView *m);

#endif
#endif
