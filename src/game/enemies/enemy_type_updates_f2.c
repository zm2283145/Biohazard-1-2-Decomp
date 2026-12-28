// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_updates_f2.c */
#define UPSTREAM_F2_PORT 1
/* The updates of File 2's enemies of type 12, 35 and 48, and steps of other types: waiting to grab, lying down, dying,
   getting up again, falling to the floor, linking up with an enemy of type 44. */

#include "common.h"
#include "enums/floor_kind.h"
#include "enemy_type_updates_f2.h"

void Enemy12_Start();
void Enemy35_Start();
void Enemy48_Start();
void Enemy_PlayLoopingMotion();
void Enemy_RunStepFlagged();
void Enemy_RunStepUnhittable();
void Enemy_UpdateTouchSounds();
void func_00569950();
void func_00569C70();
void func_00579820();
void func_00579BE0();
void func_00579FA0();
void func_0070BA50();
void func_0070BB10();
void func_0070BCC0();
void func_0070BD50();
void func_0070BF10();
void func_0070C080();
void func_0070C2B0();
void func_0070C3B0();
void func_0070C5C0();

void (*D_00717D40[5])(ActorF2 *) = {
    (void (*)(ActorF2 *))Enemy12_Start,           (void (*)(ActorF2 *))func_00569950,
    (void (*)(ActorF2 *))func_00569C70,           (void (*)(ActorF2 *))Enemy_PlayLoopingMotion,
    (void (*)(ActorF2 *))Enemy_PlayLoopingMotion,
};

void (*D_00717E50[5])(ActorF2 *) = {
    (void (*)(ActorF2 *))Enemy35_Start, (void (*)(ActorF2 *))func_00579820,
    (void (*)(ActorF2 *))func_00579BE0, (void (*)(ActorF2 *))Enemy_PlayLoopingMotion,
    (void (*)(ActorF2 *))func_00579FA0,
};

const Seats D_007200F0 = {
    {{0, 0, 0, 0}, {1, 1, 0, 0}, {1, 1, 1, 1}},
};

const Seats D_00720100 = {
    {{2, 3, 4, 5}, {0, 1, 4, 5}, {0, 1, 2, 3}},
};

/* The movement step through motion frame 74. The timer indexes the
   local Z offset before the actor's yaw is applied. */
f32 D_00726D10[8] = {2.0f, 2.4f, 2.9f, 3.1f, 2.3f, 2.7f, 3.2f, 2.6f};

void (*D_0074E920[5])(ActorF2 *) = {
    (void (*)(ActorF2 *))Enemy48_Start,           (void (*)(ActorF2 *))Enemy_UpdateTouchSounds,
    (void (*)(ActorF2 *))Enemy_PlayLoopingMotion, (void (*)(ActorF2 *))Enemy_RunStepFlagged,
    (void (*)(ActorF2 *))Enemy_RunStepUnhittable,
};

s32 D_00750390[20] = {
    0x460000, -256, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x3F800000, 0x3F99999A, 0x3F666666, 0, 0, 0,
};

void (*D_007507F0[12])(ActorF2 *) = {
    (void (*)(ActorF2 *))func_0070BA50,
    (void (*)(ActorF2 *))func_0070BB10,
    (void (*)(ActorF2 *))func_0070BCC0,
    (void (*)(ActorF2 *))func_0070BD50,
    (void (*)(ActorF2 *))func_0070BF10,
    (void (*)(ActorF2 *))func_0070C080,
    (void (*)(ActorF2 *))func_0070C2B0,
    (void (*)(ActorF2 *))func_0070C3B0,
    (void (*)(ActorF2 *))func_0070C5C0,
    NULL,
    NULL,
    NULL,
};

u8 D_00717D58[12] __attribute__((aligned(8))) = {
    0xA0, 0x0F, 0xA6, 0x0E, 6, 0, 0x60, 0xF0, 0x5A, 0xF1, 6, 0,
};

u8 D_00717E78[12] __attribute__((aligned(8))) = {
    0x70, 0x17, 0xA6, 0x0E, 6, 0, 0x90, 0xE8, 0x5A, 0xF1, 6, 0,
};

