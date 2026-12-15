/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_5_f2.c */
/* Giant spider (type 7). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"

/* The spider's own fields, which thing.h does not have yet or has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x16C - 0xCC];
    u8 unk16C;               /* 0x16C */
    u8 pad16D[0xBD4 - 0x16D];
    f32 stopRange;           /* 0xBD4: the distance at which it stops chasing (File 1's unkBBC) */
    u8 padBD8[0xC60 - 0xBD8];
    f32 route[3];            /* 0xC60: the route point it heads for: thing.h's unkC44 */
    u8 padC6C[0xD30 - 0xC6C];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
} GiantSpider;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern u8 D_0023BF7C; /* frames per game frame */
extern s32 D_24B128; /* how many route points the room has */
extern SpeedRow D_006F4DC0[];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t);
u16 random_number(s32 n);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 get_first_room_owner(u16 room);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
s16 S16_ClampAbs(s16 v, s16 limit);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6d_classified_response_state_from_alignment_and_health_candidate(Thing *t);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
s8 steer_actor_6d_away_from_projected_alignment_surface_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Action 1, step 1. Walks about along the room's route points, steering clear of walls, until its wait is over (then it
   picks a new step) or it sees a target. Without route points it walks on, and a wall close by makes it turn (step
   2). */
void func_006AD350(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        if (D_24B128 > 0) {
            if (t->unkBE8[0] != 1 || t->unkBE8[1] != 1) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->unkB9D);
            } else {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
            }
        } else {
            *(s16 *)t->unkC = 10 / D_0023BF7C;
        }
        break;
    case 1:
        left = t->unkE - 1;
        t->unkE = left;
        if (left < 0) {
            choose_actor_6d_random_primary_one_substate_candidate(t);
        } else if (t->unk12 == 0 && Thing_PickTarget(t, 250) != 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (D_24B128 > 0) {
            if (steer_actor_6d_away_from_projected_alignment_surface_candidate(t) == 0) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((GiantSpider *)t)->route) - t->rot[1], 0x16C);
            }
        } else if (t->unkBA3 == 0 && --*(s16 *)t->unkC < 0 && ((GiantSpider *)t)->unk16C != 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 2);
        } else {
            steer_actor_6d_away_from_projected_alignment_surface_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Action 1, step 4. Chases its target, along the room's route points when there are any, steering clear of walls. Picks
   its next action when its wait is over or the target is near enough. */
void func_006AD730(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        if (D_24B128 > 0) {
            if (t->unkBE8[0] != 1 || t->unkBE8[1] != 4) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
            }
        }
        break;
    case 1:
        left = t->unkE - 1;
        t->unkE = left;
        if (left < 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (t->unkBD4 < ((GiantSpider *)t)->stopRange) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (steer_actor_6d_away_from_projected_alignment_surface_candidate(t) == 0) {
            if (D_24B128 > 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((GiantSpider *)t)->route) - t->rot[1], 0x16C);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->unkBD8, 0x16C);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Action 3, step 0. Flinches from a hit (motion 0xD). Then without health it goes down; with it, it attacks (action 2,
   step 1) one time in 3 when it stands on the floor, the target is ahead, and our machine runs its room, or picks its
   next action. */
void func_006AE5C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xD, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
            } else if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)
                       && t->unkBA3 == 0 && t->unkBD8 < 0x2000 && t->unkBD8 > -0x2000
                       && random_number(1) % 3 == 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 2, 1);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Action 4, step 2. Dies: plays motion 0x13, then stays in motion 0x15. From act[2] 5 it lies there at once. */
void func_006AEDB0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x13, 0.0f);
        D_0071A030[t->set].unk45 = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x15, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 4, step 5. Dies: plays motion 0x12, then stays in motion 0x14. From act[2] 5 it lies there at once. */
void func_006AF070(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x12, 0.0f);
        D_0071A030[t->set].unk45 = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x14, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}
