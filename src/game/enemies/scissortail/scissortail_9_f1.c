/* FILE 1 ONLY | game > enemies > scissortail > scissortail_9_f1.c */
/* Scissortail (type 36). */

#include "common.h"
#include "thing.h"

extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_006F4DC0[][3];     /* [0] the speed of its motions */

/* The surface it clings to. */
typedef struct {
    u8 pad0[0xD00];
    f32 surfaceNormal[3];   /* 0xD00 */
    f32 surfacePoint[3];    /* 0xD0C */
    f32 alignment[4];       /* 0xD18: the quaternion that turns it to the surface */
} ClingView;

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Scissortail_ProbeNearestWall(void *t, f32 *normal, f32 *point);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *quat, f32 *normal, s32 mode);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
/* match: empty parameter list accepts Thing * while agreeing with player_3.c. */
void activate_actor_animation_track_banks();
s32 tick_actor_animation_tracks_candidate(void *t, f32 speed);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);

/* Moves it onto the surface found next to it, plays motion 8 for two seconds and then goes for a target or idles. */
void initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target(Thing *t) {
    ClingView *v = (ClingView *)t;

    t->unk54A |= 5;
    t->unkC94 |= 0x301;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        if (Scissortail_ProbeNearestWall(t, v->surfaceNormal, v->surfacePoint) != 0) {
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignment, v->surfaceNormal, (s8)t->unkBA3);
            func_003404F0(t->pos, v->surfacePoint, v->surfaceNormal);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        } else {
            t->unkBA3 = 0;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks(t);
        t->unkE = 120 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}
