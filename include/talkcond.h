#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > talkcond.h */
#ifndef TALKCOND_H
#define TALKCOND_H

#include "common.h"

/* A talk condition: its kind (TalkCond_Check), whether it's negated, and a value. */
typedef struct {
    u8 kind;
    u8 not;             /* 0x1: (or the comparison) */
    u16 arg;            /* 0x2 */
    s32 val;            /* 0x4 */
} TalkCond;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > talkcond.h */
#ifndef TALKCOND_H
#define TALKCOND_H

#include "common.h"

/* A talk condition: its kind (TalkCond_Check), whether it's negated, and a value. */
typedef struct {
    u8 kind;
    u8 not;             /* 0x1: (or the comparison) */
    u16 arg;            /* 0x2 */
    s32 val;            /* 0x4 */
} TalkCond;

#endif

#else
#ifndef TALKCOND_H
#define TALKCOND_H

#include "common.h"

/* A talk condition: its kind (TalkCond_Check), whether it's negated, and a value. */
typedef struct {
    u8 kind;
    u8 not;             /* 0x1: (or the comparison) */
    u16 arg;            /* 0x2 */
    s32 val;            /* 0x4 */
} TalkCond;

#endif

#endif
