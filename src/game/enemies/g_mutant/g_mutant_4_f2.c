/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_4_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

extern void *D_006F74F0[];
void clear_class_zero_actor_d2c_word_candidate(void *o);

extern void *D_24B17C;

/* Runs the handler for the actor's part type with code 0x1D and clears a value of the player. */
void func_00659BF0(Thing *t) {
    ((void (*)(Thing *, u8))D_006F74F0[t->parts[77]])(t, 0x1D);
    clear_class_zero_actor_d2c_word_candidate(D_24B17C);
}
