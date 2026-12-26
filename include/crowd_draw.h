#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > crowd_draw.h */
#ifndef CROWD_DRAW_H
#define CROWD_DRAW_H

#include "common.h"

struct Enemy;

void CrowdProp_DrawSwayGroup(struct Enemy *t, u16 unused, void *anim);
void LowZombie_DrawCrowd(struct Enemy *t, u16 unused, void *anim);

#endif

#else
#ifndef CROWD_DRAW_H
#define CROWD_DRAW_H

#include "common.h"

struct Enemy;

void CrowdProp_DrawSwayGroup(struct Enemy *t, u16 unused, void *anim);
void LowZombie_DrawCrowd(struct Enemy *t, u16 unused, void *anim);

#endif

#endif
