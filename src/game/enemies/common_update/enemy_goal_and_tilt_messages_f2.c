// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_goal_and_tilt_messages_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's online messages of an enemy's step with its goal, its lean or its timers. */

#include "common.h"
#include "enums/enemy_type.h"
#include "enemy_goal_and_tilt_messages_f2.h"

/* Applies a message with an enemy's step, both timers, its place and one interest; an enemy of type 32 that is coming
   out in room 7 is left alone. Returns the enemy, or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *EnemyMsg_ApplyStepOneInterest(NetRecord *r, StepMsg3 *m) {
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
    r->unk45 = m->unk19;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(r)) == NULL) {
        return NULL;
    }
    if (o->kind == 0x20 && o->room == 7 && o->act[0] == 5 && o->act[1] == 4 && o->act[2] >= 5) {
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
    Enemy_UnpackInterest(o, p, bit, &bit, 0, 4);
    Enemy_SetTargetByIdF2(o, m->target);
    Enemy_FollowPendingTargetF2(o);
    return o;
}

/* Applies a message with an enemy's step, its place, how it leans and both of its interests. Returns the enemy, or NULL
   when it is not there.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *EnemyMsg_ApplyStepAndTiltB(NetRecord *r, TiltMsg2 *m) {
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
    r->unk45 = m->unk24;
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
    p = Enemy_UnpackInterest(o, p, bit, &bit, 0, 4);
    Enemy_UnpackInterest(o, p, bit, &bit, 1, 6);
    Enemy_SetTargetByIdF2(o, m->target);
    Enemy_FollowPendingTargetF2(o);
    return o;
}

/* Applies a message with an enemy's step, its timer, its place and the point it goes to, and what types 33, 41 and 43
   add. Returns the enemy, or NULL when it is not there.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *EnemyMsg_ApplyStepAndGoal(NetRecord *r, GoalMsg *m) {
    ActorF2 *o;
    u16 i;

    r->posX = m->pos[0];
    r->posY = m->pos[1];
    r->posZ = m->pos[2];
    r->heading = m->heading;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(r)) == NULL) {
        return NULL;
    }
    switch (((u8 *)r)[2]) {
    case 0x21:
        o->unkD83 = 1;
        *(s16 *)&o->unkD6E = m->timer;
        break;
    default:
        o->timer1 = m->timer;
        break;
    }
    o->act[0] = m->act[0];
    o->act[1] = m->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    o->unkCB7 = m->unk16;
    o->unkC60[0] = m->goal[0];
    o->unkC60[1] = m->goal[1];
    o->unkC60[2] = m->goal[2];
    Enemy_UnpackInterestRows(o, m->interest);
    switch (o->kind) {
    case 0x21:
        *(Vec3 *)&o->unkD30 = *(Vec3 *)o->unkC60;
        if (o->act[0] == 1 && o->act[1] == 6) {
            return o;
        }
        break;
    case 0x29:
        o->unkD68 = m->extra;
        break;
    case ENEMY_THANATOS:
        o->unkD81 = 1;
        break;
    }
    for (i = 0; i < 4; i++) {
        o->unkCDA[i] = o->act[i];
    }
    o->unkCDE = 0;
    o->unkCE0 = m->timer;
    o->unkCD6 = m->heading;
    o->unkCBC[0] = m->pos[0];
    o->unkCBC[1] = m->pos[1];
    o->unkCBC[2] = m->pos[2];
    if (Enemy_CanSlideToSavedPose(o) != 0) {
        Enemy_StartSlideToSavedPose(o);
    } else {
        o->rot[1] = o->unkCD6;
        *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
    }
    return o;
}
