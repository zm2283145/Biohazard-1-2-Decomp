/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_3_f1.c */
/* Mutant shark Neptune (type 26). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern DrawObjFull D_00476DD0[];
extern DrawObjFull *D_0023BFAC;
extern u32 D_00306500[];

s32 test_actor_action_code_byte54f_is_21(DrawObjFull *o);

/* Looks for a player that is not in action 21 to 24 and stands in the box x 1000 to 1200, z 5700 to 7800; binds the
   first one found as the actor's target and returns 1, else returns whether bit 5 of D_00306500 is set. */
s32 func_0069A7B0(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (test_actor_action_code_byte54f_is_21(o) == 0 && !(o->unk38[2] < 5700.0f) && o->unk38[2] <= 7800.0f &&
            !(o->unk38[0] <= 1000.0f) && o->unk38[0] < 1200.0f) {
            t->unkC26 = i;
            D_0023BFAC = o;
            t->target = o;
            return 1;
        }
    }
    return (D_00306500[0] & 0x20) != 0;
}

/* Sets the actor's height to minus 1280 when its mode byte is 99. */
void force_actor_6ce_height_minus_1280(Thing *t) {
    if (t->unkBA5 == 0x63) {
        t->pos[1] = -1280.0f;
    }
}
