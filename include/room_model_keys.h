#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > room_model_keys.h */
#ifndef ROOM_MODEL_KEYS_H
#define ROOM_MODEL_KEYS_H

#include "common.h"

/* The room model tasks interpolate between adjacent offsets. A negative
   frame after the final key ends the movement. */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

#ifndef VERSION_F2
extern MoveKey *D_0023B320[2];
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > room_model_keys.h */
#ifndef ROOM_MODEL_KEYS_H
#define ROOM_MODEL_KEYS_H

#include "common.h"

/* The room model tasks interpolate between adjacent offsets. A negative
   frame after the final key ends the movement. */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

#ifndef VERSION_F2
extern MoveKey *D_0023B320[2];
#endif

#endif

#else
#ifndef ROOM_MODEL_KEYS_H
#define ROOM_MODEL_KEYS_H

#include "common.h"

/* The room model tasks interpolate between adjacent offsets. A negative
   frame after the final key ends the movement. */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

#ifndef VERSION_F2
extern MoveKey *D_0023B320[2];
#endif

#endif

#endif
