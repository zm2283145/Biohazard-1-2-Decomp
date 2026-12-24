/* BOTH GAMES | game > enemies > dog > dog_motion_and_actions.c */
/* Cerberus, the zombie dog (enemy type 2): changing its motion (Dog_ChangeMotion), starting an action
   (Dog_StartAction), going down, and turning round to its target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "vu0.h"

extern u8 gFrameStep; /* frames per game frame */
extern EnemySet gEnemySets[];

void Dog_StartAction(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void Dog_StartStepTimers(Thing *t);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_change_motion_f2.c. */
/* Starts a motion, blending into it over 10 frames in action 1 (except from motions 0xE, 0xF and 0x1F) and from motion
   0x1F into 0x24 in action 3; File 2's rule has more cases. A motion that is playing already plays on.
   File 1 only. */
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1 && cur != 0x1F && cur != 0xF && cur != 0xE) {
            blend = 10.0f;
        } else if (t->act[0] == 3 && motion == 0x24 && cur == 0x1F) {
            blend = 10.0f;
        } else if (cur == 0x14 && motion == 0x15) {
            blend = 0.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Goes to action 4: step 5 when the dog is dead and its set says so, else step 1.
   Both games. */
void Dog_StartDown(Thing *t) {
    if (t->hp <= 0 && gEnemySets[t->set].unk43[1] == 1) {
        Dog_StartAction(t, 4, 5);
    } else {
        Dog_StartAction(t, 4, 1);
    }
}

/* Starts an action at a step, keeping the previous pair.
   Both games. */
void Dog_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Dog_StartStepTimers(t);
    t->tellOthers = 1;
}

/* Puts the dog's upper body straight by clearing its turn offsets.
   Both games. */
void Dog_StraightenUpperBody(Thing *t) {
    FIELD(t, s16, VER(0xD08, 0xD20)) = t->pushB.v = FIELD(t, s16, VER(0xD04, 0xD1C)) =
        FIELD(t, s16, VER(0xD06, 0xD1E)) = FIELD(t, u8, VER(0xD01, 0xD19)) = 0;
}

/* Aims the dog's upper body straight ahead (0), toward its target (1), or 34 degrees left/right (2/3), sets the
   interpolation frame count when switching, and steps the neck and head bones.
   Both games. */
void Dog_UpdateHeadTrack(Thing *e, s32 a) {
    DogHeadTrackView *t = (DogHeadTrackView *)e;
    s16 ang[4] = { 0 };
    Vec3 targetPos;
    Thing *target = t->e.target;
    s16 diff;

    if (t->e.targetAngle < -0x2000 || t->e.targetAngle > 0x2000) {
        a = 0;
    }
    switch ((s8)a) {
    case 0:
        if (t->trackActive != 0) {
            t->trackActive = 0;
            ang[0] = ang[1] = ang[2] = 0;
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                diff = flAbs(ang[0] - t->curX);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x180 + 1;
                } else {
                    t->trackTimer = diff / 0xC0 + 1;
                }
            } else {
                diff = flAbs(ang[1] - t->curY);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x200 + 1;
                } else {
                    t->trackTimer = diff / 0x100 + 1;
                }
            }
        }
        if (t->trackActive == 0) {
            ang[0] = ang[1] = ang[2] = 0;
            Dog_StepHeadTrack((Thing *)t, ang);
        }
        break;
    case 1:
        if (t->e.rot[0] == 0) {
            Geom_PitchAndHeadingTo(ang, t->e.pos, target->pos);
        } else {
            targetPos = *(Vec3 *)target->pos;
            targetPos.y = t->e.pos[1];
            Geom_PitchAndHeadingTo(ang, t->e.pos, &targetPos.x);
        }
        ang[0] = -ang[0];
        ang[1] = ang[1] - t->e.rot[1];
        ang[2] = 0;
        if (t->prevTargetSlot != t->targetSlot) {
            Dog_StraightenUpperBody((Thing *)t);
        }
        if (t->trackActive != 1) {
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                diff = flAbs(ang[0] - t->curX);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x180 + 1;
                } else {
                    t->trackTimer = diff / 0xC0 + 1;
                }
            } else {
                diff = flAbs(ang[1] - t->curY);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x200 + 1;
                } else {
                    t->trackTimer = diff / 0x100 + 1;
                }
            }
        }
        t->trackActive = 1;
        Dog_StepHeadTrack((Thing *)t, ang);
        break;
    case 2:
        ang[0] = 0;
        ang[1] = 0x1800;
        ang[2] = 0;
        if (t->trackActive != 1) {
            diff = flAbs(ang[1] - t->curY);
            if (gOptions.halfRate != 0) {
                t->trackTimer = diff / 0x180 + 1;
            } else {
                t->trackTimer = diff / 0xC0 + 1;
            }
        }
        t->trackActive = 1;
        Dog_StepHeadTrack((Thing *)t, ang);
        break;
    case 3:
        ang[0] = 0;
        ang[1] = -0x1800;
        ang[2] = 0;
        if (t->trackActive != 1) {
            diff = flAbs(ang[1] - t->curY);
            if (gOptions.halfRate != 0) {
                t->trackTimer = diff / 0x180 + 1;
            } else {
                t->trackTimer = diff / 0xC0 + 1;
            }
        }
        t->trackActive = 1;
        Dog_StepHeadTrack((Thing *)t, ang);
        break;
    }
}

/* Starts to turn round to its target, with the motion for that side from frame 12, and keeps the angle.
   Both games. */
void Dog_StartTurnToTarget(Thing *t) {
    t->unk9A = t->targetAngle;
    if (t->targetAngle < 0) {
        Dog_ChangeMotion(t, VER(0xF, 0xD), 12.0f);
    } else {
        Dog_ChangeMotion(t, VER(0xE, 0xC), 12.0f);
    }
}

/* Starts to turn toward the side its target is on, by a set angle a game frame.
   Both games. */
void Dog_StartTurnToTargetSide(Thing *t) {
    if (t->targetAngle < 0) {
        Dog_ChangeMotion(t, VER(0xA, 9), 0.0f);
        t->unk9A = gFrameStep * -0x139;
    } else {
        Dog_ChangeMotion(t, VER(9, 8), 0.0f);
        t->unk9A = gFrameStep * 0x139;
    }
    activate_actor_animation_track_banks(t);
}

/* Starts the motion of a dog that has just been set up: lying down (from frame 102 of its lying motion) in action 4,
   else the motion in the action's fourth number. File 2's lying motion is 0x24.
   Both games. */
void Dog_StartSetupMotion(Thing *t) {
    if (t->act[0] == 4) {
        VER_LABEL(configure_all_animation_tracks_from_category_motion_descriptor_candidate, func_0057CC60)(t, VER(0x2B, 0x24), 102.0f, 0.0f);
    } else {
        VER_LABEL(configure_all_animation_tracks_from_category_motion_descriptor_candidate, func_0057CC60)(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
