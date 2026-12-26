#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > g_mutant_health.h */
#ifndef G_MUTANT_HEALTH_H
#define G_MUTANT_HEALTH_H

#include "common.h"

/* Health percentage covered by each step and its chance to keep the pattern. */
typedef struct {
    s8 hit;
    u8 id;
} HpStep;
extern HpStep D_0023AD10[4];
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];

extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];

#endif

#else
#ifndef G_MUTANT_HEALTH_H
#define G_MUTANT_HEALTH_H

#include "common.h"

/* Health percentage covered by each step and its chance to keep the pattern. */
typedef struct {
    s8 hit;
    u8 id;
} HpStep;
extern HpStep D_0023AD10[4];
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];

extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];

#endif

#endif
