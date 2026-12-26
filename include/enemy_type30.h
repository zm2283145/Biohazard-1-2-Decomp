#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_type30.h */
#ifndef TYPE_30_H
#define TYPE_30_H

#include "common.h"
#include "enemy.h"
#include "thing.h"

extern u8 gFrameStep;
extern Vec3 D_006DAD70;
extern Vec3 D_006DAD80;
extern Vec3 D_006DAD90;
extern Vec3 D_006DADD0;

f32 flvecCalcLength(const void *lpvec);
f32 derive_actor_60bd20_symmetric_ballistic_duration_and_vertical_step_candidate(Thing *t, f32 h, f32 v);

void Type30_LeapAtTarget(Enemy *t);
void Type30_FallFromTarget(Enemy *t);

#endif

#else
#ifndef TYPE_30_H
#define TYPE_30_H

#include "common.h"
#include "enemy.h"
#include "thing.h"

extern u8 gFrameStep;
extern Vec3 D_006DAD70;
extern Vec3 D_006DAD80;
extern Vec3 D_006DAD90;
extern Vec3 D_006DADD0;

f32 flvecCalcLength(const void *lpvec);
f32 derive_actor_60bd20_symmetric_ballistic_duration_and_vertical_step_candidate(Thing *t, f32 h, f32 v);

void Type30_LeapAtTarget(Enemy *t);
void Type30_FallFromTarget(Enemy *t);

#endif

#endif
