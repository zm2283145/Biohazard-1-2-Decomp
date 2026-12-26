// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_step_messages_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's online messages 16, 17, 32, 43, 44 and 71 about an enemy's step: the actions, timers, place, who it goes
   for and the hit that made it. */

#include "common.h"
#include "enemy_step_messages_f2.h"

/* Message 16, apply: gives the set and its enemy the place, heading, health, actions and timers of the message. Returns
   the enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceStepMsg16(NetRecord *rec, PlaceStepMsg *msg) {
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
    rec->unk45 = msg->unk14;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->rot[1] = msg->yaw;
    e->hp = msg->hp;
    e->unkBBB = rec->unk20;
    for (i = 0; i < 4; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    return e;
}

/* Message 32, apply: message 16 with one more byte for the set.
   File 2 only. */
ActorF2 *Enemy_ApplyPlaceStepMsg32(NetRecord *rec, PlaceStepMsg *msg) {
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
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->rot[1] = msg->yaw;
    e->hp = msg->hp;
    for (i = 0; i < 4; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    return e;
}

/* Message 17, apply: gives the enemy the place, health and hit of the message and starts its hurt action (3). Returns
   the enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyHurtMsg17(NetRecord *rec, HurtMsg *m) {
    ActorF2 *e;

    rec->heading = m->yaw;
    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    rec->unk1C = m->hp;
    e = (ActorF2 *)Enemy_FindActiveOfSet(rec);
    if (e == NULL) {
        return NULL;
    }
    e->contactFlags |= 1;
    e->pos[0] = m->pos[0];
    e->pos[1] = m->pos[1];
    e->pos[2] = m->pos[2];
    e->rot[1] = m->yaw;
    e->hp = m->hp;
    e->act[0] = 3;
    e->act[1] = m->step;
    e->act[2] = 0;
    e->act[3] = 0;
    e->timer2 = m->timer;
    e->unkB37 = m->unk19;
    e->hitStrength = m->strength;
    e->hitterType = m->hitterType;
    e->hitterIndex = m->hitterIndex;
    e->hitterOwnerType = m->ownerType;
    e->hitterOwnerIndex = m->ownerIndex;
    e->hitKind = m->kind;
    e->hitMotion = m->motion;
    e->unkD39 = m->unk1B;
    e->unkD3D = m->unk1C;
    if ((((ActorAltF2 *)e)->unkD2E = m->unkA) != 0) {
        e->targetIndex = m->target;
    }
    e->unkC4C = m->unk10;
    return e;
}

/* Message 43, write: the enemy's actions, timers, heading, packed place, and who it is interested in.
   File 2 only. */
void Enemy_WriteInterestStepMsg43(ActorF2 *o, NetRecord *rec) {
    u16 i;
    s8 left;
    u8 *p;

    for (i = 0; i < 2; i++) {
        ((NetInterestMsg *)gNetMsg)->body.act[i] = o->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((NetInterestMsg *)gNetMsg)->body.timer[i] = (&o->timer0)[i];
    }
    D_0076061A[0] = o->act[3];
    D_0076060A[0] = o->rot[1];
    D_0076061C[0] = rec->unk45;
    left = 0;
    p = encode_float_xyz(o->pos, D_0071A00C, 0, &left);
    p = append_low_order_integer_bits(o->unkBBB, p, left, 4, &left);
    Enemy_PackInterest(o, p, left, &left, 0, 4);
    D_0076061B[0] = o->targetIndex;
    if (o->unkC42 == 1) {
        D_0076061B[0] |= 0x80;
    }
    rec->unk7 = D_0076061B[0];
    EnemySet_ClearFollowFlag(rec);
}

/* Message 43, apply: gives the enemy the actions, timers and target of the message and starts it on them. Returns the
   enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyInterestStepMsg43(NetRecord *rec, InterestStepMsg *msg) {
    s32 bits[16];
    f32 pos[3];
    s8 left = 0;
    u8 *p = msg->packed;
    ActorF2 *e;
    u16 i;

    p = decode_int_xyz(pos, p, 0, &left);
    p = read_low_order_integer_bits(bits, p, left, 4, &left);
    rec->unk7 = msg->target;
    rec->unk45 = msg->unk18;
    rec->unk20 = bits[0];
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->act[3] = msg->step;
    e->unkBBB = bits[0];
    for (i = 0; i < 2; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    Enemy_UnpackInterest(e, p, left, &left, 0, 4);
    Enemy_SetTargetByIdF2(e, msg->target);
    e->act[2] = 0;
    Enemy_FollowPendingTargetF2(e);
    return e;
}

/* Message 44, apply: message 43 with the interest in two groups of characters.
   File 2 only. */
ActorF2 *Enemy_ApplyInterestStepMsg44(NetRecord *rec, InterestStepMsg *msg) {
    u16 i;
    s32 bits[16];
    s32 pos[3];
    s8 left = 0;
    u8 *p = msg->packed;
    ActorF2 *e;

    p = decode_int_xyz(pos, p, 0, &left);
    p = read_low_order_integer_bits(bits, p, left, 4, &left);
    rec->unk7 = msg->target44;
    rec->unk45 = msg->unk22;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->act[3] = msg->step44;
    e->unkBBB = bits[0];
    for (i = 0; i < 2; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    p = Enemy_UnpackInterest(e, p, left, &left, 0, 4);
    Enemy_UnpackInterest(e, p, left, &left, 1, 6);
    Enemy_SetTargetByIdF2(e, msg->target44);
    e->act[2] = 0;
    Enemy_FollowPendingTargetF2(e);
    return e;
}

/* Message 71, apply: keeps what the enemy was doing and moves it to the place of the message, sliding there when it
   can. Nothing when it is in action 7 already. Returns the enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplySlideMsg71(NetRecord *rec, SlideMsg *m) {
    ActorF2 *e;
    u16 i;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    rec->heading = m->yaw;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->doorId = m->door;
    if (e->act[0] == 7) {
        return e;
    }
    e->act[0] = m->action;
    e->act[1] = 0;
    e->act[2] = 0;
    e->act[3] = 0;
    for (i = 0; i < 4; i++) {
        e->unkCDA[i] = e->act[i];
    }
    e->unkCDE = 0;
    e->unkCD6 = m->yaw;
    e->unkCBC[0] = m->pos[0];
    e->unkCBC[1] = m->pos[1];
    e->unkCBC[2] = m->pos[2];
    if (Enemy_CanSlideToSavedPose(e)) {
        Enemy_StartSlideToSavedPose(e);
    } else {
        e->rot[1] = e->unkCD6;
        *(Vec3 *)e->pos = *(Vec3 *)e->unkCBC;
    }
    return e;
}

/* Applies a message that gives an enemy its action, its step and a wait: it slides to the place in the message when it
   can, else it is put there.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplySlideStepMsg(NetRecord *rec, SlideStepMsg *m) {
    ActorF2 *e;
    u16 i;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    rec->heading = m->yaw;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->timer1 = m->wait;
    e->act[0] = m->action;
    e->act[1] = m->step;
    e->act[2] = 0;
    e->act[3] = 0;
    for (i = 0; i < 4; i++) {
        e->unkCDA[i] = e->act[i];
    }
    e->unkCDE = 0;
    e->unkCE0 = m->wait;
    e->unkCD6 = m->yaw;
    e->unkCBC[0] = m->pos[0];
    e->unkCBC[1] = m->pos[1];
    e->unkCBC[2] = m->pos[2];
    if (Enemy_CanSlideToSavedPose(e)) {
        Enemy_StartSlideToSavedPose(e);
    } else {
        e->rot[1] = e->unkCD6;
        *(Vec3 *)e->pos = *(Vec3 *)e->unkCBC;
    }
    return e;
}

/* Writes the enemy's place, heading, health, actions, target and goal into the message and its set.
   File 2 only. */
void Enemy_WriteGoalStepMsg(ActorF2 *o, NetRecord *rec) {
    rec->posX = (s32)o->pos[0];
    rec->posY = (s32)o->pos[1];
    rec->posZ = (s32)o->pos[2];
    rec->heading = o->rot[1];
    rec->unk1C = o->hp;
    D_0071A004[0] = (s32)o->pos[0];
    D_0071A006[0] = (s32)o->pos[1];
    D_0071A008[0] = (s32)o->pos[2];
    D_00760614[0] = o->rot[1];
    D_00760616[0] = o->hp;
    D_00760618[0] = o->timer1;
    D_00760622[0] = o->act[0];
    D_00760623[0] = o->act[1];
    D_00760624[0] = 0;
    D_00760625[0] = o->act[3];
    D_00760626[0] = o->targetIndex;
    *(s16 *)D_0071A00C = (s32)o->unkC60[0];
    D_0071A00E[0] = (s32)o->unkC60[1];
    D_00760610[0] = (s32)o->unkC60[2];
    D_00760627[0] = ((ActorF2 *)o->target)->type;
    func_006F04C0(o, D_0076061A);
}
