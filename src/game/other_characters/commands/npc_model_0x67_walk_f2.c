/* FILE 2 ONLY | game > other characters > commands > npc_model_0x67_walk_f2.c */
/* A draft of Npc67_WalkToSpot (File 2), the walk phase of NPC model 0x67's room script (npc_models_0x65_0x67.c):
   readable C that does what the original does but is not byte-identical. Build with -DNON_MATCHING to compile it; the
   matching build ignores it. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#ifdef NON_MATCHING

/* Marks the actor as resting in the given mode: its action bytes are cleared when the mode changes.
   File 2 only. */
static void set_resting_mode(ActorSaved *a, u8 mode) {
    if (a->unkFD3 != mode) {
        a->act[0] = 0;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unkFD4 = 0;
    }
    a->unkFD3 = mode;
    a->visible = 1;
}

extern f32 D_006FD8E0[3];
void Npc_WalkTo(ActorSaved *a, f32 *to);
f32 Char_GetDistance(ActorSaved *a, f32 *pos);
void Npc67_AdvancePhase(ActorSaved *a);

/* Draft (59 against 70 instructions): the original copies the target vector with an 8-byte move and a word; a local
   array copied to the actor first would do the same.
   Walks the actor towards a fixed scenario position; within 20 units of it, sets its facing and rest mode 13 and goes to the next step of the scenario sequence.
   File 2 only. */
void Npc67_WalkToSpot(ActorSaved *a) {
    f32 target[3];

    target[0] = D_006FD8E0[0];
    target[1] = D_006FD8E0[1];
    target[2] = D_006FD8E0[2];
    a->goalPos[0] = target[0];
    a->goalPos[1] = target[1];
    a->goalPos[2] = target[2];
    Npc_WalkTo(a, target);
    if (!(a->flags & 0x08000000)) {
        set_resting_mode(a, 1);
    }
    if (Char_GetDistance(a, a->goalPos) < 20.0f) {
        a->restoreYaw = 0x5780;
        a->unkFE8 = 1;
        if (!(a->flags & 0x08000000)) {
            set_resting_mode(a, 0xD);
        }
        Npc67_AdvancePhase(a);
    }
}
#endif
