/* FILE 1 ONLY | game > other characters > commands > npc_model_0x67_walk_f1.c */
/* A draft of Npc67_WalkToSpot (File 1), the walk phase of NPC model 0x67's room script (npc_models_0x65_0x67.c). It
   is under NON_MATCHING with the line on what differs; the original assembly still builds. */

#include "common.h"
#include "ver.h"
#include "savedtarget.h"
#include "object.h"
#include "gamedecl.h"

/* A non-player character walking a fixed route, as its route task sees it. */
typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[CHR(0xBA0) - CHR(0x94)];
    s32 flags;              /* 0xBA0: bit 19 keeps it from changing motion */
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 motion;              /* 0xFB7 */
    u8 unkFB8;              /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 unkFCC;              /* 0xFCC */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 stage;               /* 0xFD2: which part of the route it is on */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 unkFF4;             /* 0xFF4 */
    u8 padFF6[0x1124 - 0xFF6];
    f32 target[3];          /* 0x1124: the point it walks to */
} RouteNpc;

typedef struct {
    f32 v[3];
} RouteSpot;
void Npc_WalkTo(RouteNpc *n, f32 *to);
f32 Char_GetDistance(RouteNpc *n, f32 *p);

/* Switches the character to motion `m` (unless its flags forbid it), restarting the motion's steps when it changes. */
#define ROUTE_SET_MOTION(n, m) \
    do { \
        if (!((n)->flags & 0x80000)) { \
            if ((n)->motion != (m)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->unkFB8 = 0; \
            } \
            (n)->motion = (m); \
            (n)->visible = 1; \
        } \
    } while (0)

extern RouteSpot D_006FD8E0;    /* the fixed scenario position it walks to */
void Npc67_AdvancePhase(RouteNpc *n);
/* Walks the character to a fixed position of the scenario; within 20 units it turns, starts motion 0xD and advances its
   scenario sequence.
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 18 words off, confidence high: asm read in full; 71 against 70 instructions, the original keeps the character in a saved register across the motion switch; next: write the motion switch as a static function shared with 0x690380 */
void Npc67_WalkToSpot(RouteNpc *n) {
    RouteSpot goal = D_006FD8E0;

    n->target[0] = goal.v[0];
    n->target[1] = goal.v[1];
    n->target[2] = goal.v[2];
    Npc_WalkTo(n, goal.v);
    ROUTE_SET_MOTION(n, 1);
    if (!(20.0f <= Char_GetDistance(n, n->target))) {
        n->unkFF4 = 0x5780;
        n->unkFCC = 1;
        ROUTE_SET_MOTION(n, 0xD);
        Npc67_AdvancePhase(n);
    }
}
#endif
