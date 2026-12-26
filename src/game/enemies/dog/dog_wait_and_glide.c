/* BOTH GAMES | game > enemies > dog > dog_wait_and_glide.c */
/* Cerberus, the zombie dog (enemy type 2): waiting hidden for its enemy set (Dog_WaitOutDelayStep) and gliding to the
   pose another machine sent (Dog_GlideToSentPose). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
extern u8 gFrameStep;
extern EnemySet gEnemySets[];
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 get_first_room_owner(u16 slot);
void Dog_StartAction(Thing *t, s32 a, s32 b);
void Dog_ChangeMotion(Thing *t, s32 id, f32 blend);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* A dog hidden until its enemy set calls it while this machine owns the room; after the number of seconds the set
   gives it tells the others and enters action 5, step 3.
   Both games. */
void Dog_WaitOutDelayStep(Thing *t) {
    t->moveFlags |= 5;
    t->noFloor = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(t->scenario)) {
            if (gEnemySets[t->set].released != 0) {
                t->act[2]++;
                t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            }
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 4;
            gEnemySets[t->set].hiddenStep = 4;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Dog_StartAction(t, 5, 3);
        }
        break;
    }
}

/* Glides the dog over 20 frames to the pose another player sent, walking with motion 5 (8 when it is more than 200
   away), then takes over the action and timers sent with it.
   Both games. */
void Dog_GlideToSentPose(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        l->count = 20;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            Dog_ChangeMotion(t, VER(8, 7), 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            Dog_ChangeMotion(t, 5, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}
