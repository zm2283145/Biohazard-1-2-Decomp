/* FILE 2 ONLY | online > game session > keeping players in step > enemy_messages_f2.c */
/* Enemies online, File 2: the messages about an enemy that carry its interest in the players, its target, its goal,
   its hurt and its death, one writer and one applier for each (see common_update_f2.c for how messages work). */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "actor_f2.h"
#include "enemy_update.h"
#include "enemy_update_f2.h"

extern u8 D_0071A004[];
void EnemySet_ClearFollowFlag(u8 *w);
void Enemy_CountKillForPlayer(ActorD *rec, s32 a, s32 b, s32 c, s32 d, s32 e);

/* The short message record at gNetMsg: its four action bytes at 4 and two halfwords at 8. */
typedef struct {
    u8 pad0[4];
    u8 act[4]; /* 0x04 */
    s16 half[2]; /* 0x08 */
    s16 more[4]; /* 0x0C */
} ShortMsg;

/* The short message record read with two action bytes at 4 and two halfwords at 6. */
typedef struct {
    u8 pad00[4];
    u8 act[2]; /* 0x04 */
    s16 half[2]; /* 0x06 */
} ShortMsgPair;

/* The tail of the short message record from 0xE, read as four bytes or as four halfwords. */
typedef struct {
    u8 pad00[0xE];
    u8 b[4]; /* 0x0E */
} MsgTailBytes;

typedef struct {
    u8 pad00[0xE];
    s16 h[4]; /* 0x0E */
} MsgTailHalves;

/* A message carrying a position as three halfwords, a heading and two action bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    s16 extra; /* 0x0A */
    u8 act0; /* 0x0C */
    u8 act1; /* 0x0D */
    u8 rest[1]; /* 0x0E */
} MsgPos;

/* A message that starts a player-bound actor: a position, a heading, a block of compact words from 0xA and the action
   bytes from 0x12. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    u8 words[8]; /* 0x0A */
    u8 act0; /* 0x12 */
    u8 act1; /* 0x13 */
    u8 unk14; /* 0x14 */
    u8 player; /* 0x15 */
} MsgBound;

/* A message that starts an actor in action 3: a position, a heading, its health and the actor's bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[4];
    s16 yaw; /* 0x0A */
    s16 hp; /* 0x0C */
    s16 unk0E; /* 0x0E */
    u8 act1; /* 0x10 */
    u8 pad11;
    u8 b12; /* 0x12 */
    u8 b13; /* 0x13 */
    u8 b14; /* 0x14 */
    u8 b15; /* 0x15 */
    u8 b16; /* 0x16 */
    u8 b17; /* 0x17 */
    u8 b18; /* 0x18 */
    u8 flag; /* 0x19 */
} MsgAct3;

/* A short message as it arrives: four action bytes and four halfwords at 4 (the last two overlap the packed values,
   which start at 8). */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 half[4]; /* 0x04 */
} ShortMsgIn;

/* A message as it arrives: four action bytes, two halfwords at 4, four at 8 and two bytes at 0x10. */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 pair[2]; /* 0x04 */
    s16 more[4]; /* 0x08 */
    u8 unk10; /* 0x10 */
    u8 unk11; /* 0x11 */
} MsgIn;

