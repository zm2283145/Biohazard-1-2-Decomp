// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > other characters > commands > npc_model_0x67_phase.c */
/* The step counter and walk phase of NPC model 0x67's room script (npc_models_0x65_0x67.c). They share a file of
   their own because the original built them with another compiler (the line above). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 v[3];
} RouteSpot;

extern RouteSpot D_006FD8E0;    /* the fixed scenario position it walks to */
void Npc_WalkTo(Npc *n, f32 *to);
f32 Char_GetDistance(Npc *n, f32 *p);

RouteSpot D_006FD8E0 = {
    {8482.0f, 310.0f, 7535.0f},
};

/* Clears the NPC's scripted-action bytes 0, 2 and 3 and goes on to the next phase of its room script (n->phase).
   match: static above Npc67_WalkToSpot so the caller keeps its values out of v0 and fills the distance branch slot.
   Both games. */
static void Npc67_AdvancePhase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* Switches the character to motion `m` (unless its status forbids it), restarting the motion's steps when it changes. */
#define ROUTE_SET_MOTION(n, m) \
    do { \
        if (!((n)->status & VER(0x80000, 0x8000000))) { \
            if ((n)->way != (m)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->wayStep[0] = 0; \
            } \
            (n)->way = (m); \
            (n)->visible = 1; \
        } \
    } while (0)

/* Phase 1 of Npc67's room script: walks the character to a fixed position of the scenario; within 20 units it turns,
   starts motion 0xD and advances its scenario sequence.
   Both games. */
void Npc67_WalkToSpot(Npc *n) {
    RouteSpot goal = D_006FD8E0;

    n->scriptGoal[0] = goal.v[0];
    n->scriptGoal[1] = goal.v[1];
    n->scriptGoal[2] = goal.v[2];
    Npc_WalkTo(n, goal.v);
    ROUTE_SET_MOTION(n, 1);
    if (!(20.0f <= Char_GetDistance(n, n->scriptGoal))) {
        FIELD(n, u16, CHR_VER(0xFF4, 0x1014)) = 0x5780;
        n->scriptKind = 1;
        ROUTE_SET_MOTION(n, 0xD);
        Npc67_AdvancePhase(n);
    }
}
