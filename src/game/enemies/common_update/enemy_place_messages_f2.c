/* FILE 2 ONLY | game > enemies > common update > enemy_place_messages_f2.c */
/* File 2's online messages that carry where an enemy is: messages 18, 29, 61, 68, 71, 74, 87 and 88, each written by
   one function and applied by another. See common_update_f2.c for how the messages work. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "object.h"
#include "savedtarget.h"

/* A position message as received from the network. */
typedef struct PosMsg {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg;

/* A position message with byte values, as received from the network. */
typedef struct PosMsg2 {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    u8 unkA; /* 0x0A */
    u8 unkB; /* 0x0B */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg2;

extern s16 D_0071A004[];
extern s16 D_0071A008[];
extern s16 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_0071A00F[];
extern u8 D_00760610[];
extern u8 D_00760611[];
ActorF2 *Enemy_FindActiveOfSet(NetRecord *rec);
extern u8 gNetMsg[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
void func_006F04C0(ActorF2 *a, s16 *p);
extern DrawObjFull gPlayers[];
s32 Enemy_FollowPendingTargetF2();
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, u8 *flag);

/* Message 18, write: puts the enemy's position, heading and four of its state bytes in its set and in the message.
   File 2 only. */
void Enemy_WritePlaceBytesMsg18(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    *(u8 *)D_0071A00E = a->unkD39;
    D_0071A00F[0] = a->unkD3D;
    D_00760610[0] = a->targetIndex;
    /* This kind keeps a byte at 0xD3E, where another keeps an angle. */
    D_00760611[0] = *(u8 *)&a->unkD3E;
}

/* Message 18, apply: takes a free enemy for the set, gives it the position, heading and state bytes of the message and
   returns it (NULL when none is free).
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceBytesMsg18(NetRecord *rec, PosMsg2 *msg) {
    ActorF2 *a;

    rec->heading = msg->unk8;
    rec->posX = msg->pos[0];
    rec->posY = msg->pos[1];
    rec->posZ = msg->pos[2];
    a = Enemy_FindActiveOfSet(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->unkD39 = msg->unkA;
    a->unkD3D = msg->unkB;
    a->targetIndex = msg->unkC;
    /* This kind keeps a byte at 0xD3E, where another keeps an angle. */
    *(u8 *)&a->unkD3E = msg->unkD;
    return a;
}

/* Message 29, write: puts the enemy's position, heading and health in its set and the message, with its hit bytes.
   File 2 only. */
void Enemy_WriteHurtStartMsg29(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->hp;
    ((s16 *)D_00760610)[0] = a->unkCFC;
    D_00760612[0] = a->hitterType;
    D_00760613[0] = a->hitterIndex;
    D_00760614[0] = a->hitterOwnerType;
    D_00760615[0] = a->hitterOwnerIndex;
    D_00760616[0] = a->hitKind;
}

/* Message 61, write: puts the enemy's position, heading, timer, action and step in its set and the message.
   File 2 only. */
void Enemy_WriteTimerActionMsg61(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->timer1;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
}

/* Message 68, write: puts the enemy's position and heading in its set and the message, with its four action numbers
   and four state bytes.
   File 2 only. */
void Enemy_WriteActionBytesMsg68(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 0xE] = a->act[i];
    }
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760612[0] = a->unkCB7;
    D_00760613[0] = a->unkCB6;
    D_00760614[0] = a->unkBC7;
    D_00760615[0] = a->unkBC6;
}

/* Message 71, write: puts the enemy's position, heading and health in its set, and its position, heading, action and
   one state byte in the message.
   File 2 only. */
void Enemy_WriteHealthPlaceMsg71(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(u8 *)D_0071A00E = a->act[0];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00F[0] = a->doorId;
}

/* Message 74, write: puts the enemy's position and heading in its set and the message, with its timer, step and one
   state byte.
   File 2 only. */
void Enemy_WriteTimerStepMsg74(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->timer3;
    D_00760610[0] = a->act[1];
    D_00760611[0] = a->unkD0A;
}

/* Message 74, apply: takes a free enemy for the set, gives it the position, heading, timer and state byte of the
   message and puts it in action 2 at the step the message names. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyTimerStepMsg74(NetRecord *rec, PosMsg *msg) {
    ActorF2 *a;

    rec->posX = msg->pos[0];
    rec->posY = msg->pos[1];
    rec->posZ = msg->pos[2];
    rec->heading = msg->unk8;
    a = Enemy_FindActiveOfSet(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->timer3 = msg->unkA;
    a->unkD0A = msg->unkD;
    a->act[0] = 2;
    a->act[1] = msg->unkC;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Does what Enemy_ApplySetHealthMsg78 does and also clears one set byte when the set is of type 1 and its next byte is
   1.
   File 2 only. */
s32 Enemy_ApplySetHealthFlagMsg(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    if (rec->type == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
    return 0;
}

/* Message 87, write: puts the enemy's position, heading and action bytes in its set and the message, then writes the
   rest with the helper that packs the interest table.
   File 2 only. */
void Enemy_WriteTargetActionMsg87(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760616[0] = a->act[0];
    D_00760617[0] = a->act[1];
    D_00760618[0] = a->act[3]; /* @bug: overwritten at once by the next line. */
    D_00760618[0] = a->unkD8B;
    D_00760619[0] = a->targetIndex;
    func_006F04C0(a, D_0071A00E);
}

/* Message 88, apply: takes a free enemy for the set and makes it follow the player the message names. Returns it or
   NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyFollowMsg88(NetRecord *rec, u8 *src) {
    ActorF2 *a;
    u8 who;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    rec->unk45 = src[1];
    a->targetIndex = src[0];
    who = a->targetIndex;
    a->target = &gPlayers[who];
    Enemy_FollowPendingTargetF2(a, who);
    return a;
}
