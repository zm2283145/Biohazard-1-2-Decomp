/* BOTH GAMES | include > game_enemies_alpha_hunter_decls.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_DECLS_H
#define GAME_ENEMIES_ALPHA_HUNTER_DECLS_H

#include "common.h"
#include "game_enemies_alpha_hunter_file_types.h"
#include "thing.h"
#include "actord.h"

void AlphaHunter_EaseAimBack(ActorD *a);
s16 AlphaHunter_GetTurnToTarget(ActorD *a, void *target);

/* The step tables. File 2's (F2) are typed by its own enemy record. */
extern void (*gAlphaHunterAttackStepsF2[])(ActorD *a);
extern void (*gAlphaHunterHurtStepsF2[])(ActorD *a);
extern void (*gAlphaHunterHiddenStepsF2[])(ActorD *a);
extern void (*gAlphaHunterDownStepsF2[])(ActorD *a);
extern void (*gAlphaHunterHurtSteps[])(Thing *t);
extern void (*gAlphaHunterDownSteps[])(Thing *t);
extern void (*gAlphaHunterAttackSteps[])(Thing *t);
extern void (*gAlphaHunterEntranceSteps[])(Thing *t);
extern void (*gAlphaHunterHiddenSteps[])(Thing *t);
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s16 step);
extern u8 D_0071A04E[];
extern void (*jtbl_23AB48)(Thing *t);
void Effect_SpawnCeilingDebris();
void AlphaHunter_SetStepTimers(Thing *t);
void AlphaHunter_ChangeMotionNoBlendF2();
extern f32 kTwoPi;
void AlphaHunter_LeanWithFloor();
extern u8 gEnemySetsStartDelay[];
extern void (*jtbl_249B48[2])(ActorD *a);
extern void (*gAlphaHunterMoveSteps[])(Thing *t);  /* the steps of action 1 */
extern void (*gAlphaHunterMoveSteps[])(Thing *t);
extern s16 D_0071CFD0[];
extern void (*D_006DAE20[])(Thing *t);  /* its actions */
extern u8 D_006DAE10[];
s32 AlphaHunter_TakeHit(Thing *t);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 n);
extern void *D_0023AB1C[];               /* its shadow */
extern void *D_0023AB20[];               /* where it can be hit */
extern u8 D_23BEB0[8];                  /* the down motion by side */
extern u8 D_23BEB8[8];                  /* the hidden motion by entrance */
extern u8 D_0071A052[];               /* the room byte of gEnemySets[0] (rows of 0x60) */

extern HunterPoseSource *D_006F4CD8[];

extern f32 D_00239E3C;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

#ifdef VERSION_F2
/* File 2's hit check, as AlphaHunter_TakeHit is File 1's. */
s32 AlphaHunter_TakeHit(Thing *t);
#include "actord.h"
void AlphaHunter_ApplyAimTurns(ActorD *a);
#endif

#endif
