/* BOTH GAMES | game > enemies > zombie > zombie_enter_down.c */
/* Zombie (type 1), both games: Zombie_EnterDown puts the zombie into its down action (action 4) at the step its kind
   and its health decide. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern EnemySet gEnemySets[];

/* File 2 has this function at 0x688010. */
#ifdef VERSION_F2
#define Enemy_HasNoHealthAndSetFlagged f2_func_00688010
#endif

s32 Enemy_HasNoHealthAndSetFlagged(Thing *t);

/* Puts the zombie into its down action (action 4) at the step its kind and whether it has health left decide.
   Both games. */
void Zombie_EnterDown(Thing *t) {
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
    if (t->posture == 1) {
        if (t->hp <= 0) {
            if (Enemy_HasNoHealthAndSetFlagged(t) != 0) {
                t->act[1] = 0xB;
                return;
            }
        }
        t->act[1] = 2;
        return;
    }
    if (t->hp <= 0 && gEnemySets[t->set].unk43[1] == 1) {
        t->act[1] = 0xA;
        return;
    }
    t->act[1] = 0;
}
