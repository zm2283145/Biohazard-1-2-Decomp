// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > targeting_5_f2.c */
/* File 2 versions of shared functions whose File 2 code differs from File 1 in shape: motion event callbacks, the scene
   record dispatch, the floor height update, the 61c3e0 idle variant, the bank track setup and the health adjustment. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;          /* 0x4 */
} ThingMotion6;

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

extern ThingMotion6 *gEnemyMotionTables[];
void configure_actor_animation_track_candidate(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);

/* Sets up every animation layer that has no mark yet from the enemy type's motion record.
   File 2 only. */
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion, s32 blend, f32 start) {
    s16 i;
    s16 *frame;

    frame = &gEnemyMotionTables[t->kind][motion].frame;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            configure_actor_animation_track_candidate(t, (MotionSet *)t->anims, *frame, i, start, blend);
            t->layers[i].motion = *frame;
        }
    }
}
