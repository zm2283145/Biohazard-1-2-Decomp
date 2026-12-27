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

/* Used by Char_StepBlownAway, func_0059D490. */
FlightDef gFlightDefs[4] = {
    { 4.0f, 250.0f, 1.5f, 0.1f, 16.0f },
    { 4.0f, 250.0f, 1.5f, 0.1f, 16.0f },
    { 4.0f, 150.0f, 2.5f, 0.1f, 16.0f },
    { 4.0f, 150.0f, 2.5f, 0.1f, 16.0f },
};

ActorHitSphere D_0071AA10[5] = {
    { { 0.0f, -5.0f, 0.0f }, 25.0f, 21 },
    { { 0.0f, 0.0f, 0.0f }, 32.0f, 11 },
    { { 0.0f, -20.0f, 0.0f }, 32.0f, 3 },
    { { 0.0f, -72.0f, 0.0f }, 38.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

ActorHitSphere D_0071AAB0[1] = {
    { { 0.0f, 10.0f, 20.0f }, 50.0f, 8 },
};

/* Used by Char_ShoulderPartner, func_00608D70. */
MotRef D_0071DE00[17] = {
    { { 0x10, 0x7, 171, 171 } },
    { { 0x10, 0x7, 172, 172 } },
    { { 0x10, 0x7, 173, 173 } },
    { { 0x10, 0x7, 174, 174 } },
    { { 0x10, 0x7, 173, 173 } },
    { { 0x10, 0x7, 173, 173 } },
    { { 0x10, 0x7, 169, 169 } },
    { { 0x10, 0x7, 170, 170 } },
    { { 0x10, 0x7, 187, 187 } },
    { { 0x10, 0x7, 188, 188 } },
    { { 0x10, 0x7, 189, 189 } },
    { { 0x10, 0x7, 190, 190 } },
    { { 0x10, 0x7, 189, 189 } },
    { { 0x10, 0x7, 189, 189 } },
    { { 0x10, 0x7, 185, 185 } },
    { { 0x10, 0x7, 186, 186 } },
    { { 0x10, 0x7, 281, 281 } },
};

ShadowDef D_0071E0B0 = { HIT_SHAPE_SPHERE, 20, { 11, NO_BONE }, { NO_BONE, NO_BONE } };

ActorHitSphere D_0071E0F0[4] = {
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 11 },
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 11 },
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 11 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

ActorHitSphere D_0074E970[2] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};
