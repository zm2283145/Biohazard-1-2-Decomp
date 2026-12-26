#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_place_hanging_ends_f2.h */
#ifndef CHAR_PLACE_HANGING_ENDS_F2_H
#define CHAR_PLACE_HANGING_ENDS_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "capsule_info.h"

typedef struct {
    f32 rot[3][4];
    Vec3 pos;
} HangingEndBone;

typedef struct {
    u8 unk0[0x820];
    HangingEndBone *parts[21];
} HangingEndsModel;

typedef struct {
    s8 root[4];
    s8 tip[4];
} HangBones;

extern HangBones D_249BD8;
extern HangBones D_249BE0;
extern Vec3 D_0071D5F0[];

void hit_cap_pk(Capsule *c, CapsuleInfo *out);
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r);

void Char_PlaceFourHangingEnds(ActorF2 *o);

#endif
#endif
