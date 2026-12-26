#ifdef UPSTREAM_F2_PORT
/* Declarations shared by library code whose maker is not known.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef PES6_DISC_CLOCK_H
#define PES6_DISC_CLOCK_H

#include "http/types_5.h"

typedef struct {
    u8 status, second, minute, hour, reserved, day, month, year;
} Ps2DiscClock;
extern s32 func_00114E20(void *clock);

#endif

#else
#ifndef PES6_DISC_CLOCK_H
#define PES6_DISC_CLOCK_H

#include "http/types_5.h"

typedef struct {
    u8 status, second, minute, hour, reserved, day, month, year;
} Ps2DiscClock;
extern s32 func_00114E20(void *clock);

#endif

#endif
