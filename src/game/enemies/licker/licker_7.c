/* BOTH GAMES | game > enemies > licker > licker_7.c */
/* GAME.BIN: the idle state of an enemy that looks around. */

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
    u8 alignMode;
} ModeView;

extern u8 D_0023BF7C;

void activate_actor_animation_track_banks(DrawObjFull *o);
void clear_actor_61c3e0_compact_tracking_history_fields(DrawObjFull *o);
u16 random_number(s32 n);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(DrawObjFull *o);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(DrawObjFull *o, s32 a);
s32 Thing_PickTarget(DrawObjFull *t, s32 range);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *t);
void tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate(DrawObjFull *o, s32 mode);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Idles for a number of motion cycles, starting a random look around every one to two seconds; goes for a target when
   one is near, else picks another idle when the cycles are over. */
void tick_idle_with_tracking(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch (((ModeView *)o)->alignMode) {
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
        clear_actor_61c3e0_compact_tracking_history_fields(o);
        o->unkC = (random_number(1) % 30 + 0x1E) / D_0023BF7C;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->unkE <= 0) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o, 2);
                clear_actor_61c3e0_compact_tracking_history_fields(o);
                break;
            }
            if (o->unkE == 1) {
                tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate(o, 2);
                o->unkC = 0x7FFF;
            }
        } else if (Thing_PickTarget(o, 0xFA) != 0) {
            select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(o);
            tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate(o, 2);
            break;
        }
        if (--o->unkC < 0) {
            o->unkC = (random_number(1) % 60 + 0x3C) / D_0023BF7C;
            tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate(o, 1);
        } else {
            tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate(o, 0);
        }
        break;
    case 10:
    case 11:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}
