/* FILE 1 ONLY | game > player > npc_step_motion_eight_idle_f1.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_step.h"

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;

void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);

#define SET_NPC_WAY_F1(n, w) \
    do { \
        if (!((n)->status & 0x80000)) { \
            if ((n)->way != (w)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->wayStep[0] = 0; \
            } \
            (n)->way = (w); \
            (n)->visible = 1; \
        } \
    } while (0)

/* Starts movement way 8 with request 0x640 when the NPC's 0x114C flag is set, then returns to way 0 once done.
   File 1 only. */
void Npc_StepMotionEightIdle(Thing *t) {
    Npc *n = (Npc *)t;

    switch (n->scriptStep[2]) {
    case 0:
        if (n->unk_113D[0xF] != 0) {
            n->scriptStep[2] = 1;
            n->scriptRequest = 0x640;
            n->demoQueued = 1;
            n->scriptKind = 1;
            SET_NPC_WAY_F1(n, 8);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        } else {
            SET_NPC_WAY_F1(n, 0);
        }
        break;
    case 1:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            SET_NPC_WAY_F1(n, 0);
        }
        break;
    }
}
