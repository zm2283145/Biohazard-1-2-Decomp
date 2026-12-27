// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > other characters > commands > commands.c */
/* The room's things: the enemies (and such) its enemy sets place, from the pool gEnemyPool. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

/* Clears o's unkFD0, unkFD2 and unkFD3 and counts unk1150 up.
   Both games. */
static void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o) {
    FIELD(o, u8, CHR_VER(0xFD0, 0xFEC)) = 0;
    FIELD(o, s32, CHR_VER(0x1150, 0x1168))++;
    FIELD(o, u8, CHR_VER(0xFD2, 0xFEE)) = 0;
    FIELD(o, u8, CHR_VER(0xFD3, 0xFEF)) = 0;
}

typedef struct {
    u8 pad[CHR_VER(0xFD2, 0xFEE)];
    u8 phase;           /* 0 and 1 are handled here */
} ScenView;

/* match: unkFB7 is read through FIELD and cleared through an integer address; the phase as a view member. */
/* Phase 0 of the scenario 29 actor: when unkBA0 does not say otherwise, drops what it held (its action, unkFB7 and
   unkFB8) and shows it; then, as phase 1, advances the room route script.
   Both games. */
void initialize_idle_and_immediately_advance_scenario29_phase_candidate(Thing *t) {
    ScenView *v = (ScenView *)t;
    switch (FIELD(t, u8, CHR_VER(0xFD2, 0xFEE))) {
    case 0:
        if (!(FIELD(t, u32, CHR_VER(0xBA0, 0xBB8)) & VER(0x80000, 0x8000000))) {
            if (FIELD(t, u8, CHR_VER(0xFB7, 0xFD3)) != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                FIELD(t, u8, CHR_VER(0xFB8, 0xFD4)) = 0;
            }
            *(u8 *)((s32)t + CHR_VER(0xFB7, 0xFD3)) = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        return;
    }
}
