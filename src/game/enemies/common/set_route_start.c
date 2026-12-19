/* BOTH GAMES | game > enemies > common > set_route_start.c */
/* Enemies: the frame step of enemies whose action is one of two functions, chosen by the action's parity. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    s16 v[4];
} Rot4;
extern void (*D_0023B018[2])(Thing *t);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);

/* Saves the actor's previous position and facing, runs the handler for its action (by parity), and builds its
   displacement.
   Both games. */
void Enemy_RunActionByParity(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    D_0023B018[t->act[0] & 1](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
}
