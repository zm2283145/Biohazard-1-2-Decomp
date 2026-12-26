#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > enemy_net_message_f1.h */
#ifndef ENEMY_NET_MESSAGE_F1_H
#define ENEMY_NET_MESSAGE_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "npc.h"

/* A message about an enemy, by bytes and by halfwords: its kind, its length, the sender and the enemy's set, then
   what the kind carries. */
typedef union {
    u8 b[0x60];
    s16 h[0x30];
} EnemyNetMsg;

/* The end of the record of an enemy that walks on walls: the way its floor faces. */
typedef struct {
    u8 unk0[0xD00];
    f32 way[3];         /* 0xD00 */
    u8 unkD0C[0xD16 - 0xD0C];
    s16 holdsTarget;    /* 0xD16: it has a player in its grip */
} EnemyWallPart;

/* The end of a zombie's record. */
typedef struct {
    u8 unk0[0xD3F];
    u8 hitByMessage;    /* 0xD3F: a message told of a hit */
    u8 unkD40[8];
    f32 placeBefore[3]; /* 0xD48 */
} EnemyZombiePart;

/* What a hit of a weapon does (0x20 bytes, the entries of the three effect tables). */
typedef struct {
    u8 unk0[4];
    u8 hitEffect;       /* 0x04 */
    u8 unk5;
    u8 hitStop;         /* 0x06: frames the hit holds the enemy */
    u8 unk7[0x12 - 7];
    u8 hitKind;         /* 0x12 */
    u8 unk13[4];
    u8 hitFlags;        /* 0x17 */
    u8 unk18[8];
} EnemyHitDef;

/* A place where an enemy comes back. */
typedef struct {
    u8 step;            /* 0x00: the step it starts with */
    u8 variant;         /* 0x01: goes to the set */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} EnemyReturnPlace;

typedef struct {
    f32 x, y, z;
} EnemyVec;

extern EnemyNetMsg gNetMsg;
extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[];
extern u8 D_006DC780[];
extern s32 D_0023A7F4[];
extern EnemyHitDef D_006E7C90[];
extern EnemyHitDef D_006E0750[];
extern EnemyHitDef D_006D6010[];
extern DrawObjFull gPlayers[];
extern Npc gNpcPool[];

u8 *append_low_order_integer_bits(s32 v, u8 *p, s8 bit, s8 n, s8 *end);
u8 *read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end);
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *decode_int_xyz(s32 *out, u8 *p, s8 bit, s8 *end);
void EnemySet_ClearFollowFlag(EnemySet *set);
void Enemy_PackInterestRows();
void Enemy_UnpackInterestRows();
Thing *Enemy_FindActiveOfSet(EnemySet *set);
void Enemy_SetTargetById(Thing *t, u8 who);
void *Enemy_FindAttacker(Thing *t);
void Nav_GetNodePos(f32 *out, s32 i);
s32 Enemy_CanActOnMessageClass(EnemySet *set, Thing *t, u8 cls);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void EnemySet_StartRandomTimer(u8 owner, u8 kind);
void Enemy_RunFlagAction(Thing *t, s32 flag);
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void create_three_model_works();
s32 resolve_interaction_pose_through_two_id_banks_candidate();
void Enemy_PickRoutePoint();
void flvecNormalize();

/* The enemy's record as one that walks on walls has it.
   File 1 only. */
#define WALL_PART(e) ((EnemyWallPart *)(e))

/* An enemy's four timers, by number.
   File 1 only. */
#define TIMERS(e) (&(e)->timer0)

#endif

#else
/* FILE 1 ONLY | include > enemy_net_message_f1.h */
#ifndef ENEMY_NET_MESSAGE_F1_H
#define ENEMY_NET_MESSAGE_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "npc.h"

/* A message about an enemy, by bytes and by halfwords: its kind, its length, the sender and the enemy's set, then
   what the kind carries. */
typedef union {
    u8 b[0x60];
    s16 h[0x30];
} EnemyNetMsg;

/* The end of the record of an enemy that walks on walls: the way its floor faces. */
typedef struct {
    u8 unk0[ENM(0xD00)];
    f32 way[3];         /* 0xD00 */
    u8 unkD0C[0xD16 - 0xD0C];
    s16 holdsTarget;    /* 0xD16: it has a player in its grip */
} EnemyWallPart;

/* The end of a zombie's record. */
typedef struct {
    u8 unk0[ENM(0xD3F)];
    u8 hitByMessage;    /* 0xD3F: a message told of a hit */
    u8 unkD40[8];
    f32 placeBefore[3]; /* 0xD48 */
} EnemyZombiePart;

/* What a hit of a weapon does (0x20 bytes, the entries of the three effect tables). */
typedef struct {
    u8 unk0[4];
    u8 hitEffect;       /* 0x04 */
    u8 unk5;
    u8 hitStop;         /* 0x06: frames the hit holds the enemy */
    u8 unk7[0x12 - 7];
    u8 hitKind;         /* 0x12 */
    u8 unk13[4];
    u8 hitFlags;        /* 0x17 */
    u8 unk18[8];
} EnemyHitDef;

/* A place where an enemy comes back. */
typedef struct {
    u8 step;            /* 0x00: the step it starts with */
    u8 variant;         /* 0x01: goes to the set */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} EnemyReturnPlace;

typedef struct {
    f32 x, y, z;
} EnemyVec;

extern EnemyNetMsg gNetMsg;
extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[];
extern u8 D_006DC780[];
extern s32 D_0023A7F4[];
extern EnemyHitDef D_006E7C90[];
extern EnemyHitDef D_006E0750[];
extern EnemyHitDef D_006D6010[];
extern DrawObjFull gPlayers[];
extern Npc gNpcPool[];

u8 *append_low_order_integer_bits(s32 v, u8 *p, s8 bit, s8 n, s8 *end);
u8 *read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end);
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *decode_int_xyz(s32 *out, u8 *p, s8 bit, s8 *end);
void EnemySet_ClearFollowFlag(EnemySet *set);
void Enemy_PackInterestRows();
void Enemy_UnpackInterestRows();
Thing *Enemy_FindActiveOfSet(EnemySet *set);
void Enemy_SetTargetById(Thing *t, u8 who);
void *Enemy_FindAttacker(Thing *t);
void Nav_GetNodePos(f32 *out, s32 i);
s32 Enemy_CanActOnMessageClass(EnemySet *set, Thing *t, u8 cls);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void EnemySet_StartRandomTimer(u8 owner, u8 kind);
void Enemy_RunFlagAction(Thing *t, s32 flag);
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void create_three_model_works();
s32 resolve_interaction_pose_through_two_id_banks_candidate();
void Enemy_PickRoutePoint();
void flvecNormalize();

/* The enemy's record as one that walks on walls has it.
   File 1 only. */
#define WALL_PART(e) ((EnemyWallPart *)(e))

/* An enemy's four timers, by number.
   File 1 only. */
#define TIMERS(e) (&(e)->timer0)

#endif

#endif
