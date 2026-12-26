#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_kind_handlers.h */
#ifndef ENEMY_KIND_HANDLERS_H
#define ENEMY_KIND_HANDLERS_H

#include "thing.h"

typedef s32 (*EnemyTest)(Thing *t);
typedef void (*EnemyAction)(Thing *t);
typedef void (*EnemyFlagAction)(Thing *t, s32 flag);

/* The two pose tables occur in both games. Only File 1 has the other three. */
extern EnemyTest gEnemyPoseChecks[100];
extern EnemyAction gEnemySlideStarts[100];
extern EnemyAction gEnemyDoorActions[100];
extern EnemyTest gEnemyHitReactions[100];
extern EnemyFlagAction gEnemyFlagActions[100];

#endif

#else
#ifndef ENEMY_KIND_HANDLERS_H
#define ENEMY_KIND_HANDLERS_H

#include "thing.h"

typedef s32 (*EnemyTest)(Thing *t);
typedef void (*EnemyAction)(Thing *t);
typedef void (*EnemyFlagAction)(Thing *t, s32 flag);

/* The two pose tables occur in both games. Only File 1 has the other three. */
extern EnemyTest gEnemyPoseChecks[100];
extern EnemyAction gEnemySlideStarts[100];
extern EnemyAction gEnemyDoorActions[100];
extern EnemyTest gEnemyHitReactions[100];
extern EnemyFlagAction gEnemyFlagActions[100];

#endif

#endif
