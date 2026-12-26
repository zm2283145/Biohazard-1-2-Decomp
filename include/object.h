#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > object.h */
#ifndef OBJECT_H
#define OBJECT_H

/* The old home of the characters and NPCs: character.h and npc.h have them now. Kept while files still use its
   names. */
#include "npc.h"

#define DrawObjFull Character

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > object.h */
#ifndef OBJECT_H
#define OBJECT_H

/* The old home of the characters and NPCs: character.h and npc.h have them now. Kept while files still use its
   names. */
#include "npc.h"

#define DrawObjFull Character

#endif

#else
#ifndef OBJECT_H
#define OBJECT_H

/* The old home of the characters and NPCs: character.h and npc.h have them now. Kept while files still use its names. */
#include "npc.h"

#define DrawObjFull Character

#endif

#endif
