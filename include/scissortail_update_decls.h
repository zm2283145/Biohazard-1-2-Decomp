/* BOTH GAMES | include > scissortail_update_decls.h */
#ifndef SCISSORTAIL_UPDATE_DECLS_H
#define SCISSORTAIL_UPDATE_DECLS_H

#include "common.h"
#include "enemy_knock.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_steps_f2.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "actor_motion_step.h"
#include "partner_ai_talking.h"
#include "shared_decls.h"
#include "enemy_splash.h"
#include "gamma_hunter.h"
#include "neptune_shark.h"
#include "regis_licker.h"
#include "game_enemies_scissortail_decls.h"
#include "game_enemies_scissortail_file_types.h"
#include "enums/act_scissortail.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} ScissortailAngles;
void accumulate_aligned_root_translation(Thing *t);
void Enemy_RunKnockbacks();
void Scissortail_BuildMatrixAndMove(Thing *t);
void Scissortail_PitchToSlope(Thing *t);
s16 heading_to_target_aligned(void *v, f32 *target);
#ifdef VERSION_F2
s32 Scissortail_TakeHit(Thing *t);
void Scissortail_SetStepTimersF2();
void Scissortail_LeanWithFloor();
void func_00630260();
void Scissortail_TurnOntoWallAhead(Thing *t);
extern f32 D_00239E34;
#endif

#endif
