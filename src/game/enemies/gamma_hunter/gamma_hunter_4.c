/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_4.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define D_00343030 func_00343030
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif
extern u8 D_0023BF7C;
extern u8 D_00341EB0[];
extern u8 D_00343030[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
void activate_actor_animation_track_banks(DrawObjFull *o);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(DrawObjFull *o, s32 motion,
                                                                                    f32 start);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(DrawObjFull *o, s32 a, s32 b);

/* Picks the motion descriptor an actor restarts with: in its action 4 by the sub-action (0x2C, 0x2F or 0x32; any
   other by the flag at 0x188), otherwise 3 or 0 by the same flag; then switches the track banks on. */
void select_actor_resume_motion(DrawObjFull *o) {
    if (o->act[0] == 4) {
        switch (o->act[1]) {
        case 0:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2C, 0.0f, 0.0f);
            break;
        case 3:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2F, 0.0f, 0.0f);
            break;
        case 6:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x32, 0.0f, 0.0f);
            break;
        default:
            if (o->unk188 != 0) {
                configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x32, 0.0f, 0.0f);
            } else {
                configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2C, 0.0f, 0.0f);
            }
            break;
        }
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->unk188 != 0) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 3, 0.0f, 0.0f);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(o);
}

/* A family actor turning toward its target: it starts the side-step motion (7 to 10, by byte 0x188 and the side the
   target is on) and turns by at most 163 or 182 per 60th of a second until its wait ends or the target is within
   0x800 (11 degrees) of its heading, then returns to action 1 with the substate in act[3]. */
void tick_family_side_step_turn(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk188 != 0) {
            if (((Thing *)o)->unkBD8 < 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 9, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0xA, 0.0f);
            }
            ((Thing *)o)->unk9A = D_0023BF7C * 0xB6;
        } else {
            if (((Thing *)o)->unkBD8 < 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 7, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 8, 0.0f);
            }
            ((Thing *)o)->unk9A = D_0023BF7C * 0xA3;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->unkE < 0 || (((Thing *)o)->unkBD8 < 0x800 && ((Thing *)o)->unkBD8 > -0x800)) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, o->act[3]);
        } else {
            o->unk92 += S16_ClampAbs(((Thing *)o)->unkBD8, ((Thing *)o)->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
