/* BOTH GAMES | game > enemies > common > set_route_start.c */
/* GAME.BIN: the start of an enemy set's route through the rooms, and steps of several enemies. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    s16 v[4];
} Rot4;
extern void (*D_0023B018[2])(Thing *t);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);

/* Saves the actor's previous position and facing, runs the handler for its action (by parity), and builds its
   displacement. */
void tick_actor_parity_primary_dispatch(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    D_0023B018[t->act[0] & 1](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
}
