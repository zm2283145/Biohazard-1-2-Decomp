/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_chase_f1.c */
/* Giant spider (type 7), File 1: standing, chasing and turning to its target. */

#include "common.h"
#include "thing.h"

extern u8 gFrameStep;

void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_ChooseAction(Thing *t);
s32 GiantSpider_IsBlockedByUnclimbableWall(Thing *t);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
s32 GiantSpider_SteerOffSurface(Thing *t);
typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed gEnemySpeeds[];

/* Action 1, step 3: stands still until its wait is over, then picks its next action.
   File 1 only. */
void GiantSpider_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 4: chases its target with its walking motion, turning at most a fixed angle a frame, until the
   wait ends or the target is near enough; a blocked path ahead sends it to action 1, step 6.
   File 1 only. */
void GiantSpider_ChaseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        return;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_ChooseAction(t);
        } else if (t->targetDist < t->chaseRange) {
            GiantSpider_ChooseAction(t);
        } else if (GiantSpider_IsBlockedByUnclimbableWall(t)) {
            GiantSpider_StartAction(t, 1, 6);
        } else if (!(s8)GiantSpider_SteerOffSurface(t)) {
            t->rot[1] += S16_ClampAbs(t->targetAngle, 0x16C);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 5: turns on the spot toward its target until it nearly faces it or its wait ends.
   File 1 only. */
void GiantSpider_TurnToTargetStep(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->targetAngle < 0) {
            GiantSpider_PlayMotion(t, 7, 0.0f);
        } else {
            GiantSpider_PlayMotion(t, 8, 0.0f);
        }
        t->unk9A = gFrameStep * 0xCC;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            GiantSpider_ChooseAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
