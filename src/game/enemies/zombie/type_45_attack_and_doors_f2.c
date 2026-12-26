// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_attack_and_doors_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 45: when it attacks, how it goes to a door and what it does there, and how zombies ease their
   head. */

#include "common.h"
#include "type_45_attack_and_doors_f2.h"
#include "enums/act_zombie.h"

/* An angle in radians as one of 65,536 parts of a turn.
   File 2 only. */
static inline u16 Angle_FromRadians(f32 r) {
    s32 v = 0.5f + 65536.0f * r / D_0024928C;
    return (s16)v;
}

/* Picks an attack by how far its target is, how it stands and how hurt it is, and starts it when it notices the target.
   Returns 1 when it did.
   Runs when Enemy45_ChooseNextStep, Enemy45_HurryAfterTarget, Enemy45_StandAndWatch and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy45_TryAttack(ActorF2 *o) {
    ActorF2 *who = o->target;
    f32 far;
    s8 step;

    if (Enemy_IsRunByThisMachine(o) == 0) {
        return 0;
    }
    if (who == NULL) {
        return 0;
    }
    if (((s16 (*)[10])o->unkC00)[o->unkC42][o->targetIndex] < 250) {
        return 0;
    }
    if (who->unkBB8 & 0x8DC8) {
        return 0;
    }
    if (o->act[0] == 0) {
        return 0;
    }
    if (o->act[0] == ZOMBIE_ACT_RUN_GRAB) {
        return 0;
    }
    if (gOptionsScenario[0] == 0x1A && gOptionsRoom[0] == 0x1A && who->motionKind == 0x31) {
        if (*(s16 *)&o->unkD54[1] <= 0) {
            far = 100.0f;
            step = 5;
        } else {
            return 0;
        }
    } else if (o->act[0] == ZOMBIE_ACT_MOVE && o->act[1] == 4 && o->timer1 <= 0) {
        far = 200.0f;
        step = 3;
    } else if (o->targetAngle >= 0x6000 || o->targetAngle < -0x5FFF) {
        far = 150.0f;
        step = 2;
    } else if (o->targetDist <= 150.0f) {
        if ((gOptionsScenario[0] == 0x1A && gOptionsRoom[0] == 0x1A) || (random_number(1) & 3)) {
            far = 150.0f;
            step = 0;
        } else if (who->hp <= who->maxHp / 2) {
            far = 150.0f;
            step = 4;
        } else {
            far = 150.0f;
            step = 1;
        }
    } else {
        return 0;
    }
    if (Thing_Notices((Thing *)o, (DrawObjFull *)who, 0x10000, 0x1B, far) != 0) {
        if (step == 5) {
            *(s16 *)&o->unkD54[1] = 450;
        }
        Enemy45_SetStep(o, 2, (u8)step);
        return 1;
    }
    return 0;
}

/* Is at a door: looks what the door ahead asks for and in which state its switch is, and goes to the step that fits;
   without one it moves on to its spot.
   Runs as entry 2 of the table that Zombie_RunUnhittablePhase reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_StepAtDoor(ActorF2 *o) {
    Vec3 at;
    Vec3 turned;
    Vec3 keep;

    o->moveFlags = 4;
    o->unkC9E = 1;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 120.0f;
    Thing_RotateVector(o, &at, &turned);
    func_003404F0(&at, o->pos, &turned);
    o->doorPending = 0;
    o->doorAction = 0;
    keep = *(Vec3 *)o->standPos;
    Zone_Trigger(50.0f, &at.x, (DrawObjFull *)o, 4);
    *(Vec3 *)o->standPos = keep;
    if (o->doorPending != 0) {
        switch (o->doorAction) {
        case 0:
            Enemy45_SetStep(o, 1, 0);
            break;
        case 7:
            o->act[2] = 3;
            break;
        case 26:
        case 41:
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(o->doorId)) {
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
                o->act[2] = 11;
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
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(o->doorId)) {
            case 1:
            case 6:
                o->act[2] = 3;
                break;
            case 5:
                o->act[2] = 9;
                break;
            default:
            case 4:
                o->act[2] = 11;
                break;
            }
            break;
        }
    } else {
        s32 status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(o->doorId);

        if (status == 1 || status == 6) {
            o->act[2] = 3;
        } else {
            move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, &D_0071CD50.x);
        }
    }
}

/* Walks to the next door of its route, by a nav point when something is in the way, and opens it when it is there.
   Runs as entry 5 of the table that Enemy45_Move reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_StepWalkToDoor(ActorF2 *o) {
    Vec3 from;
    Vec3 to;
    Vec3 back;
    s32 which;

    o->visible = 1;
    Thing_PickTarget(o, 0xFA);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (Enemy_FindNextRouteDoorPose(o, &o->doorId, &o->standHeading, o->standPos) == 0) {
            Enemy45_SetStep(o, 1, 0);
            return;
        }
        back = D_0071CD40;
        flvecRotY(&back, D_0024928C * (f32)(s32)(u16)o->standHeading / 65536.0f);
        func_003404F0(o->standPos, o->standPos, &back);
        Enemy45_GoOnWithMotion(o, 1, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->act[2]++;
        o->timer1 = 60;
        from = *(Vec3 *)o->pos;
        to = *(Vec3 *)o->standPos;
        from.y += 20.0f;
        to.y += 20.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &which) == 1) {
            o->unkCB7 = Nav_NextPoint(o->unkC60, o->standPos, o->pos);
            o->timer2 = 0;
        } else {
            *(Vec3 *)o->unkC60 = *(Vec3 *)o->standPos;
            o->timer2 = 1;
        }
        tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f);
        Enemy_TurnTowardPoint((Thing *)o, o->unkC60, o->unkBF6);
        if (Enemy_IsPointWithinRange(o->unkC60, o->pos, 80.0f) != 0) {
            if (o->timer2 != 0) {
                if (o->doorId >= 0x10) {
                    Enemy45_SetStep(o, 7, 1);
                    return;
                }
                Enemy45_SetStep(o, 7, 0);
                return;
            }
            o->act[2] = 1;
            return;
        }
        if (o->enemyFlags & 0x800) {
            Enemy45_GoWatchTarget(o);
        }
        break;
    case 3:
        break;
    }
}

/* Eases the head round to the angles in `ang`, a quarter of the way at a time and never past 67 degrees, and turns its
   bone.
   Runs when aim_actor_turn_at_target calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Zombie_EaseHeadLook(HeadEaser *o, s16 *ang) {
    Mat44 inv;
    Mat44(**bones)[2];
    ModelBonePairs *m;

    if (ang[0] >= 0x3000) {
        ang[0] = 0x2FFF;
    }
    if (ang[0] <= -0x3000) {
        ang[0] = -0x2FFF;
    }
    if (ang[1] >= 0x3000) {
        ang[1] = 0x2FFF;
    }
    if (ang[1] <= -0x3000) {
        ang[1] = -0x2FFF;
    }
    if (ang[2] >= 0x3000) {
        ang[2] = 0x2FFF;
    }
    if (ang[2] <= -0x3000) {
        ang[2] = -0x2FFF;
    }
    if (o->wait <= 0) {
        o->wait = 4;
    }
    o->step[0] = (ang[0] - o->now[0]) / o->wait;
    o->step[1] = (ang[1] - o->now[1]) / o->wait;
    o->step[2] = (ang[2] - o->now[2]) / o->wait;
    o->wait--;
    o->now[0] += o->step[0];
    o->now[1] += o->step[1];
    o->now[2] += o->step[2];
    ang[0] = o->now[0];
    ang[1] = o->now[1];
    ang[2] = o->now[2];
    m = (ModelBonePairs *)o->model;
    bones = m->bones;
    ang[0] += (s16)Angle_FromRadians(((BoneTurn *)m->bones[21])->turn[0]);
    ang[1] += (s16)Angle_FromRadians(((BoneTurn *)m->bones[21])->turn[1]);
    ang[2] += (s16)Angle_FromRadians(((BoneTurn *)m->bones[21])->turn[2]);
    func_00340310(ang[0], ang[1], ang[2], &(*m->bones[21])[1]);
    flmatInvert(&inv, &(*bones[11])[1]);
    flmatMul33_2(&(*bones[21])[1], &inv);
}
