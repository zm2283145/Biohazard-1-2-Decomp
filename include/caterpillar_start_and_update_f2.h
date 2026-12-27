/* FILE 2 ONLY | include > caterpillar_start_and_update_f2.h */
#ifndef CATERPILLAR_START_AND_UPDATE_F2_H
#define CATERPILLAR_START_AND_UPDATE_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "caterpillar_long_crawl_f2.h"

/* The two nav nodes of a room that it uses. */
typedef struct {
    u8 v;
    u8 w;
} RoomNodes;

/* How far a part gives way to a hit, and in how many frames it comes back. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 z;              /* 0x02 */
    s16 frames;         /* 0x04 */
} PartPush;

/* The caterpillar, as far as the part of its body that gives way to a hit. */
typedef struct {
    u8 unk0[0xD04];
    s16 turn[4];        /* 0xD04 */
    s16 step[4];        /* 0xD0C */
    u8 how;             /* 0xD14 */
    u8 part;            /* 0xD15 */
    u8 wait;            /* 0xD16 */
    u8 unkD17[0xD8A - 0xD17];
    s8 done;            /* 0xD8A */
} PartTurner;

extern u8 gCaterpillarIsSliding;
extern s16 D_24B200;
extern s32 D_249FA0[];
extern s32 D_249FA8[];
extern FourFloats **D_007350C4[];
extern RoomNodes D_0073C750[];
extern u8 D_0073C751[][2];
extern void (*D_0073C5D0[])();
extern DrawObjFull gPlayers[];
extern PartPush D_0073C680[];
extern s16 D_0073C682[][3];
extern s16 D_0073C684[][3];

u8 Enemy_FindFirstPlayerInPlay();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 Thing_GetPlayerDistance();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
s32 Caterpillar_IsInPlay();
s32 Caterpillar_TakeHitF2();
void Enemy_DecayKnockDown();
void Actor_MoveByMotionStep();
void Char_RotatedDisplacement();
void request_spatial_actor_sound_bank12();
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate();
void Caterpillar_SpawnEffectWhenWeak();
void Caterpillar_TurnHeadToTarget();
void enqueue_work_pointer_with_tags2_7();
void Caterpillar_TiltToFloor(Thing *, s32, s16, f32, f32);
void Caterpillar_UpdateBodyTwist();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(DrawObjFull *o, u8 k, s16 *r);
void flmatInvert();
void flvecApplyMat33(void *out, const void *v, const void *m);

void Caterpillar_InitF2(ActorF2 *o);
void Caterpillar_UpdateF2(ActorF2 *o);
void Caterpillar_TurnHitPart(ActorF2 *o);

#endif
