#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zone_start_walk_through_f2.h */
#ifndef ZONE_START_WALK_THROUGH_F2_H
#define ZONE_START_WALK_THROUGH_F2_H

#include "common.h"
#include "world_state.h"
#include "contact_basis.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "gamedecl.h"
#include "model.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "game_effects_pool_decls.h"
#include "game_player_motion_events_decls.h"
#include "game_not_sorted_yet_types.h"
#include "game_types.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"

typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 id;             /* 0x40 */
    s32 room;           /* 0x44 */
    s32 other;          /* 0x48 */
    u8 unk4C[0x5C - 0x4C];
    Vec3 pos;           /* 0x5C */
    s32 yaw;            /* 0x68 */
    s32 kind;           /* 0x6C */
    u8 unk70[0x84 - 0x70];
    u16 callArg;        /* 0x84 */
    u8 unk86[2];
    s8 call;            /* 0x88 */
} WalkZone;

extern u8 D_006D6D70[];
extern Vec3 D_00719660[];
extern Vec3 D_00719680[];

void Zone_GetCentre();
s16 Geom_HeadingTo();

void Zone_StartWalkThrough(WalkZone *z);

#endif
#endif
