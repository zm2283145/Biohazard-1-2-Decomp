/* FILE 1 ONLY | game > other characters > commands > npc_step_room2route_f1.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "npc_script_f1.h"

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

typedef struct {
    RouteSpot spot[2];
} RouteWaypoints;

extern RouteWaypoints D_006FBB30;   /* the route's two waypoints */
extern RouteSpot D_006FBB48;        /* where the route starts */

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

/* Runs a six-stage route: it appears at the start, walks to each of two waypoints (the next stage begins within 50 units
   of the point), then turns, ends the walk motion and finally stands.
   File 1 only. */
void Npc_StepRoom2Route(RouteNpc *n) {
    RouteWaypoints waypoints = D_006FBB30;
    RouteSpot start = D_006FBB48;

    switch (n->stage) {
    case 0:
        ROUTE_SET_MOTION(n, 1);
        n->stage++;
        *(RouteSpot *)n->pos = start;
        n->yaw = -0x4000;
        break;
    case 1:
    case 2:
        n->target[0] = waypoints.spot[n->stage - 1].v[0];
        n->target[1] = waypoints.spot[n->stage - 1].v[1];
        n->target[2] = waypoints.spot[n->stage - 1].v[2];
        Npc_WalkTo((Npc *)n, waypoints.spot[n->stage - 1].v);
        ROUTE_SET_MOTION(n, 1);
        if (50.0f > Char_GetDistance((DrawObjFull *)n, n->target)) {
            n->stage++;
        }
        break;
    case 3:
        n->unkFF4 = 0x8000;
        n->unkFCC = 1;
        n->stage++;
        ROUTE_SET_MOTION(n, 0xD);
        break;
    case 4:
        if (n->unkFCC == 0) {
            ROUTE_SET_MOTION(n, 0);
            n->stage++;
        }
        break;
    case 5:
        break;
    }
}
