// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_16_choose_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 16: turning round and what it does next. */

#include "common.h"
#include "enemy_type_16_choose_f2.h"

/* Turns until it faces its target or its time is up, ends the turn with a motion, waits, and goes to the next step.
   Runs as entry 4 of the table that func_0058B9D0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy16_StepTurnRound(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->targetAngle < 0) {
            Char_StartMotionIfNew((DrawObjFull *)o, 3, 0.0f);
            o->unk9A = gFrameStep * -0x59;
        } else {
            Char_StartMotionIfNew((DrawObjFull *)o, 4, 0.0f);
            o->unk9A = gFrameStep * 0x59;
        }
        if (o->unkBBB != 0) {
            o->unk9A = o->unk9A * 2;
            if (o->targetDist <= 400.0f) {
                func_0058DBF0(o);
            }
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->rot[1] += o->unk9A;
        if (--o->timer1 < 0) {
            o->act[2] = 2;
            Char_StartMotionIfNew((DrawObjFull *)o, o->motion + 2, 0.0f);
        } else if (o->targetAngle < 0x2000 && o->targetAngle > -0x2000) {
            o->act[2] = 4;
            Char_StartMotionIfNew((DrawObjFull *)o, o->motion + 2, 0.0f);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            if (o->motion == 5) {
                o->rot[1] -= 0x2576;
            } else if (o->motion == 6) {
                o->rot[1] += 0x2577;
            }
            Char_StartMotionIfNew((DrawObjFull *)o, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            o->timer1 = 20 / gFrameStep;
        }
        break;
    case 3:
        if (--o->timer1 < 0) {
            func_0058D5F0(o, 1, o->act[3]);
        }
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            if (o->motion == 5) {
                o->rot[1] -= 0x2576;
            } else if (o->motion == 6) {
                o->rot[1] += 0x2577;
            }
            Char_StartMotionIfNew((DrawObjFull *)o, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            o->timer1 = 20 / gFrameStep;
        }
        break;
    case 5:
        if (--o->timer1 < 0) {
            Enemy16_ChooseStep(o);
        }
        break;
    }
}

/* Chooses the next step by where its target is and what that one does; without a target it goes back to idling.
   Runs when Enemy16_StepBiteHeldTarget, Enemy16_StepChase, Enemy16_StepHoldTarget and 9 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy16_ChooseStep(ActorF2 *o) {
    ActorF2 *who = o->target;
    s32 side = 0;

    if (who == NULL || ((InterestRow *)&((ActorAltF2 *)o)->unkC00)[o->unkC42][o->targetIndex] < 250) {
        Enemy_ResetToIdle(o);
        return;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    switch (who->motionKind) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        side = 1;
        break;
    case 0x90:
    case 0xA0:
    case 0xB0:
        side = -1;
        break;
    }
    if (o->unkBFC == 2) {
        if (!(o->targetDist <= 250.0f)) {
            o->act[0] = 1;
            o->act[1] = 3;
        } else {
            o->act[0] = 1;
            o->act[1] = 2;
        }
    } else if (o->unkBBB != 0) {
        if (side == 1 && test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x3FFC, 0xC, o->chaseRange) != 0) {
            o->act[0] = 2;
            o->act[1] = 1;
        } else if (o->unkBFC == 1 && o->unkBFD == 3) {
            o->act[0] = 1;
            o->act[1] = 6;
        } else if (!(o->targetDist <= o->chaseRange)) {
            o->act[0] = 1;
            o->act[1] = 3;
        } else {
            o->act[0] = 1;
            o->act[1] = 6;
        }
    } else if (side == 0 && !(who->pos[1] <= o->waterY) && o->targetDist < 600.0f) {
        o->act[0] = 2;
        o->act[1] = 3;
    } else if (test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x3FFC, 0xC, o->unkBD8) != 0) {
        o->act[0] = 2;
        o->act[1] = 0;
    } else if (o->unkBFC == 1 && o->unkBFD == 3) {
        o->act[0] = 1;
        o->act[1] = 5;
    } else if (!(o->targetDist <= o->unkBD8)) {
        o->act[0] = 1;
        o->act[1] = 3;
    } else {
        o->act[0] = 1;
        o->act[1] = 2;
    }
    if (o->act[0] == 1 && (o->act[1] == 2 || o->act[1] == 3) && (o->targetAngle > 0x2000 || o->targetAngle < -0x2000)) {
        o->act[3] = o->act[1];
        o->act[0] = 1;
        o->act[1] = 4;
    }
    Enemy16_SetStepTimer(o);
    o->unkC54 = 1;
}