extern ShortMsg gNetMsg;
extern u8 D_0071A008[];
extern u8 D_00760607[];
extern u8 D_00760609[];
extern u8 D_0076060A[];
extern u8 D_0071A00B[];
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern u8 D_0076061A[];
extern u8 D_0076061B[];
extern u8 D_0076061C[];
extern u8 D_0076061D[];
extern u8 D_00760614[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760615[];
extern DrawObjFull gPlayers[];
u8 *append_low_order_integer_bits(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
ActorF2 *Enemy_FindActiveOfSet(NetRecord *rec);
void EnemySet_ApplyToEnemy(ActorF2 *a, NetRecord *rec);
void Nav_GetNodePos(f32 *out, s32 node);
void func_006F04C0(ActorF2 *a, u8 *out);
void Enemy_UnpackInterestRows(ActorF2 *a, u16 *words);
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, s8 *flag);

/* An actor's creation message as received from the network. */
typedef struct ActorMsg {
    u8 act[4]; /* 0x00 */
    s16 unk4[2]; /* 0x04 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
} ActorMsg;
extern Npc gNpcPool[];

/* Tells whether a point is within the given range of another on the ground plane (x and z).
   File 2 only. */
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 range) {
    f32 dx = a[0] - b[0];
    f32 dz = a[2] - b[2];

    /* match: the original returns the answer as a signed byte, which its callers read as an int. */
    return (s8)(Math_SafeSqrt(dx * dx + dz * dz) <= range);
}

/* Message 4, apply: counts a kill for the player the message names.
   File 2 only. */
s32 Enemy_ApplyKillCreditMsg4(void *a, u8 *p) {
    Enemy_CountKillForPlayer(a, 1, 0, p[0], 0xFF, 0xFF);
    return 0;
}

/* Message 14, write: puts the enemy's position and heading in its set and the message, with its interest values,
   timer, step and four state bytes.
   File 2 only. */
void Enemy_WritePlaceScoreMsg14(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    for (i = 0; i < 4; i++) {
        gNetMsg.more[i] = a->unkC00[i];
    }
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_00760616 = a->timer1;
    D_00760618[0] = a->act[1];
    D_00760619[0] = a->unkD39;
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unkD3B;
    D_0076061C[0] = a->unkD3C;
}

/* Message 19, write: puts the enemy's position and heading in its set and the message, with its interest values, step
   and target.
   File 2 only. */
void Enemy_WritePlaceScoreStepMsg19(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailHalves *)&gNetMsg)->h[i] = a->unkC00[i];
    }
    D_00760616[0] = a->act[1];
    D_00760617[0] = a->targetIndex;
}

/* Message 24, write: puts the enemy's action numbers, interest values and timers in the message, then its target (with
   bit 7 set for an NPC) in the message and its set.
   File 2 only. */
void Enemy_WriteTargetMsg24(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;

    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = a->act[i];
        gNetMsg.more[i] = a->unkC00[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = (&a->timer0)[j];
    }
    D_00760615[0] = rec->unk45;
    D_00760614[0] = a->targetIndex;
    if (a->unkC42 == 1) {
        D_00760614[0] |= 0x80;
    }
    rec->unk7 = D_00760614[0];
}

/* Message 24, apply: takes a free enemy for the set, gives it the action numbers, interest values and timers of the
   message and makes it follow the target the message names. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyTargetMsg24(NetRecord *rec, MsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
        a->unkC00[i] = src->more[i];
    }
    for (j = 0; j < 2; j++) {
        (&a->timer0)[j] = src->pair[j];
    }
    rec->unk7 = src->unk10;
    rec->unk45 = src->unk11;
    Enemy_SetTargetByIdF2(a, src->unk10);
    return a;
}

/* Message 25, write: puts the enemy's action numbers and two timers in the message, then packs two rows of its
   interest table after them.
   File 2 only. */
void Enemy_WriteInterestMsg25(ActorF2 *a) {
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = (&a->timer0)[j];
    }
    end = 0;
    next = Enemy_PackInterest(a, D_0071A00C, 0, &end, 0, 4);
    Enemy_PackInterest(a, next, end, &end, 1, 6);
}

/* Message 25, apply: takes a free enemy for the set, gives it the action numbers and timers of the message and unpacks
   two rows of its interest table. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyInterestMsg25(NetRecord *rec, ShortMsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
    }
    /* @bug: copies four halfwords where the sender writes two; the last two are packed values. */
    for (j = 0; j < 4; j++) {
        (&a->timer0)[j] = src->half[j];
    }
    end = 0;
    next = Enemy_UnpackInterest(a, (u8 *)src + 8, 0, &end, 0, 4);
    Enemy_UnpackInterest(a, next, end, &end, 1, 6);
    return a;
}

/* Message 30, write: puts the enemy's goal position and hidden step in its set and the message.
   File 2 only. */
void Enemy_WriteGoalMsg30(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->posX = (s32)a->unkC60[0];
    rec->posY = (s32)a->unkC60[1];
    rec->posZ = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz(a->unkC60, D_0071A004, 0, &end);
}

