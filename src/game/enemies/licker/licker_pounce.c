/* BOTH GAMES | game > enemies > licker > licker_pounce.c */
/* Licker (type 0): action 2, step 2, the pounce on its target (Licker_PounceStep). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "game.h"
#include "options.h"
#include "vu0.h"

#ifdef VERSION_F2
/* File 2's own versions of these. */
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define Thing_TakeCandidateTarget func_0057E600
#endif

/* The licker's flags, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x115];
    u8 unk115;               /* 0x115 (flags) */
} Licker;

/* The bones of a model that object.h and model.h do not name yet. */
typedef struct {
    u8 unk0[0x870];
    Mat44 *unk870;
    u8 unk874[0x890 - 0x874];
    Mat44 *unk890;
} ModelBones;

extern f32 gEnemySpeedsColumn2[][3];
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion,
                                                                                     f32 start);
s32 Thing_TakeCandidateTarget(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

/* match: built as -O4,s, like its neighbours in File 1's licker_steps_f1.c */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
/* Action 2, step 2. Pounces on its target with motion 0x1C, stretched or shortened to reach the target's height.
   When it gets hold of a player or partner it goes to step 3, otherwise it crouches (action 1, step 13; step 10 in
   File 2). File 2 also sets enemy flag 0x2000 when it takes the target.
   Both games. */
void Licker_PounceStep(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    f32 factor;
    f32 height;
    Mat44 *bone;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1C, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkC40 = (50.0f + (t->pos[1] - 69.0f - ((ModelBones *)target->model)->unk870->m[3][1])) / 95.0f;
        licker->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 7, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            licker->unk115 |= 1;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, VER(0xD, 0xA));
            t->act[2] = 2;
        } else if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(t) != 0) {
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000;
#endif
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 2, 3);
        }
        if (t->unkC40 != 1.0f) {
            bone = ((ModelBones *)t->model)->unk890;
            height = t->layers[0].frame;
            if (height <= 36.0f) {
                factor = 1.0f + (t->unkC40 - 1.0f) / 36.0f * height;
            } else {
                factor = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (height - 36.0f);
            }
            flmatScaleFactor33(bone + 1, 1.0f, 1.0f, factor);
        }
        break;
    case 12:
    case 13:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
#pragma pop
