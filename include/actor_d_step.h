#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > actor_d_step.h */
#ifndef ACTOR_D_STEP_H
#define ACTOR_D_STEP_H

/* File 2 passes an ActorD to these enemy step handlers. */
#include "actord.h"

typedef void (*ActorDStep)(ActorD *a);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > actor_d_step.h */
#ifndef ACTOR_D_STEP_H
#define ACTOR_D_STEP_H

/* File 2 passes an ActorD to these enemy step handlers. */
#include "actord.h"

typedef void (*ActorDStep)(ActorD *a);

#endif

#else
#ifndef ACTOR_D_STEP_H
#define ACTOR_D_STEP_H

/* File 2 passes an ActorD to these enemy step handlers. */
#include "actord.h"

typedef void (*ActorDStep)(ActorD *a);

#endif

#endif
