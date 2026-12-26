#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > motionm.h */
#ifndef MOTIONM_H
#define MOTIONM_H
#include "common.h"
#include "thing.h"

/* An actor as the File 2 motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x4 - 0x0];
    u8 unk4; /* 0x004 */
    u8 unk5; /* 0x005 */
    u8 pad6[0x8 - 0x6];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 unkA; /* 0x00A */
    u8 padB[0x38 - 0xB];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 unk92; /* 0x092 */
    u8 pad94[0xB8 - 0x94];
    f32 unkB8; /* 0x0B8 */
    u8 padBC[0x148 - 0xBC];
    u8 unk148; /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4]; /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520; /* 0x520 */
    u8 pad522[0x540 - 0x522];
    s16 unk540; /* 0x540 */
    u8 pad542[0xBBB - 0x542];
    u8 unkBBB; /* 0xBBB */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xBD2 - 0xBC0];
    u16 def; /* 0xBD2: its variant (Enemy.def) */
    u8 padBD4[0xC42 - 0xBD4];
    u8 unkC42; /* 0xC42 */
    u8 padC43[0xCE9 - 0xC43];
    u8 unkCE9; /* 0xCE9 */
} MotionActor;

void Enemy_PlaySoundAtFrame(s32 key, void *t, s32 a, s32 b, f32 speed);
s32 Enemy_SetAttackAtFrame(s32 frame, void *t, s8 mode, s32 sound, f32 speed);
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, void *t, s32 sound, s32 vary, f32 speed);
void Enemy_PlayEitherSoundAtFrame(s32 frame, void *t, s32 sound2, s32 sound, s32 alt, f32 speed);

void Enemy_StartDoorModelAtFrame(s32 frame, void *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

void MotionActor_PlayFrameSounds(MotionActor *t, f32 speed);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > motionm.h */
#ifndef MOTIONM_H
#define MOTIONM_H
#include "common.h"
#include "thing.h"

/* An actor as the File 2 motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x4 - 0x0];
    u8 unk4; /* 0x004 */
    u8 unk5; /* 0x005 */
    u8 pad6[0x8 - 0x6];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 unkA; /* 0x00A */
    u8 padB[0x38 - 0xB];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 unk92; /* 0x092 */
    u8 pad94[0xB8 - 0x94];
    f32 unkB8; /* 0x0B8 */
    u8 padBC[0x148 - 0xBC];
    u8 unk148; /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4]; /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520; /* 0x520 */
    u8 pad522[0x540 - 0x522];
    s16 unk540; /* 0x540 */
    u8 pad542[0xBBB - 0x542];
    u8 unkBBB; /* 0xBBB */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xBD2 - 0xBC0];
    u16 def; /* 0xBD2: its variant (Enemy.def) */
    u8 padBD4[0xC42 - 0xBD4];
    u8 unkC42; /* 0xC42 */
    u8 padC43[0xCE9 - 0xC43];
    u8 unkCE9; /* 0xCE9 */
} MotionActor;

void Enemy_PlaySoundAtFrame(s32 key, void *t, s32 a, s32 b, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, void *t, s8 mode, s32 sound, f32 speed);
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, void *t, s32 sound, s32 vary, f32 speed);
void Enemy_PlayEitherSoundAtFrame(s32 frame, void *t, s32 sound2, s32 sound, s32 alt, f32 speed);

void Enemy_SelectDoorModelAtFrame(s32 frame, void *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(MotionActor *t, f32 speed);

#endif

#else
#ifndef MOTIONM_H
#define MOTIONM_H
#include "common.h"
#include "thing.h"

/* An actor as the File 2 motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x4 - 0x0];
    u8 unk4; /* 0x004 */
    u8 unk5; /* 0x005 */
    u8 pad6[0x8 - 0x6];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 unkA; /* 0x00A */
    u8 padB[0x38 - 0xB];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 unk92; /* 0x092 */
    u8 pad94[0xB8 - 0x94];
    f32 unkB8; /* 0x0B8 */
    u8 padBC[0x148 - 0xBC];
    u8 unk148; /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4]; /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520; /* 0x520 */
    u8 pad522[0x540 - 0x522];
    s16 unk540; /* 0x540 */
    u8 pad542[0xBBB - 0x542];
    u8 unkBBB; /* 0xBBB */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xBD2 - 0xBC0];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xC42 - 0xBD4];
    u8 unkC42; /* 0xC42 */
    u8 padC43[0xCE9 - 0xC43];
    u8 unkCE9; /* 0xCE9 */
} MotionActor;

void Enemy_PlaySoundAtFrame(s32 key, void *t, s32 a, s32 b, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, void *t, s8 mode, s32 sound, f32 speed);
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, void *t, s32 sound, s32 vary, f32 speed);
void Enemy_PlayEitherSoundAtFrame(s32 frame, void *t, s32 sound2, s32 sound, s32 alt, f32 speed);

void Enemy_SelectDoorModelAtFrame(s32 frame, void *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(MotionActor *t, f32 speed);

#endif

#endif
