// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_update_and_choice_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 45: its update, what it does next, its attack from in front of a target, and lying down at a
   spot. */

#include "common.h"
#include "type_45_update_and_choice_f2.h"
#include "enums/act_zombie.h"

u8 D_0071CD30[16] = {
    0xB8, 0x0B, 0x53, 7, 6, 0, 0x60, 0xF0, 0xAD, 0xF8, 6, 0, 0, 0, 0, 0,
};

f32 D_0071CD40[3] = { 0.0f, 0.0f, -40.0f };

Vec3 D_0071CD50 = {
    0.0f, 0.0f, 5.0f,
};

Vec3 D_0071CD60 = {
    0.0f, 0.0f, 50.0f,
};

Vec3 D_0071CD70 = {
    0.0f, 0.0f, 5.0f,
};

void Enemy45_Move();
void Enemy_PlayLoopingMotion();
void Zombie_RunSpecialStep();
void dispatch_step_5E5ED0();
void dispatch_step_5E6640();
void dispatch_step_5E68A0();
void dispatch_step_5E7790();
void dispatch_step_5E8AB0();
void func_005E4D50();

void (*D_0071CC50[12])() = {
    func_005E4D50, Enemy45_Move, dispatch_step_5E5ED0, dispatch_step_5E6640, dispatch_step_5E68A0,
    Zombie_RunSpecialStep, Enemy_PlayLoopingMotion, dispatch_step_5E7790, Enemy_PlayLoopingMotion,
    Enemy_PlayLoopingMotion, dispatch_step_5E8AB0, Enemy_PlayLoopingMotion,
};

/* Updates an enemy of type 45 for one frame: hits, the step of its action, movement, knockbacks and the message of the
   frame; when its set belongs in another room it leaves.
   Runs as entry 30 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_Update(ActorF2 *o) {
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    Thing_UpdateTargetRelation(o, o->target);
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0 && Enemy45_TakeHit(o, 0) != 0) {
        Enemy45_SetStepTimers(o);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
    }
    o->unkC46 = o->unkBBB;
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    o->enemyFlags &= ~0x908;
    func_005EA0C0(o);
    D_0071CC50[o->act[0]](o);
    if (o->visible == 1) {
        Zone_CheckFloorSwitches(o);
    }
    if (o->unkC9E == 0) {
        Char_RotatedDisplacement(o);
    }
    enqueue_work_pointer_with_tags2_7(o);
    Enemy_RunKnockbacks(o, D_0071CD30, &o->unkCF0);
    Enemy45_ApplyPushes(o);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
    send_once_actor_event_from_four_scenario_tables_candidate(o, 0);
    if (o->act[0] != 0 && (o->act[0] != ZOMBIE_ACT_WAIT_TO_APPEAR || o->act[1] != 1) &&
        gOptionsScenario[1] != D_0071A052[o->set].v) {
        o->act[0] = ZOMBIE_ACT_WAIT_TO_APPEAR;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
    }
}

/* Chooses the next step: standing while no target interests it, turning along a wall between it and a target in motion,
   else as another function chooses.
   Runs when Enemy45_Hurt, Enemy45_StandAndWatch, Enemy45_StepGoToTargetNode and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Geom_HeadingTo is not declared here, so that the call gives an int, which the original cuts to 16 bits. */
void Enemy45_ChooseNextStep(ActorF2 *o) {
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
    if (Enemy_IsRunByThisMachine(o) == 0) {
        o->act[0] = ZOMBIE_ACT_MOVE;
        o->act[1] = 0;
        Enemy45_SetStepTimers(o);
        return;
    }
    if (((s16 (*)[10])o->unkC00)[o->unkC42][o->targetIndex] < 4000) {
        Enemy45_SetStep(o, 1, 0);
        return;
    }
    if ((who->unkBB8 & 0x800) && o->targetDist <= 150.0f) {
        off.x = 0.0f;
        off.y = 110.0f;
        off.z = 120.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(o, &off, (s16)func_00346C50(o->pos, who->pos), &hit, &normal) == 2) {
            o->unk9A = func_00346C50(&normal.x, &zero.x);
            Enemy45_SetStep(o, 1, 6);
            return;
        }
    }
    if (Enemy45_TryAttack(o) == 0) {
        o->act[0] = ZOMBIE_ACT_MOVE;
        if ((o->unkBFC == 1 && o->unkBFD == 2) || o->unkBFD == 0) {
            o->act[1] = 3;
        } else {
            o->act[1] = 2;
        }
        Enemy45_SetStepTimers(o);
        o->unkC54 = 1;
    }
}

/* Goes to the point 50 units ahead of its target and turns round to it while its attack plays.
   Runs as entry 5 of the table that dispatch_step_5E5ED0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_StepAttackFromAhead(ActorF2 *o) {
    ActorF2 *who = o->target;
    Vec3 ahead = D_0071CD60;
    Vec3 step = D_0071CD70;
    Vec3 off;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->timer2 = o->targetAngle + o->rot[1];
        o->contactFlags &= 0xFE;
        off = ahead;
        flvecRotY(&off, D_00239D30 * (f32)(s32)(u16)who->rot[1] / 65536.0f);
        func_003404F0(o->unkC60, who->pos, &off);
        o->timer2 = who->rot[1] + -0x8000;
        Enemy45_GoOnWithMotion(o, 9, 0);
        break;
    case 1:
        if (o->motionTracks >= 6.0f) {
            if (o->motionTracks <= 230.0f) {
                if (Enemy_TurnYawLimited((Actor *)o, o->timer2 - o->rot[1], 0xA00) != 0) {
                    o->act[2]++;
                }
            } else {
                o->act[2]++;
            }
        }
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Enemy45_SetStep(o, 1, 2);
        }
        move_actor_by_rotated_offset((Actor *)o, 5.0f, o->unkC60, &step.x);
        break;
    }
}

/* Walks to its spot, turns as it wants and lies down there; then its set's flag says whether it is gone.
   Runs as entry 3 of the table that dispatch_step_5E68A0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_StepLieAtSpot(ActorF2 *o) {
    o->moveFlags = 0xF;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x200;
    o->noFloor = 1;
    o->visible = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkC9E = 1;
        Enemy45_GoOnWithMotion(o, 1, 0);
        activate_actor_animation_track_banks(o);
        move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, &D_0071CD50.x);
        break;
    case 1:
        o->unkC9E = 1;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (Enemy_TurnYawLimited((Actor *)o, o->standHeading - o->rot[1], 0x100) != 0) {
            o->act[2]++;
            *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
            Enemy45_GoOnWithMotion(o, 0xE, 0);
        }
        move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, &D_0071CD50.x);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks >= 80.0f) {
            o->act[2]++;
            request_spatial_actor_sound_bank12(o, 0x3E, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawnF2(o) != 0) {
                Enemy45_SetStep(o, 4, 4);
            } else {
                Enemy45_SetStep(o, 4, 5);
            }
        }
        break;
    }
}
