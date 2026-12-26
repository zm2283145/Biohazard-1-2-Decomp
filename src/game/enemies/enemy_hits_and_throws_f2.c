// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_hits_and_throws_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's enemies answer a hit, and the steps that drop, throw or bring them in. */

#include "common.h"
#include "enemy_hits_and_throws_f2.h"

/* Takes a hit: who did it, from which side, its effect and sound, and the damage. Goes to its death, its hurt step or a
   knockback. Returns 1 for a new step, 2 for a knockback, 0 for none.
   Runs when func_0058B640 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy16_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s8 r;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    o->unkB37 = (u32)(u16)(Thing_GetPlayerAngleFromFacing((Thing *)o, by->kind) + 0x4000) >> 15;
    gHitEffects[o->hitKind](o, 0x10);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        if (o->act[1] == 2 || o->act[1] == 4) {
            if (o->act[2] < 2) {
                if (o->held != NULL) {
                    ((ActorF2 *)o->held)->unkB36 = 6;
                }
                Net_ReportHit(o);
                return 0;
            }
            Knockback_StartRandomPair(D_2497A8, &o->unkCF0);
            return 2;
        }
        if (r == 1) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else {
            Knockback_StartRandomPair(D_2497A8, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 3) {
        if (r == 1) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else {
            Knockback_StartRandomPair(D_2497A8, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        return 2;
    } else {
        o->act[0] = 3;
        if (r == 1) {
            o->act[1] = 1;
        } else {
            o->act[1] = 0;
        }
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes a hit: who did it, from which of eight sides, and the damage, a fifth of it but for a hit of kind 4. Goes to
   its death, to an attack or to a knockback. Returns 0 when the hit does nothing or kills it.
   Runs when Thanatos_UpdateScripted calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Thanatos_TakeHitB(ActorF2 *o) {
    s16 ang[4];

    Enemy_ScaleDifficultyWait((Thing *)o, o->unkC47);
    D_0024B294 = Enemy_FindAttacker(o);
    o->unk11C = (s32)D_0024B294;
    func_00346DE0(o, D_0024B294, ang);
    o->unkB37 = (u16)((u32)(u16)(o->rot[1] - ang[1]) >> 13);
    o->unkB37 &= 7;
    o->hitShape = D_0024A324[0];
    o->timer2 = 8 / gFrameStep;
    clear_class_zero_actor_d2c_word_candidate(D_0024B294);
    gHitEffects[o->hitKind](o, 0x2B);
    if ((u8)func_006D4410(o) == 1) {
        return 0;
    }
    if (o->hitMotion != 4) {
        o->damage /= 5;
        Enemy_SwitchTargetToAttacker(o, o->unkC41);
        if (o->enemyFlags & 0x20) {
            o->unkC54 = 0x58;
        }
    }
    switch ((s8)Enemy_ApplyHitDamage(o, D_0024B294, 500)) {
    case 1:
        o->noHitTimer = 0xFF;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        Player_CountHit(D_0024B294);
        return 0;
    case 2:
        func_006D4330(o);
        if (o->act[0] == 2) {
            o->enemyFlags &= ~0x20;
        }
        return 1;
    default:
        if (o->hitMotion == 4) {
            o->act[0] = 3;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->unkD00 = 0;
            o->unkD14 = 0;
            Knockback_StartRandomPair(D_24A340, &o->unkCF0);
        }
        return 1;
    }
}

/* Is thrown away from its attacker at 10 units a frame, falling, then lies down where it lands.
   Runs as entry 4 of the table that Dog_RunHurtActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
/* match: Enemy_GetBearingToPlayer has no prototype here: the original takes its result as a full int. */
#if 0
void Dog_StepBallisticRecoilF2(ActorF2 *o) {
    Vec3 way;
    f32 len;
    f32 h;
    ActorF2 *who = (ActorF2 *)o->unk11C;

    if (who == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->noFloor = 1;
        o->rot[1] = Enemy_GetBearingToPlayer((Thing *)o, (s8)who->kind);
        o->pos[1] = ((ModelPartsLast *)o->model)->parts[0]->pos.y;
        Dog_ChangeMotion((Thing *)o, 0x1D, 0.0f);
        PointToPoint(&way.x, o->pos, who->pos);
        way.y = 0.0f;
        len = flvecCalcLength(&way);
        if (len != 0.0f) {
            Vec3_Scale(&way.x, &way.x, 10.0f / len);
        } else {
            way.x = way.z = 0.0f;
        }
        *(Vec3 *)&o->unkD20[1] = way;
        h = o->pos[1] - o->floorY;
        if (h == 0.0f) {
            h = 0.001f;
        }
        Dog_StartJumpTimer((Thing *)o, h, 0.0f);
        if (o->timer1 <= 0) {
            o->act[2]++;
            Dog_ChangeMotion((Thing *)o, 0x1E, 0.0f);
        }
        break;
    case 1:
        o->noFloor = 1;
        ((f32 *)&o->unkD20[1])[1] -= o->unkD0;
        func_003404F0(o->pos, o->pos, &o->unkD20[1]);
        if ((s8)tick_actor_animation_tracks_candidate(o, 18.0f / o->timer1) > 0) {
            o->act[2]++;
            Dog_ChangeMotion((Thing *)o, 0x1E, 0.0f);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->pos[1] = o->floorY;
            Dog_StartDown(o);
        }
        break;
    }
}
#endif

