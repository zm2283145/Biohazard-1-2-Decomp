/* BOTH GAMES | game > enemies > licker > licker_reach_for_target.c */
/* Licker (type 0): action 2, the step in which it reaches for its target (Licker_ReachForTargetStep). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"

#ifdef VERSION_F2
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[VER(0xBA1, 0xBB9) - 0x116];
    u8 animSet;
    u8 padBA2[VER(0xC40, 0xC5C) - VER(0xBA2, 0xBBA)];
    f32 scale;
} ScaledView;

/* The members of an actor's model that object.h does not name yet: two bone matrices inside it. */
typedef struct {
    u8 pad0[0x82C];
    u8 *unk82C;
    u8 pad830[0x890 - 0x830];
    Mat44 *unk890;
} ModelBones;

void activate_actor_animation_track_banks(DrawObjFull *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void Licker_LeaveRestingPoseStep(DrawObjFull *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

extern f32 gEnemySpeedsColumn2[][3];
void prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(DrawObjFull *o, void *ptr);
u8 Licker_TickBlendedMotion(DrawObjFull *o, f32 speed);
/* Action 2, step 1. Reaches for its target: starts a motion chosen by the distance to the target, stretches one
   bone of its model by the scale it works out, and goes back to action 1 when the motion ends.
   Both games. */
void Licker_ReachForTargetStep(DrawObjFull *o) {
    ScaledView *v = (ScaledView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;

    if (target == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(
            o, ((ModelBones *)target->model)->unk82C + 0x30);
        activate_actor_animation_track_banks(o);
        v->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 6, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn2[v->animSet][0]) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 2:
        if (Licker_TickBlendedMotion(o, gEnemySpeedsColumn2[v->animSet][0]) > 0) {
            v->unk115 |= 1;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 12:
    case 13:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
