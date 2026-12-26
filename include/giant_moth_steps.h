#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > giant_moth_steps.h */
#ifndef GIANT_MOTH_STEPS_H
#define GIANT_MOTH_STEPS_H

/* The giant moth actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void Moth_Init(Enemy *t);
void Moth_Move(Enemy *t);
void Moth_Attack(Enemy *t);
void Moth_Hurt(Enemy *t);
void Moth_Gone(Enemy *t);

/* Movement. */
void Moth_Idle(Enemy *t);
void Moth_LeaveWall(Enemy *t);
void Moth_FlyAndPerch(Thing *t);
void Moth_SwoopAcrossPit(Thing *t);
void Moth_GlideToSentPose(Enemy *t);

/* After a hit. */
void Moth_HurtOnWall(Enemy *t);
void Moth_KnockedOffWall(Enemy *t);
void Moth_KnockedOffWallFast(Enemy *t);
void Moth_HurtInAir(Enemy *t);
void Moth_HurtInAir2(Enemy *t);
void Moth_HurtInAir3(Enemy *t);
void Moth_DieInAir(Thing *t);
void Moth_DieOnWall(Enemy *t);

#endif

#else
#ifndef GIANT_MOTH_STEPS_H
#define GIANT_MOTH_STEPS_H

/* The giant moth actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void Moth_Init(Thing *t);
void Moth_Move(Thing *t);
void Moth_Attack(Thing *t);
void Moth_Hurt(Thing *t);
void Moth_Gone(Thing *t);

/* Movement. */
void Moth_Idle(Thing *t);
void Moth_LeaveWall(Thing *t);
void Moth_FlyAndPerch(Thing *t);
void Moth_SwoopAcrossPit(Thing *t);
void Moth_GlideToSentPose(Thing *t);

/* After a hit. */
void Moth_HurtOnWall(Thing *t);
void Moth_KnockedOffWall(Thing *t);
void Moth_KnockedOffWallFast(Thing *t);
void Moth_HurtInAir(Thing *t);
void Moth_HurtInAir2(Thing *t);
void Moth_HurtInAir3(Thing *t);
void Moth_DieInAir(Thing *t);
void Moth_DieOnWall(Thing *t);

#endif

#endif
