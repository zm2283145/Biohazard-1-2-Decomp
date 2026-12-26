#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > crowd_place.h */
#ifndef CROWD_PLACE_H
#define CROWD_PLACE_H

#include "common.h"

/* Where a figure stands and how it sways (the crowd), and where a hidden enemy comes back: four places in a row. */
typedef struct {
    f32 pos[3];             /* 0x00 */
    s16 amplitude;          /* 0x0C */
    u16 period;             /* 0x0E: in frames (0: it stands still) */
} CrowdPlace;

#ifdef VERSION_F2
extern CrowdPlace D_00725C00[][4];
#else
extern CrowdPlace D_006E3F30[][4];
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > crowd_place.h */
#ifndef CROWD_PLACE_H
#define CROWD_PLACE_H

#include "common.h"

/* Where a figure stands and how it sways (the crowd), and where a hidden enemy comes back: four places in a row. */
typedef struct {
    f32 pos[3];             /* 0x00 */
    s16 amplitude;          /* 0x0C */
    u16 period;             /* 0x0E: in frames (0: it stands still) */
} CrowdPlace;

#ifdef VERSION_F2
extern CrowdPlace D_00725C00[][4];
#else
extern CrowdPlace D_006E3F30[][4];
#endif

#endif

#else
#ifndef CROWD_PLACE_H
#define CROWD_PLACE_H

#include "common.h"

/* Where a figure stands and how it sways (the crowd), and where a hidden enemy comes back: four places in a row. */
typedef struct {
    f32 pos[3];             /* 0x00 */
    s16 amplitude;          /* 0x0C */
    u16 period;             /* 0x0E: in frames (0: it stands still) */
} CrowdPlace;

#ifdef VERSION_F2
extern CrowdPlace D_00725C00[][4];
#else
extern CrowdPlace D_006E3F30[][4];
#endif

#endif

#endif
