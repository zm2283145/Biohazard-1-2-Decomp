#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > gamecond.h */
#ifndef GAMECOND_H
#define GAMECOND_H

#include "common.h"

/* A script condition record as File 2 lays it out: tests a value against the game state and passes when it is equal, or
   when it differs if `invert` is set. */
typedef struct CondRecord {
    u8 pad0;
    u8 invert; /* 0x01 */
    u8 pad2[2];
    s32 value; /* 0x04 */
} CondRecord;

/* The condition records whose value is 16 bits at 0x02 and whose test is 32 bits at 0x04 (zero: differs). */
typedef struct CondRecordW {
    u8 pad0[2];
    u16 value; /* 0x02 */
    s32 equal; /* 0x04 */
} CondRecordW;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > gamecond.h */
#ifndef GAMECOND_H
#define GAMECOND_H

#include "common.h"

/* A script condition record as File 2 lays it out: tests a value against the game state and passes when it is equal, or
   when it differs if `invert` is set. */
typedef struct CondRecord {
    u8 pad0;
    u8 invert; /* 0x01 */
    u8 pad2[2];
    s32 value; /* 0x04 */
} CondRecord;

/* The condition records whose value is 16 bits at 0x02 and whose test is 32 bits at 0x04 (zero: differs). */
typedef struct CondRecordW {
    u8 pad0[2];
    u16 value; /* 0x02 */
    s32 equal; /* 0x04 */
} CondRecordW;

#endif

#else
#ifndef GAMECOND_H
#define GAMECOND_H

#include "common.h"

/* A script condition record as File 2 lays it out: tests a value against the game state and passes when it is equal, or
   when it differs if `invert` is set. */
typedef struct CondRecord {
    u8 pad0;
    u8 invert; /* 0x01 */
    u8 pad2[2];
    s32 value; /* 0x04 */
} CondRecord;

/* The condition records whose value is 16 bits at 0x02 and whose test is 32 bits at 0x04 (zero: differs). */
typedef struct CondRecordW {
    u8 pad0[2];
    u16 value; /* 0x02 */
    s32 equal; /* 0x04 */
} CondRecordW;

#endif

#endif
