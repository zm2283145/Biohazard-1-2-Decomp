// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > common_update_8_f2.c */
/* More File 2 versions of shared functions that differ from File 1 in shape: motion event schedules, action choices,
   the resource action block test, the room record pass and the child render work. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
s32 flGetHierarchySI(const f32 *pos, s8 group);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* Picks the route node the actor heads for, on the start (restart 0) or once it is within 50 of its route point, and
   tells the others about a new one unless unkB9C is 1.
   match: the route goes to the callee through an integer address; as a plain pointer it adds three instructions. */
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->unkB9A != 0) {
        g = -1;
    } else {
        g = group;
    }
    if (restart == 0) {
        t->unkC9B = flGetHierarchySI(t->pos, g);
        t->unkC9A = t->unkC9B;
        t->unkC9B = Nav_NeighbourToward((u8 *)((s32)t + 0xC60), t->pos, t->unkC9A, 0, g, t->rot[1]);
        if (t->unkC9B != 0xFF && t->unkB9C != 1) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
    } else {
        dx = FIELD(t, f32, 0xC60) - t->pos[0];
        dz = FIELD(t, f32, 0xC68) - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9A = t->unkC9B;
            t->unkC9B = Nav_NeighbourToward((u8 *)((s32)t + 0xC60), t->pos, t->unkC9A, 0, g, t->rot[1]);
            if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}
