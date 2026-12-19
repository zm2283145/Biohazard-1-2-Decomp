// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_2_f1.c */
/* Mutant shark Neptune (type 26): starting its motions. */

#include "common.h"
#include "thing.h"

extern s16 D_0023BFB0; /* a shared loop counter */

void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);

/* Starts a motion. What is left of a loop over the motion layers does nothing.
   File 1 only. */
void set_actor_6ce_descriptor_after_track_count_scan_candidate(Thing *t, s32 motion, u32 blend, f32 start) {
    for (D_0023BFB0 = 0; D_0023BFB0 < t->anims->per; D_0023BFB0++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}
