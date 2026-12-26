/* FILE 2 ONLY | game > enemies > alpha hunter > hops_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Alpha Hunter (type 22): backward hop, turn-and-pounce leap, and ceiling drop-in arrival.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play; a count written as N * 60 / gFrameStep is N seconds in frames (gFrameStep
   is 2 at 30 frames a second). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "ver.h"
#include "alpha_hunter.h"
#include "alpha_hunter_actions.h"
#include "capcom/objhead.h"
#include "collection_f2.h"
#include "game_enemies_types.h"
#include "enemy_splash.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "enums/act_alpha_hunter.h"
#ifdef VERSION_F2
#include "hops_f2_names.h"
#endif

/* Code note: the original passes the hunter to AlphaHunter_CountDownCooldowns, which does not read it; the
   declaration keeps that so the code rebuilds exactly. */
void AlphaHunter_CountDownCooldowns(Thing *t);
void Enemy_RunKnockbacks();
void Thing_UpdateTargetRelation(Thing *t, void *target);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 mask);
void Char_RotatedDisplacement(Thing *o);

/* The hit check the update runs first: each game's own AlphaHunter_TakeHit. */
#ifdef VERSION_F2
#define AlphaHunter_TakeHitCheck AlphaHunter_TakeHit
#else
#define AlphaHunter_TakeHitCheck AlphaHunter_TakeHit
#endif

/* The hiding action, in each game's action numbers. */
#define HUNTER_ACT_HIDDEN VER(ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION, ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2)


/* Runs the alpha hunter for one frame; the game's enemy update calls it every frame for each alpha hunter. In order:
     - points D_0023BEC0 at this hunter's work record (aiming, cooldowns), which sits in its own record (at 0xCD8 in
       File 1, 0xCF0 in File 2); remembers where it was; clears its per-frame switches
     - keeps its target and knock-down count up to date
     - answers a hit that has landed: when the answer starts a hurt or down step it gets fresh step timers and tells
       the other players' machines (message 2)
     - notes its pose and takes its body turn from the hunters' shared pose
     - a hunter with no health left is skipped by players' aim and by partners; a living one is not
     - counts down its two attack waits and runs its action (D_006DAE20)
     - when it is shown, lets the room's trigger zones (parts of the room that start something when a character steps
       in) see it within 50 game units; moves it by its motion unless the step said not to; puts it in the list of
       things that can be hit; runs its knock-backs
     - tells the other players' machines what changed
   A hunter whose enemy set is not in our room hides (action 5, step 1).
   How the games differ: File 2 also shows it each frame, lets zones of kind 4 (File 1: kind 1) see it and puts its
   extra joint turns on its model (AlphaHunter_ApplyAimTurns).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void AlphaHunter_Update(Thing *t) {
    D_0023BEC0 = (HunterWork *)((u8 *)t + VER(0xCD8, 0xCF0));
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
#ifdef VERSION_F2
    t->visible = 1; /* drawn */
