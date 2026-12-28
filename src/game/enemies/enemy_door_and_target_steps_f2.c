// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_door_and_target_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's enemies at a door or with a target: a zombie, a scissortail, Thanatos, the caterpillar and types
   18 and 41, and which variant of a step a scissortail takes. */

#include "common.h"
#include "enemy_door_and_target_steps_f2.h"

Vec3 D_0071F738 = { 0.0f, 0.0f, -14.0f };

ThreePoints D_00720280 = {
    { { 0.0f, 5.0f, 20.0f }, { 0.0f, 5.0f, -16.0f } },
};

/* Reaches for the door ahead: goes on when it can be opened, else pounds or waits by the state of its lock.
   Runs as entry 2 of the table that Zombie_GoThroughDoor reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Zombie_SubstepTryDoor(ActorF2 *o) {
    Vec3 at;
    Vec3 out;
    s32 lock;

    o->unkC9E = 1;
    o->moveFlags = 4;
    at.z = 70.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    Thing_RotateVector(o, &at, &out);
    func_003404F0(&at, o->pos, &out);
    o->doorPending = 0;
    o->doorAction = 0;
    Zone_Trigger(50.0f, &at.x, (DrawObjFull *)o, 4);
    lock = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(o->doorId);
    if (o->doorPending != 0) {
        switch (o->doorAction) {
        case 0:
            Enemy_EnterState(o, 1, 0);
            return;
        case 7:
            o->act[2] = 3;
            break;
        case 26:
        case 41:
            switch (lock) {
            case 1:
            case 6:
                o->act[2] = 3;
                break;
            case 5:
                o->act[2] = 5;
                break;
            case 4:
                o->act[2] = 7;
                break;
            default:
                o->act[2] = 9;
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 39:
        case 40:
            o->act[2] = 9;
            break;
        }
    } else if (lock == 1 || lock == 6) {
        o->act[2] = 3;
    }
    move_actor_by_rotated_offset((Actor *)o, 5.0f, &o->unkD60, D_007267C8);
}

/* Chooses the next step of a zombie: standing while no target interests it, turning along a wall between it and a
   target in motion, turning from a wall ahead, else walking, slower within 150 units of the target.
   Runs as entries 0 to 10 of the table that Zombie_StartWander reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Geom_HeadingTo is not declared here, so that the call gives an int, which the original cuts to 16 bits. */
void Zombie_ChooseWanderStep(ActorF2 *o) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;
    Vec3 zero;
    ActorF2 *who = o->target;

    ClearBytes(&zero, 12);
    if (who == NULL) {
        return;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (((s16 (*)[10])o->unkC00)[o->unkC42][o->targetIndex] < 4000) {
        Enemy_EnterState(o, 1, 0);
        return;
    }
    if ((who->unkBB8 & 0x800) && o->targetDist <= 150.0f) {
        off.y = 110.0f;
        off.x = 0.0f;
        off.z = 120.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(o, &off, (s16)func_00346C50(o->pos, who->pos), &hit, &normal) == 2) {
            o->unk9A = func_00346C50(&normal.x, &zero.x);
            Enemy_EnterState(o, 1, 0x1D);
            return;
        }
    }
    if (f2_func_00687AD0(o) != 0) {
        return;
    }
    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 150.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(o, &off, o->rot[1], &hit, &normal) == 1) {
        Enemy_EnterState(o, 1, 0x12);
        return;
    }
    o->act[0] = 1;
    if (Enemy_IsPointWithinRange(who->pos, o->pos, 150.0f) == 0) {
        o->act[1] = 4;
    } else {
        o->act[1] = 0x1F;
    }
    Zombie_SetWait(o);
    Enemy_SetEventCode((Thing *)o, 0);
}

