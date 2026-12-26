#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > gamma_hunter_motion_sounds.h */
#ifndef GAMMA_HUNTER_MOTION_SOUNDS_H
#define GAMMA_HUNTER_MOTION_SOUNDS_H

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#ifdef VERSION_F2
#include "actord.h"
#endif

/* A sound for a motion: on the ground, and in water. */
typedef struct {
    s32 id[2];
} FloorSounds;

extern FloorSounds gGammaHunterStepSounds;
extern FloorSounds gGammaHunterStepSoundsB;
extern FloorSounds gGammaHunterStepSoundsC;
extern FloorSounds gGammaHunterFallSounds;
extern FloorSounds gGammaHunterCrySounds;

void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
#ifdef VERSION_F2
void Actor_StartBoneEffectOnFrame(s32 frame, ActorD *a, f32 speed);
#endif

#endif

#else
/* BOTH GAMES | include > gamma_hunter_motion_sounds.h */
#ifndef GAMMA_HUNTER_MOTION_SOUNDS_H
#define GAMMA_HUNTER_MOTION_SOUNDS_H

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#ifdef VERSION_F2
#include "actord.h"
#endif

/* A sound for a motion: on the ground, and in water. */
typedef struct {
    s32 id[2];
} FloorSounds;

extern FloorSounds VER_LABEL(D_0023AB78, D_249B68);
extern FloorSounds VER_LABEL(D_0023AB80, D_249B70);
extern FloorSounds VER_LABEL(D_0023AB88, D_249B78);
extern FloorSounds VER_LABEL(D_0023AB90, D_249B80);
extern FloorSounds VER_LABEL(D_0023AB98, D_249B88);

void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
#ifdef VERSION_F2
void Actor_StartBoneEffectOnFrame(s32 frame, ActorD *a, f32 speed);
#endif

#endif

#endif
