// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_steps_and_timers_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's enemies that wait, reach out or hide, and how long the licker's steps last. */

#include "common.h"
#include "enemy_steps_and_timers_f2.h"

BiteSizes D_00717D70 = {
    {1.0f, 1.0f, 1.3f, 1.3f, 1.0f, 1.0f, 1.4f, 1.0f},
};

Vec3 D_00717D90 = {
    0.0f,
    -1.0f,
    0.0f,
};

/* These steps scale their forward offsets before rotating them by the heading. */
Vec3 D_0071F728 = {0.0f, 0.0f, 60.0f};

/* Reaches for its target's head between two frames of its motion: step 0 works out the way, the others turn its spine
   to it and slide there.
   Runs when Enemy12_StepHoldAndBite, func_00569B70 and func_00569C90 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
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
            flvecRotY(&dir, kTwoPi * (f32)(s32)(u16)-o->rot[1] / 65536.0f);
            flvecNormalize(&dir);
            build_direction_pair_quaternion_from_normalized_sum_candidate(&ahead, &dir, q);
            flQuatCnv(q, &turn);
            flmatMul33_2((u8 *)((ChaserModel *)o->model)->spine + 0x40, &turn);
        }
        if (o->motionTracks >= from && o->motionTracks < to) {
            func_003404F0(o->unkC60, o->unkC60, o->velocity);
        }
    }
}

/* Comes out of a spot to hide in with a motion and an effect, tells the others, and goes for its next step. Stays
   unseen when the spot is taken or in another room.
   Runs as entry 5 of the table that dispatch_step_5D7DE0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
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
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->unkC48 = 0;
            D_0071A05A[o->set].v = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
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

/* Tells the others and makes an effect before it, then attacks when its motion ends. The first three times it sends one
   more message.
   Runs as entry 9 of the table that func_0062A270 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_StepCallOut(ActorF2 *o) {
    Vec3 at;

    o->noHitTimer = 0xFF;
    o->moveFlags |= 0xC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        D_0071A069[o->set].v = 1;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x34);
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2F);
        o->timer3 = 180 / gFrameStep;
        Enemy_ForgetTargets(o);
        at = D_0071F728;
        at.z *= o->scaleZ;
        flvecRotY(&at, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        func_003404F0(&at, &at, o->pos);
        Effect_StartPairAtPoint(&at);
        if (D_00760670[o->set].v < 3) {
            D_00760670[o->set].v++;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x39);
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Enemy_ForgetTargets(o);
            Scissortail_SetAction(o, 1, 2);
        }
        break;
    case 2:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 6);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0;
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* Is stunned after a hit: rears up, lies for a time the difficulty sets, gets up and goes on.
   Runs as entry 4 of the table that Caterpillar_RunHurtAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_StepStunned(ActorF2 *o) {
    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        Caterpillar_SetMotion(o, 0x16, 0, 0.0f, 10.0f);
        o->timer2 = Enemy_ScaleDifficultyWait((Thing *)o, o->unkC47);
        if (o->act[2] == 0xFF) {
            o->unkC54 = 0x3E;
        }
        o->act[2] = 1;
        o->unkD7E = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks >= 44.0f) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer2 <= 0) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 0x18, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}

/* Stands in the motion of its step until its time is up, then roars, dodges or attacks. Its first half second it cannot
   be staggered.
   Runs as entry 0 of the table that des_ncbc_encrypt reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Thanatos_StepStand(ActorF2 *o) {
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 1;
        func_006C4300((Thing *)o, o->act[1], 0, 0.0f, 20.0f);
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        o->unkC54 = 0x3D;
        return;
    case 0:
        o->act[2] = 1;
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        func_006C4300((Thing *)o, o->act[1], 0, 0.0f, 20.0f);
        return;
    case 1:
        D_0024B26C = tick_actor_animation_tracks_candidate(o, 1.0f);
        if (Enemy_IsRunHere(o) != 0 && --o->timer1 <= 0) {
            if (D_0024B26C != 0) {
                func_006C4410(o);
            } else {
                o->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            switch ((u8)func_006D0CA0(o)) {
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
                func_006C4410(o);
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

/* Sets how long the licker's step lasts, from a random number and, when it lies, from the difficulty, and picks its
   variant.
   Runs when Licker_ChooseNextAction, Licker_PickIdleStep, Licker_ReactToTarget and 3 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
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
            o->timer1 = Enemy_ScaleDifficultyWait((Thing *)o, o->unkC47);
        }
        break;
    }
    Licker_PickStepVariant(o);
}

/* Holds its target and bites it until it is pushed off or the target is dead.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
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
        activate_actor_animation_track_banks(o);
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
            t = create_callback_task(o, func_0054CF20);
            if (t != NULL) {
                o->unkC55 = 0;
                t->kind = 0x15;
            }
        }
        if (o->unkB36 == 4 || who->motionKind != 0xB0) {
            o->act[2]++;
            o->unkC55 = 1;
            Actor_PlayMotionOnAllTracks(o, 0x160);
        } else if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 2 && --o->timer1 < 0) {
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
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            who->unkB36 = 0x63;
            func_0056A330(o, 1, 0);
        }
        break;
    }
}
