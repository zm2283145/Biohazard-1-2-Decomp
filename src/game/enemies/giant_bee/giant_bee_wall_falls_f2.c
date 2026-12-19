/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_wall_falls_f2.c */
/* Giant bee (type 6), File 2: falling from a wall or the ceiling, appearing on a wall and reacting to a hit. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "enemy_ai.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the wall's normal */
    f32 point[3];            /* 0xD24: the point on the wall */
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD40: the height of the floor below it */
} GiantBee;

extern u8 gFrameStep; /* frames per game frame */
extern f32 D_2492F8;
extern EnemySet gEnemySets[];

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 GiantBee_FindWall(Thing *t, f32 *normal, f32 *point);
void GiantBee_NoteWaterBelow(Thing *t);
void GiantBee_PlaySplashSound(Thing *t);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Action 3, step 7: is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then
   goes to action 4: step 1 alive, else step 0, or step 2 when unk43[1] of its enemy set is 1 (meaning not known).
   File 2 only. */
void GiantBee_FallFromWallStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    f32 floor;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 3;
        GiantBee_PlayMotion(t, 0x11, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_2492F8 + bee->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_2492F8 + bee->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        floor = bee->floorY;
        if (!(floor < t->pos[1])) {
            t->pos[1] = floor;
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
            } else if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 3, step 8: is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13),
   then goes to action 4 as after step 7.
   File 2 only. */
void GiantBee_FallFromCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 1;
            t->posture = 3;
            Char_BounceHeadingOffWall(t, ((GiantBee *)t)->normal);
            t->unkD0 = -5.0f;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->pos[1] <= t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
            } else if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 5, step 3: stays hidden until its set releases it, then appears on the nearest wall and goes to action 1,
   step 10; with no wall near, to action 1, step 0.
   File 2 only. */
void GiantBee_AppearOnWallNowStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->posture = 1;
        if (gEnemySets[t->set].released != 0) {
            t->visible = 1;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 60 / gFrameStep;
            if (GiantBee_FindWall(t, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
                func_003404F0(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            FIELD(t, u8, 0xC48) = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Starts action 3 at the step for a hit it survives, by what the bee clings to and, on the floor or in the air, by
   how hard the hit was.
   File 2 only. */
void GiantBee_StartHitReaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            break;
        }
        break;
    case 1:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 7;
            break;
        case 1:
            t->act[1] = 7;
            break;
        case 2:
            t->act[1] = 7;
            break;
        }
        break;
    case 2:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 8;
            break;
        case 1:
            t->act[1] = 8;
            break;
        case 2:
            t->act[1] = 8;
            break;
        }
        break;
    case 3:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 3;
            break;
        case 1:
            t->act[1] = 4;
            break;
        case 2:
            t->act[1] = 5;
            break;
        }
        break;
    }
}