/* Message 33, write: puts the enemy's heading and health in its set, and with its action numbers, two timers and one
   set byte in the message.
   File 2 only. */
void Enemy_WriteHealthActionMsg33(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = a->act[i];
    }
    for (i = 0; i < 2; i++) {
        gNetMsg.half[i] = (&a->timer0)[i];
    }
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->hp;
    D_00760610[0] = rec->unk45;
}

/* Message 33, apply: takes a free enemy for the set, gives it the heading, health, action numbers and two timers of
   the message and returns it (NULL when none is free).
   File 2 only. */
ActorF2 *Enemy_ApplyHealthActionMsg33(NetRecord *rec, ActorMsg *msg) {
    ActorF2 *a;
    u16 i;

    rec->heading = msg->unk8;
    rec->unk1C = msg->unkA;
    rec->unk45 = msg->unkC;
    a = Enemy_FindActiveOfSet(rec);
    if (a == NULL) {
        return NULL;
    }
    a->rot[1] = msg->unk8;
    a->hp = msg->unkA;
    for (i = 0; i < 4; i++) {
        a->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&a->timer0)[i] = msg->unk4[i];
    }
    return a;
}

/* Message 34, apply: takes a free enemy for the set and gives it the action numbers, heading and position of the
   message; for a set of type 1 it also keeps the position as its place to return to. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyActionPlaceMsg34(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;
    u16 i;

    end = 0;
    decode_int_xyz(pos, src + 6, 0, &end);
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src[i];
    }
    a->rot[1] = *(s16 *)(src + 4);
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    switch (rec->type) {
    case 1:
        *(Vec3 *)((ActorAltF2 *)a)->unkD60 = *(Vec3 *)a->pos;
        break;
    }
    return a;
}

/* Message 35, apply: as Enemy_ApplyPlaceValueMsg58, for a message that also carries one more byte, which the set
   keeps.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceExtraMsg35(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_int_xyz(pos, src + 4, 0, &end);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk40 = src[0xB];
    rec->unk39 = 0;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->room = src[0];
    EnemySet_ApplyToEnemy(a, rec);
    return a;
}

/* Message 47, write: puts the enemy's two action numbers, two timers and heading in the message, then its packed
   position and target (with bit 7 set for an NPC), which the set keeps too.
   File 2 only. */
void Enemy_WriteActionTargetMsg47(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorF2 *target;

    for (i = 0; i < 2; i++) {
        ((ShortMsgPair *)&gNetMsg)->act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        ((ShortMsgPair *)&gNetMsg)->half[j] = (&a->timer0)[j];
    }
    *(s16 *)D_0076060A = a->rot[1];
    D_00760614[0] = a->unkB36;
    end = 0;
    next = encode_float_xyz(a->pos, D_0071A00C, 0, &end);
    append_low_order_integer_bits(a->unkB37, next, end, 2, &end);
    D_00760615[0] = a->targetIndex;
    target = a->target;
    if (target != NULL && target->type == 1) {
        D_00760615[0] |= 0x80;
    }
    rec->unk7 = D_00760615[0];
}

/* Message 51, apply: reads a position from the message into the set, takes a free enemy, puts it at that position in
   the room variant the message names and starts it. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceRoomMsg51(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_int_xyz(pos, src + 2, 0, &end);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk39 = 0;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->room = src[0];
    EnemySet_ApplyToEnemy(a, rec);
    return a;
}

/* Message 58, apply: as Enemy_ApplyPlaceRoomMsg51, for a message that carries one more value, which the set keeps.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceValueMsg58(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_int_xyz(pos, src + 4, 0, &end);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk39 = 0;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->room = src[0];
    EnemySet_ApplyToEnemy(a, rec);
    return a;
}

/* Message 59, write: puts the enemy's position, heading, goal, timer, action numbers and route node in its set and the
   message.
   File 2 only. */
void Enemy_WriteRouteMsg59(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_0071A00C = a->unkC60[0];
    D_0071A00E[0] = a->unkC60[1];
    *(s16 *)D_00760610 = a->unkC60[2];
    *(s16 *)D_00760616 = a->timer1;
    D_00760618[0] = a->act[0];
    D_00760619[0] = a->act[1];
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unk1F2;
    func_006F04C0(a, D_0076061C);
}