/* Adds b to a vector.
   match: x adds in place and the others from a; the same form for all three loads y and z in another order.
   File 2 only. */
static inline void Vec3_AddTo(f32 *d, const f32 *a, const f32 *b) {
    d[0] += b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

/* An enemy of type 12, each frame: how far and which way its target is, a hit on it, the handler of its action, and its
   pushes.
   File 2 only. */
void Enemy12_Update(ActorF2 *o) {
    void *target;
    u8 hit;

    o->moveFlags = 0x17;
    o->noFloor = 1;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x2100;
    target = o->target;
    if (target != NULL) {
        o->targetDist = Enemy_MeasureTargetDistance(o, target);
        o->targetAngle = Thing_GetTargetAngle(o, target);
    }
    if ((u8)o->hitPending != 0) {
        hit = Enemy_ReactToHitAndRelease(o);
        if (hit != 0) {
            if (hit == 1) {
                func_0056A380(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    D_00717D40[o->act[0]](o);
    Enemy_RunKnockbacks(o, D_00717D58, &o->unkCF0);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* An enemy of type 35, each frame: how far and which way its target is, a hit on it, the handler of its action, and its
   pushes.
   File 2 only. */
void Enemy35_Update(ActorF2 *o) {
    void *target;
    u8 hit;

    o->moveFlags = 0x17;
    o->noFloor = 1;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x2100;
    target = o->target;
    if (target != NULL) {
        o->targetDist = Enemy_MeasureTargetDistance(o, target);
        o->targetAngle = Thing_GetTargetAngle(o, target);
    }
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0) {
        hit = Enemy35_TakeHit(o);
        if (hit != 0) {
            if (hit == 1) {
                Enemy_InitDifficultyTimer(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    D_00717E50[o->act[0]](o);
    Enemy_RunKnockbacks(o, D_00717E78, &o->unkCF0);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* An enemy of type 48, each frame: keeps where it was, looks at its target, takes a hit, and runs the handler of its
   action. It moves by its motion unless the handler moved it (0xC9E).
   File 2 only. */
void Enemy48_Update(ActorF2 *o) {
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(TurnF2 *)o->prevRot = *(TurnF2 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 1;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    Thing_UpdateTargetRelation(o, o->target);
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0 && Enemy48_TakeHit(o, 0)) {
        Enemy_ResetTimersForAction(o);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
    }
    o->unkC46 = o->unkBBB;
    o->enemyFlags |= 0x201;
    o->enemyFlags &= ~8;
    D_0074E920[o->act[0]](o);
    o->moveFlags |= 0x25;
    if (o->unkC9E == 0) {
        Char_RotatedDisplacement(o);
    }
    enqueue_work_pointer_with_tags2_7(o);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Lying down after a hit: motion 0x12C and sound 7, then it lies still until its time is up and starts action 4, step
   1. Sub-step 5 has it lie there at once.
   File 2 only. */
void Enemy35_StepLieDown(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_0057A6E0(o, 0x12C);
        Enemy_ForgetTargets(o);
        request_spatial_actor_sound_bank12(o, 7, 0);
        o->timer1 += (s16)((s16)o->unk1E8 / gFrameStep);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 2:
        if (--o->timer1 < 0) {
            f2_func_0057A480(o, 4, 1);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 0.0f);
        break;
    case 5:
        o->act[2] = 2;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, 0x12C, 110.0f, 0.0f);
        break;
    }
}

/* Reaches out for a second: with a character caught it starts action 2, step 2; with none it goes back to action 1,
   step 6.
   File 2 only. */
void Enemy16_StepWaitForGrab(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Char_StartMotionIfNew((DrawObjFull *)o, 1, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unkB36 = 0;
        o->contactFlags &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x3B, 1);
        o->timer1 = 30 / gFrameStep;
        o->unkBBB = 1;
        func_0058DBF0(o);
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->contactFlags |= 1;
            func_0058D5F0(o, 1, 6);
        } else if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o)) {
            o->enemyFlags |= 0x2000;
            func_0058D5F0(o, 2, 2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn1[((ActorAltF2 *)o)->unkBB9].speed);
        break;
    }
}

/* Keeps the enemy at the surface of the water it is in, 158 or 108 below it, and sets how far it reaches: 600 when its
   target is out of the water. Not in action 0, nor in steps 5 and 6 of action 1.
   File 2 only. */
void Enemy16_StayAtWaterSurface(ActorF2 *o) {
    f32 above[3];
    u8 kind;

    o->noFloor = 1;
    o->inWater = 1;
    if (o->act[0] == 0 || (o->act[0] == 1 && (o->act[1] == 5 || o->act[1] == 6))) {
        return;
    }
    *(Vec3 *)above = *(Vec3 *)o->pos;
    above[1] += 500.0f;
    o->waterY = Coll_GetFloorHeight(above, &kind, FLOOR_KIND_WATER);
    if (kind == FLOOR_KIND_WATER) {
        if (o->unkBBB != 0) {
            o->pos[1] = o->waterY - 158.0f;
        } else {
            o->pos[1] = o->waterY - 108.0f;
        }
    }
    if (o->target != NULL && !(((ActorF2 *)o->target)->pos[1] <= o->waterY)) {
        o->unkBE4 = 600.0f;
    } else {
        o->unkBE4 = o->unkC5C;
    }
}

/* Puts up to four hidden enemies of kind 0x3F side by side at the end of the room, each with the side and row that the
   tables give, and starts them.
   File 2 only. */
void Enemy_PlaceFourOfKind63(ActorF2 *o) {
    Seats sides = D_007200F0;
    Seats rows = D_00720100;
    s32 n = 0;
    ActorF2 *t = gEnemyList;

    if (o->unk5 != 2) {
        return;
    }
    for (; t != NULL; t = t->next) {
        if (t->active != 0 && t->kind == 0x3F && t->visible == 0 && t->act[0] == 1) {
            s8 side = sides.v[o->unkBBB][n];
            s8 row = rows.v[o->unkBBB][n];

            n++;
            t->pos[0] = 0x3AFC;
            t->pos[1] = -0xA8C;
            t->pos[2] = 0x73A + 150.0f * row;
            t->rot[1] = -0x4000;
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = side;
            t->act[3] = row;
        }
        if (n >= 4) {
            break;
        }
    }
}

/* Starts an enemy that belongs to one of kind 0x2C: takes it as its target with its set and look. With none there, or a
   dead one, it goes to action 4.
   File 2 only. */
void Enemy_LinkToKind44(ActorF2 *o) {
    ActorF2 *t = gEnemyList;
    ActorF2 *found = NULL;

    o->act[0]++;
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->enemyFlags |= 0x30D;
    o->visible = 0;
    o->castsShadow = 0;
    o->shadowDef = (s32)D_00750390;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    for (; t != NULL; t = t->next) {
        if (t->active != 0 && t->kind == 0x2C) {
            found = t;
            break;
        }
    }
    o->target = found;
    if (found == NULL) {
        o->act[0] = 4;
        o->act[3] = 0;
        o->act[2] = 0;
        o->act[1] = 0;
    } else {
        o->unk550 = found->unk550;
        o->variant = found->variant;
        if (gEnemySetsDead[found->set].v & 1) {
            o->act[0] = 4;
            o->act[3] = 0;
            o->act[2] = 0;
            o->act[1] = 0;
        }
    }
}

/* Runs the handler of the enemy's step; in the first four it takes note of the players, in steps 2 and 3 it picks a
   target, and at sub-step 0 it gets its body sphere back.
   File 2 only. */
void Enemy_RunStepAndCountDown(ActorF2 *o) {
    if (o->act[1] < 4) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0x25);
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            /* match: the test reads it through the other view; the same view twice keeps its address in a register. */
            if (*(s16 *)&o->unkD24 > 0) {
                ((ActorAltF2 *)o)->unkD24--;
            }
        }
    }
    if (o->act[1] >= 2 && o->act[1] < 4) {
        Thing_PickTarget(o, 0xFA);
    }
    if (o->act[2] == 0) {
        *(BodySphere *)o->unkC8C = *D_24A608[0];
        *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
        *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    }
    D_007507F0[o->act[1]](o);
}

/* Gets up again: motion 0x1A, and what is missing of the byte at 0xBBB falls by a tenth, to 25 at least. The set counts
   as alive again. Then it goes on with action 1.
   File 2 only. */
void Enemy_StepGetUpAgain(ActorF2 *o) {
    s32 left;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 0x1A);
        left = (s16)((100 - (s16)o->unkBBB) * 90 / 100);
        if (left < 25) {
            left = 25;
        }
        o->unkBBB = 100 - (s16)left;
        Enemy44_HurtSecondPart(o, 1, left);
        Enemy_ForgetTargets(o);
        gEnemySetsDead[o->set].v = 0;
        break;
    case 1:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            if ((s8)Enemy_CheckDeathOrHit(o) == 0) {
                func_0070DE40(o, 1, 0);
            }
        }
        break;
    }
}

