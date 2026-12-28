/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_dart_and_swoop_f1.c */
/* Giant bee (type 6), File 1: tilting the bee and moving it, and the movement in a swoop. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "ver.h"
#include "object.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[VER(0xD00, 0xD00)];
    f32 normal[3];           /* 0xD00: the wall's normal */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
    u8 padD2C[0xD30 - 0xD2C];
    Vec3 swoop;              /* 0xD30: its movement while it swoops */
    u8 padD3C[0xD58 - 0xD3C];
    s16 swoopTimer;          /* 0xD58 */
} GiantBee;

extern f32 kTwoPi; /* 2 pi */

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void GiantBee_CommitMovement(Thing *t);

Vec3 D_006FC240 = { 0.0f, -25.0f, 25.0f };

/* Builds the bee's tilt from the surface it clings to and moves it for this frame; while it changes surface (action
   1, step 7) its matrix takes its new place first.
   File 1 only. */
void GiantBee_ApplyTiltAndMove(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, t->posture);
    GiantBee_CommitMovement(t);
}

/* Moves the bee along its heading in a swoop: the offset swings up and down every 12 frames and speeds up to 40
   units a frame, but never goes through the floor.
   File 1 only. */
void GiantBee_MoveInSwoop(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    Vec3 d;

    bee->swoop.y += t->unkD0;
    if (--bee->swoopTimer <= 0) {
        bee->swoopTimer = 12;
        t->unkD0 = -t->unkD0;
    }
    bee->swoop.z += t->unkD4;
    if (!(bee->swoop.z < 40.0f)) {
        bee->swoop.z = 40.0f;
    }
    d = bee->swoop;
    flvecRotY(&d.x, kTwoPi * (f32)(s32)(u16)t->unk9A / 65536.0f);
    t->pos[0] += d.x;
    t->pos[1] += d.y;
    t->pos[2] += d.z;
    if (t->floorKind != 0xFF && t->pos[1] < bee->floorY) {
        t->pos[1] = bee->floorY;
    }
}

void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern f32 kTwoPi;
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_HasTouchedCharacter(Thing *t);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *a, Vec3 *b, s32 c, f32 d);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 m, f32 d);
void GiantBee_FlyOn(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
extern Vec3 D_006FC240;

/* Action 2. Darts at its target: rises and turns to the target for 15 frames, darts along its heading for up to 10
   frames or until it meets something, then turns round and flies on.
   File 1 only. */
void GiantBee_DartAttackStep(Thing *t) {
    Vec3 hit;
    Vec3 normal;
    Vec3 v;
    void *tg = t->target;
    t->posture = 3;
    t->noFloor = 1;
    if (tg != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->timer1 = 0xF;
            t->unkD0 = 2.0f;
            GiantBee_PlayMotion(t, 8, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            t->pos[1] += t->unkD0;
            t->rot[1] += S16_ClampAbs(t->targetAngle, 0x800);
            if (--t->timer1 <= 0) {
                t->act[2]++;
                GiantBee_PlayMotion(t, 0xB, 0.0f);
                activate_actor_animation_track_banks(t);
            }
            break;
        case 2:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (!(t->layers[0].frame < 24.0f)) {
                t->act[2]++;
                v = D_006FC240;
                flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                *(Vec3 *)&t->unkCC = v;
                t->timer1 = 0xA;
                t->parts[33] &= 0xFE;
                attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6D, 1);
            }
            break;
        case 3:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            func_003404F0((Vec3 *)t->pos, (Vec3 *)t->pos, (Vec3 *)&t->unkCC);
            if (t->floorKind != 0xFF) {
                if (!(t->floorY < t->pos[1])) {
                    t->pos[1] = t->floorY;
                }
            }
            if (Enemy_HasTouchedCharacter(t)) {
                t->act[2]++;
                t->parts[33] |= 1;
                request_spatial_actor_sound_bank12(t, 8, 0);
                GiantBee_PlayMotion(t, 0xC, 0.0f);
            } else if (--t->timer1 <= 0 ||
                    GiantBee_FindWallAhead(t, &hit, &normal, 0, 50.0f)) {
                t->act[2]++;
                t->parts[33] |= 1;
                GiantBee_PlayMotion(t, 0xC, 0.0f);
            }
            break;
        case 4:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                t->rot[1] += (s16)0x8000;
                GiantBee_PlayMotionNoBlend(t, 2, 48.0f);
                GiantBee_FlyOn(t);
            }
            break;
        }
    }
}
