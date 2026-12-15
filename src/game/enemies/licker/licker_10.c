/* BOTH GAMES | game > enemies > licker > licker_10.c */
/* GAME.BIN: an enemy's wait in front of its target, and a stretched attack. */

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

extern f32 D_006F4DC8[][3];

void activate_actor_animation_track_banks(DrawObjFull *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(DrawObjFull *o, void *ptr);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
u8 tick_related_actor_blended_motion(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

/* An attack that reaches for the target: plays the motion chosen by its distance and stretches one bone by the scale at
   0xC40. */
void tick_scaled_target_action(DrawObjFull *o) {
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
        if (tick_actor_animation_tracks_candidate(o, D_006F4DC8[v->animSet][0]) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion(o, D_006F4DC8[v->animSet][0]) > 0) {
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
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}
