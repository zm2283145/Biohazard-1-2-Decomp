/* FILE 2 ONLY | game > enemies > crow > crow_attack_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's crow: attack steps 0 and 1 and their set-up, the choice of its next move step, take-off, the start of
   an action, and step 13 of action 1.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "enums/scenario.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "crow.h"
#include "game_effects_pool_decls.h"
#include "caterpillar_init_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "crow_attack_steps_f2_decls.h"
#include "trigger_zones_decls.h"
#include "game_enemies_crow_decls.h"
#include "crow_attack_steps_f2_names.h"

/* Attack step 0 of the crow, the dive and peck: runs the piece it is in. The six pieces: set up the climb
   (Crow_AttackSetUp), climb toward the target (func_005B7A30), tip over and dive (Crow_StartDiveAtTarget and
   Crow_CheckDiveEnd,
   still machine code), tumble after the dive (Crow_AttackSpinFall), and fly off to come round again
   (Crow_AttackTurnAway).
   Runs once a frame while File 2's crow is in this step; you see it rise, dive at someone and pull away.
   Where it sits: action 2, step 0 in File 2's crow tables (step_tables_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_AttackStep0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Crow_AttackSetUp(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        Crow_StartDiveAtTarget(t);
        break;
    case 3:
        Crow_CheckDiveEnd(t);
        break;
    case 4:
        Crow_AttackSpinFall(t);
        break;
    case 5:
        Crow_AttackTurnAway(t);
        break;
    }
}
#endif

/* Attack piece 0 of the crow: clears its tilt, sets a half-second countdown, a climb of 4 game units a frame, and
   starts motion 9 (rising).
   Called by Crow_AttackStep0 and Crow_AttackStep1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_AttackSetUp(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->timer1 = 30 / gFrameStep;
    t->unkD0 = 4.0f;
    Crow_SetMotion(t, 9, 0.0f);
    activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
}
#endif

/* Attack piece 1 of the crow: rises by its climb speed (its animation does not move it), turning toward its target. A
   crow whose variant is not 0 (a variant is a version of the type) stays 20 game units below the room's ceiling
   height. When the half-second countdown runs out it goes on to piece 2, with motion 0xA (tipping over) and
   its cry (sound 8).
   Runs once a frame in that piece of attack steps 0 and 1; you see the crow rise before its dive.
   Called by Crow_AttackStep0 and Crow_AttackStep1.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_005B7A30(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->pos[1] += t->unkD0;
    if (t->unk_4 != 0 && D_0047092C[0] - 20.0f <= t->pos[1]) {
        t->pos[1] = D_0047092C[0] - 20.0f;
    }
    t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
    tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 < 0) {
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0xA, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}
#endif

/* Starts the crow pulling out of its dive: moves on to the next piece, stops it touching anything, sets a timer of
   10 / frame step frames (5 frames at the normal 30 a second), and works out how much to slow down and how far to
   tip the nose back up each frame so both are done when the timer ends. The same as Actor_BeginSlide.
   Called only from code still in machine code (the dive pieces).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_005B7DE0(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->contactFlags |= 1;
    a->timer1 = 0xA / gFrameStep;
    Vec3_Scale(((ActorAltF2 *)a)->accel, &a->unkD18, 1.0f / (f32)(a->timer1 + 1));
    a->unk98 = (f32)-a->rot[0] / (f32)a->timer1;
}
#endif

/* Attack step 1 of the crow, the dive that clings on: runs the piece it is in, the same six pieces as step 0. How it
   differs in the game is in the dive pieces themselves (Crow_StartDiveAtTarget and Crow_CheckDiveEnd, still machine
   code); in File
   1 the clinging dive aims lower and holds on when it touches (Crow_DiveLatchStep).
   Runs once a frame while File 2's crow is in this step; you see it dive at someone.
   Where it sits: action 2, step 1 in File 2's crow tables (step_tables_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_AttackStep1(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Crow_AttackSetUp(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        Crow_StartDiveAtTarget(t);
        break;
    case 3:
        Crow_CheckDiveEnd(t);
        break;
    case 4:
        Crow_AttackSpinFall(t);
        break;
    case 5:
        Crow_AttackTurnAway(t);
        break;
    }
}
#endif

/* Action 2, step 2: the crow clings to the character it dived on and pecks, as File 1's Crow_PeckGrabbedPlayer does
   (actions_f1.c has the pieces).

   What the player sees: the crow holds on to the character and pecks up to three times, with feathers flying; then it
   lets go and flies off.
   When the game runs it: once a frame after the clinging dive has taken hold.

   How the games differ: File 2 sets the crow's "holding" mark while it runs (so Enemy_HasActionTwoFlag answers 1 and
   the character stays held) and clears it when the crow lets go, and it does not first check that it has a target.
   Where it sits: action 2, step 2 in File 2's crow tables (step_tables_f2.c).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_PeckGrabbedPlayer(Thing *t) {
    Thing *target = t->target;
    f32 bonePos[4];
    f32 ofs[4];

    t->enemyFlags |= 0x2000; /* File 2 marks the peck while it runs, and has no empty-target test */
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 4) {
        Crow_StartActionF2(t, 1, 8);
        CROW_PECK_DONE(t);
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer2 = 60 / gFrameStep;
        break;
    case 1:
        if (target->motionKind == 0xB0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 3;
            Actor_GetPartPosition((DrawObjFull *)target, 0x15, bonePos);
            ofs[0] = 32.0f * func_003400C0(t->rot[1]);
            ofs[2] = 32.0f * func_00340100(t->rot[1]);
            ofs[1] = -12.0f;
            Vec3_Sub(t->pos, bonePos, ofs);
            t->rot[0] = 0;
            t->timer1 = 2;
            Crow_SetMotion(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_SpawnFeatherBurst(t, 1);
        } else if (--t->timer2 <= 0) {
            Crow_StartActionF2(t, 1, 8);
            CROW_PECK_DONE(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f) == 1 && --t->timer1 <= 0) {
            t->timer0--;
            if (t->timer0 <= 0 || (t->timer0 < 2 && t->grabAnswer == 4)) {
                t->act[2] += 2;
                target->grabAnswer = 0x63;
                Crow_SetMotion(t, 15, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else {
                t->act[2]++; /* on to the next piece */
                Crow_SetMotion(t, 9, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
                Crow_SpawnFeatherBurst(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f) == 1) {
            t->act[2] = 2;
            t->timer1 = 2;
            Crow_SetMotion(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f) == 1) {
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartActionF2(t, 1, 8);
            CROW_PECK_DONE(t);
        }
        break;
    }
}
#endif

/* The second copy of the crow holds on to the player it caught and pecks: three pecks (motions 14 and 9) kept at the
   player's head by Enemy_StayAtTargetHead, then it lets go in motion 15 and goes back to action 1, step 8.
   Runs as entry 2 of the table that func_006F4D00 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_PeckGrabbedPlayer2(Thing *t) {
    Thing *target = t->target;

    t->enemyFlags |= 0x2000; /* File 2 marks the peck while it runs, and has no empty-target test */
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 4) {
        Enemy_EnterActionStep(t, 1, 8);
        CROW_PECK_DONE(t);
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer2 = 60 / gFrameStep;
        break;
    case 1:
        if (target->motionKind == 0xB0) {
            t->act[2]++;
            t->timer0 = 3;
            Enemy_StayAtTargetHead(t);
            t->rot[0] = 0;
            t->timer1 = 2;
            Enemy_SetMotion(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Crow_SpawnFeatherBurst(t, 1);
        } else if (--t->timer2 <= 0) {
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    case 2:
        Enemy_StayAtTargetHead(t);
        if (tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f) == 1 && --t->timer1 <= 0) {
            t->timer0--;
            if (t->timer0 <= 0 || (t->timer0 < 2 && t->grabAnswer == 4)) {
                t->act[2] += 2;
                target->grabAnswer = 0x63;
                Enemy_SetMotion(t, 15, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                t->act[2]++;
                Enemy_SetMotion(t, 9, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                Crow_SpawnFeatherBurst(t, 1);
            }
        }
        break;
    case 3:
        Enemy_StayAtTargetHead(t);
        if (tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f) == 1) {
            t->act[2] = 2;
            t->timer1 = 2;
            Enemy_SetMotion(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((Enemy *)t, 1.0f) == 1) {
            Enemy_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Enemy_EnterActionStep(t, 1, 8);
            CROW_PECK_DONE(t);
        }
        break;
    }
}

/* Chooses the crow's next step when it is not after anyone, and tells the other players. Each crow has one of four
   rows of three standing steps (its variant picks the row). From a step in its row it moves at random to one of the
   other two; from any step of 7 or more (flying) it goes to step 9 (coming down to land).
   Runs when a standing crow's wait is over; you see it change to another fidget, or land.
   Called by Crow_IdlePeckOrLook, Crow_MoveStep0, Crow_MoveStep0F2 and 12 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_ChooseNextMoveStep(Thing *t) {
    s8 i;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->nextStep = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->nextStep = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Crow_StartStepTimersF2(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
#endif

/* With a target, takes off (action 1, step 7); but when its interest in the target is under 250 (of 8191) and its
   stir timer is 0, it only goes on to its next standing step.
   Runs when a standing crow has watched someone for a while; you see it take off, or carry on standing.
   Called by Crow_MoveStep0F2, Crow_MoveStep1F2, Crow_MoveStep2F2 and 3 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_TakeOffOrChooseNextStepF2(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->timer3 == 0 && t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        Crow_ChooseNextMoveStep(t);
        return;
    }
    t->nextStep = 7;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[3] = 0;
    t->act[2] = 0;
    Crow_StartStepTimersF2(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
#endif

/* Starts an action at a step: it remembers the action and step it was in, starts the new step's timers and tells the
   other players: with message 32 (0x20) for action 10, with message 1 for any other.
   Runs whenever File 2's crow moves to a new action, such as back to flying after an attack.
   Called by Crow_AttackTurnAway, Crow_HurtAndTakeOffStepF2, Crow_PeckGrabbedPlayer and 4 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_StartActionF2(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Crow_StartStepTimersF2(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}
#endif

/* Puts the crow in step 13 of action 1, the glide to the place another player's machine sent (Crow_GlideToSentPose).
   Runs online when another machine sends where the crow is.
   Held in row 5 of gEnemySlideStarts, which Enemy_StartSlideToSavedPose runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Crow_EnterStepD(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xD;
    a->act[2] = 0;
    a->act[3] = 0;
}
#endif

/* The tentacle tip's update (enemy type 55): keeps its old position and angles, measures
   how far and which way its target is, answers a hit, runs the action it is in, moves it by its animation and tells
   the other players what it did. It sits in the crow's file because the original game keeps it here, between the
   crow's functions.
   Runs once a frame for each tentacle tip in play; you see it move.
   How the games differ: File 1's copy also checks the floor of the pool it sits in, hides it and asks whether the game
   is online; File 2 uses its own action table and its own way of moving by its animation.
   Where it sits: row 36 of File 2's table of enemy updates (update_slots_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void TentacleTip_Update(Thing *t) {
    s32 r;
    void *target;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Thing_GetTargetAngle(t, target);
    }
    if (t->hitPending != 0) {
        r = TentacleTip_HandleHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_005B7E40(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    D_0071A2C0[t->act[0]](t); /* File 2 does not check the pool floor or hide it */
    if (t->skipRootMotion == 0) {
        TentacleTip_MoveByRoot(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}
#endif

/* Sets up the tentacle tip when it first appears: the way it is turned, the shapes the game tests hits and bumps
   against, its size, whether it is drawn, and its starting action (hidden, action 5, or moving about, action 1).
   Runs on its first frame (action 0); you see it appear, or not, as its set says.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void TentacleTip_Init(Thing *t) {
    f32 s;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023ABF8[0];
    t->hitShape = D_0023ABFC[0];
    t->postureQuat = *D_0023AC00[0];
    *(ThingVec4 *)t->sphere = t->postureQuat;
    *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    t->enemyFlags |= 0x40;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 5;
    t->lookBone = 4;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->unkC40 = 1.0f;
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    s = read_category_resource_float_at_bba_index(t);
    t->scale[2] = s;
    t->scale[1] = s;
    t->scale[0] = s;
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        if (t->act[1] == TIP_GONE) {
            func_005B7E40(t);
            t->tellOthers = 1; /* (online) tell the other players' machines */
        }
    } else if (gEnemySets[t->set].unk45 & 1) {
        t->visible = 0; /* not drawn */
        t->act[0] = 5;
        t->act[1] = TIP_GONE;
        t->act[2] = 0;
        t->act[3] = 0;
        func_005B7E40(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        func_005B7E40(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
    reset_variant_f_base_motion_with_action4_special_case_candidate(t);
}
#endif
