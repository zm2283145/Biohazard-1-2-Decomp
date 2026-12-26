/* FILE 2 ONLY | include > enemy_score_players_f2.h */
#ifndef ENEMY_SCORE_PLAYERS_F2_H
#define ENEMY_SCORE_PLAYERS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "effect.h"

extern DrawObjFull gPlayers[];

f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
void Enemy_FadeAwareness(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot);
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot);

void Enemy_ScorePlayers(ActorF2 *o, u32 a, f32 c, f32 *bone, f32 d);

#endif
