/* FILE 2 ONLY | include > crow_flight_steps_f2.h */
#ifndef CROW_FLIGHT_STEPS_F2_H
#define CROW_FLIGHT_STEPS_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"

/* A place of the room, as far as its height. */
typedef struct {
    f32 unk0;
    f32 height;
} PerchHeight;

/* A crow, as far as its flight. */
typedef struct {
    u8 unk0[0xD28];
    f32 floorY;         /* 0xD28 */
    u8 unkD2C[4];
    f32 home[3];        /* 0xD30 */
    s16 turnWait;       /* 0xD3C */
    u8 unkD3E;
    u8 lost;            /* 0xD3F */
} CrowFlight;

extern u8 gFrameStep;
extern PerchHeight D_00475078[];

s8 flGetHierarchySI(const f32 *pos, s8 group);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 Thing_PickTarget();
void Enemy_SetMotion(Thing *, s32, f32);
void activate_actor_animation_track_banks();
u16 random_number(s32 n);
void request_spatial_actor_sound_bank12();
void Actor_ApplyRootMotion();
s32 Actor_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50();
f32 Math_SafeSqrt(f32 x);
s16 S16_ClampAbs(s16 v, s16 lim);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Crow_SpawnFeatherBurst();
void func_006F6F10();
void Enemy_EnterActionStep();
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);

void Crow_StepFlyAtTarget(ActorF2 *o);
void Crow_StepFlyRoute(ActorF2 *o);

#endif
