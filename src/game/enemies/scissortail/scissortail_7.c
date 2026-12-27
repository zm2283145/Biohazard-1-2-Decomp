/* BOTH GAMES | game > enemies > scissortail > scissortail_7.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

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
#include "vu0.h"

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
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Vec3_Sub(f32 *a, f32 *b, f32 *c);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 id);

/* Local offsets for the movement and knockback steps. */
Vec3 D_006DE6F0 __attribute__((aligned(8))) = { 0.0f, -100.0f, 0.0f };

Vec3 D_006DE700 __attribute__((aligned(8))) = { 0.0f, 86.5f, -7.3f };

#ifdef VERSION_F1
/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 11),
   and neither its 0xBA3 nor its 0xCCB is set, less than 500 away. Keeps the way there, the turn and whether it is
   more than 200 away.
   File 1 only. */
s32 admit_near_actor_contact_target_and_cache_delta_bearing_and_close_range_flag(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (FIELD(t, u8, VER(0xBA3, 0xBBB)) == 0) {
        if (FIELD(t, u8, VER(0xCCB, 0xCE3)) == 0) {
            if (t->hasSaved == 1) {
                switch (t->savedKind) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                    Vec3_Sub(t->toTarget, t->savedPos, t->pos);
                    d = flvecCalcLength(t->toTarget);
                    t->turnError = t->savedYaw - t->yaw;
                    if (d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        t->farBand = 0;
                    } else {
                        t->farBand = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 8 (9 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 9);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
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
#endif

/* The scissortail's leap, as its attack step reads it. */
typedef struct {
    u8 pad0[0xA8];
    f32 leap[3];        /* 0xA8: how far it moves each frame */
    u8 padB4[0x115 - 0xB4];
    u8 bits;            /* 0x115: bit 0 */
    u8 pad116[VER(0xB1E, 0xB36) - 0x116];
    u8 canGrab;         /* 0xB1E / 0xB36 */
    u8 inFront;         /* 0xB1F / 0xB37 */
    u8 padB20[VER(0xD28, 0xD40) - VER(0xB20, 0xB38)];
    f32 landY;          /* 0xD28 / 0xD40 */
} LeapView;

extern u8 gFrameStep;
extern f32 D_00239E18;
extern f32 D_00239D30; /* File 2's 2 pi */
extern f32 D_00239E20;
typedef struct {
    f32 v[2];
} RangePair __attribute__((aligned(8)));
/* The leap's reach for act[3] 0 and 1 (300 and 700), defined in enemy_choices_f1.c.
   match: read as one 8-byte pair, as the original copies it with ld/sd. */
extern RangePair D_0023ACB8;
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
#ifdef VERSION_F2
/* File 2's own name for this. */
#define Thing_TakeCandidateTarget func_0057E600
#endif
s32 Thing_TakeCandidateTarget(Thing *t);
s8 Char_IsInFrontOf(Thing *t, Thing *target, s32 a);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);

#ifdef VERSION_F1
/* Attack step 1: crouches (motion 0x13), and when its wait runs out leaps toward where it faces (motion 0x14),
   covering 300 or 700 units (act[3] 0 or 1) over the motion. Mid-leap it takes a hit shape (bank 0x19) while still
   high, grabs a target it can take (action 2, step 3), then lands at 0xD28 (motion 0x15) and picks its response.
   File 1 only. */
void Scissortail_LeapAttack(Thing *t) {
    LeapView *v = (LeapView *)t;
    f32 floor;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x13);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        v->canGrab = 0;
        t->timer0 = 0;
        break;
    case 1:
        if (--t->timer1 < 0) {
            RangePair range = D_0023ACB8;
            Vec3 dir = {0};

            t->act[2]++;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x14);
            dir.z = range.v[t->act[3]] / 32.0f * gFrameStep;
            flvecRotY(&dir, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)v->leap = dir;
            t->unkC40 = t->act[3] == 0 ? 1.5f : 1.0f;
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 2:
        t->noFloor = 1;
        t->pos[0] += v->leap[0];
        t->pos[2] += v->leap[2];
        floor = t->floorY;
        if (t->timer0 == 0 && t->layers[0].frame < 16.0f && t->pos[1] - floor > D_00239E20) {
            v->bits &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x19, 1);
            t->timer0 = 1;
        } else if (!(t->layers[0].frame <= 16.0f) && t->pos[1] - floor < D_00239E20) {
            v->bits |= 1;
        }
        if (v->canGrab == 1 && Thing_TakeCandidateTarget(t)) {
            v->inFront = Char_IsInFrontOf(t, t->target, 0);
            Scissortail_SetAction(t, 2, 3);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            v->bits |= 1;
        }
        break;
    case 3:
        t->act[2]++;
        t->pos[1] = v->landY;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    }
}
#endif

/* The wall leap's fields. */
typedef struct {
    u8 pad0[0xD0];
    f32 fallAccel;      /* 0xD0 */
    u8 padD4[0x1EC - 0xD4];
    f32 endFrame;       /* 0x1EC */
    u8 pad1F0[VER(0xD00, 0xD18) - 0x1F0];
    f32 normal[3];      /* 0xD00 / 0xD18 */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];        /* 0xD18 */
} WallLeapView;

/* (0, -100, 0), defined in probes.c: the point below it that it turns toward. */
extern Vec3 D_006DE6F0 __attribute__((aligned(8)));
extern f32 D_00239D7C;
void func_003404F0(f32 *out, f32 *a, f32 *b);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
s16 heading_to_target_aligned(Thing *t, f32 *target);
s16 S16_ClampAbs(s16 v, s16 limit);