/* Dies: takes no more hits, its set is marked dead and motion 0x13 starts; the player who hit it gets the hit. Sub-step
   0xFF is for one already dead when the room loads.
   File 2 only. */
void Thanatos_StepDie(ActorF2 *o) {
    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->enemyFlags |= 0x201;
    D_0023BFF0 = (DrawObjFull *)o->unk11C;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
        Player_CountHit(D_0023BFF0);
    case 0xFF:
        if (o->act[2] == 0xFF) {
            o->unkC54 = 0x46;
        }
        o->act[2] = 1;
        D_0071A04C[o->set].v = -1;
        gEnemySetsDead[o->set].v |= 1;
        func_006C4300((Thing *)o, 0x13, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        break;
    case 1:
        o->moveFlags |= 1;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        break;
    }
}

/* Lets go and falls: motion 0x1C moves it down until it is at the floor, then motion 0x1D ends the fall and its target
   is told (hand_actor_over_to_target).
   File 2 only. */
void Enemy_StepDropToFloor(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkC9E = 1;
        Actor_ChangeMotion(o, 0x1C, 0.0f);
        activate_actor_animation_track_banks(o);
        o->contactFlags &= 0xFE;
        break;
    case 1:
        o->noFloor = 1;
        if (!(o->motionTracks < o->unk1EC)) {
            func_003404F0(o->pos, o->pos, &o->unkD18);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if ((s8)Enemy_FallAndLand(o) != 0 && !(o->motionTracks < o->unk1EC)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->prevPos[1] = o->pos[1] = o->floorY;
        Actor_ChangeMotion(o, 0x1D, 0.0f);
        o->contactFlags |= 1;
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) > 0) {
            hand_actor_over_to_target(o);
        }
        break;
    }
}

