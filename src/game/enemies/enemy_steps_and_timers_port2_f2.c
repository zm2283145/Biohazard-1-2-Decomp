// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_steps_and_timers_port2_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Steps of File 2's enemies that wait, reach out or hide, and how long the licker's steps last. */

#include "common.h"
#include "enemy_steps_and_timers_f2.h"

/* Reaches for its target's head between two frames of its motion: step 0 works out the way, the others turn its spine
   to it and slide there.
   Runs when Enemy12_StepHoldAndBite, func_00569B70 and Enemy12_StepStretchToTarget call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy12_ReachForHead(ActorF2 *o, s32 step, f32 from, f32 to);
#if 0
void Enemy12_ReachForHead(ActorF2 *o, s32 step, f32 from, f32 to) {
    Vec3 ahead;
    Vec3 dir;
    Mat44 turn;
    f32 q[4];
    ActorF2 *who = o->target;

    if (who == NULL) {
        return;
    }
    if (step == 0) {
        *(Vec3 *)o->unkC60 = ((ChaserModel *)who->model)->head->pos;
        o->velocity[0] = (f32)(u32)gFrameStep * ((o->pos[0] - o->unkC60[0]) / (to - from));
        o->velocity[1] = 0.0f;
        o->velocity[2] = (f32)(u32)gFrameStep * ((o->pos[2] - o->unkC60[2]) / (to - from));
    } else {
        ahead = D_00717D90;
        PointToPoint(&dir.x, o->unkC60, o->pos);
        if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
            flvecRotY(&dir, D_002492E0 * (f32)(s32)(u16)-o->rot[1] / 65536.0f);
            flvecNormalize(&dir);
            Quat_FromDirections(&ahead, &dir, q);
            flQuatCnv(q, &turn);
            flmatMul33_2((u8 *)((ChaserModel *)o->model)->spine + 0x40, &turn);
        }
        if (o->motionTracks >= from && o->motionTracks < to) {
            Vec3_Add(o->unkC60, o->unkC60, o->velocity);
        }
    }
}
#endif

/* Comes out of a spot to hide in with a motion and an effect, tells the others, and goes for its next step. Stays
   unseen when the spot is taken or in another room.
   Runs as entry 5 of the table that Boss_UpdateTable1 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy32_StepComeOutOfHiding(ActorF2 *o);
#if 0
void Enemy32_StepComeOutOfHiding(ActorF2 *o) {
    s8 spot;

    o->moveFlags |= 3;
    o->enemyFlags |= 0x301;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        Actor_ChangeMotionSlow((ActorD *)o, 9, 0.0f);
        Enemy_ForgetTargets(o);
        spot = D_0071A054[o->set].v + 6;
        if (o->room != D_007530B0[spot].room) {
            o->act[2] = 0xFF;
            return;
        }
        if ((s8)Spots_Get(o->pos, (u8)spot) >= 0) {
            o->rot[1] = func_005DA920((u8)spot);
        } else {
            o->act[2] = 0xFF;
            return;
        }
        D_00760650[o->set].v = 1;
        o->unkBBB = 1;
        if (o->unkD30_bytes[0] == 0) {
            Effect_SpawnForEnemy(o, 0);
        }
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->unkC48 = 0;
            D_0071A05A[o->set].v = 0;
            Enemy_SendChangedMessage(o, 0x32);
            if (gOptionsScenario[1] == 12) {
                D_0071A069[o->set].v = 1;
            } else {
                D_0071A069[o->set].v = 0;
            }
            func_005D8C20(o);
        }
        break;
    default:
        o->visible = 0;
        break;
    }
}
#endif

/* Tells the others and makes an effect before it, then attacks when its motion ends. The first three times it sends one
   more message.
   Runs as entry 9 of the table that func_0062A270 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_StepCallOut(ActorF2 *o);
#if 0
void Scissortail_StepCallOut(ActorF2 *o) {
    Vec3 at;

    o->noHitTimer = 0xFF;
    o->moveFlags |= 0xC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        D_0071A069[o->set].v = 1;
        Enemy_SendChangedMessage(o, 0x34);
        Scissortail_StartMotion(o, 0x2F);
        o->timer3 = 180 / gFrameStep;
        Enemy_ForgetTargets(o);
        at = D_0071F728;
        at.z *= o->scaleZ;
        flvecRotY(&at, D_0024928C * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        Vec3_Add(&at, &at, o->pos);
        Effect_StartPairAtPoint(&at);
        if (D_00760670[o->set].v < 3) {
            D_00760670[o->set].v++;
            Enemy_SendChangedMessage(o, 0x39);
        }
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Enemy_ForgetTargets(o);
            Scissortail_SetAction(o, 1, 2);
        }
        break;
    case 2:
        o->act[2]++;
        Scissortail_StartMotion(o, 6);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0;
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}
#endif

/* Is stunned after a hit: rears up, lies for a time the difficulty sets, gets up and goes on.
   Runs as entry 4 of the table that Caterpillar_RunHurtAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_StepStunned(ActorF2 *o);
#if 0
void Caterpillar_StepStunned(ActorF2 *o) {
    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
    case 0xFF:
        or_primary_motion_track_flags_82(o);
        Caterpillar_SetMotion(o, 0x16, 0, 0.0f, 10.0f);
        o->timer2 = Enemy_RollWaitByDifficulty((Thing *)o, o->unkC47);
        if (o->act[2] == 0xFF) {
            o->unkC54 = 0x3E;
        }
        o->act[2] = 1;
        o->unkD7E = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->motionTracks >= 44.0f) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (--o->timer2 <= 0) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 0x18, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}
#endif

/* Stands in the motion of its step until its time is up, then roars, dodges or attacks. Its first half second it cannot
   be staggered.
   Runs as entry 0 of the table that des_ncbc_encrypt reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepStand(ActorF2 *o);
#if 0
void Thanatos_StepStand(ActorF2 *o) {
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 1;
        Thanatos_SetMotion((Thing *)o, o->act[1], 0, 0.0f, 20.0f);
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        o->unkC54 = 0x3D;
        return;
    case 0:
        o->act[2] = 1;
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        Thanatos_SetMotion((Thing *)o, o->act[1], 0, 0.0f, 20.0f);
        return;
    case 1:
        D_0024B26C = Actor_AdvanceMotionTracks(o, 1.0f);
        if (Enemy_IsRunHere(o) != 0 && --o->timer1 <= 0) {
            if (D_0024B26C != 0) {
                Thanatos_ChooseNext(o);
            } else {
                o->act[2]++;
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            switch ((u8)Thanatos_CompareDoorFloor(o)) {
            case 1:
                o->act[0] = 8;
                o->act[1] = 0;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                return;
            case 2:
            case 3:
                o->unkD68 = 300 / gFrameStep;
                if (Thanatos_PickRoomNode(o) != 0) {
                    o->act[0] = 1;
                    o->act[1] = 4;
                    o->act[2] = 0xFF;
                    o->act[3] = 0;
                    return;
                }
                break;
            default:
                Thanatos_ChooseNext(o);
                break;
            }
        }
        break;
    }
    if (--o->unkD70 <= 0) {
        o->unkD81 = 0;
    } else {
        o->unkD81 = 1;
    }
}
#endif

/* Sets how long the licker's step lasts, from a random number and, when it lies, from the difficulty, and picks its
   variant.
   Runs when Licker_ChooseNextAction, Licker_PickIdleStep, Licker_ReactToTarget and 3 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_SetStepTimers(ActorF2 *o);
#if 0
void Licker_SetStepTimers(ActorF2 *o) {
    o->timer1 = 0;
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0:
            o->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 5:
            o->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
        case 2:
            o->timer1 = (random_number(1) & 1) + 2;
            break;
        case 3:
            o->timer1 = (random_number(1) % 15 + 15) / gFrameStep;
            break;
        case 4:
            o->timer1 = (random_number(1) % 30 + 30) / gFrameStep;
            break;
        case 6:
        case 10:
            o->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 7:
        case 9:
            o->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        }
        break;
    case 4:
        if (o->act[1] == 3 || o->act[1] == 7) {
            o->timer1 = Enemy_RollWaitByDifficulty((Thing *)o, o->unkC47);
        }
        break;
    }
    Licker_PickStepVariant(o);
}
#endif

/* Holds its target and bites it until it is pushed off or the target is dead.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy12_StepHoldAndBite(ActorF2 *o);
#if 0
void Enemy12_StepHoldAndBite(ActorF2 *o) {
    BiteSizes sizes = D_00717D70;
    ActorF2 *who = o->target;
    ActorF2 *t;
    f32 all;

    if (who == NULL) {
        return;
    }
    o->enemyFlags |= 0x2000;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_PlayMotionOnAllTracks(o, 0x15F);
        Actor_SetTrackRestartMarks(o);
        Enemy12_ReachForHead(o, 0, 0.0f, 50.0f / gFrameStep);
        Enemy12_ReachForHead(o, 1, 0.0f, 50.0f / gFrameStep);
        o->unkC5C = o->timer0 / 100.0f;
        flmatScaleFactor33((f32 *)((FlBone *)((BonesOfModel *)o->model)->bones[3])->local, 1.0f, o->unkC5C, 1.0f);
        o->timer1 = 3;
        o->timer0 = 50.0f / gFrameStep;
        request_spatial_actor_sound_bank12(o, 5, 0);
        break;
    case 1:
        if (o->motionTracks == 12.0f) {
            t = create_callback_task(o, Task_PinPartToTargetHead);
            if (t != NULL) {
                o->unkC55 = 0;
                t->kind = 0x15;
            }
        }
        if (o->unkB36 == 4 || who->motionKind != 0xB0) {
            o->act[2]++;
            o->unkC55 = 1;
            Actor_PlayMotionOnAllTracks(o, 0x160);
        } else if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) == 2 && --o->timer1 < 0) {
            o->act[2]++;
            o->unkC55 = 1;
            who->unkB36 = 0x63;
            Actor_PlayMotionOnAllTracks(o, 0x160);
        }
        Enemy12_ReachForHead(o, 1, 0.0f, 50.0f / gFrameStep);
        if (--o->timer0 > 0) {
            all = 50.0f / gFrameStep;
            flmatScaleFactor33((f32 *)((FlBone *)((BonesOfModel *)o->model)->bones[3])->local, 1.0f,
                               o->unkC5C - (o->unkC5C - 1.0f) / all * (all - o->timer0), 1.0f);
        }
        if (sizes.v[who->set] != 1.0f) {
            flmatScaleFactor33((f32 *)((FlBone *)((BonesOfModel *)o->model)->bones[2])->local, 1.0f, sizes.v[who->set],
                               1.0f);
            flmatScaleFactor33((f32 *)((FlBone *)((BonesOfModel *)o->model)->bones[3])->local, 1.0f,
                               1.0f / sizes.v[who->set], 1.0f);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            who->unkB36 = 0x63;
            func_0056A330(o, 1, 0);
        }
        break;
    }
}
#endif

/* Stretches its neck to its target's head and back, as far as the target stands away; bites when it got hold of it.
   File 2 only. */
