#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zone_is_for_character_f2.h */
#ifndef ZONE_IS_FOR_CHARACTER_F2_H
#define ZONE_IS_FOR_CHARACTER_F2_H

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

typedef struct {
    u8 unk0[0x31];
    u8 modelSlot;       /* 0x31 */
    u8 unk32[0x3A];
    s32 kind;           /* 0x6C */
    u8 unk70[0xC];
    s32 who;            /* 0x7C */
    s32 whoId;          /* 0x80 */
} ZoneVisitor;



s32 is_locally_controlled_actor();
s32 is_secondary_actor_in_mode_zero();

s32 Zone_IsForCharacter(ZoneVisitor *z, ActorF2 *o);

#endif
#endif
