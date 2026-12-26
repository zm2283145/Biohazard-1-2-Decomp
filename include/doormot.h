#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > doormot.h */
#ifndef DOORMOT_H
#define DOORMOT_H

#include "common.h"

/* One door's opening motion (D_006E78F0, by DrawObjFull.unkAB9). */
typedef struct {
    s16 motion;         /* 0x0 */
    s16 unk2;
    f32 frame[2];       /* 0x4: when it's through (own, shared motions) */
    f32 open;           /* 0xC: the frame the door opens */
} DoorMot;

extern DoorMot D_006E78F0[];

#endif

#else
#ifndef DOORMOT_H
#define DOORMOT_H

#include "common.h"

/* One door's opening motion (D_006E78F0, by DrawObjFull.unkAB9). */
typedef struct {
    s16 motion;         /* 0x0 */
    s16 unk2;
    f32 frame[2];       /* 0x4: when it's through (own, shared motions) */
    f32 open;           /* 0xC: the frame the door opens */
} DoorMot;

extern DoorMot D_006E78F0[];

#endif

#endif
