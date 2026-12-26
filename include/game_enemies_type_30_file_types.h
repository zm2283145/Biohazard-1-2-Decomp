/* BOTH GAMES | include > game_enemies_type_30_file_types.h */
#ifndef GAME_ENEMIES_TYPE_30_FILE_TYPES_H
#define GAME_ENEMIES_TYPE_30_FILE_TYPES_H

#include "common.h"

/* Four signed step ids picked at random. */
typedef struct SignedBytes4 {
    s8 v[4];
} SignedBytes4;

/* Four floats copied as one value. */
typedef struct {
    f32 v[4];
} SetupVec4f;

typedef struct {
    s8 v[4];
} Bytes4;

#endif
