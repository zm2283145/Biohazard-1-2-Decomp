/* BOTH GAMES | include > thanatos_pick_calm_action_f2_names.h */
#ifndef THANATOS_PICK_CALM_ACTION_F2_NAMES_H
#define THANATOS_PICK_CALM_ACTION_F2_NAMES_H

/* What File 2 has only in thanatos_pick_calm_action.c, or names differently there. */

#include "common.h"
#include "thing.h"

/* The caterpillar keeps its slide a frame at 0xD2C. */
typedef struct {
    u8 pad0[0xD2C];
    f32 slide;          /* 0xD2C */
} CaterpillarSlideView;
#define CATERPILLAR_SLIDE(t) (((CaterpillarSlideView *)(t))->slide)

extern u8 gCaterpillarIsSliding;
extern f32 gCaterpillarGoalDistance;
extern f32 D_24B1E8;
extern f32 D_24B1EC;

#endif
