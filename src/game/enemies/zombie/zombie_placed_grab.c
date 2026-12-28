/* BOTH GAMES | game > enemies > zombie > zombie_placed_grab.c */
/* Zombie (type 1), both games: the grab of a zombie that is placed beside its target (action 2, step 8:
   Zombie_PlacedGrabHold, Zombie_HoldAtPlace), the hop to its enemy set's place before an attack
   (Zombie_HopToSetPlaceLoop) and the chase straight at its target (Zombie_ChaseDirectLoop). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

extern ThingSpeed gEnemySpeeds[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Enemy_EndAction(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;

extern I60 D_0071A040[];
extern I60 D_0071A048[];
extern Vec3 D_006E5548;
extern f32 kTwoPi;
extern EnemySet gEnemySets[];
extern u32 gEventFlags[];
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

/* Zombie_SetSideSpeedFromFacing rotates this vector to get the sideways movement. */
Vec3 D_006E56B8 = { 0.0f, 0.0f, 40.0f };

Vec3 D_006E5568 = { 0.0f, 0.0f, 42.0f };

/* Returns bit n of a flag array.
   Both games. */
static inline u32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}
extern u8 gFrameStep;
s8 Enemy_PickIdleMotion(Thing *t);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_SaveStateAndEndAction(Thing *t);
extern Vec3 D_006E56B8;
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);

/* Action 1, step 0x13, sub-step 1: steps its motion and turns toward its target; picks what to do next when it
   faces the target close by or has lost its target.
   Both games. */
void Zombie_ChaseDirectLoop(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    Thing *target;
    u8 idx;

    idx = t->speedRow;
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, VER(0xC40, 0xC5C)) * gEnemySpeeds[idx].mult);
    target = t->target;
    FIELD(t, Vec3, VER(0xC44, 0xC60)) = *(Vec3 *)target->pos;
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->turnSpeed);
    lim = (u32)t->sightAngle >> 1;
    err = t->targetAngle;
    if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        Enemy_EndAction(t);
        return;
    }
    if (r == 1) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, FIELD(t, s16, VER(0xD62, 0xD7A)), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 7, sub-step 1: moves along its offset while its motion plays and, at frame 18, starts the next
   motion at its saved place.
   Both games. */
void Zombie_HopToSetPlaceLoop(Thing *t) {
    Vec3 v;

    t->noHitTimer = 0xFF;
    t->pos[0] = t->pos[0] + t->unkCC;
    t->pos[2] = t->pos[2] + t->accel[2];
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].frame < 18.0f)) {
        t->act[2]++;
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x6B, 0x3A), 0);
        activate_actor_animation_track_banks(t);
        v = D_006E5548;
        flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
    }
}

/* Action 2, step 8: keeps the zombie at a fixed offset, turned to its heading, from its enemy set's place while its
   entry motion plays, then starts its next motion.
   Both games. */
void Zombie_PlacedGrabHold(Thing *t) {
    Vec3 v;

    v = D_006E5568;
    flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + gEnemySets[t->set].pos[0];
    t->pos[2] = v.z + gEnemySets[t->set].pos[2];
    if (t->grabAnswer == 6) {
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x23, 0x3E), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 5;
        Zombie_SetMotionBlend(t, VER(0x70, 0x3C), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* The zombie stays at its enemy set's place plus a fixed offset until its target has answered, then tells it it is
   done.
   Both games. */
void Zombie_HoldAtPlace(Thing *t) {
    Thing *partner = t->target;
    Vec3 v = D_006E5568;

    flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + gEnemySets[t->set].pos[0];
    t->pos[2] = v.z + gEnemySets[t->set].pos[2];
    if (t->grabAnswer == 5) {
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (t->grabAnswer == 3) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, VER(0x6C, 0x3D), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (t->grabAnswer == 4 || t->grabAnswer == 6) {
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->timer1 <= 0) {
            t->act[2] = 4;
            partner->grabAnswer = 0x63;
            Zombie_SetMotionBlend(t, VER(0x6C, 0x3D), 0);
            t->noHitTimer = 0xFF;
        } else {
            Zombie_SetMotionBlend(t, VER(0x70, 0x3C), 0);
        }
    }
}

/* Plays a motion picked at random until its enemy set may start, waits the set's seconds, then picks what to do
   next.
   Both games. */
void Zombie_IdleUntilSetReleased(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        Zombie_SetMotionBlend(t, Enemy_PickIdleMotion(t), 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    }
}

/* Sets the zombie's speed sideways, 40 units, turned by the direction it faces.
   Both games. */
void Zombie_SetSideSpeedFromFacing(Thing *t) {
    Vec3 off = D_006E56B8;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)FIELD(t, u16, 0xAC8) / 65536.0f);
    *(Vec3 *)&t->unkCC = off;
}

/* Turns the zombie to the facing of its door and, when it is there, puts it on the door's spot and goes on to the
   next sub-step.
   Both games. */
void Zombie_TurnToDoorFacing(Thing *t) {
    if (Enemy_TurnYawLimited(t, t->standHeading - t->rot[1],
                                                                   VER(0x80, 0x800)) != 0) {
        t->act[2]++;
        *(Vec3 *)t->pos = FIELD(t, Vec3, VER(0xD48, 0xD60));
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Picks the next action for kind 6 zombies: it saves its action and goes to action 1, step 0x18 or action 2, step
   7, by its event flag.
   Both games. */
void Zombie_ChooseActionKind6(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!FlagTest(gEventFlags, t->params[3])) {
        t->act[0] = 1;
        t->act[1] = 0x18;
    } else {
        t->act[0] = 2;
        t->act[1] = 7;
    }
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
