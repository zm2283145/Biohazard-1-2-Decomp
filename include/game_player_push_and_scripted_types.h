/* BOTH GAMES | include > game_player_push_and_scripted_types.h */
#ifndef GAME_PLAYER_PUSH_AND_SCRIPTED_TYPES_H
#define GAME_PLAYER_PUSH_AND_SCRIPTED_TYPES_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad00[0x1E8];
    f32 motionLength; /* 0x1E8: frames of the current motion */
} MotionLengthView;

#endif