/* A diving crow, each frame: ends the dive when it touches a character, catches one it can hold, is lower than its
   target's head, or has a wall or the floor in front.
   File 2 only. */
void Crow_CheckDiveEnd(ActorF2 *o) {
    f32 normal[3];
    f32 hit[3];
    ActorF2 *target = o->target;

    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    func_003404F0(o->pos, o->pos, &o->unkD18);
    func_005B8020(o);
    switch (o->act[1]) {
    case 0:
        if (Enemy_HasTouchedCharacter(o)) {
            func_005B7DE0(o);
            return;
        }
        break;
    case 1:
        if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o)) {
            Crow_StartActionF2(o, 2, 2);
            o->enemyFlags |= 0x2000;
            return;
        }
        break;
    }
    if (o->pos[1] <= ((HeadModel *)target->model)->bones[0x15]->world[3][1] ||
        Crow_ProbeForward((DrawObjFull *)o, normal, hit, 0, 70.0f) ||
        (o->floorKind != FLOOR_KIND_NONE && !(25.0f + o->floorY < o->pos[1]))) {
        func_005B7DE0(o);
        Crow_SetMotion((Thing *)o, 0xD, 0.0f);
        activate_actor_animation_track_banks(o);
    }
}

/* Crow_CheckDiveEnd for another flying enemy: it stops lower than bone 0xB of its target.
   File 2 only. */
