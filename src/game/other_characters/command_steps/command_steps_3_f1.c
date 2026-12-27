/* FILE 1 ONLY | game > other characters > command steps > command_steps_3_f1.c */
/* GAME.BIN (File 1 only): actor state ticks and script operations, addresses 0x662xxx to 0x692xxx. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[0xABC];
    Vec3 saved;
    s32 savedYaw;
    u8 padAC8[CHR(0xFB7) - 0xAC8 - 4];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} GoalView;
extern u32 gEventFlags[];
void advance_demo_room_script_phase(Thing *t);
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, Thing *t);
s32 enqueue_sound_bank_load();

u8 D_0070C180[16] = {
    0x73, 0x32, 0x38, 0x5F, 0x64, 0x65, 0x6D, 0x6F, 0x31, 0, 0, 0, 0, 0, 0, 0,
};

/* Keeps the actor hidden until a global flag is set, then places it at its saved position, queues a request and
   moves the demo script on.
   File 1 only. */
void wait_global4_then_resolve_target_enqueue(Thing *t) {
    GoalView *g = (GoalView *)t;

    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
        if (g->mode != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 0;
        t->visible = 1;
    }
    if (gEventFlags[0] & 4) {
        t->visible = 0;
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(0, t);
        *(Vec3 *)t->pos = g->saved;
        t->rot[1] = g->savedYaw;
        enqueue_sound_bank_load(D_0070C180, 0xC);
        advance_demo_room_script_phase(t);
        return;
    }
    t->visible = 0;
}
