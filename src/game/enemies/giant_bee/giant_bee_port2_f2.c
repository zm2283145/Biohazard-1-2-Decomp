/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_port2_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* The giant bee (enemy type 6), File 2's own: GiantBee_Hidden (action 5, hidden until its set lets it appear) and the
   steps of moving, being hurt and being down that File 2 writes its own way. GiantBee_Move (action 1) is in
   giant_bee_move_f2.c; the steps of every action are listed at the top of giant_bee.c.

   How the games differ: File 2 plays a splash when a falling bee reaches water (GiantBee_NoteWaterBelow,
   GiantBee_PlaySplashSound). Its other hurt and hidden steps are in giant_bee_wall_falls_f2.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy_ai.h"
#include "game_enemies_giant_bee_decls.h"
#include "giant_spider_decls.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"
#include "giant_bee_set_step_timers_f2.h"

void GiantBee_NoteWaterBelow(Thing *t);
void GiantBee_PlaySplashSound(Thing *t);

void GiantBee_StartApproach(Thing *t);

/* Action 1, step 12: the bee lets itself down 10 game units a frame. Each time its idle motion ends it goes for whoever
   catches its interest, or picks another idle step. Once its wait is over and someone catches its interest, it plays
   its settling motion (0x17) and then goes for them. Its wait is its enemy set's start delay, set when it appears.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start the idle motion; 1 sink and watch, running on into piece 2 each frame; 2 wait for the motion's end.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_DescendAndWatchStep(Thing *t);
#if 0
void GiantBee_DescendAndWatchStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Sink; after the wait, someone with 250 interest or more starts motion 0x17. */
        t->pos[1] -= 10.0f;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            if (Enemy_PickTarget(t, 250)) {
                t->act[2]++; /* on to the next piece */
                GiantBee_PlayMotion(t, 0x17, 0.0f);
            }
        }
        /* fall through: piece 1 runs on into piece 2 in the same frame */
    case 2:
        /* When the motion ends: go for the target, or idle. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 250)) {
                GiantBee_StartApproach(t);
            } else {
                GiantBee_ChooseIdle(t);
            }
        }
        break;
    }
}
#endif

/* Action 3, steps 4 and 5: a hit bee drops. Over a floor it falls (its fall motion, 0x10), lands (its landing motion,
   0x13) and gets up (action 4, step 1). With no floor below it, it waits 2 frames, flinches (its flinch motion, 0xE,
   from animation frame 16) and chases again (action 1, step 4). A splash plays when it falls into water.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start the fall; 1 until frame 18; 2 drop; 3 land; 4 short pause (no floor); 5 flinch (no floor).
   Name: worked out from what it does.

   How the games differ: File 1 picks an idle step after the flinch, and keeps the bee from going below the floor
   while it drops; File 2 chases again and plays the splash.

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_SinkToFloor(Thing *t);
#if 0
void GiantBee_SinkToFloor(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x10, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        /* At frame 18: drop to a floor, or pause when there is none; note any water below. */
        if (!(t->motionTracks[0].frame < 18.0f)) {
            if (t->floorKind == FLOOR_KIND_NONE) {
                t->act[2] = 4;
                t->timer1 = 2;
            } else {
                t->act[2]++; /* on to the next piece */
            }
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        /* About 45 units (D_2492F8) above the floor: it stands on it and lands. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(D_2492F8 + v->lowerHeight < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_2492F8 + v->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        /* Landing: back on the floor; when it ends, get up. */
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_StartAction(t, 4, 1);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0xE, 16.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}
#endif