void Enemy12_StepStretchToTarget(ActorF2 *o) {
    f32 d;
    f32 size;
    f32 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_PlayMotionOnAllTracks(o, 0x15E);
        o->unkB36 = 0;
        Enemy12_ReachForHead(o, 0, 154.0f, 194.0f);
        d = flvecCalcDistance(o->pos, o->unkC60);
        if (!(d <= 350.0f)) {
            d = 350.0f;
        }
        o->unkC5C = d / 200.0f;
        o->contactFlags &= ~1;
        Sound_StartFromBank(o, 12, 1);
        o->timer0 = 100;
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            func_0056A330(o, 1, 0);
        } else if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o) != 0) {
            o->enemyFlags |= 0x2000;
            func_0056A330(o, 2, 1);
        }
        Enemy12_ReachForHead(o, 1, 154.0f, 194.0f);
        size = 1.0f;
        if (size != o->unkC5C) {
            t = o->motionTracks;
            if (t <= 72.0f) {
                size += t * ((o->unkC5C - size) / 72.0f);
            } else if (t < 144.0f) {

                size = o->unkC5C - (o->unkC5C - 1.0f) / 72.0f * (t - 72.0f);
            } else {
                size = 1.0f;
            }
            flmatScaleFactor33((f32 *)((FlBone *)((BonesOfModel *)o->model)->bones[4])->local, 1.0f, size, 1.0f);
            o->timer0 = 100.0f * size;
        }
        break;
    }
}
