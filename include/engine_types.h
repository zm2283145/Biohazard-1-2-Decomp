/* BOTH GAMES | include > engine_types.h */
#ifndef ENGINE_TYPES_H
#define ENGINE_TYPES_H

#include "common.h"
#include "sprite2d.h"

typedef struct {
    u8 mode;            /* 0x00: 0 idle, 1 level rising to 1, 2 level falling to 0, 99 (LEVEL_FADE_DONE) finished */
    s32 wait;           /* 0x04: 0 nothing to draw, 1 and 2 fading, 99 (LEVEL_FADE_DONE) finished */
    u32 color;          /* 0x08 */
    f32 level;          /* 0x0C */
    f32 step;           /* 0x10 */
    Rect2D rect;        /* 0x14: the screen; its colour is the fade's with the level as alpha */
} LevelFade;

#endif
