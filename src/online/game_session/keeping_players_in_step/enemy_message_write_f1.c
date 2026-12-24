// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_write_f1.c */
/* Enemies online, File 1: writing a message about one. */

#include "enemy_net_message_f1.h"
#include "enums/actor_type.h"
#include "enums/enemy_type.h"

/* The enemy's place goes to its set.
   File 1 only. */
#define KEEP_POINT()            \
    set->pos[0] = o->pos[0];    \
    set->pos[1] = o->pos[1];    \
    set->pos[2] = o->pos[2]

/* The enemy's place and heading go to its set.
   File 1 only. */
#define KEEP_PLACE()            \
    KEEP_POINT();               \
    set->rot[1] = o->rot[1]

/* The enemy's place goes to the message, in whole numbers.
   File 1 only. */
#define PUT_PLACE()                 \
    gNetMsg.h[2] = (s32)o->pos[0];  \
    gNetMsg.h[3] = (s32)o->pos[1];  \
    gNetMsg.h[4] = (s32)o->pos[2]

/* Adds a number to the packed end of the message, in the given number of bits.
   File 1 only. */
#define PACK(v, bits) at = append_low_order_integer_bits(v, at, end, bits, &end)

/* Starts the packed part of the message at byte n with the enemy's place, 18 bits for each number.
   File 1 only. */
#define PACK_PLACE(n)           \
    end = 0;                    \
    at = &gNetMsg.b[n];         \
    PACK(o->pos[0], 18);        \
    PACK(o->pos[1], 18);        \
    PACK(o->pos[2], 18)

/* Writes the message of a kind (0x00 to 0x59) about an enemy into the outgoing message, after its kind, length and
   set, and keeps in the enemy's set what the message says of its place, health and target. An enemy a script moves,
   or one in another room than its set, writes none; done counts the ones written.
   File 1 only. */
