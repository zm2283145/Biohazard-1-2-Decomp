/* BOTH GAMES | include > game_enemies_dog_file_types.h */
#ifndef GAME_ENEMIES_DOG_FILE_TYPES_H
#define GAME_ENEMIES_DOG_FILE_TYPES_H

#include "common.h"

typedef struct {
    f32 v[4];
} DogScaleRow;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} DogSpeedRow;

/* A relocation record: a heading and a position in whole units. */
typedef struct RelocDesc {
    u8 pad0[2];
    u16 yaw; /* 0x02 */
    s32 x; /* 0x04 */
    s32 y; /* 0x08 */
    s32 z; /* 0x0C */
} RelocDesc;

#endif
