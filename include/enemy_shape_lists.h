#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_shape_lists.h */
#ifndef ENEMY_SHAPE_LISTS_H
#define ENEMY_SHAPE_LISTS_H

/* The small pointer lists in MAIN refer to these definitions in GAME.
   A shadow uses one definition, a hit list ends on a negative radius
   and each drawing entry is one vector of four values. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "enemy_draw_values.h"

#ifndef VERSION_F2
extern ShadowDef D_006DAF40, D_006DB1E0, D_006DB8C0, D_006DBA10, D_006DBDB0;
extern ShadowDef D_006DC520, D_006DDEC0, D_006DE190, D_006DF500;
extern ActorHitSphere D_006DAF80[], D_006DAFB0[], D_006DB220[], D_006DB900[];
extern ActorHitSphere D_006DBA50[], D_006DBDF0[], D_006DC560[], D_006DDF00[];
extern ActorHitSphere D_006DE1D0[], D_006DF540[];
extern Vec4f D_006DB020, D_006DB030, D_006DB260, D_006DB270, D_006DB930;
extern Vec4f D_006DBA90, D_006DBE20, D_006DBF20, D_006DC5B0, D_006DCFB0;
extern Vec4f D_006DDF40, D_006DE220, D_006DF5D0;
#else
extern ShadowDef D_0071C4F0, D_0071C670, D_0071C9A0, D_0071D000;
extern ActorHitSphere D_0071C530[], D_0071C6B0[], D_0071C9E0[], D_0071D040[];
extern Vec4f D_0071C560, D_0071C700[2], D_0071CA30, D_0071CA40, D_0071D080, D_0071D090;
#endif

#endif

#else
#ifndef ENEMY_SHAPE_LISTS_H
#define ENEMY_SHAPE_LISTS_H

/* The small pointer lists in MAIN refer to these definitions in GAME.
   A shadow uses one definition, a hit list ends on a negative radius
   and each drawing entry is one vector of four values. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "enemy_draw_values.h"

#ifndef VERSION_F2
extern ShadowDef D_006DAF40, D_006DB1E0, D_006DB8C0, D_006DBA10, D_006DBDB0;
extern ShadowDef D_006DC520, D_006DDEC0, D_006DE190, D_006DF500;
extern ActorHitSphere D_006DAF80[], D_006DAFB0[], D_006DB220[], D_006DB900[];
extern ActorHitSphere D_006DBA50[], D_006DBDF0[], D_006DC560[], D_006DDF00[];
extern ActorHitSphere D_006DE1D0[], D_006DF540[];
extern Vec4f D_006DB020, D_006DB030, D_006DB260, D_006DB270, D_006DB930;
extern Vec4f D_006DBA90, D_006DBE20, D_006DBF20, D_006DC5B0, D_006DCFB0;
extern Vec4f D_006DDF40, D_006DE220, D_006DF5D0;
#else
extern ShadowDef D_0071C4F0, D_0071C670, D_0071C9A0, D_0071D000;
extern ActorHitSphere D_0071C530[], D_0071C6B0[], D_0071C9E0[], D_0071D040[];
extern Vec4f D_0071C560, D_0071C700[2], D_0071CA30, D_0071CA40, D_0071D080, D_0071D090;
#endif

#endif

#endif
