/* FILE 2 ONLY | include > follow_attach_node_f2.h */
#ifndef FOLLOW_ATTACH_NODE_F2_H
#define FOLLOW_ATTACH_NODE_F2_H

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "row_views_f2.h"

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *bones[0x80];
} BonesView;

/* Two bone numbers, copied as one value. */
typedef struct {
    s32 b[4];
} PairBones __attribute__((aligned(16)));

/* Where a tentacle holds on: the bone and how far from it. */
typedef struct {
    s32 bone;
    Vec3 offset;
} AttachPlace;

/* A tentacle's tip or its target. */
typedef struct {
    u8 unk0[3];
    s8 kind;            /* 0x03 */
    u8 unk4[0x20];
    struct TipActor *target;/* 0x24 */
    u8 unk28[0xC];
    BonesOfModel *model;/* 0x34 */
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0x26];
    f32 size;           /* 0xBC */
    u8 unkC0[0xC64];
    u8 player;          /* 0xD24 */
    u8 node;            /* 0xD25 */
} TipActor;

extern f32 D_0024928C;
extern PairBones gTentaclePairBones;
extern AttachPlace gTentacleAttachNodes[];

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 flArcTan2(f32 y, f32 x);
void func_003404F0();
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);

s32 TentacleTip_FollowAttachNode(TipActor *t);

#endif