/* Waits, unseen, until its set is let out, then drops from above, lands with a shake and dust, and begins.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepDropInB(ActorF2 *o) {
    o->moveFlags = 0xB;
    o->noHitTimer = 0xFF;
    o->noFloor = 1;
    o->unkC55 = 0;
    switch (o->act[2]) {
    case 0xFF:
    case 0:
        if (gEnemySetsReleased[o->set].v != 0) {
            o->act[2] = 1;
            o->act[3] = 0;
            o->visible = 1;
            o->castsShadow = 1;
            o->unkC48 = 0;
            o->unkD54[1] = -2.0f;
            o->unkD0 = -3.0f;
            func_00708360((Thing *)o, 0x18, 0, 0.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            D_0071A05A[o->set].v = 0;
            o->unkC48 = 0;
            Nav_GetNodePos(o->unkC60, (u8)flGetHierarchySI(o->pos, -1));
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x5A);
        }
        break;
    case 1:
        o->pos[1] += o->unkD54[1];
        o->unkD54[1] += o->unkD0;
        if (o->pos[1] <= o->floorY) {
            o->act[2]++;
            o->pos[1] = o->floorY;
            o->contactFlags |= 1;
            func_00708360((Thing *)o, 0x19, 0, 0.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            func_00595390(0, 0, 2.0f, 30 / gFrameStep, 0);
            Effect_SpawnWithCounter(0x81, &o->mtx, 0, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->unkC55 = 1;
            Enemy_ResetShapesAndDecide(o);
        }
        break;
    }
}

/* Comes in through the door its set names, or through one it breaks first, then goes on.
   Runs as entry 8 of the table that Enemy41_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepComeThroughDoor(ActorF2 *o) {
    u8 n;

    o->moveFlags = 0xB;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        o->doorPending = 0;
        o->doorAction = 0;
        n = D_0071A054[o->set].v;
        if (n < 0x10) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, n, o);
            func_00701F10((Thing *)o, 0x13, 0, 0.0f, 10.0f);
        } else {
            o->act[2] = 3;
            o->timer1 = 120 / gFrameStep;
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(n - 0x10), o);
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        o->rot[1] = o->standHeading;
        *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->act[2]++;
            func_00701F10((Thing *)o, 0x11, 0, 290.0f, 10.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            func_00701FE0(o);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer1 <= 0) {
            func_00701FE0(o);
        }
        break;
    }
}

/* Sets up enemy type 13: its shapes and marks, and its first step, or its death when its set was already dead.
   Runs as entry 0 of the table that Enemy_Step reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy13_Start(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->shadowDef = D_00249AE0[0];
    o->hitShape = D_00249AE4[0];
    *(FourFloats *)o->unkC8C = *D_00249AE8[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x1040;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->unk551 = 1;
    ((DrawObjFull *)o)->lookBone = 1;
    o->unkD00 = 0;
    o->unkD14 = 0;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (gEnemySetsDead[o->set].v & 1) {
        o->act[0] = 4;
        o->act[1] = 2;
        o->act[2] = 5;
        o->act[3] = 0;
        o->visible = 0;
    } else if (gEnemySetsDead[o->set].v & 2) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 5;
        o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    func_00562600(o);
    o->unkC54 = 0x18;
    Enemy_StartIdleOrDeath(o);
}