/* Attack step 2, as Scissortail_LeapAttack from a wall or ceiling: waits out its crouch plus the motion's length,
   then springs off (motion 0x14) at 15.625 units a frame times gFrameStep, falling ever faster and turning its back
   to the floor for 22 game frames, after which it is upright (posture 0). It grabs a target on the way like the
   floor leap, lands at 0xD28 (motion 0x15) and picks its response.
   File 2 has no empty-target test, marks the grab in enemyFlags (0x2000), and its fields sit 0x18 further on.
   Both games. */
void Scissortail_LeapDownAttack(Thing *t) {
    LeapView *v = (LeapView *)t;
    WallLeapView *w = (WallLeapView *)t;
    f32 floor;

#ifndef VERSION_F2
    if (t->target == NULL) { /* File 2 has no empty-target test */
        return;
    }
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x13);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        v->canGrab = 0;
        t->timer0 = 0;
        t->timer1 += (s16)((s16)w->endFrame / (s16)gFrameStep);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Vec3 dir = {0};

            t->act[2]++;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x14);
            t->timer0 = 22 / gFrameStep;
            dir.z = 15.625f * gFrameStep;
            flvecRotY(&dir, VER_LABEL(D_00239E18, D_00239D30) * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)v->leap = dir;
            w->fallAccel = gFrameStep;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        t->noFloor = 1;
        func_003404F0(t->pos, t->pos, v->leap);
        if (--t->timer0 > 0) {
            Vec3 at = D_006DE6F0;

            t->unkC82 = 1;
            v->leap[1] -= w->fallAccel;
            w->normal[1] += D_00239D7C;
            flvecNormalize(w->normal);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(w->tilt, w->normal, 1);
            func_003404F0(&at.x, &at.x, t->pos);
            t->rot[1] += S16_ClampAbs((s16)heading_to_target_aligned(t, &at.x) - t->rot[1], t->turnSpeed);
        } else if (t->timer0 == 0) {
            v->leap[1] = 0.0f;
            t->posture = 0;
            t->unkC40 = (t->pos[1] - v->landY) / 174.0f;
        }
        floor = t->floorY;
        if (t->timer0 == 0 && t->layers[0].frame < 16.0f && t->pos[1] - floor > D_00239E20) {
            v->bits &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x19, 1);
            t->timer0 = 1;
        } else if (!(t->layers[0].frame <= 16.0f) && t->pos[1] - floor < D_00239E20) {
            v->bits |= 1;
        }
        if (v->canGrab == 1 && Thing_TakeCandidateTarget(t)) {
            v->inFront = Char_IsInFrontOf(t, t->target, 0);
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000; /* File 2 marks the grab */
#endif
            Scissortail_SetAction(t, 2, 3);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            v->bits |= 1;
        }
        break;
    case 3:
        t->act[2]++;
        t->pos[1] = v->landY;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    }
}

/* (0, 86.5, -7.3), defined in probes.c: where it sits on the target it holds. */
extern Vec3 D_006DE700 __attribute__((aligned(8)));
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);

/* Attack step 3: grabs its target. It springs onto the target from in front or behind (motion 0x16 or 0x17), sits
   on it at an offset turned with its own heading, then holds on (motion 0x18) and marks the target's byte 0xB1E 0x62.
   It lets go (0x63) when the hold ends or the target breaks free, gets thrown when the target's byte asks (4 or 5),
   falls off when the target dies (health 1), lands (motion 0x15) and picks its response, or action 4 at no health.
   File 2 marks the grab in enemyFlags (0x2000) until step 10.
   Both games. */
void Scissortail_GrabTarget(Thing *t) {
    LeapView *v = (LeapView *)t;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
#ifdef VERSION_F2
    if (t->act[2] < 10) { /* File 2 marks the grab until step 10 */
        t->enemyFlags |= 0x2000;
    }
#endif
    switch (t->act[2]) {
    case 0: {
        Vec3 ofs;

        t->noFloor = 1;
        t->act[2]++;
        t->posture = 0;
        if (v->inFront == 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x16);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x17);
        }
        t->unkC82 = 1;
        ofs = D_006DE700;
        flvecRotY(&ofs, VER_LABEL(D_00239E18, D_00239D30) * (s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(t->pos, target->pos, &ofs.x);
        break;
    }
    case 1:
        t->noFloor = 1;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            *(Vec3 *)t->pos = *(Vec3 *)target->pos;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x18);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->timer1 = 1;
            ((LeapView *)target)->canGrab = 0x62;
        }
        break;
    case 2:
        if (test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
            t->act[2]++;
            ((LeapView *)target)->canGrab = 0x63;
            t->timer0 = 60 / gFrameStep;
            break;
        }
        if (target->hp == 1) {
            t->act[2] = 5;
            t->unkC40 = 0.0f;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x1A);
            break;
        }
        if (v->canGrab == 5) {
            t->act[2] = 4;
            t->timer0 = 100 / gFrameStep;
            break;
        }
        if (v->canGrab == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            t->timer0 = 60 / gFrameStep;
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                ((LeapView *)target)->canGrab = 0x63;
                t->timer0 = 60 / gFrameStep;
            }
        }
        break;
    case 3:
        if (--t->timer0 < 0) {
            t->act[2] = 5;
            t->unkC40 = 156.0f;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x1A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 4:
        if (--t->timer0 < 0) {
            t->act[2] = 5;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x1B);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 10;
        }
        break;
    case 10:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                Scissortail_SetAction(t, 4, 0);
            }
        }
        break;
    }
}

