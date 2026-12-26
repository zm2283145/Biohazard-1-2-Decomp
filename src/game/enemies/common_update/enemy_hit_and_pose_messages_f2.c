// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_hit_and_pose_messages_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's online messages of an enemy that was hit, and of its pose. */

#include "common.h"
#include "enemy_hit_and_pose_messages_f2.h"

/* Writes the message of a hit: the enemy's place, actions, timers and health, who hit it and how hard.
   Runs when Enemy_WriteMessage and Enemy_WritePlaceFullMsg42 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WriteHitMsg(ActorF2 *o, NetRecord *r) {
    s8 bit;
    u16 i;
    u8 *p;
    s32 n;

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
    D_00760611[0] = o->hitterIndex;
    D_00760610[0] = o->hitterOwnerIndex;
    D_0076061D[0] = o->unkB36;
    D_0076061E[0] = r->unk45;
    D_0076061F[0] = (o->enemyFlags & 0x4000) != 0;
    bit = 0;
    p = encode_float_xyz(o->pos, D_00760612, 0, &bit);
    p = append_low_order_integer_bits(o->unkBBB, p, bit, 4, &bit);
    p = append_low_order_integer_bits(o->hitterType, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->hitterOwnerType, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->hitStrength, p, bit, 3, &bit);
    p = append_low_order_integer_bits(o->hitKind, p, bit, 5, &bit);
    p = append_low_order_integer_bits(o->unkB37, p, bit, 1, &bit);
    n = o->unkC4C >= 0x400 ? 0x3FF : (u16)o->unkC4C;
    append_low_order_integer_bits((u16)n, p, bit, 10, &bit);
    EnemySet_ClearFollowFlag(r);
}

/* Applies the message of a pose: actions, timers and interest, sliding to its place when it can. Returns the enemy or
   NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyPoseMsg(NetRecord *r, EnemySetMsg *m) {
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
    r->unk45 = m->unk18;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(r)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 2; i++) {
        o->act[i] = m->act[i];
        o->unkCDA[i] = m->act[i];
        (&o->timer0)[i] = ((s16 *)m)[i + 1];
        (&o->unkCDE)[i] = ((s16 *)m)[i + 1];
    }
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
    Enemy_UnpackInterest(o, p, bit, &bit, 0, 4);
    Enemy_SetTargetByIdF2(o, m->target);
    o->act[2] = 0;
    Enemy_FollowPendingTargetF2(o);
    return o;
}
