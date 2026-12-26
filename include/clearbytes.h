#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > clearbytes.h */
#ifndef CLEARBYTES_H
#define CLEARBYTES_H

#include "common.h"

/* Zeroes a buffer a byte at a time, skipping a null one.
   Both games. */
/* match: the count in its own local gives the original's registers. */
static inline void ClearBytes(void *dst, s32 n) {
    u8 *p = dst;
    s32 left = n;

    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--left != 0);
    }
}

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > clearbytes.h */
#ifndef CLEARBYTES_H
#define CLEARBYTES_H

#include "common.h"

/* Zeroes a buffer a byte at a time, skipping a null one.
   Both games. */
/* match: the count in its own local gives the original's registers. */
static inline void ClearBytes(void *dst, s32 n) {
    u8 *p = dst;
    s32 left = n;

    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--left != 0);
    }
}

#endif

#else
#ifndef CLEARBYTES_H
#define CLEARBYTES_H

#include "common.h"

/* Zeroes a buffer a byte at a time, skipping a null one.
   Both games. */
/* match: the count in its own local gives the original's registers. */
static inline void ClearBytes(void *dst, s32 n) {
    u8 *p = dst;
    s32 left = n;

    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--left != 0);
    }
}

#endif

#endif
