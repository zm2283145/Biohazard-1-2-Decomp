/* FILE 1 ONLY | game > enemies > leechman > leechman_down_steps_f1.c */
/* Leechman (type 27), File 1: the steps of action 4 (down) that get it up and turn it while it lies, and the hidden
 * step (action 5, step 2) that waits to come out. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
extern u8 gEnemySetTimer[];
extern EnemySet gEnemySets[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Enemy_ForgetTargets(Thing *t);
s32 get_first_room_owner(u16 room);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void Leechman_StartAction(Thing *t, s32 act, s32 step);
void Leechman_PlayMotion(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Action 4, step 5: plays that motion to its end, then goes to action 4, step 0.
   File 1 only. */
void Leechman_PlayTurnedMotionStep(Thing *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Leechman_PlayMotion(o, 0x21, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Leechman_StartAction(o, 4, 0);
        }
        break;
    }
}

/* Action 4, step 7: plays that motion to its end, then goes to action 4, step 0.
   File 1 only. */
void Leechman_PlayTurnedOtherWayMotionStep(Thing *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Leechman_PlayMotion(o, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Leechman_StartAction(o, 4, 0);
        }
        break;
    }
}

/* Action 4, step 1: gets up with its first get-up motion, refilling its health if it had none, and goes back to
   idling (action 1, step 0) when the motion ends.
   File 1 only. */
void Leechman_GetUpStep(Thing *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Leechman_PlayMotion(o, 0x1E, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Leechman_StartAction(o, 1, 0);
            o->act[2] = 0xA;
        }
        break;
    }
}

/* Action 4, step 3: gets up with its second get-up motion, refilling its health if it had none, and goes back to
   idling (action 1, step 0) when the motion ends.
   File 1 only. */
void Leechman_GetUpAfterLieStillStep(Thing *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Leechman_PlayMotion(o, 0x1D, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Leechman_StartAction(o, 1, 0);
            o->act[2] = 0xA;
        }
        break;
    }
}

/* Action 4, step 4: turns a quarter turn and holds the first frame of a motion until its wait runs out, then goes
   to action 4, step 5.
   File 1 only. */
void Leechman_HoldTurnedStep(Thing *o) {
    s16 t;

    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->rot[1] += 0x4000;
        Leechman_PlayMotion(o, 0x21, 0.0f);
        Enemy_ForgetTargets(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Leechman_StartAction(o, 4, 5);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 5:
        o->act[2] = 1;
        Leechman_PlayMotion(o, 0x21, 0.0f);
        break;
    }
}

/* Action 4, step 6: turns a quarter turn the other way and holds the first frame of a motion until its wait runs
   out, then goes to action 4, step 7.
   File 1 only. */
void Leechman_HoldTurnedOtherWayStep(Thing *o) {
    s16 t;

    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->rot[1] -= 0x4000;
        Leechman_PlayMotion(o, 0x22, 0.0f);
        Enemy_ForgetTargets(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Leechman_StartAction(o, 4, 7);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 5:
        o->act[2] = 1;
        Leechman_PlayMotion(o, 0x22, 0.0f);
        break;
    }
}

/* Action 5, step 2: stays hidden until its enemy set releases it and this machine runs the room, tells the other
   players, then goes to action 5, step 3 to come out.
   File 1 only. */
void Leechman_WaitToEmergeStep(Thing *o) {
    o->moveFlags |= 0xD;
    o->unkC82 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->scenario)) {
            if (gEnemySets[o->set].released != 0) {
                o->unkC2B = 4;
                gEnemySets[o->set].hiddenStep = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                Leechman_StartAction(o, 5, 3);
            }
        }
        break;
    }
}
