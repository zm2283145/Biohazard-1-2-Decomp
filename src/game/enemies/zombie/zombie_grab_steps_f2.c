/* FILE 2 ONLY | game > enemies > zombie > zombie_grab_steps_f2.c */
/* The zombie's grab of a player, the steps File 2 has here (see Enemy_RunStepWhileTargetInMotionB0 in enemies_f2.c, which runs the steps
   of the first grab from its table by act[2]).

   Zombie_FirstGrabConnect waits until the player is in state 0xB0 (grabbed), works out where the zombie should stand
   beside the player and tells the player so (answer 0x62 in unkB36); Zombie_FirstGrabPullIn moves it there over five
   frames; Zombie_GrabHold keeps it beside the player while the player's answers (unkB36) say what happens next. The
   other grabs have their own copies of these steps (Zombie_SecondGrabConnect and the rest, in zombie_13_f2.c). */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "gamedecl.h"
#include "vu0.h"

Vec3 D_00726A80 = {
    0.0f,
    0.0f,
    -14.0f,
};

/* Grab step: waits for the player to reach state 0xB0, then starts motion 0x1D, works out the move to its place
   beside the
   player (spread over five frames) and answers the player with 0x62. When the timer in timer2 runs out first, it picks
   its next action.
   File 2 only. */
void Zombie_FirstGrabConnect(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1;
    if (target->motionKind == 0xB0) {
        a->act[2]++;
        Zombie_SetMotionBlend((Thing *)a, 0x1D, 0);
        off = D_00726A48;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)target->pos, &off);
        Vec3_Sub((Vec3 *)((ActorAltF2 *)a)->accel, &off, (Vec3 *)a->pos);
        a->timer0 = 5;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->timer2 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->enemyFlags &= ~0x2000;
    }
}

/* Grab step: makes the move that Zombie_FirstGrabConnect worked out, a fifth of it a frame, and starts motion 0x1F when
   motion 0x1D ends; it then sets timer1 to 4 and timer2 to 0, which Zombie_GrabHold counts down. When the player
   answers 6 (unkB36) it goes to step 6 with motion 0x20 instead.
   File 2 only. */
void Zombie_FirstGrabPullIn(ActorF2 *a) {
    s16 left;

    left = a->timer0;
    if (left > 0) {
        a->timer0 = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->accel[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->accel[2] / 5.0f;
    }
    a->unkC9E = 1;
    if (a->unkB36 == 6) {
        a->act[2] = 6;
        Zombie_SetMotionBlend((Thing *)a, 0x20, 0);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->timer1 = 4;
        a->timer2 = 0;
        Zombie_SetMotionBlend((Thing *)a, 0x1F, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Holding step: keeps the zombie at its place beside the player. The player's answer in unkB36 decides what happens:
   5 sends it to action 3 step 5; 4 and 6 send it to step 6 with motion 0x2B or 0x2E. Without an answer, motions 0x29
   and
   0x2A take turns until the count in timer1 runs out; then it answers the player with 2 and goes to step 7 with motion
   0x2D. Which of the zombie's grabs starts this step is not known.
   File 2 only. */
void Zombie_GrabHold(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A80;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer2 = 100;
        a->timer1 = 1;
    } else if (a->unkB36 == 4) {
        a->act[2] = 6;
        Zombie_SetMotionBlend((Thing *)a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) {
        a->act[2] = 6;
        Zombie_SetMotionBlend((Thing *)a, 0x2E, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            a->act[2] = 7;
            target->unkB36 = 2;
            Zombie_SetMotionBlend((Thing *)a, 0x2D, 0);
            return;
        }
        if (a->timer1 & 1) {
            Zombie_SetMotionBlend((Thing *)a, 0x29, 0);
        } else {
            Zombie_SetMotionBlend((Thing *)a, 0x2A, 0);
        }
        activate_actor_animation_track_banks(a);
    }
}
