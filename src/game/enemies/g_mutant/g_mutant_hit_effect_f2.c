/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_hit_effect_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "g_mutant.h"

extern void *gHitEffects[];
void clear_class_zero_actor_d2c_word_candidate(void *o);

extern void *D_24B17C;

/* The G-Mutant, File 2: its own version of the function that runs the effect of the hit it took and resets the record
   the attacker keeps for the hit (File 1's also calls the empty effect_family_noop).
   File 2 only. */
void GMutant_RunHitEffect(Thing *t) {
    ((void (*)(Thing *, u8))gHitEffects[t->parts[77]])(t, 0x1D);
    clear_class_zero_actor_d2c_word_candidate(D_24B17C);
}