#endif
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && AlphaHunter_TakeHitCheck(t) != 0) {
        AlphaHunter_SetStepTimers(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->posture;
    t->postureQuat = *D_006F4CD8[0]->pose0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    AlphaHunter_CountDownCooldowns(t);
    D_006DAE20[t->act[0]](t);
    if (t->visible == 1) {
        Zone_Trigger(50.0f, t->pos, t, VER(1, 4));
    }
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DAE10, D_0023BEC0);
#ifdef VERSION_F2
    AlphaHunter_ApplyAimTurns((ActorD *)t);
#endif
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    if (t->act[0] != ALPHA_HUNTER_ACT_INIT && (t->act[0] != HUNTER_ACT_HIDDEN || t->act[1] != 1) &&
        gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = HUNTER_ACT_HIDDEN;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}
#endif


#ifndef VERSION_F2
/* Action 0 of the alpha hunter: sets it up as its room loads. Shown, no motion yet, on the floor, players' aim and
   partners skip it, no route node yet. It gets the first entry of the game's table of shadows (D_0023AB1C) and of
   hit shapes (D_0023AB20), its body turn from the hunters' shared pose, its collision switches 0x20FFFF (which kinds
   of thing it bumps into; what each switch stands for is not known yet), bone 24 (0x18) as the bone others look at,
   and 13 (0xD) in a byte whose use is not known yet; its aim is cleared and two bytes of its work record are set to 0.
   Then one of four starts:
     - its enemy set is in another room: it hides (action 5, step 1)
     - its set is marked dead or down: it lies down (action 4, at the step its record gives, piece 3) with no health
     - it has an entrance to make (the record's entrance value, unkC2B, is not 0): it hides at that hidden step, with
       its motion for that entrance
     - otherwise: it stands (motion 0), starts idling (action 1, step 0), gets fresh step timers
       (AlphaHunter_SetStepTimers) and tells the other players' machines
   Every start but the entrance at hidden step 2 also resets its appearance fade (unk_CA0 -1 "off", unk_CA1 255) and
   hides model part 1.
   Runs every frame it is in action 0 (in practice once: every start moves it on to another action).
   Code note: the room test reads the enemy set rows as bytes, as gEnemySetsDead does, so it rebuilds exactly.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void AlphaHunter_Init(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->shadowDef = D_0023AB1C[0];
    t->hitShape = D_0023AB20[0];
    t->postureQuat = *D_006F4CD8[0]->pose0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->lookBone = 0x18;
    t->unk551 = 0xD;
    AlphaHunter_ClearAim(t);
    D_0023BEC0->pad0[0x10] = 0;
    D_0023BEC0->pad0[0x24] = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptions.room != D_0071A052[t->set * 0x60]) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (gEnemySetsDead[t->set * 0x60] & 3) {
        AlphaHunter_ChangeMotion(t, D_23BEB0[t->unkB9E]);
        t->act[0] = ALPHA_HUNTER_ACT_RUN_DOWN_ACTION;
        t->act[1] = t->unkB9E;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0; /* no health left */
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (t->unkC2B != 0) {
        AlphaHunter_ChangeMotion(t, D_23BEB8[t->unkC2B & 0xFF]);
        t->act[0] = ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        if (t->unkC2B != 2) {
            t->partShown[1] = 0;
            t->unk_CA0 = -1;
            t->unk_CA1 = 0xFF;
        }
        return;
    }
    AlphaHunter_ChangeMotion(t, 0);
    t->posture = 0;
    t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->partShown[1] = 0;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
#endif
#endif

/* Action 1, step 7: the hunter hops backward. The player sees it spring back away from them. It plays the take-off
   (motion 4) and on its frame 18 leaves the ground moving 20 game units a frame straight back from its heading and 32
   up; each frame 3.2 game units a frame are taken off the rising speed (the word D_00239E3C), so it comes down. Nothing
   can hit it from the take-off until it is in the air (its no-hit timer, unk32, set to 0xFF: for ever). When it
   reaches the floor it plays the landing (motion 5) and chooses its next action.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_BackHop(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkCC = -(func_003400C0(t->rot[1]) * 20.0f);
            t->unkD0 = 32.0f;
            t->unkD4 = -(func_00340100(t->rot[1]) * 20.0f);
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *D_006F4CD8[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->layers[0].frame < 30.0f) {
            t->noHitTimer = 0xFF;
        }
#endif
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *D_006F4CD8[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floorY;
            t->noFloor = 0;
            VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlendF2)(t, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 4: the pounce. The player sees the hunter crouch, turn to them and leap at them. During motion 0x16
   it turns toward where the target was (up to 0x800, about 11 degrees, a frame), and nothing can hit it (its no-hit
   timer, unk32, set to 0xFF). On the motion's frame 18 it leaps forward at 16 game units a frame and 32 up, and takes
   part in hits and collision again (contactFlags loses its value 1, "left out"). Each frame 3.2 game units a frame
   are taken off the rising speed (the word D_00239E3C). It lands once both the jump has reached the floor and the
   motion has ended (unk10: 0 in the air, 1 landed), plays the recovery motion 0x17, and picks its next action.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_TurnAndPounce(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        if (t->targetIsNpc == 2) {
            s32 turn = AlphaHunter_GetTurnToTarget((ActorD *)t, t->target);

            t->timer2 = turn + t->rot[1];
        } else {
            t->timer2 = t->targetAngle + t->rot[1];
        }
#else
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
#endif
        VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 0x16);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        VER_LABEL(Enemy_TurnBy, Enemy_TurnYawLimited)(&t->actor, *(s16 *)t->unk10 - t->rot[1], 0x800);
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkCC = func_003400C0(t->rot[1]) * 16.0f;
            t->unkD0 = 32.0f;
            t->unkD4 = func_00340100(t->rot[1]) * 16.0f;
            t->contactFlags &= ~1;
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *D_006F4CD8[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->layers[0].frame < 30.0f) {
            t->noHitTimer = 0xFF;
        }
#endif
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unk10 = 0;
        }
        break;
    case 3:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *D_006F4CD8[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        if (*(s16 *)t->unk10 == 0) {
            func_003404F0(t->pos, t->pos, &t->unkCC);
            t->unkD0 += D_00239E3C;
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->pos[1] = floorY;
                *(s16 *)t->unk10 = 1;
            }
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0 && *(s16 *)t->unk10 != 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlendF2)(t, 0x17);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

#ifndef VERSION_F2
/* Action 5 (hidden), step 4, File 1's copy: the hunter drops into the room from above. It waits, hidden, until its
   enemy set has started (the set's value at 0x2E, unk2E, is not 0), then its start delay (the set's value at 0x41,
   unk41, in seconds). Then it shows and rises 16 game units a frame for ten times its sixth parameter in frames while
   playing motion 4, and leaps forward along its heading at 10 game units a frame (the place D_006DAF18 holds 0, 0, 10)
   and 16 up; each frame 3.2 game units a frame are taken off the rising speed (the word D_00239E3C), so it comes
   down. It lands on the floor, or back at the height it rose from when there is no floor within 2000 game units
   below, with motion 5, and then chooses to idle or roam. All the while walls do not stop it and nothing can hit it
   (move switches 5, no-hit timer 0xFF), and players' aim and partners skip it (enemyFlags 1 and 0x200; 8 not known
   yet).
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void AlphaHunter_RiseAndDropIn(Thing *t) {
    Vec3 step = D_006DAF18;
    f32 probe[3];
    f32 floorY;
    u8 kind;

    t->moveFlags = 5;
    t->unk32 = 0xFF;
    t->enemyFlags |= 0x209;
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].unk2E != 0) {
            t->act[2]++; /* on to the next piece */
            t->unkE = (s16)gEnemySets[t->set].unk41 * 60 / gFrameStep;
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->unkE = t->params[5] * 10;
            AlphaHunter_ChangeMotionNoBlend(t, 4);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += 16.0f;
        if (--t->unkE <= 0) {
            t->act[2]++; /* on to the next piece */
            flvecRotY(&step, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)&t->unkCC = step;
            t->unkD0 = 16.0f;
            D_0023BEC0->startY = t->pos[1];
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        probe[0] = 0.0f;
        probe[1] = -2000.0f;
        probe[2] = 0.0f;
        func_003404F0(probe, probe, t->pos);
        if (Coll_IsLineBlocked(t->pos, probe, 0xFF, 0x81) == 1) {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->act[2]++; /* on to the next piece */
                t->noFloor = 0;
                t->pos[1] = floorY;
                AlphaHunter_ChangeMotion(t, 5);
            }
        } else if (!(D_0023BEC0->startY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 4:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
#endif
#endif
