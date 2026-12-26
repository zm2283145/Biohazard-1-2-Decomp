// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_walk_messages_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's online messages 0, 1, 14, 19, 64, 67 and 68 about an enemy's step, sending the message that was written, and
   telling the others that an enemy set goes to another room. */

#include "common.h"
#include "enums/enemy_type.h"
#include "enemy_walk_messages_f2.h"

/* Message 0, write: the enemy's actions, timers, place and who it is interested in, in two groups.
   Runs when Enemy_WriteMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WritePlaceStepMsg0(ActorF2 *o, NetRecord *rec) {
    s8 left;
    u8 *p;
    u16 i;

    rec->posX = (s32)o->pos[0];
    rec->posY = (s32)o->pos[1];
    rec->posZ = (s32)o->pos[2];
    rec->heading = o->rot[1];
    rec->unk20 = o->unkBBB;
    for (i = 0; i < 4; i++) {
        ((StepMsgStart *)gNetMsg)->act[i] = o->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((StepMsgStart *)gNetMsg)->timer[i] = (&o->timer0)[i];
    }
    D_0071A00C[0] = o->rot[1];
    D_00760627[0] = rec->unk45;
    left = 0;
    p = encode_float_xyz(o->pos, D_0071A00E, 0, &left);
    p = append_low_order_integer_bits(o->unkBBB, p, left, 4, &left);
    p = Enemy_PackInterest(o, p, left, &left, 0, 4);
    Enemy_PackInterest(o, p, left, &left, 1, 4);
    D_00760626[0] = o->targetIndex;
    if (o->unkC42 == 1) {
        D_00760626[0] |= 0x80;
    }
    rec->unk7 = D_00760626[0];
    EnemySet_ClearFollowFlag(rec);
}

/* Message 1, write: message 0 with the interest in one group.
   Runs when Enemy_WriteMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WritePlaceStepMsg1(ActorF2 *o, NetRecord *rec) {
    s8 left;
    u8 *p;
    u16 i;

    rec->posX = (s32)o->pos[0];
    rec->posY = (s32)o->pos[1];
    rec->posZ = (s32)o->pos[2];
    rec->heading = o->rot[1];
    rec->unk20 = o->unkBBB;
    for (i = 0; i < 4; i++) {
        ((StepMsgStart *)gNetMsg)->act[i] = o->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((StepMsgStart *)gNetMsg)->timer[i] = (&o->timer0)[i];
    }
    D_0071A00C[0] = o->rot[1];
    D_0076061D[0] = rec->unk45;
    left = 0;
    p = encode_float_xyz(o->pos, D_0071A00E, 0, &left);
    p = append_low_order_integer_bits(o->unkBBB, p, left, 4, &left);
    Enemy_PackInterest(o, p, left, &left, 0, 4);
    D_0076061C[0] = o->targetIndex;
    if (o->unkC42 == 1) {
        D_0076061C[0] |= 0x80;
    }
    rec->unk7 = D_0076061C[0];
    EnemySet_ClearFollowFlag(rec);
}

/* Message 14, apply: starts a step of action 1 towards a nav point, at the place of the message, sliding there when it
   can. Returns the enemy or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyNodeStepMsg14(NetRecord *rec, NodeStepMsg *m) {
    ActorF2 *e;
    u16 i;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->act[0] = 1;
    e->act[1] = m->step;
    e->act[2] = 0;
    e->act[3] = 0;
    e->unkCB7 = m->node;
    Nav_GetNodePos(e->unkC60, e->unkCB7);
    e->unkD39 = m->unk15;
    e->unkD3B = m->unk17;
    e->unkD3C = m->unk18;
    for (i = 0; i < 4; i++) {
        e->unkC00[i] = m->interest[i];
    }
    for (i = 0; i < 4; i++) {
        e->unkCDA[i] = e->act[i];
    }
    e->unkCDE = 0;
    e->unkCE0 = m->unk12;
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

/* Message 19, apply: starts a step of action 5 against the player of the message, sliding to the place it gives.
   Returns the enemy or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyTargetStepMsg19(NetRecord *rec, WalkStepMsg *m) {
    ActorF2 *e;
    u16 i;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->act[0] = 5;
    e->act[1] = m->step;
    e->act[2] = 0;
    e->act[3] = 0;
    e->targetIndex = m->target;
    e->unkC42 = 0;
    e->target = &gPlayers[e->targetIndex];
    for (i = 0; i < 4; i++) {
        e->unkC00[i] = m->unkA[i];
    }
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

/* Message 64, apply: gives the enemy the place, actions, goal and target (a player or another enemy) of the message.
   Returns the enemy or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyChaseMsg64(NetRecord *rec, ChaseMsg *m) {
    ActorF2 *e;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    rec->heading = m->yaw;
    rec->unk1C = m->hp;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    e->timer1 = m->timer;
    e->act[0] = m->act[0];
    e->act[1] = m->act[1];
    e->act[2] = 0;
    e->act[3] = m->act[3];
    e->targetIndex = m->target;
    e->unkC60[0] = m->goal[0];
    e->unkC60[1] = m->goal[1];
    e->unkC60[2] = m->goal[2];
    e->pos[0] = m->pos[0];
    e->pos[1] = m->pos[1];
    e->pos[2] = m->pos[2];
    e->rot[1] = m->yaw;
    switch (m->targetKind) {
    case 0:
        e->target = &gPlayers[e->targetIndex];
        break;
    case 2:
        e->target = &gEnemyPool[e->targetIndex];
        break;
    default:
        e->target = gPlayers;
        break;
    }
    Enemy_UnpackInterestRows(e, m->rows);
    return e;
}

/* Message 67, apply: gives the enemy the actions of the message and slides it to its place; type 41 and Thanatos are
   put there at once. Returns the enemy or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyActionMsg67(NetRecord *rec, ActionStepMsg *m) {
    ActorF2 *e;
    u16 i;
    u16 k;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        e->act[i] = m->act[i];
    }
    e->act[2] = 0;
    if (e->kind == 0x29 || e->kind == ENEMY_THANATOS) {
        e->pos[0] = rec->posX;
        e->pos[1] = rec->posY;
        e->pos[2] = rec->posZ;
        return e;
    }
    for (k = 0; k < 4; k++) {
        e->unkCDA[k] = e->act[k];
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

/* Message 68, apply: message 67 with the nav points the enemy comes from and goes to, and two more bytes for type 33.
   Returns the enemy or NULL.
   Runs when Enemy_ApplyMessage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Enemy_ApplyNodeActionMsg68(NetRecord *rec, NodeActionMsg *m) {
    ActorF2 *e;
    u16 i;
    s16 k;

    rec->posX = m->pos[0];
    rec->posY = m->pos[1];
    rec->posZ = m->pos[2];
    rec->heading = m->yaw;
    if ((e = (ActorF2 *)Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        e->act[i] = m->act[i];
    }
    e->unkCB7 = m->node;
    e->unkCB6 = m->unkF;
    Nav_GetNodePos(e->unkC60, e->unkCB7);
    for (k = 0; k < 4; k++) {
        e->unkCDA[k] = e->act[k];
    }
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
    if (e->kind == 0x21) {
        e->unkBC7 = m->unk10;
        e->unkBC6 = m->unk11;
        Nav_GetNodePos((u8 *)e + 0xD30, e->unkC57);
    }
    return e;
}

/* Sends the message in gNetMsg about an enemy to the other players: only from the one who runs its room, and to 2, 3 or
   4 by the enemy's type. Messages 4 and 50 always go to 4.
   Runs when EnemySet_MoveThroughLinkAndTell, EnemySet_SendToRoom and conditionally_encode_actor_action_and_flush_changed_record_candidate call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_PublishNetMessage(ActorF2 *o) {
    s32 to = 2;

    switch (o->kind) {
    case 0xF:
    case ENEMY_QUEEN_LEECH:
    case ENEMY_REGIS_LICKER:
    case ENEMY_G_MUTANT:
    case 0x29:
    case 0x2A:
    case ENEMY_THANATOS:
    case 0x2C:
    case 0x2D:
    case 0x33:
    case 0x36:
    case 0x3A:
    case 0x40:
        to = 3;
        break;
    case 0x21:
        if (o->def == 0) {
            to = 3;
        }
        break;
    case 0x20:
        to = 3;
        if (gNetMsg[0] == 0x23) {
            to = 4;
        }
        break;
    }
    if (o->unkBB2 != 0) {
        if (test_registry_entity_owned_by_current_local_actor(2, o->set) == 0) {
            return;
        }
    } else if (gGame.playerNo != get_first_room_owner(o->room)) {
        return;
    }
    if (gNetMsg[0] == 0x32 || gNetMsg[0] == 4) {
        func_001AF000(8, gNetMsg, 0, 4);
    } else {
        func_001AF000(8, gNetMsg, 0, to);
    }
}

/* Moves an enemy's set to a point of another room and tells the other players (message 0x23). Only online, and not for
   a set that is another's.
   Runs when func_005DA620 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void EnemySet_SendToRoom(ActorF2 *o, s32 room, s32 step, s32 msg) {
    f32 pos[3];
    s8 left;
    NetRecord *set;

    if (is_session_submode_1_or_2() != 0 && o->unkBB4 != 1) {
        gNetMsg[0] = msg;
        D_0071A001[0] = D_006DC780[(s8)msg];
        D_0071A003[0] = o->set;
        set = (NetRecord *)&gEnemySets[o->set];
        if (Enemy_PickRoutePoint(pos, room, *(s8 *)&set->unk22) < 0) {
            pos[0] = set->posX;
            pos[1] = set->posY;
            pos[2] = set->posZ;
        }
        switch ((s8)msg) {
        case 0x23:
            D_0071A004[0] = room;
            D_0071A005[0] = step;
            D_0071A006[0] = 0;
            D_0071A00F[0] = set->unk40;
            left = 0;
            encode_float_xyz(pos, D_0071A008, 0, &left);
            break;
        }
        set->posX = pos[0];
        set->posY = pos[1];
        set->posZ = pos[2];
        set->unk22 = room;
        set->unk24 = step;
        set->unk3E = 0;
        set->unk39 = 0;
        Enemy_PublishNetMessage(o);
    }
}
