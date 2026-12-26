// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_door_spot_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's characters that go to a door's spot and then do something there. */

#include "common.h"
#include "enums/condition.h"
#include "char_door_spot_steps_f2.h"

/* Stands the character up again: action 1, step 0, with its standing motion.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* How long a motion is mixed in, by the condition.
   File 2 only. */
static inline f32 Char_GetBlendByCondition(DrawObjFull *o) {
    if (o->condition == CONDITION_DANGER) {
        return -16.0f;
    }
    return -8.0f;
}

/* Step 0x1D: goes to the door's spot and goes through two motions there, which turn it round; one of three pairs by
   `act[3]`.
   Runs as entry 29 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepTurnRoundAtDoor(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xF;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[3] = 0;
        o->moveStart[0] = ((ActorF2 *)o)->standPos[0];
        o->moveStart[2] = ((ActorF2 *)o)->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = ((ActorF2 *)o)->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 10;
    case 10:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        case 0:
        default:
            Char_StartMotion(o, 0x203A, 0.0f, Char_GetBlendByCondition(o));
            break;
        case 1:
            Char_StartMotion(o, 0x203D, 0.0f, Char_GetBlendByCondition(o));
            break;
        case 2:
            Char_StartMotion(o, 0x2040, 0.0f, Char_GetBlendByCondition(o));
            break;
        }
        break;
    case 11:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->act[2] = 20;
        o->motionSpeed = 1.0f;
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        o->rot[1] += -0x8000;
        break;
    case 20:
        tick_actor_animation_tracks_candidate((ActorF2 *)o, o->motionSpeed);
        break;
    }
}
