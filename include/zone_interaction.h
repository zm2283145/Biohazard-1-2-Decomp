#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > zone_interaction.h */
#ifndef ZONE_INTERACTION_H
#define ZONE_INTERACTION_H

#include "common.h"
#include "job.h"

/* A kind 4 zone starts the interaction job with this command in args[1].
   When mode2 is 2, id2 is the player flag to clear at the end. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    void *actor;            /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;

/* The condition record of a script check: which test to run, and its two arguments. */
typedef struct {
    u8 pad0[0x10];
    s32 mode;           /* 0x10 */
    s32 value;          /* 0x14 */
    s32 expect;         /* 0x18 */
} CheckRec;

extern void (*gZoneInteractionJob[])(Job *j);
extern void (*gZoneKind3Jobs[])(Job *j); /* File 1: the jobs a command of kind 3 starts (game_ptr_tables_f1.c) */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > zone_interaction.h */
#ifndef ZONE_INTERACTION_H
#define ZONE_INTERACTION_H

#include "common.h"
#include "job.h"

/* A kind 4 zone starts the interaction job with this command in args[1].
   When mode2 is 2, id2 is the player flag to clear at the end. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    void *actor;            /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;

/* The condition record of a script check: which test to run, and its two arguments. */
typedef struct {
    u8 pad0[0x10];
    s32 mode;           /* 0x10 */
    s32 value;          /* 0x14 */
    s32 expect;         /* 0x18 */
} CheckRec;

extern void (*gZoneInteractionJob[])(Job *j);
extern void (*gZoneKind3Jobs[])(Job *j); /* File 1: the jobs a command of kind 3 starts (game_ptr_tables_f1.c) */

#endif

#else
/* BOTH GAMES | include > zone_interaction.h */
#ifndef ZONE_INTERACTION_H
#define ZONE_INTERACTION_H

#include "common.h"
#include "job.h"

/* A kind 4 zone starts the interaction job with this command in args[1].
   When mode2 is 2, id2 is the player flag to clear at the end. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    void *actor;            /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;

/* The condition record of a script check: which test to run, and its two arguments. */
typedef struct {
    u8 pad0[0x10];
    s32 mode;           /* 0x10 */
    s32 value;          /* 0x14 */
    s32 expect;         /* 0x18 */
} CheckRec;

extern void (*gZoneInteractionJob[])(Job *j);
#ifdef VERSION_F2
extern void (*D_00718810[])(Job *j);
#else
extern void (*D_006D67B0[])(Job *j);
#endif /* File 1: the jobs a command of kind 3 starts (game_ptr_tables_f1.c) */

#endif

#endif
