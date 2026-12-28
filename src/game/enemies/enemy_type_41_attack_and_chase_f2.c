// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_attack_and_chase_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 41 and the one like it (B): one frame, chasing, wandering, attacking. */

#include "common.h"
#include "enemy_type_41_attack_and_chase_f2.h"

s16 D_0074FFE0[8] = {
    6370, 5460, 5460, 5460, 5460, 0, 0, 0,
};

s16 D_0074FFF0[8] = {
    364, 728, 910, 910, 182, 0, 0, 0,
};

s16 D_007501D0[8] = {
    6370, 5460, 5460, 7280, 7280, 0, 0, 0,
};

s16 D_007501E0[8] = {
    364, 546, 364, 728, 728, 0, 0, 0,
};

void func_006FE170();
void func_006FE5E0();
void func_006FE870();
void func_006FE890();
void func_006FF070();
void func_006FF230();
void func_006FF6E0();
void func_00700190();
void func_00701870();
void func_00701A70();
void func_00701BC0();
void func_007027C0();

void (*D_0074FF30[12])(ActorF2 *) = {
    (void (*)(ActorF2 *))func_006FE170, (void (*)(ActorF2 *))func_006FE890, (void (*)(ActorF2 *))func_006FF230,
    (void (*)(ActorF2 *))func_00701A70, (void (*)(ActorF2 *))func_00701BC0, (void (*)(ActorF2 *))func_006FF070,
    (void (*)(ActorF2 *))func_006FF6E0, (void (*)(ActorF2 *))func_00700190, (void (*)(ActorF2 *))func_00701870,
    (void (*)(ActorF2 *))func_006FE870, (void (*)(ActorF2 *))func_007027C0, (void (*)(ActorF2 *))func_006FE5E0,
};

