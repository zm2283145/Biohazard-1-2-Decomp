#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_motion.h */
#ifndef ENEMY_MOTION_H
#define ENEMY_MOTION_H

#include "common.h"

/* Short form of an enemy motion. All unmarked layers use the same frame.
   Some callers address the frame directly and step three shorts per motion. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* Each enemy type uses one of the 6, 8 or 12 byte motion formats. */
extern void *gEnemyMotionTables[];

/* Motion tables whose individual entries are still unknown. */
#ifdef VERSION_F2
extern u32 D_0071D0A0[];
extern u32 D_00750970[];
#else
extern u32 D_006DB280[];
#endif

#endif

#else
#ifndef ENEMY_MOTION_H
#define ENEMY_MOTION_H

#include "common.h"

/* Short form of an enemy motion. All unmarked layers use the same frame.
   Some callers address the frame directly and step three shorts per motion. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* Each enemy type uses one of the 6, 8 or 12 byte motion formats. */
extern void *gEnemyMotionTables[];

/* Motion tables whose individual entries are still unknown. */
#ifdef VERSION_F2
extern u32 D_0071D0A0[];
extern u32 D_00750970[];
#else
extern u32 D_006DB280[];
#endif

#endif

#endif
