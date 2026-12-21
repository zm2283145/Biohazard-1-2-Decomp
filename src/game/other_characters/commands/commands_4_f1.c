/* FILE 1 ONLY | game > other characters > commands > commands_4_f1.c */
/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"
extern Vec3 D_006FBB58;
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o);

typedef struct {
    u8 pad[CHR(0xFB7)];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} GoalView;
/* Walks the NPC to a fixed position and, once it is within 50 units, moves the room script on.
   File 1 only. */
void approach_scenario29_fixed_position(Thing *t) {
    GoalView *g = (GoalView *)t;
    Vec3 v;

    v = D_006FBB58;
    g->goal.x = v.x;
    g->goal.y = v.y;
    g->goal.z = v.z;
    Npc_WalkTo(t, &g->goal.x);
    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1;
    }
    if (50.0f <= Char_GetDistance(t, &g->goal.x)) {
        return;
    }
    advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
}
