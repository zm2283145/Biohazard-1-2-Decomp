/* BOTH GAMES | include > giant_spider_f1_decls.h */
#ifndef GIANT_SPIDER_F1_DECLS_H
#define GIANT_SPIDER_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "giant_spider.h"

#ifdef VERSION_F1
extern u8 gFrameStep; /* frames per game frame */
#endif
#ifdef VERSION_F1
extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
#endif
#ifdef VERSION_F1
extern void (*D_006FD0E0[])(Thing *t); /* the steps of action 1 */
#endif
#ifdef VERSION_F1
extern EnemySet gEnemySets[];
#endif
#ifdef VERSION_F1
extern f32 gEnemySpeeds[][3];
#endif
#ifdef VERSION_F1
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
#endif
#ifdef VERSION_F1
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
#endif
#ifdef VERSION_F1
s32 get_first_room_owner(s32 room);
#endif
#ifdef VERSION_F1
void Enemy_StartReactionTimer(Thing *t);
#endif
#ifdef VERSION_F1
void GiantSpider_StartDownAfterHit(Thing *t);
#endif
#ifdef VERSION_F1
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
#endif

#endif