void Enemy_CheckDiveEnd(ActorF2 *o) {
    f32 normal[3];
    f32 hit[3];
    ActorF2 *target = o->target;

    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    func_003404F0(o->pos, o->pos, &o->unkD18);
    Actor_CheckSpecialFloor(o);
    switch (o->act[1]) {
    case 0:
        if (Enemy_HasTouchedCharacter(o)) {
            Actor_BeginSlide(o);
            return;
        }
        break;
    case 1:
        if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o)) {
            Enemy_EnterActionStep(o, 2, 2);
            o->enemyFlags |= 0x2000;
            return;
        }
        break;
    }
    if (o->pos[1] <= ((HeadModel *)target->model)->bones[0xB]->world[3][1] ||
        Actor_ProbeForward((DrawObjFull *)o, normal, hit, 0, 70.0f) ||
        (o->floorKind != FLOOR_KIND_NONE && !(25.0f + o->floorY < o->pos[1]))) {
        Actor_BeginSlide(o);
        Enemy_SetMotion((Thing *)o, 0xD, 0.0f);
        activate_actor_animation_track_banks(o);
    }
}

/* Moves it by its motion's root, turned by its heading and stretched by its scale; in action 2, step 0 by its reach.
   File 2 only. */
void TentacleTip_MoveByRoot(ActorF2 *o) {
    Mat44 m;
    Mat44 scale;

    flmatInit(&m);
    func_00340310(o->rot[0], o->rot[1], o->rot[2], &m);
    if (o->act[0] == 2 && o->act[1] == 0) {
        flmatMakeScale(&scale, 1.0f, o->unkC5C, o->unkC5C);
        flmatMul33(&m, &scale, &m);
    } else if (!(o->moveFlags & 8)) {
        flmatMakeScale(&scale, o->scaleX, 1.0f, o->scaleZ);
        flmatMul33(&m, &scale, &m);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(o->velocity, o->rootMove, &m);
    o->velocity[0] *= o->moveScale;
    o->velocity[1] *= o->moveScale;
    o->velocity[2] *= o->moveScale;
    Vec3_AddTo(o->pos, o->pos, o->velocity);
}

/* A lunge: until frame 74 it goes forward by the table's length for its strength; from frame 76 on it can be hit
   again. At the end it goes back to action 1, step 1.
   File 2 only. */
void Zombie_StepLunge(ActorF2 *o) {
    Vec3 step;
    s8 ended;

    if (o->motionTracks <= 74.0f) {
        step.y = 0.0f;
        step.x = 0.0f;
        step.z = D_00726D10[o->timer0];
        flvecRotY(&step, 6.2831855f * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        o->pos[0] += step.x;
        o->pos[2] += step.z;
    }
    ended = tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    if (ended > 0) {
        o->contactFlags |= 1;
        Enemy_EnterState(o, 1, 1);
    } else if (!(o->motionTracks < 76.0f)) {
        o->noHitTimer = 0;
        o->enemyFlags &= ~0x201;
    }
}

/* Where a zombie turns its head: to its target when track is set and the target is seen within 2000 and not behind,
   else straight on.
   File 2 only. */
void Zombie_PickHeadTurn(ActorF2 *o, s32 track) {
    ActorAltF2 *head = (ActorAltF2 *)o;
    void *target = o->target;
    s16 look[3];
    s32 on;

    if (o->unk5 == 0) {
        switch (o->unkBB3 & 1) {
        case 0:
            break;
        default:
            return;
        }
        if (o->unk4 == 6 || o->unk4 == 9) {
            return;
        }
        if (track != 0) {
            if (target == NULL || !(o->enemyFlags & 0x800) || !(o->targetDist < 2000.0f) || o->targetAngle >= 0x6000 ||
                o->targetAngle < -0x5FFF) {
                head->headTurnOn = 0;
                on = 0;
            } else {
                on = 1;
            }
        } else {
            on = 0;
        }
        if (on) {
            head->headTurn[0] = 0;
            head->headTurn[1] = o->targetAngle;
            head->headTurn[2] = 0;
        } else {
            head->headTurn[0] = 0;
            head->headTurn[1] = 0;
            head->headTurn[2] = 0;
            head->headTurnOn = 0;
        }
        if (head->headTurnOn == 0) {
            head->headTurnWait = 8;
            head->headTurnOn = 1;
        }
        look[0] = head->headTurn[0];
        look[1] = head->headTurn[1];
        look[2] = head->headTurn[2];
        Zombie_TurnHeadBy(o, look);
    }
}
