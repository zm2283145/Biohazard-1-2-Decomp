/* FILE 2 ONLY | include > zombie_fall_on_back_or_front_f2.h */
#ifndef ZOMBIE_FALL_ON_BACK_OR_FRONT_F2_H
#define ZOMBIE_FALL_ON_BACK_OR_FRONT_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "zombie_lie_downed_decls.h"

/* Two rows of three frames. */
typedef struct {
    f32 v[2][3];
} FallFrames;

/* The table of them, which is copied by quadwords. */
typedef union { u128 whole[2]; FallFrames f; } FallTable;

extern FallTable D_00726C00;    /* the frames at which it touches the floor, for each fall */

s32 f2_func_00688010(Thing *t);
void Effect_Spawn41AtBone(Actor *, s32, f32);
void func_00687210(ActorF2 *a, s32 x, s32 y);

void Zombie_FallBySide(Thing *t);

#endif