/* Message 60, write: puts the enemy's position and heading in its set and the message, with its two action numbers and
   the interest table; enemy type 43 adds one more value.
   File 2 only. */
void Enemy_WritePlaceActionMsg60(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    func_006F04C0(a, D_00760612);
    if (a->kind == 0x2B) {
        D_0071A00E[0] = ((ActorAltF2 *)a)->unkD6E;
    }
}

/* Message 60, apply: takes a free enemy for the message's position and heading, starts it from the two action numbers,
   restores its interest table and, for enemy type 43, keeps one more value. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceActionMsg60(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy_UnpackInterestRows(a, (u16 *)src->rest);
    if (a->kind == 0x2B) {
        ((ActorAltF2 *)a)->unkD6E = src->extra;
    }
    return a;
}

/* Message 62, write: puts the enemy's position, heading, health, step and hit bytes in its set and the message.
   File 2 only. */
void Enemy_WriteHurtMsg62(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    D_0076061D[0] = rec->unk45;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    D_0071A00E[0] = a->rot[1];
    D_00760616[0] = a->hitterType;
    D_00760617[0] = a->hitterIndex;
    D_00760618[0] = a->hitterOwnerType;
    D_00760619[0] = a->hitterOwnerIndex;
    D_0076061A[0] = a->hitKind;
    D_0076061C[0] = a->hitMotion;
    D_0076061B[0] = a->unkB37;
    D_00760614[0] = a->act[1];
    *(s16 *)D_00760610 = a->hp;
    *(s16 *)D_00760612 = a->unkC4C;
}

/* Message 62, apply: takes a free enemy for a message that starts action 3, gives it the position, heading, health and
   hit bytes of the message and puts it in action 3. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyHurtMsg62(NetRecord *rec, MsgAct3 *src) {
    ActorF2 *a;

    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    rec->unk1C = src->hp;
    rec->unk45 = src->flag;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->contactFlags |= 1;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->hp = src->hp;
    a->act[0] = 3;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->hitterType = src->b12;
    a->hitterIndex = src->b13;
    a->hitterOwnerType = src->b14;
    a->hitterOwnerIndex = src->b15;
    a->hitKind = src->b16;
    a->hitMotion = src->b18;
    a->unkB37 = src->b17;
    a->unkC4C = src->unk0E;
    return a;
}

/* Message 63, write: puts the enemy's position, heading and health in its set, and its health and hit bytes in the
   message.
   File 2 only. */
void Enemy_WriteHitBytesMsg63(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(s16 *)D_0071A004 = a->hp;
    *(u8 *)D_0071A006 = a->hitterType;
    D_00760607[0] = a->hitterIndex;
    D_0071A008[0] = a->hitterOwnerType;
    D_00760609[0] = a->hitterOwnerIndex;
    D_0076060A[0] = a->hitKind;
    D_0071A00C[0] = a->hitMotion;
    D_0071A00B[0] = a->unkB37;
}

/* Message 65, write: puts the enemy's position and heading in its set and the message, with its timer, two action
   numbers and route node; enemy type 43 adds one more byte.
   File 2 only. */
void Enemy_WriteRouteStepMsg65(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->timer3;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    D_00760612[0] = a->unkCB7;
    if (a->kind == 0x2B) {
        D_00760613[0] = a->unkD3A;
    }
}

/* Message 65, apply: takes a free enemy for the message's position and heading, gives it the timer and route node,
   takes the node's position as its goal and starts it from the two action numbers. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyRouteStepMsg65(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->timer3 = src->extra;
    a->unkCB7 = src->rest[0];
    Nav_GetNodePos(a->unkC60, a->unkCB7);
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->kind == 0x2B) {
        a->unkD39 = src->rest[1];
    }
    return a;
}

/* Message 67, write: puts the enemy's position, heading and health in its set and the message, with its four action
   numbers.
   File 2 only. */
void Enemy_WritePlaceHealthActionMsg67(ActorF2 *a, NetRecord *rec) {
    s16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailBytes *)&gNetMsg)->b[i] = a->act[i];
    }
}

