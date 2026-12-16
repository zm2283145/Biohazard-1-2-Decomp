#ifndef CROWD_DRAW_H
#define CROWD_DRAW_H

#include "common.h"

struct Enemy;

void CrowdProp_DrawSwayGroup(struct Enemy *t, u16 unused, void *anim);
void LowZombie_DrawCrowd(struct Enemy *t, u16 unused, void *anim);

#endif
