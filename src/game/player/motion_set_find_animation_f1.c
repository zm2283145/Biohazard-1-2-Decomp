// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > motion_set_find_animation_f1.c */
/* How File 1 finds the animation of a motion in a motion set. */

#include "common.h"

typedef struct {
    u8 first;           /* 0x00 */
    u8 count;           /* 0x01 */
    u16 unk2;
    u16 cell[2000];     /* 0x04 */
} MotionCells;

typedef struct {
    u8 pad0[2];
    u8 type;            /* 0x02 */
} ActorTypeView;

/* Returns the first nonzero animation entry of an actor's motion set for motion `id`, or the entry read last.
   File 1 only. */
u16 lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(ActorTypeView *o, MotionCells *set, u16 id) {
    u8 i;
    u16 v;

    switch (o->type) {
    case 0:
    case 1:
        if (set->count != 1 && set->first == 0) {
            for (i = 0; i < set->count; i++) {
                v = set->cell[i + set->cell[(id & 0x7FFF) + 2000]];
                if (v != 0) {
                    break;
                }
            }
        } else {
            v = set->cell[id / 100 * 200 + id % 100 * set->count - set->first];
        }
        break;
    default:
        for (i = 0; i < set->count; i++) {
            v = set->cell[i - set->first + (id / 100 * 200 + id % 100 * set->count)];
            if (v != 0) {
                break;
            }
        }
        break;
    }
    return v;
}
