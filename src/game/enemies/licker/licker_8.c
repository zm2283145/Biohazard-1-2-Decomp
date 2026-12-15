/* BOTH GAMES | game > enemies > licker > licker_8.c */
/* GAME.BIN: two enemy motions, and how the buttons steer a character in special phases. */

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
    u8 alignMode;
} AlignView;

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *o);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *o, s32 motion,
                                                                                     f32 start);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Plays motion 4 (5 in alignment mode 2), blended in when it comes from motion 0x21, until its wait ends, then picks
   the next action; phase 2 restarts the motion and phase 10 goes back to the start. */
void tick_hit_reaction_start(DrawObjFull *o) {
    AlignView *v = (AlignView *)o;
    f32 blend = 0.0f;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk520 == 0x21) {
            blend = 22.0f;
        }
        switch (v->alignMode) {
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
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        o->act[2] = 1;
        switch (v->alignMode) {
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
