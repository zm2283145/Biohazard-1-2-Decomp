#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > motion_ref.h */
#ifndef MOTION_REF_H
#define MOTION_REF_H

#include "common.h"

/* Char_UnpackMotionRef reads the set from the high nibble of v[0]'s low
   byte and the two frame numbers from the low 12 bits of v[2] and v[3]. */
typedef struct {
    s16 v[4];
} MotRef;

/* A motion reference unpacked (Char_UnpackMotionRef). */
typedef struct {
    s8 set;             /* 0x0: which of the character's motion sets */
    u8 unk1;
    s8 unk2;            /* 0x2: (nonzero) Char_OrMotionTrackEvents */
    s8 unk3;            /* 0x3: its D_006E7C30 entry */
    s8 unk4;            /* 0x4: its D_006E7C50 entry (the move per frame) */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 pad7;
    s16 frame1;         /* 0x8: layer 1's (and 2-4's) motion */
    s16 frame0;         /* 0xA: layer 0's */
} MotInfo;              /* 0xC */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > motion_ref.h */
#ifndef MOTION_REF_H
#define MOTION_REF_H

#include "common.h"

/* Char_UnpackMotionRef reads the set from the high nibble of v[0]'s low
   byte and the two frame numbers from the low 12 bits of v[2] and v[3]. */
typedef struct {
    s16 v[4];
} MotRef;

/* A motion reference unpacked (Char_UnpackMotionRef). */
typedef struct {
    s8 set;             /* 0x0: which of the character's motion sets */
    u8 unk1;
    s8 unk2;            /* 0x2: (nonzero) Char_OrMotionTrackEvents */
    s8 unk3;            /* 0x3: its D_006E7C30 entry */
    s8 unk4;            /* 0x4: its D_006E7C50 entry (the move per frame) */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 pad7;
    s16 frame1;         /* 0x8: layer 1's (and 2-4's) motion */
    s16 frame0;         /* 0xA: layer 0's */
} MotInfo;              /* 0xC */

#endif

#else
#ifndef MOTION_REF_H
#define MOTION_REF_H

#include "common.h"

/* Char_UnpackMotionRef reads the set from the high nibble of v[0]'s low
   byte and the two frame numbers from the low 12 bits of v[2] and v[3]. */
typedef struct {
    s16 v[4];
} MotRef;

#endif

#endif
