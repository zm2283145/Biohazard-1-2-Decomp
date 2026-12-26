#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > motion_set_find_animation_f2.h */
#ifndef MOTION_SET_FIND_ANIMATION_F2_H
#define MOTION_SET_FIND_ANIMATION_F2_H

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
    u8 first;           /* 0x00 */
    u8 count;           /* 0x01 */
    u16 unk2;
    u16 cell[2000];     /* 0x04 */
} MotionCells;





u16 MotionSet_FindMotion(ActorF2 *o, MotionCells *set, u16 id);

#endif
#endif
