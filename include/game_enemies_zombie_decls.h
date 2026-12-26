#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_enemies_zombie_decls.h */
#ifndef GAME_ENEMIES_ZOMBIE_DECLS_H
#define GAME_ENEMIES_ZOMBIE_DECLS_H

#include "common.h"
#include "game_enemies_zombie_file_types.h"
#include "game_enemies_zombie_types.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "actord.h"

extern f32 D_00239E78;
extern s8 gZombieChaseMotions[];
extern s16 D_006E5330[];
extern Vec3 D_006E5548;
extern Vec3 D_006E5568;
extern s16 D_006E56E0[];
extern s16 D_00726CF0[];
extern f32 D_249310;
void Enemy45_GoIdle(ActorD *a);
void Enemy45_MoveThroughDoor(ActorD *a, s8 node, s32 x);
void Enemy45_SetStepTimers(ActorD *a);
void Enemy_SetScenarioEventFlag(s32 idx, s32 on);
void Zombie_MoveThroughDoor(ActorF2 *a, s8 node, void *rec);
void reset_four_target_bytes_to_ff(ActorF2 *a);

void func_00688410(Thing *t);
void Zombie_PickHeadTurn();
extern void (*D_0071CDE0[])(Thing *t);
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
extern void (*D_007266B0[])(Thing *);
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold);
extern Vec3 D_006E5428;
extern Vec3 D_006E5490;
extern Vec3 D_006E5508;
extern Vec3 D_006E5598;
extern Vec3 D_006E5470;
extern Vec3 D_006E54D0;
extern Vec3 D_006E5460;
extern Vec3 D_006E54C0;
extern s8 D_006E57D0[];
extern s8 D_006E57E0[];
extern void (*gZombieMoveByKind[])(Thing *t);
extern void (*gZombieIdlePieces[])(Thing *);
extern void (*gZombieRelocatePieces[])(Thing *);
extern void (*gZombieRelocateOtherPosePieces[])(Thing *);
extern void (*gZombieScriptStages[2])(Thing *);
extern void (*gZombieWalkSlopePlusPieces[])(Thing *t);
extern void (*gZombieWalkSlopeMinusPieces[])(Thing *t);
extern void (*gZombieChasePieces[])(Thing *t);
extern void (*gZombiePatrolPieces[])(Thing *t);
extern void (*gZombieChaseDirectPieces[])(Thing *t);
extern void (*gZombieActAtMarkPieces[])(Thing *t);
extern void (*gZombieHopToSetPlacePieces[])(Thing *t);
extern void (*gZombieTurnAttackPieces[])(Thing *t);
extern void (*gZombieTurnSwipePieces[])(Thing *t);
extern void (*gZombieDownSteps[])(Thing *t);
extern void (*gZombieOpenDoorPieces[])(Thing *t);
extern void (*gZombieReenterSteps[])(Thing *t);
extern void (*gZombieChaseSlopePlusPieces[2])(Thing *t);
extern void (*gZombieChaseSlopeMinusPieces[2])(Thing *t);
extern void (*gZombieGoSlopePlusPieces[2])(Thing *t);
extern void (*gZombieGoSlopeMinusPieces[2])(Thing *t);
extern void (*gZombieWalkToMarkPieces[2])(Thing *t);
extern void (*gZombieLieAfterGrabPieces[2])(Thing *t);
extern void (*gZombieLieForAWhilePieces[2])(Thing *t);
extern void (*gZombieLungePieces[2])(Thing *t);
extern void (*gZombieClearDoorwayPieces[2])(Thing *t);
extern void (*gZombieComeInDoorPieces[])(Thing *t);
extern void (*gZombieWalkOutOfDoorPieces[2])(Thing *t);
extern void (*gZombieComeInLinkedDoorPieces[])(Thing *t);
extern void (*D_0071CC80[])(Thing *t);
extern void (*jtbl_0071CCB0[])(ActorD *a);
extern void (*jtbl_0071CCC8[])(ActorD *a);
extern void (*jtbl_0071CD10[])(ActorD *a);
extern void (*jtbl_0071CD20[])(ActorD *a);
extern void (*jtbl_0071CE20[])(ActorD *a);
extern void (*jtbl_0071CCE0[])(ActorD *a);
extern void (*gZombieChaseNearHomePieces[])(Thing *t);
extern void (*gZombieSecondGrabPieces[])(Thing *);
extern void (*gZombieThirdGrabPieces[])(Thing *);
extern void (*jtbl_249DE8[2])(Thing *t);
extern void (*gZombieComeInByDoorPieces[])(Thing *t);
extern void (*jtbl_00726B58[])(Thing *t);
void Enemy45_GoWatchTarget();
s32 Enemy45_TryAttack();
void Zombie_EaseHeadLook();
extern u8 D_0023AD28;
void Zombie_RandomiseChaseWait(Thing *t);
void Zombie_ChooseAfterGetUp(Thing *t);
extern Vec3 D_00726A90;
extern Vec3 D_00726AE0;
void Zombie_DecayPushes(Thing *t);
s32 Zombie_PickRandomMotion(Thing *t);
#ifdef VERSION_F2
extern void (*gZombiePlacedGrabPieces[])(ActorF2 *);
#endif
extern IdList4 D_0023AE38;      /* ids to pick from, 0xFFFF ends them */
extern Vec3 D_006E56B8;
extern u16 D_006E5280[];
extern Rec8 D_006E5382[];
extern Rec8 D_006E5384[];
extern void (*gZombieGoThroughDoorPieces[])(Thing *t);
void Zombie_SetSideSpeedFromFacing(Thing *t);
extern void (*gZombieHurtSteps[])(Thing *);
extern IdList2 D_0023AE40;
extern List3 D_0023AE48;
extern List3 D_0023AE50;
extern Vec3 D_006E5480;
extern Vec3 D_006E54E0;
extern void (*gZombieGrabSteps[])(Thing *t);
extern void (*gZombieGrabAPieces[])(Thing *t, DrawObjFull *p);
extern void (*gZombieGrabBPieces[])(Thing *t, DrawObjFull *p);
#ifndef VERSION_F2
extern void (*gZombiePlacedGrabPieces[])(Thing *t);
#endif
extern void (*gZombieGrabCPieces[])(Thing *t);

