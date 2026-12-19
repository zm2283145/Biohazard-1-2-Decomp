/* BOTH GAMES | game > effects > effect_on_floor_81_and_heights.c */
/* Effects: the one on a floor of kind 0x81, and the heights kept for four enemies. */

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"

extern f32 D_0070E4C0[4];

Obj250L *Effect_SpawnSurfaceEffect(Thing *t, s32 kind, f32 *pos);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes effect kind on the floor under pos when that floor is of kind 0x81; scale (when given)
   becomes its velocity, with flag 4.
   File 1 only. */
void Effect_SpawnSurfaceEffectOnFloor(u8 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &p.x);
        /* @bug: the spawn returns NULL when the effect pool is full; the write below has no test. */
        if (scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Keeps the height of a thing of kind 0 to 3 in the table of recorded heights.
   Both games. */
void Effect_RecordHeight(Thing *t) {
    if (t->kind < 4) {
        D_0070E4C0[t->kind] = t->pos[1];
    }
}
