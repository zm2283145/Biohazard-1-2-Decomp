/* BOTH GAMES | game > enemies > licker > licker_crouch_wait.c */
/* Licker (type 0): action 1, the step in which it crouches and waits (Licker_CrouchWaitStep). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"

/* File 2 names this callee by its own address. */
#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#endif

/* The alignment mode of an enemy that clings to surfaces, which object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 posture;
} AlignView;

void activate_actor_animation_track_banks(DrawObjFull *o);
void Licker_ChooseNextAction(DrawObjFull *o);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *o, s32 motion,
                                                                                     f32 start);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Action 1, step 13 (File 2: step 10). Crouches (motion 4, or 5 on the ceiling; blended in after motion 0x21) until
   its wait ends, then picks the next action.
   Both games. */
void Licker_CrouchWaitStep(DrawObjFull *o) {
    AlignView *v = (AlignView *)o;
    f32 blend = 0.0f;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->motion == 0x21) {
            blend = 22.0f;
        }
        switch (v->posture) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 4, blend);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 5, blend);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        frames = o->timer1 - 1;
        o->timer1 = frames;
        if ((s16)frames < 0) {
            Licker_ChooseNextAction(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        o->act[2] = 1;
        switch (v->posture) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 4, 22.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 5, 22.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}