void Enemy_WriteMessage(Thing *o, s32 kind, u8 *done) {
    EnemySet *set;
    u8 *at;
    s8 i;
    s8 end;
    s32 knock;

    if (o->scripted == 1) {
        return;
    }
    if (o->always != 0 && o->room != gEnemySets[o->set].room) {
        return;
    }
    (*done)++;
    gNetMsg.b[0] = kind;
    gNetMsg.b[1] = D_006DC780[kind];
    gNetMsg.b[3] = o->set;
    set = &gEnemySets[o->set];
    switch (kind) {
    case 0:
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x27] = set->dead;
        PACK_PLACE(0xE);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 4; i++) {
            PACK(o->interest[1][i], 13);
        }
        gNetMsg.b[0x26] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x26] |= 0x80;
        }
        set->target = gNetMsg.b[0x26];
        EnemySet_ClearFollowFlag(set);
        break;
    case 1:
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x1D] = set->dead;
        PACK_PLACE(0xE);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        gNetMsg.b[0x1C] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x1C] |= 0x80;
        }
        set->target = gNetMsg.b[0x1C];
        EnemySet_ClearFollowFlag(set);
        break;
    case 2:
        KEEP_PLACE();
        set->hp = o->hp;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x10] = o->hitterIndex;
        gNetMsg.b[0x11] = o->hitterOwnerIndex;
        gNetMsg.b[0x1D] = set->dead;
        PACK_PLACE(0x12);
        PACK(o->hitterType, 5);
        PACK(o->hitterOwnerType, 5);
        PACK(o->hitStrength, 3);
        PACK(o->hitKind, 5);
        PACK(o->hitWhere, 3);
        knock = o->knockDown;
        if (knock >= 0x400) {
            knock = 0x3FF;
        }
        PACK((s16)knock, 10);
        EnemySet_ClearFollowFlag(set);
        break;
    case 6:
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        gNetMsg.h[4] = o->timer1;
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x28] = set->dead;
        gNetMsg.b[0xC] = (s32)(1.5f * WALL_PART(o)->way[0]);
        gNetMsg.b[0xD] = (s32)(1.5f * WALL_PART(o)->way[1]);
        gNetMsg.b[0xE] = (s32)(1.5f * WALL_PART(o)->way[2]);
        PACK_PLACE(0x10);
        PACK(o->posture, 2);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 6; i++) {
            PACK(o->interest[1][i], 13);
        }
        gNetMsg.b[0xF] = o->targetIndex;
        if (o->targetIsNpc == 1) {
            gNetMsg.b[0xF] |= 0x80;
        }
        set->target = gNetMsg.b[0xF];
        EnemySet_ClearFollowFlag(set);
        break;
    case 7:
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        gNetMsg.h[4] = o->timer1;
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x1E] = set->dead;
        gNetMsg.b[0xC] = (s32)(1.5f * WALL_PART(o)->way[0]);
        gNetMsg.b[0xD] = (s32)(1.5f * WALL_PART(o)->way[1]);
        gNetMsg.b[0xE] = (s32)(1.5f * WALL_PART(o)->way[2]);
        PACK_PLACE(0x10);
        PACK(o->posture, 2);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        gNetMsg.b[0xF] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0xF] |= 0x80;
        }
        set->target = gNetMsg.b[0xF];
        EnemySet_ClearFollowFlag(set);
        break;
    case 8:
        set->hp = o->hp;
        gNetMsg.h[2] = o->hp;
        break;
    case 9:
        set->unk21 = o->unkB9E;
        gNetMsg.b[4] = gEnemySetTimer[o->set];
        gNetMsg.b[5] = o->unkB9E;
        break;
    case 0xA:
        KEEP_PLACE();
        set->posture = o->posture;
        set->hp = o->hp;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x18] = set->dead;
        PACK_PLACE(0x10);
        PACK(o->posture, 4);
        break;
    case 0xE:
        KEEP_PLACE();
        for (i = 0; i < 4; i++) {
            gNetMsg.h[6 + i] = o->interest[0][i];
        }
        PUT_PLACE();
        gNetMsg.h[10] = o->rot[1];
        gNetMsg.h[11] = o->timer1;
        gNetMsg.b[0x18] = o->act[1];
        gNetMsg.b[0x19] = o->unkD1C[5];
        gNetMsg.b[0x1A] = o->nextNode;
        gNetMsg.b[0x1B] = o->unkD23;
        gNetMsg.b[0x1C] = o->unkD24;
        break;
    case 0x11:
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[8] = o->rot[1];
        gNetMsg.h[9] = o->hp;
        gNetMsg.b[0x16] = o->act[1];
        gNetMsg.h[6] = o->timer2;
        gNetMsg.b[0x1D] = o->hitWhere;
        gNetMsg.b[0x17] = o->hitStrength;
        gNetMsg.b[0x18] = o->hitterType;
        gNetMsg.b[0x19] = o->hitterIndex;
        gNetMsg.b[0x1A] = o->hitterOwnerType;
        gNetMsg.b[0x1B] = o->hitterOwnerIndex;
        gNetMsg.b[0x1C] = o->hitKind;
        gNetMsg.b[0x1E] = o->hitMotion;
        gNetMsg.b[0x1F] = o->unkD1C[6];
        gNetMsg.b[0x20] = o->unkD1C[9];
        if ((gNetMsg.h[7] = WALL_PART(o)->holdsTarget) != 0) {
            gNetMsg.b[0x21] = o->targetIndex;
        }
        gNetMsg.h[10] = o->knockDown;
        break;
    case 0x12:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0xE] = o->unkD1C[5];
        gNetMsg.b[0xF] = o->unkD1C[9];
        gNetMsg.b[0x10] = o->targetIndex;
        gNetMsg.b[0x11] = o->unkD1C[10];
        break;
    case 0x13:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        for (i = 0; i < 4; i++) {
            gNetMsg.h[7 + i] = o->interest[0][i];
        }
        gNetMsg.b[0x16] = o->act[1];
        gNetMsg.b[0x17] = o->targetIndex;
        break;
    case 0x14:
        gNetMsg.h[2] = (s32)o->pos[0];
        break;
    case 0x18:
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[6 + i] = o->interest[0][i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        break;
    case 0x19:
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[4 + i] = TIMERS(o)[i]; /* the last two are written over by what is packed */
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        end = 0;
        at = &gNetMsg.b[0xC];
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 6; i++) {
            PACK(o->interest[1][i], 13);
        }
        break;
    case 0x1C:
        KEEP_PLACE();
        gNetMsg.b[6] = o->act[1];
        gNetMsg.h[2] = o->timer1;
        gNetMsg.b[7] = o->unk_CE7;
        break;
    case 0x1D:
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.h[8] = o->unkCE4;
        gNetMsg.b[0x12] = o->hitterType;
        gNetMsg.b[0x13] = o->hitterIndex;
        gNetMsg.b[0x14] = o->hitterOwnerType;
        gNetMsg.b[0x15] = o->hitterOwnerIndex;
        gNetMsg.b[0x16] = o->hitKind;
        break;
    case 0x1E:
        set->pos[0] = o->goalPos[0];
        set->pos[1] = o->goalPos[1];
        set->pos[2] = o->goalPos[2];
        set->hiddenStep = o->unkC2B;
        gNetMsg.b[0xB] = o->unkC2B;
        end = 0;
        encode_float_xyz(o->goalPos, &gNetMsg.b[4], 0, &end);
        break;
    case 0x1F:
        KEEP_PLACE();
        set->hp = o->hp;
        set->unk39 = o->unkD7B;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x18] = set->unk43[0];
        gNetMsg.b[0x19] = set->dead;
        gNetMsg.b[0x1A] = set->unk39;
        end = 0;
        at = encode_float_xyz(o->pos, &gNetMsg.b[0x10], 0, &end);
        PACK(o->posture, 4);
        break;
    case 0x20:
        KEEP_PLACE();
        set->hp = o->hp;
        set->unk39 = o->unkD7B;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x18] = set->unk43[0];
        gNetMsg.b[0x19] = set->dead;
        end = 0;
        at = encode_float_xyz(o->pos, &gNetMsg.b[0x10], 0, &end);
        PACK(o->posture, 4);
        break;
    case 0x21:
        set->rot[1] = o->rot[1];
        set->hp = o->hp;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x10] = set->dead;
        break;
    case 0x22:
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        gNetMsg.h[4] = o->rot[1];
        end = 0;
        encode_float_xyz(o->pos, &gNetMsg.b[0xA], 0, &end);
        break;
    case 0x28:
        KEEP_PLACE();
        set->posture = o->posture;
    case 0x2B:
        for (i = 0; i < 2; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[3 + i] = TIMERS(o)[i];
        }
        gNetMsg.b[0x1A] = o->act[3];
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x1C] = set->dead;
        PACK_PLACE(0xC);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        gNetMsg.b[0x1B] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x1B] |= 0x80;
        }
        set->target = gNetMsg.b[0x1B];
        EnemySet_ClearFollowFlag(set);
        break;
    case 0x29:
        KEEP_PLACE();
        set->posture = o->posture;
    case 0x2C:
        for (i = 0; i < 2; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[3 + i] = TIMERS(o)[i];
        }
        gNetMsg.b[0x24] = o->act[3];
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x26] = set->dead;
        PACK_PLACE(0xC);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 6; i++) {
            PACK(o->interest[1][i], 13);
        }
        gNetMsg.b[0x25] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x1B] |= 0x80; /* @bug: the target is in byte 0x25, so a target that is an NPC is not marked */
        }
        set->target = gNetMsg.b[0x25];
        EnemySet_ClearFollowFlag(set);
        break;
    case 0x2A:
        KEEP_PLACE();
    case 0x2D:
        set->hp = o->hp;
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x11] = o->hitterIndex;
        gNetMsg.b[0x10] = o->hitterOwnerIndex;
        gNetMsg.b[0x1D] = o->grabAnswer;
        gNetMsg.b[0x1E] = set->dead;
        PACK_PLACE(0x12);
        PACK(o->posture, 4);
        PACK(o->hitterType, 5);
        PACK(o->hitterOwnerType, 5);
        PACK(o->hitStrength, 3);
        PACK(o->hitKind, 5);
        PACK(o->hitWhere, 1);
        knock = o->knockDown;
        if (knock >= 0x400) {
            knock = 0x3FF;
        }
        PACK((s16)knock, 10);
        EnemySet_ClearFollowFlag(set);
        break;
    case 0x2E:
        KEEP_PLACE();
    case 0x2F:
        for (i = 0; i < 2; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[3 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x14] = o->grabAnswer;
        PACK_PLACE(0xC);
        PACK(o->hitWhere, 2);
        gNetMsg.b[0x15] = o->targetIndex;
        if (((Thing *)o->found)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x15] |= 0x80;
        }
        set->target = gNetMsg.b[0x15];
        break;
    case 0x32:
        gNetMsg.b[4] = o->index;
        gNetMsg.b[5] = o->unkC2B;
        set->hiddenStep = gNetMsg.b[5];
        break;
    case 0x34:
        gNetMsg.b[4] = o->index;
        gNetMsg.b[5] = gEnemySets[o->set].unk39;
        set->unk39 = gNetMsg.b[5];
        break;
    case 0x35:
        KEEP_POINT();
        end = 0;
        encode_float_xyz(o->pos, &gNetMsg.b[4], 0, &end);
        break;
    case 0x37:
        set->target = o->foundIndex;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[0xA + i] = o->act[i];
        }
        gNetMsg.h[2] = o->timer0;
        gNetMsg.h[3] = o->timer3;
        gNetMsg.b[8] = o->targetIndex;
        if (o->targetIsNpc == 1) {
            gNetMsg.b[8] |= 0x80;
        }
        break;
    case 0x38:
        gNetMsg.b[4] = o->nextNode;
        gNetMsg.b[5] = o->node;
        break;
    case 0x3B:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer1;
        gNetMsg.b[0x10] = o->act[0];
        gNetMsg.b[0x11] = o->act[1];
        gNetMsg.b[0x12] = o->nextNode;
        Enemy_PackInterestRows(o, &gNetMsg.b[0x14]);
        break;
    case 0x3C:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x10] = o->act[0];
        gNetMsg.b[0x11] = o->act[1];
        if (o->kind == ENEMY_THANATOS) {
            gNetMsg.h[7] = o->unk_D56;
        }
        break;
    case 0x3D:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer1;
        gNetMsg.b[0x10] = o->act[0];
        gNetMsg.b[0x11] = o->act[1];
        break;
    case 0x3E:
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[7] = o->rot[1];
        gNetMsg.b[0x16] = o->hitterType;
        gNetMsg.b[0x17] = o->hitterIndex;
        gNetMsg.b[0x18] = o->hitterOwnerType;
        gNetMsg.b[0x19] = o->hitterOwnerIndex;
        gNetMsg.b[0x1A] = o->hitKind;
        gNetMsg.b[0x1C] = o->hitMotion;
        gNetMsg.b[0x1B] = o->hitWhere;
        gNetMsg.b[0x14] = o->act[1];
        gNetMsg.h[8] = o->hp;
        gNetMsg.h[9] = o->knockDown;
        break;
    case 0x3F:
        KEEP_PLACE();
        set->hp = o->hp;
        gNetMsg.h[2] = o->hp;
        gNetMsg.b[6] = o->hitterType;
        gNetMsg.b[7] = o->hitterIndex;
        gNetMsg.b[8] = o->hitterOwnerType;
        gNetMsg.b[9] = o->hitterOwnerIndex;
        gNetMsg.b[0xA] = o->hitKind;
        gNetMsg.b[0xC] = o->hitMotion;
        gNetMsg.b[0xB] = o->hitWhere;
        break;
    case 0x40:
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.h[8] = o->timer1;
        gNetMsg.b[0x1A] = o->act[0];
        gNetMsg.b[0x1B] = o->act[1];
        gNetMsg.b[0x1C] = 0;
        gNetMsg.b[0x1D] = o->act[3];
        gNetMsg.b[0x1E] = o->targetIndex;
        Enemy_PackInterestRows(o, &gNetMsg.b[0x12]);
        break;
    case 0x41:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer3;
        gNetMsg.b[0x10] = o->act[1];
        gNetMsg.b[0x11] = o->nextNode;
        if (o->kind == ENEMY_THANATOS) {
            gNetMsg.b[0x12] = o->unkD1C[6];
        }
        break;
    case 0x42:
        KEEP_PLACE();
        set->hp = o->hp;
        set->dead |= 1;
        /* match: the low byte of the s16, read as a byte; a plain read loads the halfword */
        gNetMsg.b[4] = *(u8 *)&o->unkCE8;
        break;
    case 0x43:
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0xE] = o->act[1];
        break;
    case 0x44:
        KEEP_PLACE();
        gNetMsg.b[4] = o->nextNode;
        gNetMsg.b[5] = o->node;
        break;
    case 0x45:
        KEEP_PLACE();
        set->hp = o->hp;
        gNetMsg.h[2] = o->hp;
        gNetMsg.b[6] = o->hitterType;
        gNetMsg.b[7] = o->hitterIndex;
        gNetMsg.b[8] = o->hitterOwnerType;
        gNetMsg.b[9] = o->hitterOwnerIndex;
        gNetMsg.b[0xA] = o->hitKind;
        gNetMsg.b[0xC] = o->hitMotion;
        gNetMsg.b[0xB] = o->hitWhere;
        break;
    case 0x46:
    case 0x59:
        KEEP_PLACE();
        set->hp = o->hp = -1;
        gNetMsg.b[4] = o->act[1];
        gNetMsg.b[0xB] = o->hitWhere;
        gNetMsg.b[5] = o->hitStrength;
        gNetMsg.b[6] = o->hitterType;
        gNetMsg.b[7] = o->hitterIndex;
        gNetMsg.b[8] = o->hitterOwnerType;
        gNetMsg.b[9] = o->hitterOwnerIndex;
        gNetMsg.b[0xA] = o->hitKind;
        gNetMsg.b[0xC] = o->hitMotion;
        break;
    case 0x47:
        KEEP_PLACE();
        set->hp = o->hp;
        gNetMsg.b[0xE] = o->act[0];
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        /* match: doorId is signed; the game reads it unsigned here */
        gNetMsg.b[0xF] = *(u8 *)&o->doorId;
        break;
    case 0x48:
        gNetMsg.b[4] = o->act[0];
        gNetMsg.b[5] = o->act[1];
        break;
    case 0x4A:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer3;
        gNetMsg.b[0x10] = o->act[1];
        gNetMsg.b[0x11] = o->unkCDB[0x17];
        break;
    case 0x50:
        gNetMsg.b[4] = o->room;
        /* match: doorId is signed; the game reads it unsigned here */
        gNetMsg.b[5] = *(u8 *)&o->doorId;
        break;
    case 0x51:
        break;
    case 0x57:
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x16] = o->act[0];
        gNetMsg.b[0x17] = o->act[1];
        gNetMsg.b[0x18] = o->act[3]; /* the next line writes over it */
        gNetMsg.b[0x18] = o->unkD6D[2];
        gNetMsg.b[0x19] = o->targetIndex;
        Enemy_PackInterestRows(o, &gNetMsg.b[0xE]);
        break;
    case 0x58:
        gNetMsg.b[5] = set->dead;
        gNetMsg.b[4] = o->targetIndex;
        EnemySet_ClearFollowFlag(set);
        break;
    }
}
