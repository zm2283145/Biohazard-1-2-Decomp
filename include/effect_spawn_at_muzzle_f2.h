#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_spawn_at_muzzle_f2.h */
#ifndef EFFECT_SPAWN_AT_MUZZLE_F2_H
#define EFFECT_SPAWN_AT_MUZZLE_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"
#include "effect_spawns_and_flash_f2.h"

extern Vec3 D_00719A28;
extern ThreeTints D_00719A40;

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Effect_SpawnHeldSpray();
Obj250L *Effect_SpawnStandard();
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);

void Effect_SpawnAtMuzzle(ActorF2 *o, Mat44 *m, Vec3 *at, u32 kind);

#endif
#endif
