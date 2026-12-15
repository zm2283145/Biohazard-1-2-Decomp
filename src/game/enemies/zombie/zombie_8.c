// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > zombie > zombie_8.c */
/* The room's things: the enemies (and such) its enemy sets place, from the pool D_003FFCA0. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u16 v[4];
} IdList4;
extern IdList4 D_0023AE38;      /* ids to pick from, 0xFFFF ends them */
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);

/* NOT USED BY FILE 2: its own is in game/enemies/zombie/zombie_20_f2.c. */
/* One of D_0023AE38's ids that pass for t (choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate), less 100; 0 when none. */
s32 func_00679430(Thing *t) {
    IdList4 list = D_0023AE38;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}
