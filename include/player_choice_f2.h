/* FILE 2 ONLY | include > player_choice_f2.h */
#ifndef PLAYER_CHOICE_F2_H
#define PLAYER_CHOICE_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_angles.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern EnemyRowByte D_00760672[];
extern u8 D_0073C220[3][8][5];
extern u8 D_0073C248[8][5];
extern u16 D_0073C2D0[];
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
extern f32 D_0024B13C;

f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
s32 get_session_mode_byte(void);
s32 Enemy_CanTargetPlayerF2();

void Enemy_PickBestPlayer(ActorF2 *t, s16 range);
void Enemy_LoadTargetPriorities(ActorF2 *t);

extern f32 D_002492C0;

s16 derive_positive_counter(f32 base, f32 scale, s16 offset);
/* match: declared here with a signed angle, as the original's caller saw it. */
s16 Enemy_GetTurnStep(s16 cur, s16 target, s16 step);
s32 Thing_IsInView();
f32 Math_SafeSqrt(f32);
void Geom_PitchAndHeadingTo();
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 frames);

#endif
