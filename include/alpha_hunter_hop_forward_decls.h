/* BOTH GAMES | include > alpha_hunter_hop_forward_decls.h */
#ifndef ALPHA_HUNTER_HOP_FORWARD_DECLS_H
#define ALPHA_HUNTER_HOP_FORWARD_DECLS_H

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "enemy.h"
#include "alpha_hunter.h"
#include "hit_shapes.h"
#include "actor_step.h"
#include "caterpillar.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "motionm.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "game_enemies_alpha_hunter_file_types.h"

extern f32 D_00239E3C;          /* the pull of gravity on a hop */
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
f32 func_003400C0(s32 angle);
f32 func_00340100(s32 angle);
#ifdef VERSION_F2
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
#endif

#endif