extern void (*jtbl_00726BE0[])(Thing *t); /* File 2: f2_func_0067C1A0's steps */

/* Where a zombie is heading (0xD48 on), as Zombie_ChooseNextAction reads it. */
typedef struct {
    u8 pad[0xD48];
    f32 x;
    f32 y;
    f32 z;
} ZombieGoalView;

#endif
#else
/* BOTH GAMES | include > game_enemies_zombie_decls.h */
#ifndef GAME_ENEMIES_ZOMBIE_DECLS_H
#define GAME_ENEMIES_ZOMBIE_DECLS_H

#include "common.h"
#include "game_enemies_zombie_file_types.h"
#include "game_enemies_zombie_types.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "actord.h"

extern f32 D_00239E78;
extern s8 D_006E5230[];
extern s16 D_006E5330[];
extern Vec3 D_006E5548;
extern Vec3 D_006E5568;
extern s16 D_006E56E0[];
extern s16 D_00726CF0[];
extern f32 D_249310;
void Enemy45_GoIdle(ActorD *a);
void Enemy45_MoveThroughDoor(ActorD *a, s8 node, s32 x);
void Enemy45_SetStepTimers(ActorD *a);
void Enemy_SetScenarioEventFlag(s32 idx, s32 on);
void Zombie_MoveThroughDoor(ActorF2 *a, s8 node, void *rec);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);

