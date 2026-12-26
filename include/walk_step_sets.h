#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > walk_step_sets.h */
#ifndef WALK_STEP_SETS_H
#define WALK_STEP_SETS_H

#include "common.h"
#include "ver.h"

/* Action 1's step tables: the act[1] values a character's walking, running, backing away and turning checks start,
   one set per kind of floor ([0] ordinary floors, [1] kind 3). Entry 1 and 2 turn left and right; 3 goes forward; 4 and
   5 turn on the spot (or walking: 8 and 4); 6 runs; 9 backs away (5 while aiming); 7, 8, 10, 11, 13 and 14 turn in the
   other motions. File 1 has 16 entries per set, File 2 has 12. */
typedef struct {
#ifdef VERSION_F2
    u16 s[12];
#else
    u16 s[16];
#endif
} StepSet;
extern StepSet gWalkStepSets[];

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > walk_step_sets.h */
#ifndef WALK_STEP_SETS_H
#define WALK_STEP_SETS_H

#include "common.h"
#include "ver.h"

/* Action 1's step tables: the act[1] values a character's walking, running, backing away and turning checks start,
   one set per kind of floor ([0] ordinary floors, [1] kind 3). Entry 1 and 2 turn left and right; 3 goes forward; 4 and
   5 turn on the spot (or walking: 8 and 4); 6 runs; 9 backs away (5 while aiming); 7, 8, 10, 11, 13 and 14 turn in the
   other motions. File 1 has 16 entries per set, File 2 has 12. */
typedef struct {
#ifdef VERSION_F2
    u16 s[12];
#else
    u16 s[16];
#endif
} StepSet;
extern StepSet gWalkStepSets[];

#endif

#else
#ifndef WALK_STEP_SETS_H
#define WALK_STEP_SETS_H

#include "common.h"
#include "ver.h"

/* Action 1's step tables: the act[1] values a character's walking, running, backing away and turning checks start,
   one set per kind of floor ([0] ordinary floors, [1] kind 3). Entry 1 and 2 turn left and right; 3 goes forward; 4 and
   5 turn on the spot (or walking: 8 and 4); 6 runs; 9 backs away (5 while aiming); 7, 8, 10, 11, 13 and 14 turn in the
   other motions. File 1 has 16 entries per set, File 2 has 12. */
typedef struct {
#ifdef VERSION_F2
    u16 s[12];
#else
    u16 s[16];
#endif
} StepSet;
extern StepSet gWalkStepSets[];

#endif

#endif
