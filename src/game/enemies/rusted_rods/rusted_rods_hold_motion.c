/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_hold_motion.c */
/* Cluster of rusted steel rods (type 56): the step that plays the rods' motion while the thing that spawned them is
   shown. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed gEnemySpeeds[];
extern s8 *D_0023BE58;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(void *t, s16 motion, u32 blend,
                                                                                         f32 start);

/* While the thing that spawned the rods is shown, plays motion 2 at its speed; otherwise hides the rods and starts
   action 5.
   Both games. */
void RustedRods_PlayHoldMotionStep(Thing *t) {
    if (D_0023BE58[1] == 0) {
        t->act[0] = 5;
        t->visible = 0;
    } else {
        /* match: a switch with a default gives the original's beq / b layout for the step test */
        switch (t->act[1]) {
        case 0:
            t->act[1]++;
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, 2, 0, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        default:
            tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
            break;
        }
    }
}