/* Looks for water below a falling bee: it looks for a water surface from 500 game units above the bee and keeps its
   height. It notes whether there is water (timer0 1) or not (0).

   When the game runs it: once, when the bee starts to drop (GiantBee_SinkToFloor). In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_NoteWaterBelow(Thing *t);
#if 0
void GiantBee_NoteWaterBelow(Thing *t) {
    u8 kind;
    Vec3 pos;

    t->timer0 = 0;
    pos = *(Vec3 *)t->pos;
    pos.y += 500.0f;
    ((BeeTail *)t)->waterHeight = Coll_GetFloorHeight(&pos.x, &kind, FLOOR_KIND_WATER);
    if (kind == FLOOR_KIND_WATER) {
        t->timer0 = 1;
    }
}
#endif

/* Plays the splash (sound 0xD of the shared sound bank 12, at the bee) once, when the falling bee reaches the water
   that GiantBee_NoteWaterBelow found.

   When the game runs it: each frame the bee drops. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_PlaySplashSound(Thing *t);
#if 0
void GiantBee_PlaySplashSound(Thing *t) {
    if (t->timer0 != 0 && t->pos[1] <= ((BeeTail *)t)->waterHeight) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xD, 0);
        t->timer0 = 0;
    }
}
#endif

/* Action 3, step 9: the bee dies on the floor. It plays its fall (0x12), landing (0x13) and death (0x16) motions in
   turn, then goes to action 4: step 2 (respawn) when its enemy set's respawn setting is 1 (it comes back), else step 0
   (fade away). Nothing can hit it, players' aim skips it, and its animation does not move it.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_DieOnFloorStep(Thing *t);
#if 0
void GiantBee_DieOnFloorStep(Thing *t) {
    t->moveFlags |= MOVE_NO_HITS; /* for this frame */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 1; /* players' aim skips it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x16, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}
#endif

/* Action 4, step 1: the bee gets up (motion 0x15) and picks an idle step.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_GetUpStep(Thing *t);
#if 0
void GiantBee_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x15, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}
#endif

/* Action 5, hidden until its enemy set lets it appear: runs the hidden step it is in (the table
   gGiantBeeHiddenStepsF2), then sets enemy flag 0x100 (what it does is not known yet).

   When the game runs it: every frame of action 5. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_Hidden(Thing *t);
#if 0
void GiantBee_Hidden(Thing *t) {
    gGiantBeeHiddenStepsF2[t->act[1]](t);
    t->enemyFlags |= 0x100;
}
#endif

/* Action 5, steps 0 and 1: the bee stays hidden and out of play. It is not drawn, nothing can hit it, and players'
   and partners' aim skips it.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_StayHidden(Thing *t);
#if 0
void GiantBee_StayHidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F; /* all five move flags: walls do not stop it, nothing hits it, and the rest */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
}
#endif

/* Action 5, step 4: the bee stays hidden until its enemy set is released and the set's start delay has passed. Then
   it appears: with a wall near, it clings to the nearest one and lets itself down (action 1, step 12); with none, it
   idles on the floor (action 1, step 0). The other players' machines are told it has appeared (message 0x32).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 hide; 1 wait for the release; 2 wait the delay, then appear.
   Name: worked out from what it does.

   How the games differ: File 2 also hides the bee again in pieces 1 and 2.

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_AppearOnWallStep(Thing *t);
#if 0
void GiantBee_AppearOnWallStep(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    s16 left;

    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1; /* on a wall */
        t->visible = 0; /* not drawn */
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        /* Released: the set's delay, in seconds, turned into frames (30 a second in play). */
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        t->visible = 0; /* not drawn */
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            t->visible = 1; /* drawn */
            if (GiantBee_FindWall(&t->actor, &v->refVec.x, &v->contact.x) != 0) {
                /* Line up with the wall and stand on it, one unit off along its facing. */
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
                Vec3_Add(t->pos, &v->contact.x, &v->refVec.x);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            t->unkC2B = 0; /* clears its hidden step (unkC2B) */
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}
#endif

/* The bee sets off toward its target: from a wall it pushes off (action 1, step 3), elsewhere it takes off (step 2).
   When the target holds under 250 of its interest it picks an idle step instead. It tells the other players.

   When the game runs it: when an idle or wait step finds a target. In: t, the bee. Out: nothing (nothing happens
   with no target).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_StartApproach(Thing *t);
#if 0
void GiantBee_StartApproach(Thing *t) {
    if (t->target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
            GiantBee_ChooseIdle(t);
            return;
        }
        if (t->posture == 1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 2;
        }
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = t->nextStep;
        t->act[2] = 0;
        t->act[3] = 0;
        GiantBee_SetStepTimers(t);
        t->tellOthers = 1; /* online: send where it is and what it does */
    }
}
#endif

