/* BOTH GAMES | include > game_enemies_scissortail_file_types.h */
#ifndef GAME_ENEMIES_SCISSORTAIL_FILE_TYPES_H
#define GAME_ENEMIES_SCISSORTAIL_FILE_TYPES_H

#include "common.h"

/* An enemy's animation speeds by its unkBA1 (a row). */
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} ChaseSpeedRow;

/* Where an enemy comes back into a room, from the room's respawn points (.epp). */
typedef struct {
    u8 kind;
    u8 pad1;
    u16 yaw;
    s32 pos[3];
} RelocDescriptor;

#endif
