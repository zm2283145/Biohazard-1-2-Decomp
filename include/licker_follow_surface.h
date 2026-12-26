#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > licker_follow_surface.h */
#ifndef LICKER_FOLLOW_SURFACE_H
#define LICKER_FOLLOW_SURFACE_H

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
#define LICKER_CHANGE_ACTION Licker_StartActionSavingOld
void Licker_StartActionSavingOld(Thing *t, u8 act, u8 step);
#else
#define LICKER_CHANGE_ACTION Licker_ChangeAction
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
#endif
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Licker_SnapToSurface(Thing *t);

#endif
#endif
