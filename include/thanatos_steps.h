#ifndef THANATOS_STEPS_H
#define THANATOS_STEPS_H

/* The thanatos actions and the steps they dispatch. */
#include "enemy_step.h"
#include "thanatos.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

/* Actions. */
void Thanatos_Hurt(Thing *t);

/* After a hit. */
void Thanatos_Flinch(Thing *t);
void tick_actor_6f18a0_alternate_directional(Thing *t);
void tick_actor_6f18a0_primary_three_fixed(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Thanatos_SetUp(Thing *t);
void Thanatos_Roam(Thing *t);
void Thanatos_Attack(Thing *t);
void tick_actor_6f18a0_primary_four(Thing *t);
void Thanatos_Wait(Thing *t);
void Thanatos_Chase(Thing *t);
void func_006C23B0(Thing *t);
void Thanatos_GoToNextRoom(Thing *t);
void Thanatos_ComeIntoRoom(Thing *t);
void Thanatos_Hidden(Thing *t);

/* Roaming. */
void Thanatos_WanderStep(Thing *t);
void Thanatos_TurnAndWaitStep(Thing *t);
void Thanatos_RouteAheadStep(Thing *t);
void Thanatos_ReturnHomeStep(Thing *t);

/* Attacks. */
void Thanatos_StrikeStep(Thing *t);
#else

/* Actions. */
void func_006CECE0(Thing *t);
void func_006CF640(Thing *t);
void func_006D0E20(Thing *t);
void func_006D4680(Thing *t);
void func_006D09B0(Thing *t);
void tick_actor_follow_target(ActorF2 *a);
void func_006D2760(Thing *t);
void func_006D2F00(Thing *t);
void func_006D3870(Thing *t);
void Thanatos_Hidden(ActorF2 *a);
void func_006D5890(ActorF2 *a);

/* Roaming. */
void func_006CF660(Thing *t);
void func_006CFCC0(Thing *t);
void Thanatos_RouteAheadStep(Thing *t);
void Thanatos_ReturnHomeStep(Thing *t);

/* Attacks. */
void Thanatos_StrikeStep(Thing *t);
#endif

/* Waiting and entering the room. */
#ifdef VERSION_F1
void Thanatos_WaitStep(Thing *t);
void func_006C3940(Thing *t);
void Thanatos_PauseAfterEntryStep(Thing *t);
#else
void func_006D0A70(Thing *t);
void Thanatos_StepDoorBreakthrough(Thing *t);
void func_006C3940(Thing *t);
void func_006D3F40(Thing *t);
#endif

#endif
