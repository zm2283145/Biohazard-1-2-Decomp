/* BOTH GAMES | include > game_enemies_zombie_file_types.h */
#ifndef GAME_ENEMIES_ZOMBIE_FILE_TYPES_H
#define GAME_ENEMIES_ZOMBIE_FILE_TYPES_H

#include "common.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ChaseActorSpeed;

/* A list of three ids. */
typedef struct {
    u16 v[3];
} IdList3;

typedef struct {
    f32 speed;
    u8 pad[8];
} PatrolActorSpeed;

typedef struct {
    u16 v[4];
} IdList4;

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} PlacedActorSpeed;

typedef struct {
    u8 v;
    u8 pad[0x5F];
} B60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} S60;

typedef struct {
    u16 v[2];
} IdList2;

typedef struct {
    f32 speed;
    f32 pad[2];
} StepsActorSpeed;

typedef struct {
    u16 v[3];
} List3;

#endif
