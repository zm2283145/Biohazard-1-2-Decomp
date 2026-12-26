#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_step_helpers_f2.h */
#ifndef CHAR_STEP_HELPERS_F2_H
#define CHAR_STEP_HELPERS_F2_H

/* What nearly every step of a character in File 2 does: starting a step, standing again, easing over to a spot. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "effect.h"
#include "actor_f2.h"
#include "enums/actor_type.h"
#include "enums/condition.h"
#include "model.h"
#include "motion_ref.h"

extern f32 kGpTwoPi;
void Char_SaveStart();
void Char_SendUpdate();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Actor_SetTrackRestartMarks();
void or_primary_motion_track_flags_82();
s32 Char_TakeMotionChange();
s32 Char_StepToDoorSpot();
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
s32 is_session_offline();
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 flCalcTransVelocity(f32, f32, f32 *, FlBone *);
void interpolate_position_smooth(f32 *, f32 *, f32 *, f32, f32);
void Angle_Ease(s16 *, s16 *, s16 *, f32, f32);

/* Lets the character stand again, its motion blended in over so many frames.
   Games: Both games.
   Versions: Japanese. */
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
    Actor_SetTrackRestartMarks(o);
}

/* Clears the motion's own movement of this frame.
   Games: Both games.
   Versions: Japanese. */
static inline void stop_root(DrawObjFull *o) {
    o->rootMove[0] = 0.0f;
    o->rootMove[1] = 0.0f;
    o->rootMove[2] = 0.0f;
}

/* How a step blends in from walking: over 16 frames in danger, else over 8.
   File 2 only. */
static inline f32 Char_GetBlendByCondition(DrawObjFull *o) {
    if (o->condition == CONDITION_DANGER) {
        return -16.0f;
    }
    return -8.0f;
}

/* Starts a step of an action.
   Games: Both games.
   Versions: Japanese. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Begins to ease over from here to the goal (moveStart, moveHeading).
   File 2 only. */
static inline void start_ease(DrawObjFull *o) {
    *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
    o->easeHeading = o->rot[1];
    o->timer3 = gOptions.halfRate ? 10 : 20;
}

/* Puts the character at the goal.
   File 2 only. */
static inline void place_at_goal(DrawObjFull *o) {
    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
    o->rot[1] = o->moveHeading;
}

/* Eases the character on to the goal, a frame a call; at the last one it stands there.
   File 2 only. */
static inline void ease_to_goal(DrawObjFull *o) {
    f32 nf;

    if (o->timer3 != 0) {
        nf = gOptions.halfRate ? 10 : 20;
        o->timer3--;
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
        Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
        stop_root(o);
        if (o->timer3 == 0) {
            place_at_goal(o);
        }
    }
}

/* Makes the spot of the action the goal, at the height we are at.
   File 2 only. */
static inline void goal_from_spot(DrawObjFull *o) {
    o->moveStart[0] = o->standPos[0];
    o->moveStart[2] = o->standPos[2];
    o->moveStart[1] = o->pos[1];
    o->moveHeading = o->standHeading;
}

/* Moves the goal by `v`, which is given ahead of the character as it is to stand there.
   File 2 only. */
static inline void add_to_goal(DrawObjFull *o, f32 *v) {
    flvecRotY(v, kGpTwoPi * (f32)(s32)(u16)o->moveHeading / 65536.0f);
    ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
    ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
    ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
}

#endif
#else
/* FILE 2 ONLY | include > char_step_helpers_f2.h */
#ifndef CHAR_STEP_HELPERS_F2_H
#define CHAR_STEP_HELPERS_F2_H

/* What nearly every step of a character in File 2 does: starting a step, standing again, easing over to a spot. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "effect.h"
#include "actor_f2.h"
#include "enums/actor_type.h"
#include "enums/condition.h"
#include "model.h"
#include "motion_ref.h"

extern f32 kGpTwoPi;
void Char_SaveStart();
void serialize_actor_state_message_candidate();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void activate_actor_animation_track_banks();
void or_primary_animation_track_flags_82();
s32 Char_TakeMotionChange();
s32 Char_StepToDoorSpot();
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
s32 is_session_offline();
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 flCalcTransVelocity(f32, f32, f32 *, FlBone *);
void interpolate_position_smooth(f32 *, f32 *, f32 *, f32, f32);
void Angle_Ease(s16 *, s16 *, s16 *, f32, f32);

/* Lets the character stand again, its motion blended in over so many frames.
   Games: Both games.
   Versions: Japanese.
   Both games. */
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

/* Clears the motion's own movement of this frame.
   File 2 only. */
static inline void stop_root(DrawObjFull *o) {
    o->rootMove[0] = 0.0f;
    o->rootMove[1] = 0.0f;
    o->rootMove[2] = 0.0f;
}

/* How a step blends in from walking: over 16 frames in danger, else over 8.
   File 2 only. */
static inline f32 Char_GetBlendByCondition(DrawObjFull *o) {
    if (o->condition == CONDITION_DANGER) {
        return -16.0f;
    }
    return -8.0f;
}

/* Starts a step of an action.
   Games: Both games.
   Versions: Japanese.
   Both games. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Begins to ease over from here to the goal (moveStart, moveHeading).
   File 2 only. */
static inline void start_ease(DrawObjFull *o) {
    *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
    o->easeHeading = o->rot[1];
    o->timer3 = gOptions.halfRate ? 10 : 20;
}

/* Puts the character at the goal.
   File 2 only. */
static inline void place_at_goal(DrawObjFull *o) {
    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
    o->rot[1] = o->moveHeading;
}

/* Eases the character on to the goal, a frame a call; at the last one it stands there.
   File 2 only. */
static inline void ease_to_goal(DrawObjFull *o) {
    f32 nf;

    if (o->timer3 != 0) {
        nf = gOptions.halfRate ? 10 : 20;
        o->timer3--;
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
        Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
        stop_root(o);
        if (o->timer3 == 0) {
            place_at_goal(o);
        }
    }
}

/* Makes the spot of the action the goal, at the height we are at.
   File 2 only. */
static inline void goal_from_spot(DrawObjFull *o) {
    o->moveStart[0] = o->standPos[0];
    o->moveStart[2] = o->standPos[2];
    o->moveStart[1] = o->pos[1];
    o->moveHeading = o->standHeading;
}

/* Moves the goal by `v`, which is given ahead of the character as it is to stand there.
   File 2 only. */
static inline void add_to_goal(DrawObjFull *o, f32 *v) {
    flvecRotY(v, kGpTwoPi * (f32)(s32)(u16)o->moveHeading / 65536.0f);
    ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
    ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
    ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
}

#endif
#endif