/* A bee of kind 0 picks its next move at the end of a chase. Under 250 interest in its target: glide (action 1, step
   16). Close to the target (the game's shared reaction test,
   Enemy_ChooseAnswerToTarget, answers 3 or 4): attack with a dart (action
   2, step 0) or a sting dive (step 1), even odds, unless the target is in a state the bee leaves alone (status bits
   0x8DC8): then it chases on. Otherwise it swoops past (action 1, step 15) when it was chasing, else it chases (step
   4). It tells the other players.

   When the game runs it: through GiantBee_ChooseAttack. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1 leaves alone a target with status bits 0x02000178 or in its action 5.

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_PickAttackOrMove(Thing *t);
#if 0
void GiantBee_PickAttackOrMove(Thing *t) {
    DrawObjFull *target = t->target;
    s8 response;

    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = 0x10;
    } else {
        /* How the target stands toward the bee (a helper still in assembly; 3 and 4 lead to an attack). */
        response = Enemy_ChooseAnswerToTarget(t, 0x10000, 24, 400.0f);
        switch (response) {
        case 3:
        case 4:
            if (target->status & 0x8DC8) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 4;
            } else {
                t->act[0] = GIANT_BEE_ACT_ATTACK;
                if (random_number(1) & 1) {
                    t->act[1] = 0;
                } else {
                    t->act[1] = 1;
                }
            }
            break;
        case 1:
        case 2:
        default:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xF;
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 4;
            }
            break;
        }
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}
#endif

/* Does nothing in the game. In the original it reads the bee's piece and returns; only that read is left.

   When the game runs it: at the end of GiantBee_SetStepTimers. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == GIANT_BEE_ACT_MOVE) {
            /* Code note: an empty test of the piece, kept so it rebuilds exactly. */
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Lines the bee's body up with the surface it holds on to and settles its move for this frame. While it moves onto
   another surface (action 1, step 7) its drawing matrix (the grid of numbers that places it) first gets its new
   position.

   When the game runs it: through Enemy_ApplyTiltAndMoveByType (its caller is still in assembly). In: t, the bee.
   Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_ApplyTiltAndMove(Thing *t);
#if 0
void GiantBee_ApplyTiltAndMove(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    if (t->act[0] == GIANT_BEE_ACT_MOVE && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis(v->alignQuat, &v->refVec.x, t->posture);
    GiantBee_CommitMovement(t);
}
#endif

/* Sets the two timers of the bee's step: how long it lasts, by its step and the frame rate, and for a flight the way it
   goes, which it keeps when it comes from a step that had one.

   When the game runs it: as a new step starts.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_SetStepTimers(Thing *t) {
    TimedGiantBee *o = (TimedGiantBee *)t;

    o->timer1 = 0;
    o->timer0 = 0;
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0:
            o->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            o->timer1 = ((s32)(u16)random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 4:
            if (o->before[0] == 1 && (o->before[1] == 0xB || o->before[1] == 4 || o->before[1] == 0xF)) {
                o->timer0 = o->aim;
            } else {
                o->timer0 = o->rotY;
            }
            o->timer1 = 30;
            break;
        case 8:
            o->timer0 = (u16)random_number(1) & 1;
            o->timer1 = (s32)(u16)random_number(1) % 2 * 30 + 30;
            break;
        case 0xE:
            if (o->before[0] == 1 && o->before[1] == 0xF) {
                o->timer0 = o->aim;
            } else {
                o->timer0 = o->rotY;
            }
            o->timer1 = ((s32)(u16)random_number(1) % 6 + 3) * 30 / gFrameStep;
            break;
        case 0xB:
            if (o->before[0] == 1 && o->before[1] == 4) {
                o->timer0 = o->aim;
            } else {
                o->timer0 = o->rotY;
            }
            break;
        case 0xF:
            o->timer0 = o->aim;
            o->timer1 = ((s32)(u16)random_number(1) % 3 + 1) * 10;
            break;
        case 0x10:
            o->timer0 = o->aim;
            o->timer1 = ((s32)(u16)random_number(1) % 3 + 1) * 10;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    GiantBee_ReadStepOnly(t);
}
