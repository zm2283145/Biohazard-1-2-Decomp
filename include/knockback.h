#ifndef KNOCKBACK_H
#define KNOCKBACK_H

/* How an enemy is pushed back when it is hit: the slots that run the push and the table that sets it up. */

#include "enemy_knock.h"
#include "thing.h"

void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);

#endif
