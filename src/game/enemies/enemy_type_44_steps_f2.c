// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: how it follows a route and chases, which motion it goes on with, the motions its parts
   start with, how long a step lasts, and the part it sends at a target. */

#include "common.h"
#include "enemy_type_44_steps_f2.h"

s8 D_00750AC0[32] = {
    0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0,
};

/* Follows its route: near enough to a target it looks for its next step, or goes for the target; a joined part that was
   hurt makes it go for the target at once.
   Runs as entry 1 of the table that Enemy_RunStepAndCountDown reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepRouteWalk(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unkBFC == 1 && o->unkBFD == 1) {
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        } else {
            Enemy44_PickMotion(o, 1, 2);
        }
        if (gNavNodeCount > 0) {
            if (o->unkBFC != 1 || o->unkBFD != 1) {
                Enemy_UpdateRouteGoal(o, 0, o->unkBB5);
            } else {
                Enemy_UpdateRouteGoal(o, 1, o->unkBB5);
            }
        }
        break;
    case 1:
        o->timer1--;
        if ((s8)func_0070F8F0(o) != 0) {
            if (o->timer1 < 0) {
                func_0070D990(o);
            } else if (Thing_PickTarget(o, 0xFA) != 0) {
                Enemy44_ChooseStep(o);
            }
        } else if (o->unkBCA > 0) {
            Enemy44_ChooseStep(o);
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(o, 1, o->unkBB5);
            o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unkBF6);
        }
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        break;
    }
}

/* Runs after its target along the nav points until the step's time is up or it is within 400 units.
   Runs as entry 3 of the table that Enemy_RunStepAndCountDown reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepChase(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unkBFC == 1 && o->unkBFD == 3) {
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        } else {
            Enemy44_PickMotion(o, 1, 2);
        }
        if (gNavNodeCount > 0) {
            if (o->unkBFC != 1 || o->unkBFD != 3) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        if ((--o->timer1 < 0 || o->targetDist < 400.0f) && (s8)func_0070F8F0(o) != 0) {
            Enemy44_ChooseStep(o);
        } else if (o->unkBCA > 0) {
            Enemy44_ChooseStep(o);
        } else if (o->rootMove[2] > 0.0f && gNavNodeCount > 0) {
            o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unkBF6);
            Enemy_UpdateChaseGoal(o, 1);
        }
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        break;
    }
}

/* Starts a motion on both of its first tracks, on the foot it stands on: how 0 to 3 is to start, to change foot, to
   grab or to turn.
   Runs when Enemy44_AdvanceMotions, Enemy44_StepAppear, Enemy44_StepChase and 14 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_PickMotion(ActorF2 *o, s32 how, s32 motion) {
    f32 start = 0.0f;
    s32 side;
    s32 now;

    now = o->motion;
    side = D_00750AC0[now] & 1;

    if ((now == 2 || now == 3) && o->motionTracks < 0.5f * o->unk1E8) {
        side ^= 1;
    }
    if (how == 0) {
        motion += side;
    } else if (how == 1) {
        switch (now) {
        case 0:
            motion = 2;
            break;
        case 1:
            motion = 3;
            break;
        case 3:
            motion = 0;
            break;
        case 2:
            motion = 1;
            break;
        default:
            motion = side + 2;
            break;
        }
        if (motion == 0 || motion == 1) {
            o->timer3 = 60 / gFrameStep;
        }
    } else if (how == 2) {
        motion += side;
        if (motion == 0x10 || motion == 0x11) {
            start = 194.0f;
        }
    } else if (how == 3) {
        motion += side;
        if ((motion == 0x16 || motion == 0x17) && now == motion) {
            start = 4.0f;
        }
    }
    o->unkC55 = how;
    Enemy44_StartTrackMotion((DrawObjFull *)o, motion, 1, start);
    Enemy44_StartTrackMotion((DrawObjFull *)o, motion, 0, start);
}

/* Starts the motions of all six tracks: standing, or lying (two ways) when it is dying.
   Runs when Enemy44_Start calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StartMotions(ActorF2 *o) {
    if (o->act[0] == 4) {
        if (o->act[1] == 2) {
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1C, 1, 136.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1C, 0, 136.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x21, 2, 156.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x24, 3, 8.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x28, 4, 166.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x28, 5, 162.0f);
        } else {
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x18, 1, 136.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x18, 0, 136.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1E, 2, 0.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x23, 3, 0.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x25, 4, 0.0f);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x26, 5, 0.0f);
        }
    } else {
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0, 1, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0, 0, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1E, 2, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x23, 3, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x25, 4, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x26, 5, 0.0f);
    }
}

/* Sets how long the step of its action lasts, from a random number and, when it lies, from the difficulty.
   Runs when Enemy44_ChooseStep, Enemy44_Start, Enemy44_Update and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_SetStepTimer(ActorF2 *o) {
    o->timer1 = 0;
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 1:
        case 3:
            o->timer1 = (random_number(1) % 300 + 300) / gFrameStep;
            break;
        case 2:
            o->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        }
        break;
    case 2:
        if (o->act[1] == 3) {
            if (o->unkBFC == 2 && o->unkBFD == 3) {
                o->timer1 = (random_number(1) % 60 + 120) / gFrameStep;
            } else {
                o->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            }
        }
        break;
    case 4:
        if (o->act[1] == 0) {
            o->timer1 = Enemy_ScaleDifficultyWait((Thing *)o, o->unkC47) + (s16)o->unkC48 * 60 / gFrameStep;
        }
        break;
    }
}

/* Sends one of its six parts (type 62) to the player it watches, or to a point 700 units ahead of it when it watches
   none; a player behind it is gone to directly, one before it by its own place.
   Runs when Enemy44_StepSendParts calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_SendPart(ActorF2 *o, u8 n) {
    ActorF2 *p;
    s16 turn;
    ActorF2 *found = NULL;
    s32 k = n % 6;
    Vec3 at;

    for (p = gEnemyList; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x3E && p->unk4 == k) {
            found = p;
            break;
        }
    }
    if (found == NULL) {
        return;
    }
    found->timer1 = 300;
    if (o->unkC56 < (u32)D_0023BE14) {
        turn = Enemy44_GetTurnTo(o, &gPlayers[o->unkC56]);
        at = D_00476E08[o->unkC56].v;
    } else {
        at.y = 0.0f;
        at.z = -700.0f;
        at.x = 0.0f;
        turn = -0x8000;
        flvecRotY(&at, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        func_003404F0(&at, &at, o->pos);
    }
    if (turn < -0x4000 || turn > 0x4000) {
        *(Vec3 *)found->unkC60 = at;
    } else {
        *(Vec3 *)found->unkC60 = *(Vec3 *)&o->unkD18;
    }
    found->unk5 = o->unkC56;
    found->act[0] = 2;
    found->act[1] = found->act[2] = found->act[3] = 0;
    request_spatial_actor_sound_bank12(o, 5, 0);
}
