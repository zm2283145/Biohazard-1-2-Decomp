// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > motion_set_find_animation_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 finds the animation of a motion. */

#include "common.h"
#include "motion_set_find_animation_f2.h"
#include "enums/actor_type.h"

/* Which animation of a set belongs to motion `id`: the first that is there of the ones it has.
   File 2 only. */
u16 MotionSet_FindMotion(ActorF2 *o, MotionCells *set, u16 id) {
    u8 i;
    u16 v;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (set->count != 1 && set->first == 0) {
            for (i = 0; i < set->count; i++) {
                v = set->cell[i + (set->cell[(id & 0x7FFF) + 2000] & 0x7FFF)];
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
