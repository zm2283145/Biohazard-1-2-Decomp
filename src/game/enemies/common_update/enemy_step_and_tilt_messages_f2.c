// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_step_and_tilt_messages_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's online messages of an enemy's step: its place, its timers and what hit it. */

#include "common.h"
#include "enemy_step_and_tilt_messages_f2.h"

/* Applies a message with an enemy's step, both timers, its place and what it is interested in. Returns the enemy, or

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x1]; u8 v[1]; } f_D_00760628;
} D_00760627;
#undef D_00760628
#define D_00760628 (D_00760627.f_D_00760628.v)
   NULL when it is not there.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *EnemyMsg_ApplyStepAndTimers(NetRecord *r, StepMsg2 *m) {
    s32 pos[3];
    s32 n[16];
    s8 bit = 0;
    u8 *p;
    ActorF2 *o;
    u16 i;

    p = m->pos;
    p = decode_int_xyz(pos, p, 0, &bit);
    p = read_low_order_integer_bits(n, p, bit, 4, &bit);
    r->posX = pos[0];
    r->posY = pos[1];
    r->posZ = pos[2];
    r->heading = m->heading;
    r->unk7 = m->target;
    r->unk20 = n[0];
    r->unk45 = m->unk23;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(r)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        o->act[i] = m->act[i];
        o->unkCDA[i] = m->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&o->timer0)[i] = m->timers[i];
        (&o->unkCDE)[i] = m->timers[i];
    }
    o->unkCD6 = m->heading;
    o->unkCBC[0] = pos[0];
    o->unkCBC[1] = pos[1];
    o->unkCBC[2] = pos[2];
    o->unkCE3 = n[0];
    if (Enemy_CanSlideToSavedPose(o) != 0) {
        Enemy_StartSlideToSavedPose(o);
    } else {
        o->rot[1] = o->unkCD6;
        *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
    }
    o->unkBBB = n[0];
    p = Enemy_UnpackInterest(o, p, bit, &bit, 0, 4);
    Enemy_UnpackInterest(o, p, bit, &bit, 1, 6);
    Enemy_SetTargetByIdF2(o, m->target);
    Enemy_FollowPendingTargetF2(o);
    return o;
}

/* Applies a message with an enemy's step, both timers, the part that was hit and its place. Returns the enemy, or NULL
   when it is not there.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *EnemyMsg_ApplyStepAndPart(NetRecord *r, PoseMsg2 *m) {
    s32 pos[3];
    s32 n[16];
    s8 bit = 0;
    u8 *p;
    ActorF2 *o;
    u16 i;

    p = m->pos;
    p = decode_int_xyz(pos, p, 0, &bit);
    p = read_low_order_integer_bits(n, p, bit, 4, &bit);
    r->posX = pos[0];
    r->posY = pos[1];
    r->posZ = pos[2];
    r->unk20 = n[0];
    r->heading = m->heading;
    r->unk7 = m->target;
    r->unk45 = m->unk22;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(r)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 2; i++) {
        o->act[i] = m->act[i];
        o->unkCDA[i] = m->act[i];
        (&o->timer0)[i] = ((s16 *)m)[i + 1];
        (&o->unkCDE)[i] = ((s16 *)m)[i + 1];
    }
    o->unkCDA[2] = 0;
    o->unkCDA[3] = m->part;
    o->unkCD6 = m->heading;
    o->unkCBC[0] = pos[0];
    o->unkCBC[1] = pos[1];
    o->unkCBC[2] = pos[2];
    o->unkCE3 = n[0];
    if (Enemy_CanSlideToSavedPose(o) != 0) {
        Enemy_StartSlideToSavedPose(o);
    } else {
        o->rot[1] = o->unkCD6;
        *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
        o->act[3] = m->sub;
    }
    o->unkBBB = n[0];
    p = Enemy_UnpackInterest(o, p, bit, &bit, 0, 4);
    Enemy_UnpackInterest(o, p, bit, &bit, 1, 6);
    Enemy_SetTargetByIdF2(o, m->target);
    o->act[2] = 0;
    Enemy_FollowPendingTargetF2(o);
    return o;
}

/* Applies a message with an enemy's step, its place and how it leans. Returns the enemy, or NULL when it is not there.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *EnemyMsg_ApplyStepAndTilt(NetRecord *r, TiltMsg *m) {
    s32 pos[3];
    s32 n[16];
    s8 bit = 0;
    u8 *p;
    ActorF2 *o;
    u16 i;

    p = m->pos;
    p = decode_int_xyz(pos, p, 0, &bit);
    p = read_low_order_integer_bits(n, p, bit, 4, &bit);
    r->posX = pos[0];
    r->posY = pos[1];
    r->posZ = pos[2];
    r->heading = m->heading;
    r->unk7 = m->target;
    r->unk20 = n[0];
    r->unk45 = m->unk1A;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(r)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        o->act[i] = m->act[i];
        o->unkCDA[i] = m->act[i];
    }
    o->unkCDE = 0;
    o->unkCE0 = m->timer;
    o->unkCD6 = m->heading;
    o->unkCBC[0] = pos[0];
    o->unkCBC[1] = pos[1];
    o->unkCBC[2] = pos[2];
    o->unkCE3 = n[0];
    if (Enemy_CanSlideToSavedPose(o) != 0) {
        Enemy_StartSlideToSavedPose(o);
    } else {
        o->rot[1] = o->unkCD6;
        *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
        o->timer0 = o->timer2 = o->timer3 = 0;
        o->timer1 = m->timer;
    }
    o->unkBBB = n[0];
    o->unkD18 = m->tilt[0];
    o->unkD1C = m->tilt[1];
    o->unkD20[0] = m->tilt[2];
    Enemy_ApplyTiltAndMoveByType(o);
    Enemy_UnpackInterest(o, p, bit, &bit, 0, 4);
    Enemy_SetTargetByIdF2(o, m->target);
    Enemy_FollowPendingTargetF2(o);
    return o;
}

/* Writes the message of a hurt enemy: its step, both timers, its place and health, and what hit it.
   Runs when Enemy_WriteMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void EnemyMsg_WriteHurtStep(ActorF2 *o, NetRecord *r) {
    s8 bit;
    u16 i;
    u8 *p;
    s32 n;

    r->posX = o->pos[0];
    r->posY = o->pos[1];
    r->posZ = o->pos[2];
    r->heading = o->rot[1];
    r->unk1C = o->hp;
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 4] = o->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((s16 *)gNetMsg)[i + 4] = (&o->timer0)[i];
    }
    D_0071A00C[0] = o->rot[1];
    D_0071A00E[0] = o->hp;
    D_00760610[0] = o->hitterIndex;
    D_00760611[0] = o->hitterOwnerIndex;
    D_0076061D[0] = r->unk45;
    bit = 0;
    p = encode_float_xyz(o->pos, D_00760612, 0, &bit);
    p = append_low_order_integer_bits(o->hitterType, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->hitterOwnerType, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->hitStrength, p, bit, 3, &bit);
    p = append_low_order_integer_bits(o->hitKind, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->unkB37, p, bit, 3, &bit);
    n = o->unkC4C >= 0x400 ? 0x3FF : (u16)o->unkC4C;
    p = append_low_order_integer_bits((u16)n, p, bit, 10, &bit);
    append_low_order_integer_bits((o->enemyFlags & 0x4000) != 0, p, bit, 1, &bit);
    EnemySet_ClearFollowFlag(r);
}

/* EnemyMsg_WriteHurtStep with one more byte of the enemy, which its set keeps too.
   Runs when Enemy_WriteMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void EnemyMsg_WriteHurtStepB(ActorF2 *o, NetRecord *r) {
    s8 bit;
    u16 i;
    u8 *p;
    s32 n;

    r->posX = o->pos[0];
    r->posY = o->pos[1];
    r->posZ = o->pos[2];
    r->heading = o->rot[1];
    r->unk1C = o->hp;
    r->unk20 = o->unkBBB;
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 4] = o->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((s16 *)gNetMsg)[i + 4] = (&o->timer0)[i];
    }
    D_0071A00C[0] = o->rot[1];
    D_0071A00E[0] = o->hp;
    D_00760610[0] = o->hitterIndex;
    D_00760611[0] = o->hitterOwnerIndex;
    D_0076061D[0] = r->unk45;
    D_0076061E[0] = o->unkBBB;
    bit = 0;
    p = encode_float_xyz(o->pos, D_00760612, 0, &bit);
    p = append_low_order_integer_bits(o->hitterType, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->hitterOwnerType, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->hitStrength, p, bit, 3, &bit);
    p = append_low_order_integer_bits(o->hitKind, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->unkB37, p, bit, 3, &bit);
    n = o->unkC4C >= 0x400 ? 0x3FF : (u16)o->unkC4C;
    p = append_low_order_integer_bits((u16)n, p, bit, 10, &bit);
    append_low_order_integer_bits((o->enemyFlags & 0x4000) != 0, p, bit, 1, &bit);
    EnemySet_ClearFollowFlag(r);
}

/* Applies message 47: the step in which an enemy holds its target, and whom. Returns the enemy, or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyHoldStepMsg47(NetRecord *rec, HoldStepMsg *msg) {
    s8 left = 0;
    s32 pos[3];
    s32 bits[16];
    ActorF2 *e;
    u16 i;
    u8 *p;

    p = decode_int_xyz(pos, msg->packed, 0, &left);
    rec->unk7 = msg->target;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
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

/* Writes message 6: an enemy's place, step, how it is tilted, and its interest in the players and the partners.
   match: the casts of the packed place give the original's order of the arguments.
   Runs when Enemy_WriteMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WritePlaceTiltMsg6(ActorF2 *o, NetRecord *rec) {
    s8 left;
    u8 *p;
    u16 i;

    rec->posX = (s32)o->pos[0];
    rec->posY = (s32)o->pos[1];
    rec->posZ = (s32)o->pos[2];
    rec->heading = o->rot[1];
    rec->unk20 = o->unkBBB;
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 4] = o->act[i];
    }
    D_0071A008[0] = o->timer1;
    D_0076060A[0] = o->rot[1];
    D_00760628[0] = rec->unk45;
    ((s8 *)D_0071A00C)[0] = 1.5f * o->unkD18;
    D_0076060D[0] = 1.5f * o->unkD1C;
    ((s8 *)D_0071A00E)[0] = 1.5f * o->unkD20[0];
    left = 0;
    p = encode_float_xyz(o->pos, (s32)D_00760610, 0, &left);
    p = append_low_order_integer_bits(o->unkBBB, p, left, 4, &left);
    p = Enemy_PackInterest(o, p, left, &left, 0, 4);
    Enemy_PackInterest(o, p, left, &left, 1, 6);
    D_0071A00F[0] = o->targetIndex;
    if (o->unkC42 == 1) {
        D_0071A00F[0] |= 0x80;
    }
    rec->unk7 = D_0071A00F[0];
    EnemySet_ClearFollowFlag(rec);
}

/* Writes message 7: Enemy_WritePlaceTiltMsg6 without the interest in the partners.
   match: the casts of the packed place give the original's order of the arguments.
   Runs when Enemy_WriteMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WritePlaceTiltMsg7(ActorF2 *o, NetRecord *rec) {
    s8 left;
    u8 *p;
    u16 i;

    rec->posX = (s32)o->pos[0];
    rec->posY = (s32)o->pos[1];
    rec->posZ = (s32)o->pos[2];
    rec->heading = o->rot[1];
    rec->unk20 = o->unkBBB;
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 4] = o->act[i];
    }
    D_0071A008[0] = o->timer1;
    D_0076060A[0] = o->rot[1];
    D_0076061E[0] = rec->unk45;
    ((s8 *)D_0071A00C)[0] = 1.5f * o->unkD18;
    D_0076060D[0] = 1.5f * o->unkD1C;
    ((s8 *)D_0071A00E)[0] = 1.5f * o->unkD20[0];
    left = 0;
    p = encode_float_xyz(o->pos, (s32)D_00760610, 0, &left);
    p = append_low_order_integer_bits(o->unkBBB, p, left, 4, &left);
    Enemy_PackInterest(o, p, left, &left, 0, 4);
    D_0071A00F[0] = o->targetIndex;
    if (o->unkC42 == 1) {
        D_0071A00F[0] |= 0x80;
    }
    rec->unk7 = D_0071A00F[0];
    EnemySet_ClearFollowFlag(rec);
}
