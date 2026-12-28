/* FILE 2 ONLY | menus > in game > game_small_layouts_f2.c */
/* GAME.BIN: screen layouts, motion references and flights of the gameplay program. */
#include "common.h"
#include "actor_hit_sphere.h"
#include "hit_shapes.h"
#include "hurt_blown_away.h"
#include "menus_inventory_map_and_files_types.h"
#include "motion_ref.h"
#include "results_players.h"
#include "sprite2d.h"
#include "src/game/game_flow/room_change/game_phases.h"

ShadowDef D_0071E0B0 = { HIT_SHAPE_SPHERE, 20, { 11, NO_BONE }, { NO_BONE, NO_BONE } };

ActorHitSphere D_0071E0F0[4] = {
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 11 },
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 11 },
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 11 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};
