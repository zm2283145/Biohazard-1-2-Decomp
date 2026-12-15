#ifndef ENEMY_ZONE_H
#define ENEMY_ZONE_H

#include "common.h"
#include "enemy.h"
#include "zone.h"

/* The room script walks the active enemies using their full Enemy records. */
extern Enemy *D_0023BDF4;

s32 Zone_Contains(Zone *z, f32 *p);
void EvFlag_PutAsOurs(s32 id, s32 on);

#endif
