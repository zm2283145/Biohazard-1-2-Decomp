// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_hurt_messages_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's online messages 17, 31, 44 and 46 about an enemy: the hit it took, its place and step, who it is
   interested in, the character it grabs. */

#include "common.h"
#include "enemy_hurt_messages_f2.h"

/* Message 17, write: the place, health and hit of an enemy that was hurt.
   File 2 only. */
void Enemy_WriteHurtMsg17(ActorF2 *o, NetRecord *rec) {
    rec->posX = (s32)o->pos[0];
    rec->posY = (s32)o->pos[1];
    rec->posZ = (s32)o->pos[2];
    rec->heading = o->rot[1];
    rec->unk1C = o->hp;
    D_0071A004[0] = (s32)o->pos[0];
    D_0071A006[0] = (s32)o->pos[1];
    D_0071A008[0] = (s32)o->pos[2];
    D_00760610[0] = o->rot[1];
    D_00760612[0] = o->hp;
    ((u8 *)D_00760616)[0] = o->act[1];
    *(s16 *)D_0071A00C = o->timer2;
    D_0076061D[0] = o->unkB37;
    D_00760617[0] = o->hitStrength;
    ((u8 *)D_00760618)[0] = o->hitterType;
    D_00760619[0] = o->hitterIndex;
    D_0076061A[0] = o->hitterOwnerType;
    D_0076061B[0] = o->hitterOwnerIndex;
    D_0076061C[0] = o->hitKind;
    D_0076061E[0] = o->hitMotion;
    D_0076061F[0] = o->unkD3A;
    D_00760620[0] = o->unkD3D;
    if ((D_0071A00E[0] = ((ActorAltF2 *)o)->unkD2E) != 0) {
        D_00760621[0] = o->targetIndex;
    }
    D_00760614[0] = o->unkC4C;
}

/* Message 31, apply: gives the set and its enemy the place, heading, health, actions and timers of the message. Returns
   the enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceStepMsg31(NetRecord *rec, PlaceStepMsg31 *msg) {
    s8 left = 0;
    s32 pos[3];
    s32 bits[16];
    u8 *p = msg->packed;
    ActorF2 *e;
    u16 i;

    p = decode_int_xyz(pos, p, 0, &left);
    read_low_order_integer_bits(bits, p, left, 4, &left);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk20 = bits[0];
    rec->heading = msg->yaw;
    rec->unk1C = msg->hp;
    rec->unk43 = msg->unk14;
    rec->unk45 = msg->unk15;
    rec->unk39 = msg->unk16;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->rot[1] = msg->yaw;
    e->hp = msg->hp;
    e->unkD93 = msg->unk16;
    for (i = 0; i < 4; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    return e;
}

/* Message 44, write: message 43 with the interest in two groups of characters.
   File 2 only. */
void Enemy_WriteInterestStepMsg44(ActorF2 *o, NetRecord *rec) {
    u16 i;
    s8 left;
    u8 *p;

    for (i = 0; i < 2; i++) {
        ((NetInterestMsg *)gNetMsg)->body.act[i] = o->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((NetInterestMsg *)gNetMsg)->body.timer[i] = (&o->timer0)[i];
    }
    D_00760624[0] = o->act[3];
    D_0076060A[0] = o->rot[1];
    D_00760626[0] = rec->unk45;
    left = 0;
    p = encode_float_xyz(o->pos, D_0071A00C, 0, &left);
    p = append_low_order_integer_bits(o->unkBBB, p, left, 4, &left);
    p = Enemy_PackInterest(o, p, left, &left, 0, 4);
    Enemy_PackInterest(o, p, left, &left, 1, 6);
    D_00760625[0] = o->targetIndex;
    if (o->unkC42 == 1) {
        D_00760625[0] |= 0x80;
    }
    rec->unk7 = D_00760625[0];
    EnemySet_ClearFollowFlag(rec);
}

/* Message 46, apply: gives the enemy the place, actions and timers of the message, and the character it goes for as the
   one it holds. Returns the enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyGrabStepMsg46(NetRecord *rec, GrabStepMsg *msg) {
    s8 left = 0;
    s32 pos[3];
    s32 bits[16];
    ActorF2 *e;
    u16 i;
    u8 *p;

    p = decode_int_xyz(pos, msg->packed, 0, &left);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->heading = msg->yaw;
    rec->unk7 = msg->target;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->rot[1] = msg->yaw;
    e->unkB36 = msg->unk10;
    for (i = 0; i < 2; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    read_low_order_integer_bits(bits, p, left, 2, &left);
    e->unkB37 = bits[0];
    Enemy_SetTargetByIdF2(e, msg->target);
    e->held = e->target;
    e->act[2] = 0;
    return e;
}