/* Does what Enemy_WriteHitBytesMsg63 does, for another enemy type.
   File 2 only. */
void Enemy_WriteHitBytesSameAsMsg63(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(s16 *)D_0071A004 = a->hp;
    *(u8 *)D_0071A006 = a->hitterType;
    D_00760607[0] = a->hitterIndex;
    D_0071A008[0] = a->hitterOwnerType;
    D_00760609[0] = a->hitterOwnerIndex;
    D_0076060A[0] = a->hitKind;
    D_0071A00C[0] = a->hitMotion;
    D_0071A00B[0] = a->unkB37;
}

/* Puts the enemy's position and heading in its set, sets the health of both to -1 and writes the enemy's step and hit
   bytes in the message; Enemy_WriteDeadStartMsg89 calls it.
   File 2 only. */
void Enemy_WriteDeadStartBytes(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    a->hp = -1;
    rec->unk1C = -1;
    rec->unk45 = 1;
    D_0071A004[0] = a->act[1];
    D_0071A00B[0] = a->unkB37;
    D_0071A005[0] = a->hitStrength;
    *(u8 *)D_0071A006 = a->hitterType;
    D_00760607[0] = a->hitterIndex;
    D_0071A008[0] = a->hitterOwnerType;
    D_00760609[0] = a->hitterOwnerIndex;
    D_0076060A[0] = a->hitKind;
    D_0071A00C[0] = a->hitMotion;
}

/* Message 87, apply: takes a free enemy for a message that starts an enemy bound to a player, gives it the position,
   heading and action numbers, binds it to the player the message names and restores its interest table. Returns it or
   NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyTargetActionMsg87(NetRecord *rec, MsgBound *src) {
    ActorF2 *a;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unkD8B = src->unk14;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkC42 = 0;
    a->targetIndex = src->player;
    a->target = &gPlayers[a->targetIndex];
    Enemy_UnpackInterestRows(a, (u16 *)src->words);
    return a;
}

/* Message 88, write: puts one set byte and the enemy's target number in the message, then clears the set's follow
   flag.
   File 2 only. */
void Enemy_WriteFollowMsg88(Thing *t, u8 *w) {
    D_0071A005[0] = w[0x45];
    D_0071A004[0] = t->targetIndex;
    EnemySet_ClearFollowFlag(w);
}

/* Message 89, apply: takes a free enemy for the set unless it is already in action 4, and starts it in action 4 with
   the step and hit bytes of the message. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyDeadStartMsg89(NetRecord *rec, u8 *src) {
    ActorF2 *a = Enemy_FindActiveOfSet(rec);

    if (a == NULL) {
        return NULL;
    }
    if (a->act[0] == 4) {
        return a;
    }
    rec->unk1C = -1;
    a->noHitTimer = 0xFF;
    a->contactFlags |= 1;
    a->act[0] = 4;
    a->act[1] = src[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkB37 = src[7];
    a->hitStrength = src[1];
    a->hitterType = src[2];
    a->hitterIndex = src[3];
    a->hitterOwnerType = src[4];
    a->hitterOwnerIndex = src[5];
    a->hitKind = src[6];
    a->hitMotion = src[8];
    a->hp = -1;
    return a;
}

/* Message 90, write: as Enemy_WriteGoalMsg30, and also puts the enemy's step in the message.
   File 2 only. */
void Enemy_WriteGoalStepMsg90(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->posX = (s32)a->unkC60[0];
    rec->posY = (s32)a->unkC60[1];
    rec->posZ = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz(a->unkC60, D_0071A004, 0, &end);
    D_0071A00C[0] = a->act[1];
}

/* File 2's copy of Enemy_SetTargetById.
   File 2 only. */
void Enemy_SetTargetByIdF2(ActorF2 *a, s32 slot) {
    s32 id = slot & 0xFF;

    a->targetIndex = id & ~0x80;
    if (id & 0x80) {
        a->unkC42 = 1;
        a->target = &gNpcPool[a->targetIndex % 10];
    } else {
        a->unkC42 = 0;
        a->target = &gPlayers[a->targetIndex & 3];
    }
}