/* Runs one frame: its target and how far it is, a hit it takes, the action, its movement and its head, and what the
   others are told.
   Runs when Enemy41_UpdateB calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_Update(ActorF2 *o) {
    if (o->room != D_0071A052[o->set].v) {
        o->act[0] = 9;
    }
    D_0024B2C4 = o->target;
    if (o->pos[0] == o->prevPos[0] && o->pos[2] == o->prevPos[2]) {
        D_0024B2AC = 0;
    } else {
        D_0024B2AC = 1;
    }
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->visible = 1;
    o->castsShadow = 1;
    o->moveFlags = 0x10;
    o->unkC54 = 0;
    o->unkC55 = 1;
    o->enemyFlags &= ~1;
    o->noHitTimer = 0;
    o->noFloor = 0;
    D_0024B2B0 = 0;
    o->unkC9E = 0;
    o->unkC4A = 1;
    o->rootMove[0] = o->rootMove[1] = o->rootMove[2] = 0.0f;
    if (o->act[0] != 4 && (gEventFlags[2] & 0x200000) && !(gEventFlags[18] & 0x200000)) {
        o->hitPending = 1;
        o->damage = o->hp + 1;
    }
    if ((D_0024B2C4 = o->target) != NULL) {
        o->targetDist = Thing_GetPlayerDistance(o, (s8)D_0024B2C4->kind);
    }
    if (o->act[0] != 3 && o->act[0] != 4) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0);
    }
    if (o->act[0] != 4 && o->act[0] != 9 && o->visible == 1) {
        Enemy_SpawnEffect80OnBody(o);
        if ((u8)o->hitPending != 0) {
            Enemy41_TakeHit(o);
        }
    }
    if (o->act[0] != 3) {
        Enemy_DecayKnockDown(o);
    }
    if (o->act[0] != 0) {
        send_once_actor_event_from_four_scenario_tables_candidate(o, 0);
    }
    D_0074FF30[o->act[0]](o);
    if (o->unkC9E == 0) {
        if (D_0024B2B0 != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    Enemy41_TurnHeadToTarget(o, 0);
    enqueue_work_pointer_with_tags2_7(o);
    Npc_ApplyBoneAngles(o);
    switch (o->unkC55) {
    case 1:
        D_0048AC10.flagBanks[0][3] |= 0x40;
        D_0048AC10.flagBanks[0][3] &= ~0x80;
        break;
    case 0xFF:
        D_0048AC10.flagBanks[0][3] &= ~0x40;
        D_0048AC10.flagBanks[0][3] |= 0x80;
        break;
    }
    o->unkBCC = o->unkC54;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Chases its target, by the nav points when something is between them, until it is close enough for an attack or has
   lost it.
   Runs as entry 1 of the table that Enemy_RunWithTarget and func_006AF0B0 read.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepChase(ActorF2 *o) {
    ChasingEnemy *c = (ChasingEnemy *)o;

    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 64;
    case 0:
        o->act[2] = 1;
        c->unkD66 = 0;
        c->frames = 0;
        if (D_0071A110[0] != o->unk1F2) {
            func_00701F10((Thing *)o, 0x12, 0, 0.0f, 10.0f);
        }
        o->contactFlags = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xA7, 1);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn1[((ActorAltF2 *)o)->unkBB9].speed);
        if (func_00701F00(o) != 0 && c->frames >= 10 &&
            ((u8)Thing_PickTarget(o, 250) == 0 || o->targetDist <= 100.0f ||
             (s8)Thing_IsInView((Actor *)o, o->unkC60, 0x9C68) == 0)) {
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        if (func_00701F00(o) != 0 && gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2C4, 0x8000, 14, 200.0f)) {
            o->contactFlags |= 1;
            Enemy41_PickCloseAttack(o);
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->contactFlags |= 1;
            func_00701F10((Thing *)o, 0x1B, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        }
        return;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            func_00701FE0(o);
        }
        return;
    }
    if (Actor_IsLineBlocked(o, D_0024B2C4)) {
        D_0024B2BC = o->unkC60[0] - o->pos[0];
        D_0024B2B8 = o->unkC60[2] - o->pos[2];
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2B4 = 0.0f;
            }
        } else {
            D_0024B2B4 = 0.0f;
        }
        if (D_0024B2B4 <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, D_0024B2C4->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->unkC60[0] = D_0024B2C4->pos[0];
        o->unkC60[2] = D_0024B2C4->pos[2];
    }
    o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8 * 2, 0xE38, 0);
    c->frames++;
}

/* As Enemy41_StepChase, for the other one.
   Runs as entries 1 and 2 of the table that Npc_UpdateBrainB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepChaseB(ActorF2 *o) {
    ChasingEnemy *c = (ChasingEnemy *)o;

    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 64;
    case 0:
        o->act[2] = 1;
        c->unkD66 = 0;
        c->frames = 0;
        if (D_0071A140[0] != o->unk1F2) {
            func_00708360((Thing *)o, 0x1A, 0, 0.0f, 10.0f);
        }
        request_spatial_actor_sound_bank12(o, 0x33, 0);
        break;
    case 1:
        if (Enemy_IsRunByThisMachine(o) != 0 && c->frames >= 10 &&
            ((u8)Thing_PickTarget(o, 250) == 0 || (s8)Thing_IsInView((Actor *)o, o->unkC60, 0x9C68) == 0)) {
            o->act[2] = 2;
            o->contactFlags |= 1;
            func_00708360((Thing *)o, 0x1B, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (Player_OwnsActorRoom(o) != 0 && gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2EC, 0x4718, 14, 100.0f)) {
            o->act[0] = 2;
            o->act[1] = 5;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            Enemy_ResetShapesAndDecide(o);
        }
        return;
    }
    if (func_00708A50(o, D_0024B2EC)) {
        D_0024B2E4 = o->unkC60[0] - o->pos[0];
        D_0024B2E0 = o->unkC60[2] - o->pos[2];
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2DC = 0.0f;
            }
        } else {
            D_0024B2DC = 0.0f;
        }
        if (D_0024B2DC <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, D_0024B2EC->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->unkC60[0] = D_0024B2EC->pos[0];
        o->unkC60[2] = D_0024B2EC->pos[2];
    }
    o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0x6AA4, 1);
    if (func_00705AA0(o) != 0 && o->targetDist < 100.0f && Thing_IsInView((Actor *)o, D_0024B2EC->pos, 0x5550) != 0) {
        Enemy_ResetShapesAndDecide(o);
        return;
    }
    c->frames++;
}

/* Plays an attack, turning to its target from a set frame on; one of them is a leap, one ends turned round.
   Runs as entries 0, 1, 2, 3 and 4 of the table that func_006FF230 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepAttack(ActorF2 *o) {
    LeapingEnemy *l = (LeapingEnemy *)o;

    switch (o->act[2]) {
    case 0xFF:
    case 0:
        func_00701F10((Thing *)o, o->act[1] + 0x13, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        if (o->act[2] == 0xFF) {
            o->unkC54 = 60;
        }
        o->act[2] = 1;
        o->contactFlags |= 1;
        l->push = 6.0f;
        ((ActorAltF2 *)o)->accel[2] = D_002492C4;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn2[((ActorAltF2 *)o)->unkBB9].speed)) {
            if (o->act[1] == 3) {
                o->act[2]++;
                o->timer0 = 2 / gFrameStep;
                o->rot[1] ^= 0x8000;
                func_00701F10((Thing *)o, 0, 0, 0.0f, 0.0f);
            } else {
                func_00701FE0(o);
            }
        }
        if (o->act[1] == 4 && !(l->push <= 0.0f)) {
            o->rootMove[2] += l->push;
            l->push += ((ActorAltF2 *)o)->accel[2];
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn2[((ActorAltF2 *)o)->unkBB9].speed);
        if (--o->timer0 <= 0) {
            func_00701FE0(o);
        }
        break;
    }
    if (D_0024B2C4 != NULL) {
        switch (o->act[3]) {
        case 0:
            if (!(o->motionTracks < (f32)D_24A588[o->act[1]])) {
                if (Thing_IsInView((Actor *)o, D_0024B2C4->pos, 0x1554) == 0) {
                    o->act[3] = 1;
                    func_006FF600(o, D_0024B2C4->pos, D_0074FFF0[o->act[1]]);
                } else {
                    o->act[3] = 99;
                }
            }
            break;
        case 1:
            if (Thing_IsInView((Actor *)o, D_0024B2C4->pos, D_0074FFE0[o->act[1]]) != 0) {
                o->act[3]++;
            } else if (Motion_IsInHitWindow(o) != 0) {
                o->rot[1] += o->unk9A;
            }
            break;
        }
    }
}

/* As Enemy41_StepAttack, for the other one, without the leap.
   Runs as entries 0, 1, 2, 3 and 4 of the table that func_00705060 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepAttackB(ActorF2 *o) {
    ActorAltF2 *a = (ActorAltF2 *)o;

    switch (o->act[2]) {
    case 0xFF:
    case 0:
        o->act[3] = 0;
        func_00708360((Thing *)o, o->act[1] + 0xC, 0, 0.0f, 10.0f);
        if (o->act[2] == 0xFF) {
            o->unkC54 = 60;
        }
        o->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn2[((ActorAltF2 *)o)->unkBB9].speed)) {
            a->unkD60_half = 0;
            switch (o->act[1]) {
            case 1:
            case 2:
                a->unkD60_half = 40 / gFrameStep;
            default:
                Enemy_ResetShapesAndDecide(o);
                break;
            case 4:
                o->act[2]++;
                o->timer0 = 2 / gFrameStep;
                o->rot[1] ^= 0x8000;
                func_00708360((Thing *)o, 0, 0, 0.0f, 0.0f);
                break;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn2[((ActorAltF2 *)o)->unkBB9].speed);
        if (--o->timer0 <= 0) {
            Enemy_ResetShapesAndDecide(o);
        }
        break;
    }
    if (D_0024B2EC != NULL) {
        switch (o->act[3]) {
        case 0:
            if (!(o->motionTracks < (f32)D_24A5C0[o->act[1]])) {
                if (Thing_IsInView((Actor *)o, D_0024B2EC->pos, 0x1554) == 0) {
                    o->act[3] = 1;
                    func_00705530(o, D_0024B2EC->pos, D_007501E0[o->act[1]]);
                } else {
                    o->act[3] = 99;
                }
            }
            break;
        case 1:
            if (Thing_IsInView((Actor *)o, D_0024B2EC->pos, D_007501D0[o->act[1]]) != 0) {
                o->act[3]++;
            } else if (Enemy_AttackIsActive(o) != 0) {
                o->rot[1] += o->unk9A;
            }
            break;
        }
    }
}
