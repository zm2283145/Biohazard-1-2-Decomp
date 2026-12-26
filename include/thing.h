#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > thing.h */
#ifndef THING_H
#define THING_H

/* The old home of the enemies: enemy.h has them now. Kept while files still use its names. */
#include "enemy.h"

#define Thing Enemy
typedef ThingVec4 Vec4f;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > thing.h */
#ifndef THING_H
#define THING_H

/* The old home of the enemies: enemy.h has them now. Kept while files still use its names. */
#include "enemy.h"

#define Thing Enemy
typedef ThingVec4 Vec4f;

#endif

#else
#ifndef THING_H
#define THING_H

/* The old home of the enemies: enemy.h has them now. Kept while files still use its names. */
#include "enemy.h"

#define Thing Enemy
typedef ThingVec4 Vec4f;

#endif

#endif
