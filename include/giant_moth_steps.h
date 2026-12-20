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
