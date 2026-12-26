/* FILE 2 ONLY | include > enemy_walk_messages_f2.h */
#ifndef ENEMY_WALK_MESSAGES_F2_H
#define ENEMY_WALK_MESSAGES_F2_H

#include "common.h"
#include "enemy_set_routes.h"
#include "game.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"

/* Message 19. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 yaw;            /* 0x08 */
    s16 unkA[4];
    u8 step;            /* 0x12 */
    u8 target;          /* 0x13 */
} WalkStepMsg;

/* Message 14. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 interest[4];    /* 0x08 */
    s16 yaw;            /* 0x10 */
    s16 unk12;
    u8 step;            /* 0x14 */
    u8 unk15;
    u8 node;            /* 0x16 */
    u8 unk17;
    u8 unk18;
} NodeStepMsg;

/* Message 67. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 yaw;            /* 0x08 */
    u8 act[4];          /* 0x0A */
} ActionStepMsg;

/* Message 68. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 yaw;            /* 0x08 */
    u8 act[4];          /* 0x0A */
    u8 node;            /* 0x0E */
    u8 unkF;
    u8 unk10;
    u8 unk11;
} NodeActionMsg;

/* Message 64. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 goal[3];        /* 0x08 */
    u8 unkE[2];
    s16 yaw;            /* 0x10 */
    s16 hp;             /* 0x12 */
    s16 timer;          /* 0x14 */
    u8 rows[8];         /* 0x16 */
    u8 act[4];          /* 0x1E */
    u8 target;          /* 0x22 */
    u8 targetKind;      /* 0x23 */
} ChaseMsg;

/* An enemy, as far as its size. */
typedef struct {
    u8 unk0[0xDB0];
} EnemyRow;

/* The start of a step message: its head, the actions and the timers. */
typedef struct {
    u8 head[4];         /* 0x00 */
    u8 act[4];          /* 0x04 */
    s16 timer[2];       /* 0x08 */
} StepMsgStart;

extern DrawObjFull gPlayers[];
extern EnemyRow gEnemyPool[];
extern u8 gNetMsg[];
extern s16 D_0071A00C[];
extern u8 D_0071A00E[];
extern u8 D_0076061C[];
extern u8 D_0076061D[];
extern u8 D_006DC780[];    /* by message */
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 D_0071A008[];
extern u8 D_0071A00F[];
extern u8 D_00760626[];
extern u8 D_00760627[];

Thing *Enemy_FindActiveOfSet();
s32 Enemy_CanSlideToSavedPose();
void Enemy_StartSlideToSavedPose();
s32 get_first_room_owner(s32 room);
s32 is_session_submode_1_or_2(void);
void Nav_GetNodePos();
u8 *encode_float_xyz();
u8 *append_low_order_integer_bits();
u8 *Enemy_PackInterest();
void EnemySet_ClearFollowFlag();
s32 test_registry_entity_owned_by_current_local_actor();
void func_001AF000();
void Enemy_UnpackInterestRows();

void Enemy_WritePlaceStepMsg0(ActorF2 *o, NetRecord *rec);
void Enemy_WritePlaceStepMsg1(ActorF2 *o, NetRecord *rec);
ActorF2 *Enemy_ApplyNodeStepMsg14(NetRecord *rec, NodeStepMsg *m);
ActorF2 *Enemy_ApplyTargetStepMsg19(NetRecord *rec, WalkStepMsg *m);
ActorF2 *Enemy_ApplyChaseMsg64(NetRecord *rec, ChaseMsg *m);
ActorF2 *Enemy_ApplyActionMsg67(NetRecord *rec, ActionStepMsg *m);
ActorF2 *Enemy_ApplyNodeActionMsg68(NetRecord *rec, NodeActionMsg *m);
void Enemy_PublishNetMessage(ActorF2 *o);
void EnemySet_SendToRoom(ActorF2 *o, s32 room, s32 step, s32 msg);

#endif
