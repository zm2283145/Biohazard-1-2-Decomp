/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_6.c */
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
extern f32 D_006F4DC0[][3];
extern u8 D_00341EB0[];
extern u8 D_00343030[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(DrawObjFull *o);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(DrawObjFull *o);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(DrawObjFull *o);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);

/* A variant F actor turning on the spot: it starts the left or right turn motion (by act[3]) and turns 364 (2
   degrees) per 60th of a second until its wait runs out, then picks its next state; when it finds a target it reacts
   to that one instead. */
void tick_variant_f_turn_wait(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            ((Thing *)o)->unk9A = D_0023BF7C * 0x16C;
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 4, 0.0f);
        } else {
            ((Thing *)o)->unk9A = D_0023BF7C * -0x16C;
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 3, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += ((Thing *)o)->unk9A;
        if (--o->unkE < 0) {
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o) != 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[*((u8 *)&o->unkBA0 + 1)][0]);
        break;
    }
}
