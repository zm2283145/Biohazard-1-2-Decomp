/* BOTH GAMES | include > game_sound_file_types.h */
#ifndef GAME_SOUND_FILE_TYPES_H
#define GAME_SOUND_FILE_TYPES_H

#include "common.h"

/* A key of a drop: the height it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} DropKey;

#endif
