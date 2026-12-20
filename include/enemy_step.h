#ifndef ENEMY_STEP_H
#define ENEMY_STEP_H

/* The update routines call the selected action or step with the enemy. */
#include "thing.h"
#include "object.h"

typedef void (*EnemyStep)(Thing *t);
void Enemy_PlayLoopingMotion(DrawObjFull *o);

#endif
