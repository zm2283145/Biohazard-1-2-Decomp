// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > other characters > commands > npc_model_0x67_phase.c */
/* The step counter of NPC model 0x67's room script (npc_models_0x65_0x67.c). It has a file of its own because the
   original was built with another compiler (the line above), so it cannot share a file with the code next to it. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

/* Clears the NPC's scripted-action bytes 0, 2 and 3 and goes on to the next phase of its room script (n->phase).
   Both games. */
void Npc67_AdvancePhase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}