/* Comes out below its spot with two effects and tells the others; then it chooses again.
   Runs as entry 10 of the table that func_0062A270 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_StepComeOut(ActorF2 *o) {
    Vec3 at;

    o->noFloor = 1;
    o->noHitTimer = 0xFF;
    o->moveFlags |= 0xC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        D_0071A069[o->set].v = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x34);
        o->visible = 1;
        o->pos[1] = o->unkD40 - 150.0f;
        if (D_00760670[o->set].v < 3) {
            o->hp = o->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 8);
        }
        at = D_0071F738;
        at.z *= o->scaleZ;
        flvecRotY(&at, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        func_003404F0(&at, &at, o->pos);
        at.y = o->unkD40;
        Effect_StartPairAtPoint(&at);
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x2E);
        o->timer3 = 180 / gFrameStep;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            reroll_actor_step(o);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* Breaks into a room: sets the room's flag and shakes the screen, stands for 2 seconds and goes on.
   Runs as entry 1 of the table that Thanatos_RunUntouchableAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006C3940(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks >= 26.0f) {
            o->act[2]++;
            switch (o->room) {
            case 0x53:
                EvFlag_PutAsOurs(0x3E, 1);
                func_00595390(0, 0, 2.0f, 30 / gFrameStep, 0);
                break;
            case 0x5B:
                EvFlag_PutAsOurs(0x6C, 1);
                func_00595390(0, 0, 2.0f, 30 / gFrameStep, 0);
                break;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->act[2]++;
            o->timer0 = 120 / gFrameStep;
            func_006C4300((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 <= 0) {
            func_006C4410(o);
            Enemy_ForgetTargets(o);
        }
        break;
    }
}
#endif

/* Attacks who comes near: a player in reach from the side they are on, one behind it when nothing is in the way; else
   it goes on with its step.
   Runs as entry 5 of the table that Caterpillar_UpdateF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_StepWatchForPrey(ActorF2 *o) {
    u16 who;

    if (Caterpillar_TryCloseAttack(o) != 0) {
        return;
    }
    who = Caterpillar_FindPlayerToCatch(o);
    if (who == 0xFFFF) {
        o->act[0] = 2;
        o->act[1] = 3;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        return;
    }
    if (who & 0x8000) {
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        gCaterpillarRandom = random_number(1) & 0xF;
        if (gCaterpillarRandom < 4) {
            gCaterpillarRandom = 5;
        } else {
            gCaterpillarRandom = 0;
        }
        if (who & 1) {
            o->act[1] = gCaterpillarRandom;
        } else {
            o->act[1] = gCaterpillarRandom + 1;
        }
        return;
    }
    if ((u8)Caterpillar_IsRoomOwner(o) != 0 && o->unkD7E == 0) {
        o->rot[1] ^= 0x8000;
        if (Enemy_GetSideInView(o, gCaterpillarTarget, 0x8000, 0x16, 250.0f) != 0) {
            o->rot[1] ^= 0x8000;
            gCaterpillarRandom = random_number(1) & 1;
            o->act[0] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            if (who & 1) {
                o->act[1] = 7;
            } else {
                o->act[1] = 8;
            }
            return;
        }
        o->rot[1] ^= 0x8000;
    }
    o->contactFlags |= 1;
    D_249FB4[o->act[1]](o);
}

/* Puts the enemy on a bone of its target, along that bone in its second step, facing the target. Returns 0 when it is
   not on one.
   Runs when Enemy18_StepClingToTarget calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
extern f32 D_0024928C;
s32 Enemy18_PlaceOnTarget(ActorF2 *o) {
    ActorF2 *who = o->target;
    ThreePoints offs = D_00720280;
    Vec3 at;
    Vec3 dir;

    if (who == NULL) {
        return 0;
    }
    if (o->unkD24 <= 0) {
        return 0;
    }
    Vec3_Scale(&at.x, &offs.v[o->unkD25].x, who->scaleZ);
    flvecApplyMat33_2(&at, ((TwoBones *)who->model)->a);
    func_003404F0(o->pos, &at, &((TwoBones *)who->model)->a->pos);
    if (o->unkD25 == 1) {
        PointToPoint(&dir.x, &((TwoBones *)who->model)->b->pos.x, &((TwoBones *)who->model)->a->pos.x);
        flvecRotY(&dir, D_0024928C * (f32)(s32)(u16)-who->rot[1] / 65536.0f);
        if (dir.y != 0.0f && dir.z != 0.0f) {
            dir.x = 0.0f;
            flvecNormalize(&dir);
            o->rot[0] = 0x4000 - (u16)(s16)(s32)(0.5f + 65536.0f * flArcTan2(dir.y, dir.z) / D_0024928C);
        } else {
            o->rot[0] = 0;
        }
    } else {
        o->rot[0] = 0;
    }
    o->rot[1] = func_00346C50(o->pos, who->pos);
    return 1;
}

/* Glides in 40 frames to the point of a door while it turns to the door's heading; its place in the end is exactly
   that.
   Runs when Enemy_LeaveByDoor and Enemy_StepGoThroughDoor call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_GlideToDoor(ActorF2 *o, Vec3 *to) {
    Vec3 at = *to;
    s16 ang[4];
    u32 want;
    u32 now;
    u32 d;
    s32 n;

    switch (o->act[3]) {
    case 0:
        D_0024B2B0 = 1;
        o->act[3]++;
        D_0024B2BC = o->pos[0] - at.x;
        D_0024B2B8 = o->pos[2] - at.z;
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        n = 40 / gFrameStep;
        o->velocity[2] = o->rootMove[2] = D_0024B2B4 / n;
        o->timer0 = n;
        want = (u16)o->standHeading;
        now = (u16)o->rot[1];
        d = now < want ? want - now : now - want;
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (want < now) {
            want += 0x10000;
        }
        want -= now;
        if (want > 0x8000) {
            o->unk9A = -(d / n);
        } else {
            o->unk9A = d / n;
        }
        Geom_PitchAndHeadingTo(ang, o->pos, &at.x);
        o->unk96 = ang[1];
        break;
    case 1:
        D_0024B2B0 = 1;
        if (--o->timer0 <= 0) {
            o->act[3]++;
            *(Vec3 *)o->pos = *(Vec3 *)o->unkD20;
            o->rot[1] = o->standHeading;
        } else {
            o->rootMove[2] = o->velocity[2];
            o->rot[1] += o->unk9A;
        }
        break;
    }
}

/* Enemy41_GlideToDoor for the other enemy that leaves by a door.
   Runs when Enemy41_StepOpenDoorB and Enemy_LeaveByDoorB call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_GlideToDoorB(ActorF2 *o, Vec3 *to) {
    Vec3 at = *to;
    s16 ang[4];
    u32 want;
    u32 now;
    u32 d;
    s32 n;

    switch (o->act[3]) {
    case 0:
        D_0024B2D8 = 1;
        o->act[3]++;
        D_0024B2E4 = o->pos[0] - at.x;
        D_0024B2E0 = o->pos[2] - at.z;
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        n = 40 / gFrameStep;
        o->velocity[2] = o->rootMove[2] = D_0024B2DC / n;
        o->timer0 = n;
        want = (u16)o->standHeading;
        now = (u16)o->rot[1];
        d = now < want ? want - now : now - want;
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (want < now) {
            want += 0x10000;
        }
        want -= now;
        if (want > 0x8000) {
            o->unk9A = -(d / n);
        } else {
            o->unk9A = d / n;
        }
        Geom_PitchAndHeadingTo(ang, o->pos, &at.x);
        o->unk96 = ang[1];
        break;
    case 1:
        D_0024B2D8 = 1;
        if (--o->timer0 <= 0) {
            o->act[3]++;
            *(Vec3 *)o->pos = *(Vec3 *)o->unkD20;
            o->rot[1] = o->standHeading;
        } else {
            o->rootMove[2] = o->velocity[2];
            o->rot[1] += o->unk9A;
        }
        break;
    }
}
