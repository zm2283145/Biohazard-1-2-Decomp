/* BOTH GAMES | game > effects > effects_5.c */
/* Effects: the one on a floor of kind 0x81, and the heights kept for four enemies. */

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"

extern f32 D_0070E4C0[4];

Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(Thing *t, s32 kind, f32 *pos);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes effect kind on the floor under pos when that floor is of kind 0x81; scale (when given)
   becomes its velocity, with flag 4. */
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(u8 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = allocate_actor_owned_surface_effect_from_mode_table_candidate(NULL, kind, &p.x);
        if (scale != NULL) {
            *(Vec3 *)e->unkB4 = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Keeps the height of a thing of kind 0 to 3 in D_0070E4C0. */
void save_actor_height_in_four_slot_bookmark_candidate(Thing *t) {
    if (t->kind < 4) {
        D_0070E4C0[t->kind] = t->pos[1];
    }
}
