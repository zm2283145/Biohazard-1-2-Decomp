/* FILE 2 ONLY | game > scripts > thanatos_leap_along_route_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but
   each time it comes down on the next waypoint of its route (func_006D1FC0, starting at a random one), and it
   leaps again 30 frames into each landing until its count of leaps (D_0023B3B8, 1 to 4 picked at random) runs out. */

#include "thanatos_leap_along_route_decls.h"
#ifdef VERSION_F2
#include "thanatos_leap_along_route_f2_names.h"
#endif

/* A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each
   time it comes down on the next waypoint of its route (func_006D1FC0, starting at a random one), and it leaps
   again at frame 30 of each landing motion (a frame of the animation, not a second) until its count of leaps (one of
   four numbers from a small fixed table, picked at random) runs out. Each landing raises dust (effect 0x81) and marks
   him as landed; the last ends the action (Enemy_RecoverFromHit) when its motion ends.
   Runs every frame while it leaps; you see it bound from point to point. Speeds are game units per frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Thanatos_ScriptedLeapAlongRoute(Thing *t) {
    LeapsView *v = (LeapsView *)t;
    Mat44 m;
    Vec3 dir;
    Vec3 fwd;
    s16 ang[4];
    s16 ang2[4];

    switch (t->act[2]) {
    case 0xFF:
        t->timer1 = D_0023B3B8[random_number(1) & 3];
        v->step = random_number(1) & 0xF;
        v->step++;
        t->tellOthers = 0x57;
        /* fall through */
    case 0:
        t->act[3] = 0;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            if (D_0070956A[0] != (u16)t->layers[0].motion) {
                func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            }
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++; /* on to the next piece */
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            t->castsShadow = 0;
        }
        break;
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[2]++; /* on to the next piece */
        D_0023C020 = ((RouteGoalView *)t)->goal.x - t->pos[0];
        D_0023C01C = ((RouteGoalView *)t)->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        t->timer0 = D_0023C018 / 1000.0f;
        t->timer0 = t->timer0 / gFrameStep;
        break;
    case 5:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->castsShadow = 1;
            Enemy_PlayVariedSoundAtFrame(t->layers[0].frame, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                func_006D1FC0(t);
                Geom_PitchAndHeadingTo(ang, t->pos, D_0023C028->pos);
                t->rot[1] = ang[1];
            }
        }
        break;
    case 6:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        if (t->pos[1] < t->floorY) {
            if (--t->timer1 <= 0) {
                t->act[2] = 8;
            } else {
                t->act[2]++; /* on to the next piece */
            }
            t->pos[1] = t->floorY;
            func_006D36F0(t, 0x12, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(&t->actor);
            flmatInit(&m);
            Effect_SpawnWithCounter(0x81, &m, t->pos, 0);
            v->landed = 1;
        }
        break;
    case 7:
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 30.0f)) {
            t->act[2] = 2;
            t->act[3] = 0;
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            func_006D36F0(t, 0x11, 0, 20.0f, 16.0f);
        }
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion && D_00709522[0] != (u16)t->layers[0].motion) {
            t->act[3]++;
            t->timer3 = random_number(1) & 0x7F;
            t->timer3 = t->timer3 + 0x3F;
            t->timer3 = t->timer3 & 0x7F;
        }
        break;
    case 1:
        if (--t->timer3 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            func_006D1FC0(t);
            Geom_PitchAndHeadingTo(ang2, t->pos, D_0023C028->pos);
            t->rot[1] = ang2[1];
        }
        break;
    }
}

#ifdef VERSION_F2
/* The second Thanatos leaps up out of sight and comes down where its target stands, once, then goes on.
   Runs as entry 3 of the table that func_006D12F0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_ScriptedJumpAtTarget(Thing *t) {
    LeapsView *v = (LeapsView *)t;
    Mat44 m;
    Vec3 dir;
    Vec3 fwd;
    s16 ang[4];

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x41;
        /* fall through */
    case 0:
        t->act[3] = 0;
        ((ActorF2 *)t)->unkD68 = 720 / gFrameStep;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            if (D_0070956A[0] != (u16)t->layers[0].motion) {
                func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            }
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
            t->noHitTimer = 0xFF;
            t->castsShadow = 0;
        }
        break;
    case 3:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 4:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        D_0023C020 = ((RouteGoalView *)t)->goal.x - t->pos[0];
        D_0023C01C = ((RouteGoalView *)t)->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        t->timer0 = D_0023C018 / 500.0f;
        t->timer0 = t->timer0 << 2;
        t->timer0 = t->timer0 / gFrameStep;
        break;
    case 5:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->castsShadow = 1;
            Enemy_PlayVariedSoundAtFrame(t->layers[0].frame, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                ((RouteGoalView *)t)->goal = *(Vec3 *)D_0023C028->pos;
                t->pos[0] = ((RouteGoalView *)t)->goal.x;
                t->pos[2] = ((RouteGoalView *)t)->goal.z;
            }
        }
        Geom_PitchAndHeadingTo(ang, t->pos, D_0023C028->pos);
        t->rot[1] = ang[1];
        break;
    case 6:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            func_006D36F0(t, 0x12, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(&t->actor);
            flmatInit(&m);
            Effect_SpawnWithCounter(0x81, &m, t->pos, 0);
            func_00595390(0, 0, 2.0f, 30 / gFrameStep, 0);
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion && D_00709522[0] != (u16)t->layers[0].motion) {
            t->act[3]++;
            t->timer3 = random_number(1) & 0x7F;
            t->timer3 = t->timer3 + 0x3F;
            t->timer3 = t->timer3 & 0x7F;
        }
        break;
    case 1:
        if (--t->timer3 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            ((RouteGoalView *)t)->goal = *(Vec3 *)D_0023C028->pos;
            t->pos[0] = ((RouteGoalView *)t)->goal.x;
            t->pos[2] = ((RouteGoalView *)t)->goal.z;
        }
        break;
    }
}
#endif
#endif
