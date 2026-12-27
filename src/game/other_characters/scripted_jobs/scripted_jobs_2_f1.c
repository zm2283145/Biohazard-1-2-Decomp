/* FILE 1 ONLY | game > other characters > scripted jobs > scripted_jobs_2_f1.c */
/* GAME.BIN (File 1 only): small functions of the actors, rooms and scripts. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"

f32 Char_GetDistance(u8 *o, f32 *pos);

extern u32 gEventFlags[];

s32 test_near_script_position(void *o);

/* Tells whether the actor is within 20 units of its script goal (0x1124).
   File 1 only. */
s32 test_actor_within_20_of_script_position_1124_candidate(u8 *o) {
    return Char_GetDistance(o, (f32 *)(o + CHR(0x1124))) < 20.0f;
}

/* Tells whether the actor has reached its script position or global flag 0x20000 is set.
   File 1 only. */
s32 test_script_position_or_global_flag20000_candidate(void *o) {
    if (test_near_script_position(o)) {
        return 1;
    }
    return (gEventFlags[0] & 0x20000) != 0;
}
