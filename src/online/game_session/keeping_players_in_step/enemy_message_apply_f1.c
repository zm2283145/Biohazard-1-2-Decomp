// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_apply_f1.c */
/* Enemies online, File 1: taking over a message about one. */

#include "enemy_net_message_f1.h"
#include "enums/enemy_type.h"
#include "game.h"

/* The enemy's record as a zombie has it.
   File 1 only. */
#define ZOMBIE_PART(e) ((EnemyZombiePart *)(e))

/* The two timers of the slide to a place a message gave, by number.
   File 1 only. */
#define SLIDE_TIMERS(e) (&(e)->slideTimer0)

/* Takes over a message of another player's machine about an enemy: what it says of place, health and target goes to
   the enemy's set, and, when that enemy is out in this room, to the enemy too. One that is far from the place the
   message gives slides there where it can. Kinds 0x50 to 0x54 bring back, move, hurt or kill the enemy, if its set
   may take them. Messages of this machine itself are left out.
   File 1 only. */
void decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate(s32 from, u8 *msg, s32 unused) {
    s8 end;
    s32 pos[3];
    f32 point[3];
    EnemyVec dirA;
    EnemyVec dirB;
    s32 bits[16];
    s32 players[4];
    s32 npcs[6];
    u8 *at;
    Thing *e;
    EnemySet *set;
    EnemyNetMsg *m;
    u8 kind = msg[0];
    s8 i;
    s16 damage;
    Thing *killer;
    u8 dead;
    u8 type;
    s32 who;
    s16 health;
    u8 n;
    Thing *by;
    s16 left;
    EnemyHitDef *def;
    EnemyReturnPlace *place;

    if (msg[2] == gGame.playerNo) {
        return;
    }
    m = (EnemyNetMsg *)(msg + 4);
    n = msg[3];
    set = &gEnemySets[n];
    e = NULL;
    switch (kind) {
    case 0:
        end = 0;
        at = &m->b[0xA];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->target = m->b[0x22];
        set->posture = bits[0];
        set->dead = m->b[0x23];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                SLIDE_TIMERS(e)[i] = m->h[2 + i];
            }
            e->slideHeading = m->h[4];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[4];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                for (i = 0; i < 2; i++) {
                    TIMERS(e)[i] = m->h[2 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
            Enemy_SetTargetById(e, m->b[0x22]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 1:
        end = 0;
        at = &m->b[0xA];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->target = m->b[0x18];
        set->posture = bits[0];
        set->dead = m->b[0x19];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                SLIDE_TIMERS(e)[i] = m->h[2 + i];
            }
            e->slideHeading = m->h[4];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[4];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                for (i = 0; i < 2; i++) {
                    TIMERS(e)[i] = m->h[2 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0x18]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 2:
        end = 0;
        at = &m->b[0xE];
        at = decode_int_xyz(pos, at, 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->dead = m->b[0x19];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->hitterOwnerIndex = m->b[0xD];
            e->hitterIndex = m->b[0xC];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterOwnerType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitStrength = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitKind = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitWhere = bits[0];
            read_low_order_integer_bits(&bits[0], at, end, 10, &end);
            e->knockDown = bits[0];
            e->partner = Enemy_FindAttacker(e);
            e->contactFlags |= 1;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 6:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 2, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[3];
        set->target = m->b[0xB];
        set->posture = bits[0];
        set->dead = m->b[0x24];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[2];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                e->timer0 = e->timer2 = e->timer3 = 0;
                e->timer1 = m->h[2];
            }
            e->posture = bits[0];
            WALL_PART(e)->way[0] = (s8)m->b[8];
            WALL_PART(e)->way[1] = (s8)m->b[9];
            WALL_PART(e)->way[2] = (s8)m->b[0xA];
            Enemy_AlignToFloorByType(e);
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0xB]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 7:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 2, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[3];
        set->target = m->b[0xB];
        set->posture = bits[0];
        set->dead = m->b[0x1A];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[2];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                e->timer0 = e->timer2 = e->timer3 = 0;
                e->timer1 = m->h[2];
            }
            e->posture = bits[0];
            WALL_PART(e)->way[0] = (s8)m->b[8];
            WALL_PART(e)->way[1] = (s8)m->b[9];
            WALL_PART(e)->way[2] = (s8)m->b[0xA];
            Enemy_AlignToFloorByType(e);
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0xB]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 8:
        set->hp = m->h[0];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            gEnemySetTimer[e->set] = 0xFF;
            e->hp = m->h[0];
        }
        break;
    case 9:
        gEnemySetTimer[n] = m->b[0];
        gEnemySetTimer[n]++;
        if (gEnemySetTimer[n] == 0xFF) {
            gEnemySetTimer[n] = 0xFE;
        }
        set->unk21 = m->b[1];
        break;
    case 0xA:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->dead = m->b[0x14];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->posture = set->posture;
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0xE:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 1;
            e->act[1] = m->b[0x14];
            e->act[2] = 0;
            e->act[3] = 0;
            e->nextNode = m->b[0x16];
            Nav_GetNodePos(e->goalPos, e->nextNode);
            e->unkD1C[5] = m->b[0x15];
            e->unkD23 = m->b[0x17];
            e->unkD24 = m->b[0x18];
            for (i = 0; i < 4; i++) {
                e->interest[0][i] = m->h[4 + i];
            }
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[9];
            e->slideHeading = m->h[8];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[8];
            }
        }
        break;
    case 0x11:
        set->rot[1] = m->h[6];
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->hp = m->h[7];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->contactFlags |= 1;
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[6];
            e->hp = m->h[7];
            e->act[0] = 3;
            e->act[1] = m->b[0x12];
            e->act[2] = 0;
            e->act[3] = 0;
            e->timer2 = m->h[4];
            e->hitWhere = m->b[0x19];
            e->hitStrength = m->b[0x13];
            e->hitterType = m->b[0x14];
            e->hitterIndex = m->b[0x15];
            e->hitterOwnerType = m->b[0x16];
            e->hitterOwnerIndex = m->b[0x17];
            e->hitKind = m->b[0x18];
            e->hitMotion = m->b[0x1A];
            e->unkD1C[5] = m->b[0x1B];
            e->unkD1C[9] = m->b[0x1C];
            if ((WALL_PART(e)->holdsTarget = m->h[5]) != 0) {
                e->targetIndex = m->b[0x1D];
            }
            e->knockDown = m->h[8];
        }
        break;
    case 0x12:
        set->rot[1] = m->h[4];
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->unkD1C[5] = m->b[0xA];
            e->unkD1C[9] = m->b[0xB];
            e->targetIndex = m->b[0xC];
            e->unkD1C[10] = m->b[0xD];
        }
        break;
    case 0x13:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 5;
            e->act[1] = m->b[0x12];
            e->act[2] = 0;
            e->act[3] = 0;
            e->targetIndex = m->b[0x13];
            e->targetIsNpc = 0;
            e->target = &gPlayers[e->targetIndex];
            for (i = 0; i < 4; i++) {
                e->interest[0][i] = m->h[5 + i];
            }
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x14:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->act[0] = 2;
            e->act[1] = 3;
            e->act[2] = e->act[3] = 0;
            e->unkC37 = 1;
            e->contactFlags |= 1;
        }
        break;
    case 0x18:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
                e->interest[0][i] = m->h[4 + i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x19:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[2 + i];
            }
            at = &m->b[8];
            end = 0;
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
        }
        break;
    case 0x1C:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 1;
            e->act[1] = m->b[2];
            e->act[2] = 0;
            e->act[3] = 0;
            e->timer1 = m->h[0];
            e->unk_CE7 = m->b[3];
        }
        break;
    case 0x1D:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->contactFlags |= 1;
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->unkCE4 = m->h[6];
            e->hp = m->h[5];
            e->hitterType = m->b[0xE];
            e->hitterIndex = m->b[0xF];
            e->hitterOwnerType = m->b[0x10];
            e->hitterOwnerIndex = m->b[0x11];
            e->hitKind = m->b[0x12];
            e->act[0] = 3;
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
        }
        break;
    case 0x1E:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hiddenStep = m->b[7];
        break;
    case 0x1F:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->unk43[0] = m->b[0x14];
        set->dead = m->b[0x15];
        set->unk39 = m->b[0x16];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->unkD7B = m->b[0x16];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x20:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->unk43[0] = m->b[0x14];
        set->dead = m->b[0x15];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x21:
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->dead = m->b[0xC];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x22:
        end = 0;
        decode_int_xyz(pos, &m->b[6], 0, &end);
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            e->rot[1] = m->h[2];
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            switch (set->type) {
            case ENEMY_ZOMBIE:
                *(EnemyVec *)ZOMBIE_PART(e)->placeBefore = *(EnemyVec *)e->pos;
                break;
            }
        }
        break;
    case 0x23:
        end = 0;
        decode_int_xyz(pos, &m->b[4], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->room = m->b[0];
        set->place = m->b[1];
        /* match: the s16 at 0x3E of the set, which has no member of its own yet */
        *(s16 *)&set->unk3B[3] = m->h[1];
        set->routeNode = m->b[0xB];
        set->unk39 = 0;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->room = m->b[0];
            EnemySet_ApplyToEnemy(e, set);
        }
        break;
    case 0x28:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[3];
        set->target = m->b[0x17];
        set->dead = m->b[0x18];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 2; i++) {
                e->slideAct[i] = m->b[i];
                SLIDE_TIMERS(e)[i] = m->h[1 + i];
            }
            e->slideAct[3] = m->b[3];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                e->act[3] = m->b[0x16];
                for (i = 0; i < 2; i++) {
                    e->act[i] = m->b[i];
                    TIMERS(e)[i] = m->h[1 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0x17]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2B:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->target = m->b[0x17];
        set->dead = m->b[0x18];
        set->posture = bits[0];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[3] = m->b[0x16];
            e->posture = bits[0];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0x17]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x29:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[3];
        set->target = m->b[0x21];
        set->dead = m->b[0x22];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 2; i++) {
                e->slideAct[i] = m->b[i];
                SLIDE_TIMERS(e)[i] = m->h[1 + i];
            }
            e->slideAct[2] = 0;
            e->slideAct[3] = m->b[3];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                e->act[3] = m->b[0x20];
                for (i = 0; i < 2; i++) {
                    e->act[i] = m->b[i];
                    TIMERS(e)[i] = m->h[1 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
            Enemy_SetTargetById(e, m->b[0x21]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2C:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->target = m->b[0x21];
        set->dead = m->b[0x22];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[3] = m->b[0x20];
            e->posture = bits[0];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
            Enemy_SetTargetById(e, m->b[0x21]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2A:
        end = 0;
        at = &m->b[0xE];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        dead = set->dead;
        set->dead = m->b[0x1A];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->hitterOwnerIndex = m->b[0xC];
            e->hitterIndex = m->b[0xD];
            e->grabAnswer = m->b[0x19];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterOwnerType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitStrength = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitKind = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 1, &end);
            e->hitWhere = bits[0];
            read_low_order_integer_bits(&bits[0], at, end, 10, &end);
            e->knockDown = bits[0];
            e->partner = Enemy_FindAttacker(e);
            e->contactFlags |= 1;
            if ((set->dead & 8) && !(dead & 8)) {
                create_three_model_works(e, 3);
            }
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2D:
        end = 0;
        at = &m->b[0xE];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->hp = m->h[5];
        set->dead = m->b[0x1A];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
            e->hp = m->h[5];
            e->hitterOwnerIndex = m->b[0xC];
            e->hitterIndex = m->b[0xD];
            e->grabAnswer = m->b[0x19];
            e->posture = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterOwnerType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitStrength = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitKind = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 1, &end);
            e->hitWhere = bits[0];
            read_low_order_integer_bits(&bits[0], at, end, 10, &end);
            e->knockDown = bits[0];
            e->partner = Enemy_FindAttacker(e);
            e->contactFlags |= 1;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2E:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[3];
        set->target = m->b[0x11];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[3];
            e->grabAnswer = m->b[0x10];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            read_low_order_integer_bits(&bits[0], at, end, 2, &end);
            e->hitWhere = bits[0];
            Enemy_SetTargetById(e, m->b[0x11]);
            e->found = e->target;
            e->act[2] = 0;
        }
        break;
    case 0x2F:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        set->target = m->b[0x11];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->grabAnswer = m->b[0x10];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            read_low_order_integer_bits(&bits[0], at, end, 2, &end);
            e->hitWhere = bits[0];
            Enemy_SetTargetById(e, m->b[0x11]);
            e->found = e->target;
            e->act[2] = 0;
        }
        break;
    case 0x32:
        set->hiddenStep = m->b[1];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->unkC2B = m->b[1];
        }
        break;
    case 0x33:
        end = 0;
        decode_int_xyz(pos, &m->b[2], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->room = m->b[0];
        set->place = m->b[1];
        set->unk39 = 0;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->room = m->b[0];
            EnemySet_ApplyToEnemy(e, set);
        }
        break;
    case 0x34:
        set->unk39 = m->b[1];
        break;
    case 0x35:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->unk39 = 0;
        break;
    case 0x36:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 2;
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitShape = (void *)D_0023A7F4[0];
            e->hp = -1;
        }
        break;
    case 0x37:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[6 + i];
            }
            e->targetIndex = m->b[4] & ~0x80;
            if (m->b[4] & 0x80) {
                e->targetIsNpc = 1;
                e->target = &gNpcPool[e->targetIndex % 10];
            } else {
                e->targetIsNpc = 0;
                e->target = &gPlayers[e->targetIndex & 3];
            }
        }
        break;
    case 0x38:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->nextNode = m->b[0];
            e->node = m->b[1];
        }
        break;
    case 0x39:
        set->routeNode = m->b[0];
        break;
    case 0x3A:
        end = 0;
        decode_int_xyz(pos, &m->b[4], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->room = m->b[0];
        set->place = m->b[1];
        /* match: the s16 at 0x3E of the set, which has no member of its own yet */
        *(s16 *)&set->unk3B[3] = m->h[1];
        set->unk39 = 0;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->room = m->b[0];
            EnemySet_ApplyToEnemy(e, set);
        }
        break;
    case 0x3B:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->timer1 = m->h[5];
            e->act[0] = m->b[0xC];
            e->act[1] = m->b[0xD];
            e->act[2] = 0;
            e->act[3] = 0;
            e->nextNode = m->b[0xE];
            Nav_GetNodePos(e->goalPos, e->nextNode);
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[5];
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
            if (e->kind == ENEMY_THANATOS) {
                e->unkD65 = 1;
            }
        }
        break;
    case 0x3C:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->act[0] = m->b[0xC];
            e->act[1] = m->b[0xD];
            e->act[2] = 0;
            e->act[3] = 0;
            if (e->kind == ENEMY_THANATOS) {
                e->unk_D56 = m->h[5];
            }
        }
        break;
    case 0x3D:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->timer1 = m->h[5];
            e->act[0] = m->b[0xC];
            e->act[1] = m->b[0xD];
            e->act[2] = 0;
            e->act[3] = 0;
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[5];
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x3E:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[5];
        set->hp = m->h[6];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->contactFlags |= 1;
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[5];
            e->hp = m->h[6];
            e->act[0] = 3;
            e->act[1] = m->b[0x10];
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitterType = m->b[0x12];
            e->hitterIndex = m->b[0x13];
            e->hitterOwnerType = m->b[0x14];
            e->hitterOwnerIndex = m->b[0x15];
            e->hitKind = m->b[0x16];
            e->hitMotion = m->b[0x18];
            e->hitWhere = m->b[0x17];
            e->knockDown = m->h[7];
        }
        break;
    case 0x3F:
        set->hp = m->h[6];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            ZOMBIE_PART(e)->hitByMessage = 1;
            e->hp = m->h[0];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hitWhere = m->b[7];
        }
        break;
    case 0x40:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->timer1 = m->h[6];
            e->act[0] = m->b[0x16];
            e->act[1] = m->b[0x17];
            e->act[2] = 0;
            e->act[3] = m->b[0x19];
            e->targetIndex = m->b[0x1A];
            e->target = &gPlayers[e->targetIndex];
            Enemy_UnpackInterestRows(e, &gNetMsg.h[9]);
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[6];
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x41:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->timer3 = m->h[5];
            e->nextNode = m->b[0xD];
            Nav_GetNodePos(e->goalPos, e->nextNode);
            e->act[0] = 2;
            e->act[1] = m->b[0xC];
            e->act[2] = 0;
            e->act[3] = 0;
            if (e->kind == ENEMY_THANATOS) {
                e->unkD1C[5] = m->b[0xE];
            }
        }
        break;
    case 0x42:
        set->hp = -1;
        set->dead = 1;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->noHitTimer = 0xFF;
            e->contactFlags |= 1;
            /* match: a byte store into the s16; a plain store writes the halfword */
            *(u8 *)&e->unkCE8 = m->b[0];
            e->act[0] = 4;
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
            e->hp = -1;
        }
        break;
    case 0x43:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 1;
            e->act[1] = m->b[0xA];
            e->act[2] = 0;
            e->act[3] = 0;
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x44:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->nextNode = m->b[0];
            e->node = m->b[1];
            Nav_GetNodePos(e->goalPos, e->nextNode);
        }
        break;
    case 0x45:
        set->hp = m->h[0];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->unkD2C = 1;
            e->hp = m->h[0];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hitWhere = m->b[7];
        }
        break;
    case 0x46:
        set->hp = -1;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->noHitTimer = 0xFF;
            e->contactFlags |= 1;
            e->act[0] = 4;
            e->act[1] = m->b[0];
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitWhere = m->b[7];
            e->hitStrength = m->b[1];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hp = -1;
        }
        break;
    case 0x47:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->doorId = m->b[0xB];
            e->act[0] = m->b[0xA];
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x48:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = m->b[0];
            e->act[1] = m->b[1];
            e->act[2] = 0;
            e->act[3] = 0;
        }
        break;
    case 0x49:
        gEnemySetTimer[set->index] = m->b[0];
        break;
    case 0x4A:
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->timer3 = m->h[5];
            e->unkCDB[0x17] = m->b[0xD];
            e->act[0] = 2;
            e->act[1] = m->b[0xC];
            e->act[2] = 0;
            e->act[3] = 0;
        }
        break;
    case 0x4C:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hiddenStep = m->b[7];
        break;
    case 0x4D:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hp = m->h[4];
        set->dead = m->b[0xA];
        set->routeNode = m->b[7];
        if (set->type == ENEMY_ZOMBIE && set->unk46 == 1) {
            set->unk39 = 0;
        }
        break;
    case 0x4E:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hp = m->h[4];
        set->dead = m->b[0xA];
        set->routeNode = m->b[7];
        break;
    case 0x4F:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hiddenStep = m->b[7];
        set->routeNode = m->b[8];
        break;
    case 0x50:
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 0)) {
            set->dead = 0;
            if (set->hp <= 0) {
                set->hp = 1;
            }
            gEnemySetTimer[set->index] = 0xFF;
            if (e != NULL) {
                if (e->hp <= 0) {
                    e->hp = 1;
                }
                e->color[0] = e->color[1] = e->color[2] = e->color[3] = 0xFF;
                e->room = m->b[0];
                e->doorId = m->b[1];
                resolve_interaction_pose_through_two_id_banks_candidate(m->b[1], e, e->pos, &e->standHeading, 0);
                e->rot[1] = e->standHeading;
                Enemy_RunDoorAction(e);
            }
        }
        break;
    case 0x51:
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 0)) {
            Enemy_PickRoutePoint(point, (s8)m->b[0], (s8)set->room);
            set->room = m->b[0];
            set->place = m->b[1];
            set->unk39 = 0;
            set->pos[0] = point[0];
            set->pos[1] = point[1];
            set->pos[2] = point[2];
            set->dead = 0;
            if (set->hp <= 0) {
                set->hp = 1;
            }
            gEnemySetTimer[set->index] = 0xFF;
            if (e != NULL) {
                e->room = m->b[0];
                e->pos[0] = point[0];
                e->pos[1] = point[1];
                e->pos[2] = point[2];
                if (e->hp <= 0) {
                    e->hp = 1;
                }
                e->color[0] = e->color[1] = e->color[2] = e->color[3] = 0xFF;
                EnemySet_ApplyToEnemy(e, set);
            }
        }
        break;
    case 0x52:
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 1)) {
            if (e != NULL) {
                if (e->hp != 0x7FFF && e->hp > 0) {
                    damage = m->h[2];
                    if (damage >= e->hp) {
                        damage = e->hp - 1;
                    }
                }
                who = (u16)m->h[0];
                switch ((u8)(who >> 12)) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
                case 4:
                    type = 5;
                    break;
                case 5:
                    type = 9;
                    break;
                default:
                    type = 0xFF;
                    break;
                }
                e->hitterOwnerType = type;
                e->hitterOwnerIndex = (u16)who & 0xFFF;
                e->hitterType = type;
                e->hitterIndex = (u16)who & 0xFFF;
                if ((by = Enemy_FindAttacker(e)) == NULL) {
                    dirA.x = dirA.y = dirA.z = 0;
                } else {
                    dirA = *(EnemyVec *)by->pos;
                }
                Vec3_Sub(&dirA.x, e->pos, &dirA.x);
                flvecNormalize(&dirA);
                switch ((m->b[3] >> 3) & 3) {
                case 0:
                    def = &D_006E7C90[m->b[2]];
                    break;
                case 1:
                    def = &D_006E0750[m->b[2]];
                    break;
                case 2:
                    def = &D_006D6010[m->b[2]];
                    break;
                default:
                    def = &D_006E7C90[m->b[2]];
                    break;
                }
                e->partner = by;
                *(EnemyVec *)e->hitPos = *(EnemyVec *)e->pos;
                *(EnemyVec *)e->hitDir = dirA;
                e->damage = (s16)damage;
                e->hitStop = def->hitStop;
                e->unk13D = def->hitEffect;
                e->hitMotion = 0;
                e->hitPending = 0;
                e->hitStrength = m->b[3] & 3;
                if (m->b[3] & 4) {
                    e->hitKind = 9;
                } else {
                    e->hitKind = def->hitKind;
                }
                e->hitWeapon = m->b[2];
                e->hitFlags = def->hitFlags;
                *(s32 *)e->unk144 = 0;
                e->unk14C = 0;
                e->unk14D = 0;
                e->staggerDamage = 0;
                Enemy_DispatchHitReaction(e);
                health = e->hp;
            } else {
                if (set->hp != 0x7FFF && set->hp > 0) {
                    if ((set->hp -= m->h[2]) <= 0) {
                        set->hp = 1;
                    }
                }
                health = set->hp;
            }
            set->hp = health;
            set->dead &= ~1;
            gEnemySetTimer[set->index] = 0xFF;
        }
        break;
    case 0x53:
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 2)) {
            if (e != NULL) {
                left = e->hp;
                who = (u16)m->h[0];
                switch ((u8)(who >> 12)) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
                case 4:
                    type = 5;
                    break;
                case 5:
                    type = 9;
                    break;
                default:
                    type = 0xFF;
                    break;
                }
                e->hitterOwnerType = type;
                e->hitterOwnerIndex = (u16)who & 0xFFF;
                e->hitterType = type;
                e->hitterIndex = (u16)who & 0xFFF;
                if ((killer = Enemy_FindAttacker(e)) == NULL) {
                    dirB.x = dirB.y = dirB.z = 0;
                } else {
                    dirB = *(EnemyVec *)killer->pos;
                }
                Vec3_Sub(&dirB.x, e->pos, &dirB.x);
                flvecNormalize(&dirB);
                switch ((m->b[3] >> 3) & 3) {
                case 0:
                    def = &D_006E7C90[m->b[2]];
                    break;
                case 1:
                    def = &D_006E0750[m->b[2]];
                    break;
                case 2:
                    def = &D_006D6010[m->b[2]];
                    break;
                default:
                    def = &D_006E7C90[m->b[2]];
                    break;
                }
                e->partner = killer;
                *(EnemyVec *)e->hitPos = *(EnemyVec *)e->pos;
                *(EnemyVec *)e->hitDir = dirB;
                e->damage = (s16)left;
                e->hitStop = def->hitStop;
                e->unk13D = def->hitEffect;
                e->hitMotion = 0;
                e->hitPending = 0;
                e->hitStrength = m->b[3] & 3;
                if (m->b[3] & 4) {
                    e->hitKind = 9;
                } else {
                    e->hitKind = def->hitKind;
                }
                e->hitWeapon = m->b[2];
                e->hitFlags = def->hitFlags;
                *(s32 *)e->unk144 = 0;
                e->unk14C = 0;
                e->unk14D = 0;
                e->staggerDamage = 0;
                Enemy_DispatchHitReaction(e);
                health = e->hp;
                e->unkB9E = m->b[4];
            } else {
                set->hp = 0;
                health = 0;
            }
            set->hp = health;
            set->dead = 1;
            EnemySet_StartRandomTimer(set->index, set->unk4F);
            set->unk21 = m->b[4];
        }
        break;
    case 0x54:
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 2)) {
            if (e != NULL) {
                e->hp = 0;
                e->unkB9E = m->b[0];
                Enemy_RunFlagAction(e, m->b[1]);
            }
            set->hp = 0;
            set->dead = 1;
            EnemySet_StartRandomTimer(set->index, set->unk4F);
            set->unk21 = m->b[0];
        }
        break;
    case 0x55:
        if ((place = (EnemyReturnPlace *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(m->b[1], m->b[2], m->b[0])) != NULL) {
            set->pos[0] = place->pos[0];
            set->pos[1] = place->pos[1];
            set->pos[2] = place->pos[2];
            set->rot[1] = place->yaw;
            set->hp = set->maxHp;
            set->unk39 = 0;
            set->dead = 0;
            set->unk43[0] = place->variant;
            if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
                e->pos[0] = place->pos[0];
                e->pos[1] = place->pos[1];
                e->pos[2] = place->pos[2];
                e->rot[1] = place->yaw;
                e->hp = e->maxHp;
                e->act[0] = 5;
                e->act[1] = place->step;
                e->act[2] = 0;
                e->act[3] = 0;
            }
            gEnemySetTimer[set->index] = 0xFF;
        }
        break;
    case 0x57:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            set->pos[0] = m->h[0];
            set->pos[1] = m->h[1];
            set->pos[2] = m->h[2];
            set->rot[1] = m->h[4];
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->unkD6D[2] = m->b[0x14];
            e->act[0] = m->b[0x12];
            e->act[1] = m->b[0x13];
            e->act[2] = 0;
            e->act[3] = 0;
            e->targetIsNpc = 0;
            e->targetIndex = m->b[0x15];
            e->target = &gPlayers[e->targetIndex];
            Enemy_UnpackInterestRows(e, &gNetMsg.h[7]);
        }
        break;
    case 0x58:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            set->dead = m->b[1];
            e->targetIndex = m->b[0];
            e->target = &gPlayers[e->targetIndex];
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x59:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL && e->act[0] != 4) {
            set->hp = -1;
            e->noHitTimer = 0xFF;
            e->contactFlags |= 1;
            e->act[0] = 4;
            e->act[1] = m->b[0];
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitWhere = m->b[7];
            e->hitStrength = m->b[1];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hp = -1;
        }
        break;
    }
    if (e != NULL) {
        *(EnemyVec *)e->prevPos = *(EnemyVec *)e->pos;
    }
}
