// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_spot_and_turn_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: how it goes to a spot of its room and turns to the player it watches, and how it starts a
   motion on one of its tracks. */

#include "common.h"
#include "enemy_type_44_spot_and_turn_f2.h"

/* Walks to its spot for at most 30 seconds, until it is within 200 units or out of health, then plays its last motion
   there and ends the step.
   Runs as entry 5 of the table that Enemy_RunStepAndCountDown reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepWalkToSpot(ActorF2 *o) {
    f32 dx;
    f32 dz;
    f32 d;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 4);
        o->timer1 = 900 / gFrameStep;
        *(FourFloats *)&o->unkC8C = *D_0024A60C[0];
        *(FourFloats *)o->sphere = *(FourFloats *)&o->unkC8C;
        *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
        Enemy_ForgetTargets(o);
        break;
    case 1:
        dx = D_00750850.x - o->pos[0];
        dz = D_00750850.z - o->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        if ((--o->timer1 < 0 || d < 200.0f || o->hp <= 0) && o->motionTracks >= o->unk1EC) {
            o->act[2]++;
        } else {
            o->rot[1] +=
                S16_ClampAbs((s16)((s16)func_00346C50(o->pos, &D_00750850.x) - o->rot[1]) + 0x7FFF + 1, o->unkBF8);
        }
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        break;
    case 2:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 6);
        break;
    case 3:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            func_0070D990(o);
        }
        break;
    }
}

/* Watches the player its message names: more than 135 degrees off, it starts to turn round, and while it turns it
   follows the player. Its other way in plays motion 0x29 on its arms, then turns it round at once.
   Runs as entry 7 of the table that Enemy_RunStepAndCountDown reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepTurnToPlayer(ActorF2 *o) {
    s32 turn;
    s16 motion;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 1, 2);
        o->unkC56 = o->act[3] & 3;
        break;
    case 1:
        o->contactFlags |= 1;
        turn = Enemy44_GetTurnTo(o, &gPlayers[o->unkC56]);
        motion = o->motion;
        if (motion == 0 || motion == 1) {
            if ((s16)turn <= -0x6000 || (s16)turn >= 0x6000) {
                func_0070DE40(o, 2, 3);
                o->act[3] = o->unkC56;
            }
        } else if (motion == 2 || motion == 3) {
            o->rot[1] += S16_ClampAbs((s16)turn + 0x7FFF + 1, o->unkBF6);
        }
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        break;
    case 10:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 8);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x29, 4, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x29, 5, 0.0f);
        o->unkC56 = o->act[3];
        break;
    case 11:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->rot[1] += -0x8000;
        Enemy44_PickMotion(o, 0, 0);
        if ((s8)Enemy_CheckDeathOrHit(o) == 0) {
            func_0070DE40(o, 2, 3);
            o->act[3] = o->unkC56;
        }
        break;
    }
}

/* Starts a motion on one of its tracks, with a blend that fits what it does now, or lets the track run on when it plays
   that motion already. Notes the motion of the body and of either arm.
   Runs when Enemy44_AdvanceMotions, Enemy44_PickMotion, Enemy44_StartGlowChange and 9 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start) {
    s32 id;
    s32 layer = track;
    s32 old = o->motionTracks[layer].motion;
    u16 *playing = &o->motionTracks[layer].motion;
    f32 blend;

    if (layer == 0) {
        id = D_00750976[motion][0];
    } else {
        id = D_00750974[motion][0];
    }
    if (old != id || motion == 0x16 || motion == 0x17) {
        blend = 16.0f;
        if (layer < 2) {
            if (o->motion == 8 || o->motion == 9) {
                blend = 0.0f;
            } else if (o->motion == 4 || o->motion == 5 || o->motion == 0x18 || o->motion == 0x19) {
                blend = 40.0f;
            }
        }
        if (o->motion == -1) {
            blend = 0.0f;
        }
        if ((u8)configure_actor_animation_track_candidate(o, (MotionSet *)((ActorF2 *)o)->anims, id, track, start, blend) == 0) {
            *playing = id;
        }
        if (layer < 2) {
            if (D_00750973[motion][0] != 0) {
                o->motionTracks[layer].restart = 1;
                o->motionTracks2[layer].restart = 1;
            }
        } else if (motion != 0x21 && motion != 0x24 && motion != 0x28) {
            o->motionTracks[layer].restart = 1;
            o->motionTracks2[layer].restart = 1;
        }
        if (layer == 4) {
            ((ActorF2 *)o)->layerBusy[0] = 1;
        } else if (layer == 5) {
            ((ActorF2 *)o)->layerBusy[1] = 1;
        }
    } else {
        advance_actor_animation_track_and_extract_motion_candidate(o, track, 1.0f);
    }
    if (layer == 0) {
        o->motion = motion;
    } else if (layer == 4) {
        ((ActorF2 *)o)->unkBC6 = motion;
    } else if (layer == 5) {
        ((ActorF2 *)o)->unkBC7 = motion;
    }
}

/* How far o has to turn to look at another: the turn it has noted when there is no other.
   Runs when Enemy44_AnswerNearestPlayer, Enemy44_ChooseStep, Enemy44_SendPart and 3 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s16 Enemy44_GetTurnTo(ActorF2 *o, ActorF2 *to) {
    s16 turn = o->targetAngle; /* @bug: reads o before it looks whether there is one */

    if (o == NULL || to == NULL) {
        return turn;
    }
    turn = (s16)func_00346C50(o->pos, to->pos) - o->rot[1];
    return turn;
}
