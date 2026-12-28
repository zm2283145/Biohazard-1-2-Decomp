/* FILE 2 ONLY | game > enemies > licker > licker_motion_and_heading_f2.c */
/* Licker (type 0), File 2: starting a motion
   (request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40) and finding the heading to a
   point. */

#include "common.h"
#include "thing.h"
#include "actord.h"
#include "vu0.h"

s32 func_00346C50(f32 *a, f32 *b);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void flQuatMul(f32 *a, f32 *b, f32 *out);

Vec3 D_0071D9F0 = {0.0f, 1.0f, 0.0f};

Vec3 D_0071DA00 = {0.0f, -1.0f, 0.0f};

/* Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few
   motions); a motion that is playing already plays on.
   File 2 only. */
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == 1 && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF && cur != 0x10 && cur != 0x11 &&
                   cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Returns the heading from the actor to a point, by what it stands on (byte 0xBBB): the ordinary heading for 0, or for
   1 and 2 the heading in a frame turned by its up vector.
   File 2 only. */
s16 Licker_GetHeadingToPoint(ActorD *t, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_0071D9F0;
    Vec3 a = D_0071DA00;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    /* unkBB8.byte[3] is the licker's posture (0 floor, 1 wall, 2 ceiling): File 2's view of the enemy has no member
   for it. */
    switch (t->unkBB8.byte[3]) {
    case 0:
        r = func_00346C50(t->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(t->unkD18, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, t->unkD18, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(t->unkD18, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
