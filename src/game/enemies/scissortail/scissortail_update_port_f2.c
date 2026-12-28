/* FILE 2 ONLY | game > enemies > scissortail > scissortail_update_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the
   function of its current action, moves it and keeps it above the floor. */

#include "scissortail_update_decls.h"
#ifdef VERSION_F2
#include "scissortail_update_f2_names.h"
#endif

void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback();
void dispatch_step_62C6B0();
void dispatch_step_62CF20();
void dispatch_step_62D530();
void func_00629DC0();
void func_0062A270();

/* Actions. */
void (*D_006DE5C0[6])(Enemy *t) = {
    (void (*)(Enemy *t))func_00629DC0, (void (*)(Enemy *t))func_0062A270,
    (void (*)(Enemy *t))dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback,
    (void (*)(Enemy *t))dispatch_step_62C6B0, (void (*)(Enemy *t))dispatch_step_62CF20,
    (void (*)(Enemy *t))dispatch_step_62D530,
};

KnockDef D_006DE6A8[2] = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

/* The scissortail's frame: runs once a frame for each scissortail in the room. In order: it keeps its old position and
   angles, measures its target, lets its knock-down count fade, answers a hit (and, online, tells the others, message
   2), marks itself skipped by aim while dead or hidden, runs the function of its current action, moves by its
   animation, hides its shadow while hidden, tilts to the floor's slope (Scissortail_PitchToSlope), keeps hidden ones
   hidden (Scissortail_KeepHidden), shakes from blows, in its walking and chasing steps climbs onto a wall ahead from
   the floor (Scissortail_StepOntoWall) or follows the edge of the wall it is on (Scissortail_FollowSurfaceEdge),
   keeps itself at least 50 game units (times its size) above its floor while on a wall, places itself for drawing
   and, online, sends what its steps asked. Outside End of the Road (scenario 6) a live one of its first look
   (variant 0) has two bones (41 and 42, parts of its model) scaled by the stored constant D_00239E34.
   Where it sits: row 19 of D_006D7110.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Scissortail_Update(Thing *t) {
    DrawObjFull *target;
    s32 r;
    s32 step;
    f32 lowest;

    *(f32 *)&t->unkD1C[0xC] = t->floorY; /* keep the floor's height (the byte place unkD1C + 0xC) for this frame */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ScissortailAngles *)t->prevRot = *(ScissortailAngles *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
#ifdef VERSION_F2
    t->enemyFlags &= ~0x2100;
#endif
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = heading_to_target_aligned(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        r = VER_LABEL(Scissortail_TakeHit, Scissortail_TakeHit)(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                VER_LABEL(Scissortail_SetStepTimers, Scissortail_SetStepTimersF2)(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0 || VER_LABEL(t->unkC37, gEnemySets[t->set].unk39) != 0) {
        t->enemyFlags |= 0x301;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DE5C0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        accumulate_aligned_root_translation(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
#ifndef VERSION_F2
    if (t->unkC37 != 0) {
        t->shadow = 0;
    } else {
        t->shadow = 1;
    }
#endif
    VER_LABEL(Scissortail_PitchToSlope, Scissortail_LeanWithFloor)(t);
    VER_LABEL(Scissortail_KeepHidden, func_00630260)(t);
    if (t->posture == 1) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DE6A8, t->unkCD8);
    if (t->posture != 0) {
        t->noFloor = 1; /* it is not put on the floor */
    }
    /* Code note: steps 6 and 7, and 10 and 11, are tested as ranges, as the original does (match: steps 6 and 7, and
       10 and 11, as ranges; plain tests compile another way). */
    if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION &&
        VER_LABEL((t->act[1] == 2 || (u32)(t->act[1] - 6) <= 1 || (u32)(t->act[1] - 0xA) <= 1 || t->act[1] == 0x10),
            (t->act[1] == 2 || t->act[1] == 6 || t->act[1] == 7)) &&
        t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            VER_LABEL(Scissortail_StepOntoWall, Scissortail_TurnOntoWallAhead)(t);
            break;
        case 1:
            Scissortail_FollowSurfaceEdge(t);
            break;
        }
    }
    if (t->act[1] != VER(0xF, 0xB)) {
        step = t->posture;
        if (step != 2) {
            if (step == 1) {
                lowest = *(f32 *)&t->unkD1C[0xC] + 50.0f * t->scale[2];
                if (t->pos[1] < lowest) {
                    t->pos[1] = lowest;
                }
            }
            Scissortail_BuildMatrixAndMove(t);
        }
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    if (VER_LABEL(gOptionsScenario[0] != 6 && t->hp > 0, t->visible != 0) && t->def == 0) {
        flmatScale33(((FlBone **)t->model->blockTable)[41]->local[0], D_00239E34);
        flmatScale33(((FlBone **)t->model->blockTable)[42]->local[0], D_00239E34);
    }
}

#ifdef VERSION_F2
/* The scissortail takes a hit: the damage, what it lets go of, and the action it goes to by what it was doing. Returns
   0 when nothing changes, 1 for a new action, 2 when it is only knocked.
   Runs when Scissortail_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Scissortail_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0x24);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)hit);
    }
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (res == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, 2);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
    if (act0 == SCISSORTAIL_ACT_RUN_ATTACK_ACTION) {
        t->contactFlags |= 1;
        if (t->act[1] == 3) {
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (t->hitStrength == 0) {
                    return 0;
                }
                t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
                t->act[1] = 5;
            } else {
                Knockback_StartRandomPair(D_249CD0, (Knock *)t->unkCD8);
                return 2;
            }
        } else if ((t->act[1] == 1 || t->act[1] == 2) && !(t->pos[1] <= t->unkD28)) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = 4;
        } else if (res != 0) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = 0;
        }
    } else if (act0 == SCISSORTAIL_ACT_RUN_HURT_ACTION) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else {
            Knockback_StartRandomPair(D_249CD0, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == SCISSORTAIL_ACT_RUN_DOWN_ACTION) {
        if (res == 1 && t->act[1] == 1) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else if (res == 1 && (t->act[1] == 0 || t->act[1] == 3)) {
            t->act[0] = SCISSORTAIL_ACT_RUN_DOWN_ACTION;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_249CD0, (Knock *)t->unkCD8);
            return 2;
        }
    } else {
        if (t->act[1] == 5) {
            memset(t->interest, 0, 0x28);
        }
        if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION && t->act[1] == 11) {
            Knockback_StartRandomPair(D_249CD0, (Knock *)t->unkCD8);
            return 2;
        }
        if (res != 0) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            switch (t->hitStrength) {
            case 0:
                t->act[1] = 0;
                break;
            case 1:
                t->act[1] = 1;
                break;
            case 2:
                t->act[1] = t->posture + 2;
                break;
            }
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif
