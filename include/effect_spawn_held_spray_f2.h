#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_spawn_held_spray_f2.h */
#ifndef EFFECT_SPAWN_HELD_SPRAY_F2_H
#define EFFECT_SPAWN_HELD_SPRAY_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "game_player_types.h"

typedef struct {
    u8 id;
    u8 variant;
} EffectPick;

extern Obj250L *gRenderWorkHead;
extern EffectPick D_00715B80[];
extern u8 gEffectMasks[];

Obj250L *Effect_AllocForId();
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition();
void Effect_InitParts();
s32 Effect_Free();
void Effect_DrawQueuedPart();
void Effect_UpdateHeldSpray();

s32 Effect_SpawnHeldSpray(void *owner, Mat44 *m, Vec3 *pos, s32 row, u32 opt);

#endif
#endif
