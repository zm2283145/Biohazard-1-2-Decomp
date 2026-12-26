/* BOTH GAMES | include > player_become_zombie_decls.h */
#ifndef PLAYER_BECOME_ZOMBIE_DECLS_H
#define PLAYER_BECOME_ZOMBIE_DECLS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "effect_pool.h"
#include "enemy_placement.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "game_items_decls.h"
#include "game_player_commands_decls.h"
#include "game_types.h"
#include "game_player_f1_decls.h"
#include "game_player_decls.h"
#include "player_25_f1_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

s32 Grid_FindUnder(u8 *area, f32 *pos);
void Char_SendOwnState();
#ifdef VERSION_F2
void Grid_ResetPush(u8 i);
s32 Grid_FindOccupantUnder();
void restore_actor_by_mode();
#include "row_views_f2.h"
extern PlayerByte D_47C9F0[];
#endif

#endif
