/* BOTH GAMES | game > enemies > zombie > zombie_9.c */
/* GAME.BIN: how an enemy enters its action 4. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern EnemySet D_0071A030[];

/* File 2 has this function at 0x688010. */
#ifdef VERSION_F2
#define test_actor_nonpositive_health_and_roster_status_one_candidate f2_func_00688010
#endif

s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);

/* Puts the actor in action 4: the substate follows from its bytes 0x4 and 0xBA3 and whether it has health left. */
void enter_actor_primary_four_response(Thing *t) {
    u8 kind;

    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    kind = t->unk4;
    if (kind == 6) {
        t->act[1] = 8;
        return;
    }
    if (kind == 9) {
        t->act[1] = 9;
        return;
    }
    if (t->unkBA3 == 1) {
        if (t->hp <= 0) {
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                t->act[1] = 0xB;
                return;
            }
        }
        t->act[1] = 2;
        return;
    }
    if (t->hp <= 0 && D_0071A030[t->set].unk43[1] == 1) {
        t->act[1] = 0xA;
        return;
    }
    t->act[1] = 0;
}
