#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_enemies_alpha_hunter_file_types.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_FILE_TYPES_H
#define GAME_ENEMIES_ALPHA_HUNTER_FILE_TYPES_H

#include "common.h"
#include "thing.h"

/* Where an alpha hunter reads its posture quaternion from (gHunterPoseSources). */
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} HunterPoseSource;

/* The hunter's work block: how its body aims at its target. */
typedef struct {
    u8 unk0[0x40];
    u8 unk40;           /* 0x40 */
    u8 unk41[0x44 - 0x41];
    s16 unk44;          /* 0x44 */
    s16 unk46[3];       /* 0x46 */
    s16 unk4C[6];       /* 0x4C */
} WorkC;

/* The speeds of a walk. */
typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} AlphaSpeedRow;

#endif
#else
/* BOTH GAMES | include > game_enemies_alpha_hunter_file_types.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_FILE_TYPES_H
#define GAME_ENEMIES_ALPHA_HUNTER_FILE_TYPES_H

#include "common.h"
#include "thing.h"

/* Where an alpha hunter reads its posture quaternion from (gHunterPoseSources). */
#ifndef HUNTER_POSE_SOURCE_DEFINED
#define HUNTER_POSE_SOURCE_DEFINED
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} HunterPoseSource;
#endif

/* The hunter's work block: how its body aims at its target. */
typedef struct {
    u8 unk0[0x40];
    u8 unk40;           /* 0x40 */
    u8 unk41[0x44 - 0x41];
    s16 unk44;          /* 0x44 */
    s16 unk46[3];       /* 0x46 */
    s16 unk4C[6];       /* 0x4C */
} WorkC;

/* The speeds of a walk. */
typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} AlphaSpeedRow;

#endif
#endif
