// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_apply_packed_state_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2 takes over the state of an enemy from another machine. */

#include "common.h"
#include "enemy_apply_packed_state_f2.h"

/* Unpacks a message with all that matters about an enemy into its set, and into the enemy when it is there: place,
   heading, health, action, and who hit it. Returns the enemy, or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplySetMessage(SetState *set, SetStateMsg *msg) {
    s8 bit = 0;
    s32 at[3];
    s32 v[16];
    ActorF2 *o;
    u8 was;
    u16 i;
    u8 *p;

    p = msg->bits;
    p = decode_int_xyz(at, p, 0, &bit);
    p = read_low_order_integer_bits(&v[0], p, bit, 4, &bit);
    p = read_low_order_integer_bits(&v[1], p, bit, 5, &bit);
    p = read_low_order_integer_bits(&v[2], p, bit, 5, &bit);
    p = read_low_order_integer_bits(&v[3], p, bit, 3, &bit);
    p = read_low_order_integer_bits(&v[4], p, bit, 5, &bit);
    p = read_low_order_integer_bits(&v[5], p, bit, 1, &bit);
    read_low_order_integer_bits(&v[6], p, bit, 10, &bit);
    if (v[1] & 0x10) {
        v[1] |= ~0xF;
    }
    if (v[2] & 0x10) {
        v[2] |= ~0xF;
    }
    set->x = at[0];
    set->y = at[1];
    set->z = at[2];
    set->heading = msg->heading;
    set->hp = msg->hp;
    was = set->flags;
    set->flags = msg->flags;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(set)) == NULL) {
        return NULL;
    }
    o->pos[0] = at[0];
    o->pos[1] = at[1];
    o->pos[2] = at[2];
    o->unkBBB = v[0];
    for (i = 0; i < 4; i++) {
        o->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((StateActor *)o)->timer[i] = msg->timer[i];
    }
    o->rot[1] = msg->heading;
    o->hp = msg->hp;
    o->hitterOwnerIndex = msg->ownerIndex;
    o->hitterIndex = msg->hitterIndex;
    o->unkB36 = msg->unk19;
    o->hitterType = v[1];
    o->hitterOwnerType = v[2];
    o->hitStrength = v[3];
    o->hitKind = v[4];
    o->unkB37 = v[5];
    o->unkC4C = v[6];
    o->unk11C = (s32)Enemy_FindAttacker(o);
    o->contactFlags |= 1;
    if (set->flags & 8) {
        if (!(was & 8)) {
            create_three_model_works(o, 3);
        }
    }
    Enemy_FollowPendingTargetF2(o);
    return o;
}

/* Applies message 2: an enemy's place, health and step after a hit, and who hit it, how. Returns the enemy, or NULL.
   match: the constants without a sign give the original's order of the registers.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyHitPlaceMsg2(NetRecord *rec, HitPlaceMsg *msg) {
    s8 left = 0;
    s32 pos[3];
    s32 bits[16];
    ActorF2 *e;
    u16 i;
    u8 *p;

    p = msg->packed;
    p = decode_int_xyz(pos, p, 0, &left);
    p = read_low_order_integer_bits(&bits[0], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[1], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[2], p, left, 3, &left);
    p = read_low_order_integer_bits(&bits[3], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[4], p, left, 3, &left);
    p = read_low_order_integer_bits(&bits[5], p, left, 10, &left);
    read_low_order_integer_bits(&bits[6], p, left, 1, &left);
    if (bits[0] & 0x10) {
        bits[0] = bits[0] | 0xFFFFFFF0;
    }
    if (bits[1] & 0x10) {
        bits[1] = bits[1] | 0xFFFFFFF0;
    }
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->heading = msg->yaw;
    rec->unk1C = msg->hp;
    rec->unk45 = msg->unk19;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->rot[1] = msg->yaw;
    e->hp = msg->hp;
    e->hitterOwnerIndex = msg->where;
    e->hitterIndex = msg->hitter;
    for (i = 0; i < 4; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    e->hitterType = bits[0];
    e->hitterOwnerType = bits[1];
    e->hitStrength = bits[2];
    e->hitKind = bits[3];
    e->unkB37 = bits[4];
    e->unkC4C = bits[5];
    e->unk11C = (s32)Enemy_FindAttacker(e);
    e->contactFlags |= 1;
    Enemy_FollowPendingTargetF2(e);
    return e;
}

/* Applies message 3: Enemy_ApplyHitPlaceMsg2 with one value more.
   match: the constants without a sign give the original's order of the registers.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyHitPlaceMsg3(NetRecord *rec, HitPlaceMsg *msg) {
    s8 left = 0;
    s32 pos[3];
    s32 bits[16];
    ActorF2 *e;
    u16 i;
    u8 *p;

    p = msg->packed;
    p = decode_int_xyz(pos, p, 0, &left);
    p = read_low_order_integer_bits(&bits[0], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[1], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[2], p, left, 3, &left);
    p = read_low_order_integer_bits(&bits[3], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[4], p, left, 3, &left);
    p = read_low_order_integer_bits(&bits[5], p, left, 10, &left);
    read_low_order_integer_bits(&bits[6], p, left, 1, &left);
    if (bits[0] & 0x10) {
        bits[0] = bits[0] | 0xFFFFFFF0;
    }
    if (bits[1] & 0x10) {
        bits[1] = bits[1] | 0xFFFFFFF0;
    }
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->heading = msg->yaw;
    rec->unk1C = msg->hp;
    rec->unk45 = msg->unk19;
    rec->unk20 = msg->unk1A;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->rot[1] = msg->yaw;
    e->hp = msg->hp;
    e->hitterOwnerIndex = msg->where;
    e->hitterIndex = msg->hitter;
    e->unkBBB = msg->unk1A;
    for (i = 0; i < 4; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    e->hitterType = bits[0];
    e->hitterOwnerType = bits[1];
    e->hitStrength = bits[2];
    e->hitKind = bits[3];
    e->unkB37 = bits[4];
    e->unkC4C = bits[5];
    e->unk11C = (s32)Enemy_FindAttacker(e);
    e->contactFlags |= 1;
    Enemy_FollowPendingTargetF2(e);
    return e;
}

/* Applies message 45: an enemy's health and step after a hit, and who hit it, how. Returns the enemy, or NULL.
   match: the constants without a sign give the original's order of the registers.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyHitStepMsg45(NetRecord *rec, HitStepMsg *msg) {
    s8 left = 0;
    s32 pos[3];
    s32 bits[16];
    ActorF2 *e;
    u16 i;
    u8 *p;

    p = msg->packed;
    p = decode_int_xyz(pos, p, 0, &left);
    p = read_low_order_integer_bits(&bits[0], p, left, 4, &left);
    p = read_low_order_integer_bits(&bits[1], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[2], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[3], p, left, 3, &left);
    p = read_low_order_integer_bits(&bits[4], p, left, 5, &left);
    p = read_low_order_integer_bits(&bits[5], p, left, 1, &left);
    read_low_order_integer_bits(&bits[6], p, left, 10, &left);
    if (bits[1] & 0x10) {
        bits[1] = bits[1] | 0xFFFFFFF0;
    }
    if (bits[2] & 0x10) {
        bits[2] = bits[2] | 0xFFFFFFF0;
    }
    rec->unk1C = msg->hp;
    rec->unk45 = msg->unk1A;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        e->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&e->timer0)[i] = msg->timer[i];
    }
    e->hp = msg->hp;
    e->hitterOwnerIndex = msg->where;
    e->hitterIndex = msg->hitter;
    e->unkB36 = msg->unk19;
    e->unkBBB = bits[0];
    e->hitterType = bits[1];
    e->hitterOwnerType = bits[2];
    e->hitStrength = bits[3];
    e->hitKind = bits[4];
    e->unkB37 = bits[5];
    e->unkC4C = bits[6];
    e->unk11C = (s32)Enemy_FindAttacker(e);
    e->contactFlags |= 1;
    Enemy_FollowPendingTargetF2(e);
    return e;
}
