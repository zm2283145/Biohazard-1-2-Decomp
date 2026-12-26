/* FILE 2 ONLY | include > dog_fall_from_wall_f2.h */
#ifndef DOG_FALL_FROM_WALL_F2_H
#define DOG_FALL_FROM_WALL_F2_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "item.h"
#include "actord.h"
#include "vu0.h"
#include "enums/floor_kind.h"

/* A dog, as far as its fall. */
typedef struct {
    u8 pad0[0xC5C];     /* 0x00 */
    f32 lowestFloor;    /* 0xC5C */
    u8 padC60[0xD28 - 0xC60];/* 0xC60 */
    f32 fallStep;       /* 0xD28 */
} DogFall;

/* A model, as far as its bones. */
typedef struct { u8 pad0[0x820]; f32 (*bone[16])[4]; } DogModel;

extern void (*jtbl_0071C5C0[])();
extern Vec3 D_006DA978;
extern f32 D_0024928C;
extern u8 gFrameStep;
extern s32 D_00249CB0[];

s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartAction();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 Enemy_HasTouchedCharacter();
s32 Dog_IsPathBlockedF2(ActorD *a, f32 dist);
void *Char_Get(u8 type, u8 n);

void Dog_RunAttackActionF2(ActorF2 *t);
void Dog_LeapAndFallStepF2(ActorF2 *t);

#endif
