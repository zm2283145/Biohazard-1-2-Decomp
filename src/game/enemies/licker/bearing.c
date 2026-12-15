/* BOTH GAMES | game > enemies > licker > bearing.c */
/* Licker. Select a motion by the bearing to the target. */

#include "common.h"
#include "enemy.h"
#include "ver.h"

#ifdef VERSION_F2
#define pick_response_action func_005FC400
#define func_005F0900 func_005FCB30
#else
s32 start_room23_mask_action(Enemy *o);
#endif
s32 pick_response_action(Enemy *o);
void func_005F0900(Enemy *o);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Enemy *o);

/* Turn for a target far to the side. Steps 10 and 12 switch between walking and running. */
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Enemy *o) {
    s8 pick;

#ifndef VERSION_F2
    if (start_room23_mask_action(o) != 0) {
        return;
    }
#endif
    o->unkBE8[0] = o->act[0];
    o->unkBE8[1] = o->act[1];
    if (o->unkBF8[(u8)o->unkC25][o->unkC26] < 250) {
        select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o);
        return;
    }
    pick = pick_response_action(o);
    if (pick < 0) {
        return;
    }
    if (o->act[0] == 1 && (pick == 1 || pick == 3) && (o->unkBD8 < -0x800 || o->unkBD8 > 0x800)) {
        o->act[3] = o->act[1];
        o->act[1] = 4;
    }
    if (o->act[0] == 1 && o->act[1] != 2 && o->act[1] != VER(13, 10) && (o->unk520 == 4 || o->unk520 == 5)) {
        o->act[2] = 10;
    } else if (o->act[0] == 2 && (o->act[1] == 1 || o->act[1] == 2) && o->unk520 != 4 && o->unk520 != 5) {
        o->act[2] = 12;
    }
    func_005F0900(o);
    o->unkC36 = 7;
}
