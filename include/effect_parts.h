#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > effect_parts.h */
#ifndef EFFECT_PARTS_H
#define EFFECT_PARTS_H

/* Effects and weapon motion tracks: sampling piece channels, child part tracks, facing parts, water splashes, and
   weapon motion sets. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "gamedecl.h"

typedef struct LightKey LightKey;
typedef struct PieceOwner PieceOwner;
typedef struct PieceState PieceState;
typedef struct EffectPart EffectPart;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} PieceAngles;

typedef struct {
    s32 keys;
    s16 count;
    s16 type;
} PieceTrackChan;

typedef struct {
    u8 pad0[4];
    u32 count;
    s32 channel[1];
} PieceChanList;

typedef struct {
    u8 pad0[0x808];
    u8 *lists;
    u8 pad80C[0x1024 - 0x80C];
    s16 table[16][16];
} PieceTrackSetA;

typedef struct {
    u8 pad0[4];
    s32 channelBase;
} PieceTrackSetB;

typedef struct {
    u8 pad0[0x18];
    PieceTrackSetA *a;
    PieceTrackSetB *b;
} PieceTrackSets;

typedef struct {
    u8 pad0[1];
    u8 row;
    u16 block;
    u8 pad4[0x50 - 4];
    f32 scale[1];
} PieceScalePart;

typedef struct {
    u8 pad0[0x34];
    s16 yaw;
} ChildPartYaw;

typedef struct {
    u8 pad0[1];
    u8 row;
    u16 block;
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 clearA;
    s32 clearB;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
    u8 pad44[0x50 - 0x44];
    f32 chan[1];
} ChildTrackPart;

extern Vec3 D_006DE5B0;
extern f32 D_00239D30;
extern u8 D_00713FC0[][0x800];

f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n);
void Effect_ReleaseParts(Obj250L *p);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
void Effect_SamplePartChannel11(PieceOwner *e, PieceState *part, f32 s);
void Effect_PushPartTowardCamera(Obj250L *o, EffectPart *part, f32 s);
void Vec3_RotateAroundY(f32 *v, s32 angle);
void Effect_GetSpawnPoint(f32 *out, Character *actor, s32 node, f32 x, f32 z);
void request_bank2_sound_remapped(f32 *pos, s32 id);

void Eff_SamplePieceChannels(Obj250L *e, PieceScalePart *st);
void Eff_StepFacingParts(Obj250L *e);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Eff_QueueParts(Obj250L *o);
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > effect_parts.h */
#ifndef EFFECT_PARTS_H
#define EFFECT_PARTS_H

/* Effects and weapon motion tracks: sampling piece channels, child part tracks, facing parts, water splashes, and
   weapon motion sets. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "gamedecl.h"

typedef struct LightKey LightKey;
typedef struct PieceOwner PieceOwner;
typedef struct PieceState PieceState;
typedef struct EffectPart EffectPart;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} PieceAngles;

typedef struct {
    s32 keys;
    s16 count;
    s16 type;
} PieceTrackChan;

typedef struct {
    u8 pad0[4];
    u32 count;
    s32 channel[1];
} PieceChanList;

typedef struct {
    u8 pad0[0x808];
    u8 *lists;
    u8 pad80C[0x1024 - 0x80C];
    s16 table[16][16];
} PieceTrackSetA;

typedef struct {
    u8 pad0[4];
    s32 channelBase;
} PieceTrackSetB;

typedef struct {
    u8 pad0[0x18];
    PieceTrackSetA *a;
    PieceTrackSetB *b;
} PieceTrackSets;

typedef struct {
    u8 pad0[1];
    u8 row;
    u16 block;
    u8 pad4[0x50 - 4];
    f32 scale[1];
} PieceScalePart;

typedef struct {
    u8 pad0[0x34];
    s16 yaw;
} ChildPartYaw;

typedef struct {
    u8 pad0[1];
    u8 row;
    u16 block;
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 clearA;
    s32 clearB;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
    u8 pad44[0x50 - 0x44];
    f32 chan[1];
} ChildTrackPart;

extern Vec3 D_006DE5B0;
extern f32 D_00239D30;
extern u8 D_00713FC0[][0x800];

f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n);
void Effect_ReleaseParts(Obj250L *p);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
void Effect_SamplePartChannel11(PieceOwner *e, PieceState *part, f32 s);
void Effect_PushPartTowardCamera(Obj250L *o, EffectPart *part, f32 s);
void Vec3_RotateAroundY(f32 *v, s32 angle);
void Effect_GetSpawnPoint(f32 *out, Character *actor, s32 node, f32 x, f32 z);
void request_bank2_sound_remapped(f32 *pos, s32 id);

void Eff_SamplePieceChannels(Obj250L *e, PieceScalePart *st);
void Eff_StepFacingParts(Obj250L *e);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Eff_QueueParts(Obj250L *o);
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which);

#endif

#else
#ifndef EFFECT_PARTS_H
#define EFFECT_PARTS_H

/* Effects and weapon motion tracks: sampling piece channels, child part tracks, facing parts, water splashes, and
   weapon motion sets. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "gamedecl.h"

typedef struct LightKey LightKey;
typedef struct PieceOwner PieceOwner;
typedef struct PieceState PieceState;
typedef struct EffectPart EffectPart;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} PieceAngles;

typedef struct {
    s32 keys;
    s16 count;
    s16 type;
} PieceTrackChan;

typedef struct {
    u8 pad0[4];
    u32 count;
    s32 channel[1];
} PieceChanList;

typedef struct {
    u8 pad0[0x808];
    u8 *lists;
    u8 pad80C[0x1024 - 0x80C];
    s16 table[16][16];
} PieceTrackSetA;

typedef struct {
    u8 pad0[4];
    s32 channelBase;
} PieceTrackSetB;

typedef struct {
    u8 pad0[0x18];
    PieceTrackSetA *a;
    PieceTrackSetB *b;
} PieceTrackSets;

typedef struct {
    u8 pad0[1];
    u8 row;
    u16 block;
    u8 pad4[0x50 - 4];
    f32 scale[1];
} PieceScalePart;

typedef struct {
    u8 pad0[0x34];
    s16 yaw;
} ChildPartYaw;

typedef struct {
    u8 pad0[1];
    u8 row;
    u16 block;
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 clearA;
    s32 clearB;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
    u8 pad44[0x50 - 0x44];
    f32 chan[1];
} ChildTrackPart;

extern Vec3 D_006DE5B0;
extern f32 D_00239D30;
extern u8 D_00713FC0[][0x800];

f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n);
void Effect_ReleaseParts(Obj250L *p);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
void Effect_SamplePartChannel11(PieceOwner *e, PieceState *part, f32 s);
void Effect_PushPartTowardCamera(Obj250L *o, EffectPart *part, f32 s);
void Vec3_RotateAroundY(f32 *v, s32 angle);
void Effect_GetSpawnPoint(f32 *out, Character *actor, s32 node, f32 x, f32 z);
void request_bank2_sound_remapped(f32 *pos, s32 id);

void Eff_SamplePieceChannels(Obj250L *e, PieceScalePart *st);
void Eff_StepFacingParts(Obj250L *e);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Eff_QueueParts(Obj250L *o);
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which);

#endif

#endif