void func_00688410(Thing *t);
void Zombie_PickHeadTurn();
extern void (*D_0071CDE0[])(Thing *t);
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
extern void (*D_007266B0[])(Thing *);
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold);
extern Vec3 D_006E5428;
extern Vec3 D_006E5490;
extern Vec3 D_006E5508;
extern Vec3 D_006E5598;
extern Vec3 D_006E5470;
extern Vec3 D_006E54D0;
extern Vec3 D_006E5460;
extern Vec3 D_006E54C0;
extern s8 D_006E57D0[];
extern s8 D_006E57E0[];
extern void (*gZombieMoveByKind[])(Thing *t);
extern void (*gZombieIdlePieces[])(Thing *);
extern void (*gZombieRelocatePieces[])(Thing *);
extern void (*gZombieRelocateOtherPosePieces[])(Thing *);
extern void (*gZombieScriptStages[2])(Thing *);
extern void (*gZombieWalkSlopePlusPieces[])(Thing *t);
extern void (*gZombieWalkSlopeMinusPieces[])(Thing *t);
extern void (*gZombieChasePieces[])(Thing *t);
extern void (*gZombiePatrolPieces[])(Thing *t);
extern void (*gZombieChaseDirectPieces[])(Thing *t);
extern void (*gZombieActAtMarkPieces[])(Thing *t);
extern void (*gZombieHopToSetPlacePieces[])(Thing *t);
extern void (*gZombieTurnAttackPieces[])(Thing *t);
extern void (*gZombieTurnSwipePieces[])(Thing *t);
extern void (*gZombieDownSteps[])(Thing *t);
extern void (*gZombieOpenDoorPieces[])(Thing *t);
extern void (*gZombieReenterSteps[])(Thing *t);
extern void (*gZombieChaseSlopePlusPieces[2])(Thing *t);
extern void (*gZombieChaseSlopeMinusPieces[2])(Thing *t);
extern void (*gZombieGoSlopePlusPieces[2])(Thing *t);
extern void (*gZombieGoSlopeMinusPieces[2])(Thing *t);
extern void (*gZombieWalkToMarkPieces[2])(Thing *t);
extern void (*gZombieLieAfterGrabPieces[2])(Thing *t);
extern void (*gZombieLieForAWhilePieces[2])(Thing *t);
extern void (*gZombieLungePieces[2])(Thing *t);
extern void (*gZombieClearDoorwayPieces[2])(Thing *t);
extern void (*gZombieComeInDoorPieces[])(Thing *t);
extern void (*gZombieWalkOutOfDoorPieces[2])(Thing *t);
extern void (*gZombieComeInLinkedDoorPieces[])(Thing *t);
extern void (*D_0071CC80[])(Thing *t);
extern void (*jtbl_0071CCB0[])(ActorD *a);
extern void (*jtbl_0071CCC8[])(ActorD *a);
extern void (*jtbl_0071CD10[])(ActorD *a);
extern void (*jtbl_0071CD20[])(ActorD *a);
extern void (*jtbl_0071CE20[])(ActorD *a);
extern void (*jtbl_0071CCE0[])(ActorD *a);
extern void (*gZombieChaseNearHomePieces[])(Thing *t);
extern void (*gZombieSecondGrabPieces[])(Thing *);
extern void (*gZombieThirdGrabPieces[])(Thing *);
extern void (*jtbl_249DE8[2])(Thing *t);
extern void (*gZombieComeInByDoorPieces[])(Thing *t);
extern void (*jtbl_00726B58[])(Thing *t);
void Enemy45_GoWatchTarget();
s32 Enemy45_TryAttack();
void Zombie_EaseHeadLook();
extern u8 D_0023AD28;
void Zombie_RandomiseChaseWait(Thing *t);
void Zombie_ChooseAfterGetUp(Thing *t);
extern Vec3 D_00726A90;
extern Vec3 D_00726AE0;
void Zombie_DecayPushes(Thing *t);
s32 Zombie_PickRandomMotion(Thing *t);
#ifdef VERSION_F2
extern void (*gZombiePlacedGrabPieces[])(ActorF2 *);
#endif
extern IdList4 D_0023AE38;      /* ids to pick from, 0xFFFF ends them */
extern Vec3 D_006E56B8;
extern u16 D_006E5280[];
extern Rec8 D_006E5382[];
extern Rec8 D_006E5384[];
extern void (*jtbl_006E5690[])(Thing *t);
void Zombie_SetSideSpeedFromFacing(Thing *t);
extern void (*jtbl_006E4AF0[])(Thing *);
extern IdList2 D_0023AE40;
extern List3 D_0023AE48;
extern List3 D_0023AE50;
extern Vec3 D_006E5480;
extern Vec3 D_006E54E0;
extern void (*gZombieGrabSteps[])(Thing *t);
extern void (*gZombieGrabAPieces[])(Thing *t, DrawObjFull *p);
extern void (*gZombieGrabBPieces[])(Thing *t, DrawObjFull *p);
#ifndef VERSION_F2
extern void (*gZombiePlacedGrabPieces[])(Thing *t);
#endif
extern void (*gZombieGrabCPieces[])(Thing *t);

extern void (*jtbl_00726BE0[])(Thing *t); /* File 2: f2_func_0067C1A0's steps */

/* Where a zombie is heading (0xD48 on), as Zombie_ChooseNextAction reads it. */
typedef struct {
    u8 pad[0xD48];
    f32 x;
    f32 y;
    f32 z;
} ZombieGoalView;

#endif
#endif
