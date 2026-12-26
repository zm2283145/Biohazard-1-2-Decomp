#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_type_44_spot_and_turn_f2.h */
#ifndef ENEMY_TYPE_44_SPOT_AND_TURN_F2_H
#define ENEMY_TYPE_44_SPOT_AND_TURN_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "motion.h"
#include "enemy_f2_steps.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern s8 D_00750973[][8];    /* by motion: 1 to start again */
extern s16 D_00750974[][4];    /* by motion: its id on the other tracks */
extern s16 D_00750976[][4];    /* by motion: its id on the first track */
extern FourFloats *D_0024A60C[];
extern Vec3 D_00750850;    /* its spot */

void Enemy_ForgetTargets();
s16 Geom_HeadingTo();
s16 S16_ClampAbs(s16 v, s16 lim);
f32 Math_SafeSqrt(f32 x);
void func_0070DE40();
s16 Enemy44_GetTurnTo();
s32 Enemy_CheckDeathOrHit();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy44_PickMotion();
s32 Actor_StartMotionTrack(DrawObjFull *, MotionSet *, s32, u16, f32, f32);
s32 advance_track_and_extract_motion(DrawObjFull *, u16, f32);
void Enemy44_ChooseNextStep();

void Enemy44_StepWalkToSpot(ActorF2 *o);
void Enemy44_StepTurnToPlayer(ActorF2 *o);
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start);

#endif
#else
/* FILE 2 ONLY | include > enemy_type_44_spot_and_turn_f2.h */
#ifndef ENEMY_TYPE_44_SPOT_AND_TURN_F2_H
#define ENEMY_TYPE_44_SPOT_AND_TURN_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "motion.h"
#include "enemy_f2_steps.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern s8 D_00750973[][8];    /* by motion: 1 to start again */
extern s16 D_00750974[][4];    /* by motion: its id on the other tracks */
extern s16 D_00750976[][4];    /* by motion: its id on the first track */
extern FourFloats *D_0024A60C[];
extern Vec3 D_00750850;    /* its spot */

void Enemy_ForgetTargets();
s16 func_00346C50();
s16 S16_ClampAbs(s16 v, s16 lim);
f32 Math_SafeSqrt(f32 x);
void func_0070DE40();
s16 Enemy44_GetTurnTo();
s32 Enemy_CheckDeathOrHit();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy44_PickMotion();
s32 configure_actor_animation_track_candidate(DrawObjFull *, MotionSet *, s32, u16, f32, f32);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *, u16, f32);
void func_0070D990();

void Enemy44_StepWalkToSpot(ActorF2 *o);
void Enemy44_StepTurnToPlayer(ActorF2 *o);
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start);

#endif
#endif
