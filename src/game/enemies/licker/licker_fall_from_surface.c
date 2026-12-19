/* BOTH GAMES | game > enemies > licker > licker_fall_from_surface.c */
/* Licker (type 0): action 3, the step in which it falls from the surface it was knocked off
   (Licker_FallFromSurfaceStep). */

#include "common.h"
#include "ver.h"
#include "object.h"

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif

/* The members of a dropping actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 posture;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;
} HopView;
extern f32 D_00239E14;

void activate_actor_animation_track_banks(DrawObjFull *o);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 act, s32 step);

extern f32 D_00239E80;
void Char_BounceHeadingOffWall(DrawObjFull *o, f32 *v);
void Licker_StartFall(DrawObjFull *o, f32 height, f32 speed);
/* Action 3, step 4. Falls from the surface it was knocked off (motion 0x26, then 0x27 while it falls) until its
   timer ends or it reaches the floor, then goes down (action 4).
   Both games. */
void Licker_FallFromSurfaceStep(DrawObjFull *o) {
    HopView *v = (HopView *)o;
    f32 height;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x26, 0.0f);
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            v->unkBA5 = 1;
            height = o->pos[1] - (D_00239E80 + v->surfaceOfs);
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = D_00239E14;
            }
            v->posture = 0;
            Char_BounceHeadingOffWall(o, v->refVec);
            Licker_StartFall(o, v->dropHeight, -10.0f);
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x27, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        return;
    case 2:
        v->unkBA5 = 1;
        v->fallSpeed -= v->gravity;
        o->pos[1] += v->fallSpeed;
        if (--o->timer1 < 0 || o->pos[1] <= D_00239E80 + v->surfaceOfs) {
            o->pos[1] = D_00239E80 + v->surfaceOfs;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
