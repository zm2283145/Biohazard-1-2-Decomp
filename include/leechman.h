#ifndef LEECHMAN_H
#define LEECHMAN_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct {
#ifdef VERSION_F1_PAL
    u8 pad0[0xB36];
#else
    u8 pad0[0xB1E];
#endif
    u8 grabAnswer;      /* 0xB1E / PAL 0xB36: the two actors pass the grab state here */
    u8 hitWhere;        /* 0xB1F / PAL 0xB37 */
    u8 padB20[0xD18 - 0xB20];
    Vec3 delta;         /* 0xD18 / PAL 0xD30: how far it moves per frame to reach the target */
} LeechmanGrab;

extern Vec3 D_006D6FE8;
extern Vec3 D_006D6FF8;

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion, f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 act, s32 step);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(Thing *t);

#endif
