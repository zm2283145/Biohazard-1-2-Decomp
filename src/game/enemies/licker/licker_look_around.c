/* BOTH GAMES | game > enemies > licker > licker_look_around.c */
/* Licker (type 0): action 1, the idle step in which it looks around (Licker_LookAroundStep). */

#include "common.h"
#include "ver.h"
#include "object.h"

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#endif

/* The member of an actor that object.h does not name yet: the alignment mode at 0xBA3. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 posture;
} ModeView;

extern u8 gFrameStep;

void activate_actor_animation_track_banks(DrawObjFull *o);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
void Licker_PickIdleStep(DrawObjFull *o, s32 a);
s32 Thing_PickTarget(DrawObjFull *t, s32 range);
void Licker_LeaveRestingPoseStep(DrawObjFull *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Licker_ClearLookHistory(DrawObjFull *o);
u16 random_number(s32 n);
void Licker_ReactToTarget(DrawObjFull *o);
void Licker_StepRandomHeadTrack(DrawObjFull *o, s32 mode);

/* Action 1, step 2. Idles for a number of motion cycles, starting a random look around every one to two seconds;
   goes for a target when one comes near, else picks another idle when the cycles are over.
   Both games. */
void Licker_LookAroundStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch (((ModeView *)o)->posture) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 2, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 2, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 3, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        Licker_ClearLookHistory(o);
        o->timer0 = (random_number(1) % 30 + 0x1E) / gFrameStep;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->timer1 <= 0) {
                Licker_PickIdleStep(o, 2);
                Licker_ClearLookHistory(o);
                break;
            }
            if (o->timer1 == 1) {
                Licker_StepRandomHeadTrack(o, 2);
                o->timer0 = 0x7FFF;
            }
        } else if (Thing_PickTarget(o, 0xFA) != 0) {
            Licker_ReactToTarget(o);
            Licker_StepRandomHeadTrack(o, 2);
            break;
        }
        if (--o->timer0 < 0) {
            o->timer0 = (random_number(1) % 60 + 0x3C) / gFrameStep;
            Licker_StepRandomHeadTrack(o, 1);
        } else {
            Licker_StepRandomHeadTrack(o, 0);
        }
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
