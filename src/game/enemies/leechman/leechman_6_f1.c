/* FILE 1 ONLY | game > enemies > leechman > leechman_6_f1.c */
/* Leechman (type 27). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "leechman.h"
#include "vu0.h"

s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);

Vec3 D_006D6FE8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -90.0f };

Vec3 D_006D6FF8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -90.0f };

/* It moves into place over five frames, alternates two motions four times, then lets go.
   The two grabs have separate offsets and consecutive sets of four motions.
   File 1 only. */
static inline void Leechman_Grab(Thing *t, const Vec3 *offset, s32 motion) {
    Thing *target = t->target;
    LeechmanGrab *grab = (LeechmanGrab *)t;
    LeechmanGrab *held = (LeechmanGrab *)target;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0x2C;
    switch (t->act[2]) {
    case 0: {
        Vec3 p;

        t->act[2]++;
        p = *offset;
        flvecRotY(&p.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        grab->delta.x = (target->pos[0] + p.x - t->pos[0]) / 5.0f;
        grab->delta.z = (target->pos[2] + p.z - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        Leechman_PlayMotion(t, motion, 0.0f);
        held->grabAnswer = 0x62;
        break;
    }
    case 1:
        if (--t->timer1 >= 0) {
            t->pos[0] += grab->delta.x;
            t->pos[2] += grab->delta.z;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->timer1 = 4;
            t->timer3 = 0;
        }
        break;
    case 2:
        t->act[2]++;
        if (!(t->timer3 & 1)) {
            Leechman_PlayMotion(t, motion + 1, 0.0f);
        } else {
            Leechman_PlayMotion(t, motion + 2, 0.0f);
        }
        t->timer3++;
        break;
    case 3:
        if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
            t->act[2] = 5;
            held->grabAnswer = 0x63;
            Leechman_PlayMotion(t, motion + 3, 0.0f);
            break;
        }
        if (grab->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 5;
            Leechman_PlayMotion(t, motion + 3, 0.0f);
            break;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                held->grabAnswer = 0x63;
            } else {
                t->act[2] = 2;
            }
        }
        break;
    case 4:
        t->act[2]++;
        Leechman_PlayMotion(t, motion + 3, 0.0f);
        break;
    case 5:
        t->moveFlags &= ~0x20;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* The grab that starts at motion 15.
   File 1 only. */
void Leechman_GrabMotion15(Thing *t) {
    Leechman_Grab(t, &D_006D6FE8, 15);
}

/* The grab that starts at motion 19.
   File 1 only. */
void Leechman_GrabMotion19(Thing *t) {
    Leechman_Grab(t, &D_006D6FF8, 19);
}

/* Leechman plays a hit reaction, then takes the recovery step for that same hit.
   File 1 only. */
void Leechman_ReactToHit(Thing *t) {
    LeechmanGrab *hit = (LeechmanGrab *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (hit->hitWhere & 3) {
        case 0:
            Leechman_PlayMotion(t, 25, 0.0f);
            break;
        case 1:
            Leechman_PlayMotion(t, 27, 0.0f);
            break;
        case 2:
            Leechman_PlayMotion(t, 26, 0.0f);
            break;
        case 3:
            Leechman_PlayMotion(t, 28, 0.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            switch (hit->hitWhere & 3) {
            case 0:
                Leechman_StartAction(t, 4, 0);
                break;
            case 1:
                Leechman_StartAction(t, 4, 4);
                break;
            case 2:
                Leechman_StartAction(t, 4, 2);
                break;
            case 3:
                Leechman_StartAction(t, 4, 6);
                break;
            }
        }
        break;
    }
}
