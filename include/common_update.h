#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > common_update.h */
#ifndef COMMON_UPDATE_H
#define COMMON_UPDATE_H

#include "enemy.h"

extern u8 D_0023AFC8[8];
s32 Enemy_Notices(struct Enemy *t, void *target, s32 angle, s32 flag, f32 dist);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > common_update.h */
#ifndef COMMON_UPDATE_H
#define COMMON_UPDATE_H

#include "enemy.h"

extern u8 D_0023AFC8[8];
s32 Thing_Notices(struct Enemy *t, void *target, s32 angle, s32 flag, f32 dist);

#endif

#else
#ifndef COMMON_UPDATE_H
#define COMMON_UPDATE_H

#include "enemy.h"

extern u8 D_0023AFC8[8];
s32 Thing_Notices(struct Enemy *t, void *target, s32 angle, s32 flag, f32 dist);

#endif

#endif
