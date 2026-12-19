// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_3_f1.c */
/* The giant caterpillar (enemy type 10): starting a motion. */

#include "common.h"
#include "thing.h"

extern s16 D_0023BE70;          /* (a shared loop counter) */
void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
    u32 blend, f32 start);

/* Starts motion from frame start, with a blend of that many frames. The empty loop only leaves the number of motion
   layers in D_0023BE70.
   File 1 only. */
void Caterpillar_SetMotion(Thing *t, s32 motion, f32 start, f32 blend) {
    for (D_0023BE70 = 0; D_0023BE70 < t->anims->per; D_0023BE70++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}
