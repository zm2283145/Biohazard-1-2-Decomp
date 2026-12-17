#ifndef LICKER_H
#define LICKER_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

typedef struct HitThing HitThing;

typedef struct {
    u8 pad0[0xC];
    s16 recoilTimer;    /* 0xC: horizontal pushback countdown */
    s16 fallTimer;      /* 0xE: fall or turn countdown */
    u8 pad10[0xA8 - 0x10];
    f32 recoilVel[3];   /* 0xA8: recoil velocity vector */
    u8 padB4[0xD0 - 0xB4];
    f32 gravity;        /* 0xD0: downward acceleration per frame */
    u8 padD4[0x11C - 0xD4];
    Thing *hitBy;       /* 0x11C: actor that struck the licker */
    u8 pad120[VER(0xBA3, 0xBBB) - 0x120];
    u8 alignStep;       /* 0xBA3: 0 to probe cardinal walls, 1 to face refVec */
    u8 padBA4;
    s8 airborne;        /* 0xBA5: set while dropping or recoiling through the air */
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;     /* 0xC40: starting height above the floor */
    u8 padC44[VER(0xC82, 0xC9E) - VER(0xC44, 0xC60)];
    s8 rootLock;        /* 0xC82: suppresses root-motion translation while turning */
    u8 padC83[VER(0xD00, 0xD18) - VER(0xC83, 0xC9F)];
    f32 refVec[3];      /* 0xD00: wall reference direction vector */
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;     /* 0xD2C: floor surface height offset */
} LickerReactView;

extern u8 D_0023BF7C;
extern f32 D_00239E80;
extern f32 D_00239E14;

void activate_actor_animation_track_banks(DrawObjFull *o);
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 *out, const f32 *in, f32 scale);
s16 func_00346C50(const f32 *from, const f32 *to);
s32 probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate(Thing *t, f32 *normalOut, f32 *pointOut);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(HitThing *t, f32 *vec);
#ifdef VERSION_F2
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, u8 act, u8 step);
static inline void Licker_RequestMotion(Thing *t, s32 motion, f32 start) {
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, motion, start);
}
static inline void Licker_SetAction(Thing *t, s32 act, s32 step) {
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, act, step);
}
#else
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
static inline void Licker_RequestMotion(Thing *t, s32 motion, f32 start) {
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, motion, start);
}
static inline void Licker_SetAction(Thing *t, s32 act, s32 step) {
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, act, step);
}
#endif
void set_ballistic_timer(Thing *t, f32 height, f32 speed);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Licker_TurnToSurface(Thing *t);
void Licker_RecoilAndFall(Thing *t);

#endif
