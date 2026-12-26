/* FILE 2 ONLY | include > enemy_apply_packed_state_f2.h */
#ifndef ENEMY_APPLY_PACKED_STATE_F2_H
#define ENEMY_APPLY_PACKED_STATE_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"

/* All that is sent about an enemy set. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer[2];       /* 0x04 */
    s16 heading;        /* 0x08 */
    s16 hp;             /* 0x0A */
    u8 ownerIndex;      /* 0x0C */
    u8 hitterIndex;     /* 0x0D */
    u8 bits[0xB];       /* 0x0E */
    u8 unk19;
    u8 flags;           /* 0x1A */
} SetStateMsg;

/* An enemy set, as far as what is sent about it. */
typedef struct {
    u8 unk0[0xC];
    s32 heading;        /* 0x0C */
    s32 x;              /* 0x10 */
    s32 y;              /* 0x14 */
    s32 z;              /* 0x18 */
    s16 hp;             /* 0x1C */
    u8 unk1E[0x27];
    u8 flags;           /* 0x45 */
} SetState;

/* An enemy, as far as what is sent about it. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    s16 timer[2];       /* 0x0C */
    u8 unk10[0x28];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[3];         /* 0x90 */
} StateActor;

Thing *Enemy_FindActiveOfSet();
s32 Enemy_FollowPendingTargetF2();
void *Enemy_FindAttacker();
u8 *read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end);
u8 *decode_int_xyz(s32 *out, u8 *p, s8 bit, s8 *end);
void create_three_model_works();

ActorF2 *Enemy_ApplySetMessage(SetState *set, SetStateMsg *msg);

typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer[2];       /* 0x04 */
    s16 yaw;            /* 0x08 */
    s16 hp;             /* 0x0A */
    u8 hitter;          /* 0x0C */
    u8 where;           /* 0x0D */
    u8 packed[11];      /* 0x0E */
    u8 unk19;
    u8 unk1A;
} HitPlaceMsg;

typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer[2];       /* 0x04 */
    s16 unk8;
    s16 hp;             /* 0x0A */
    u8 where;           /* 0x0C */
    u8 hitter;          /* 0x0D */
    u8 packed[11];      /* 0x0E */
    u8 unk19;
    u8 unk1A;
} HitStepMsg;

ActorF2 *Enemy_ApplyHitPlaceMsg2(NetRecord *rec, HitPlaceMsg *msg);
ActorF2 *Enemy_ApplyHitPlaceMsg3(NetRecord *rec, HitPlaceMsg *msg);
ActorF2 *Enemy_ApplyHitStepMsg45(NetRecord *rec, HitStepMsg *msg);

#endif
