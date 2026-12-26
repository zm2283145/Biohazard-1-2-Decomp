// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_pick_node_f2.c */
#define UPSTREAM_F2_PORT 1
/* Where Thanatos goes next in the rooms with several floors. */

#include "common.h"
#include "thanatos_pick_node_f2.h"

/* Picks the nav node Thanatos goes to in rooms 4, 0x50 and 0x56, by the floor it is on, once its wait is over. Returns
   1 when there is one.
   Runs when Thanatos_StepGoAfterTarget, Thanatos_StepRunAfterTarget, Thanatos_StepStand and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Thanatos_PickRoomNode(ActorF2 *o) {
    s8 band;
    s32 floor;
    s8 node;

    if ((u8)Enemy_IsRunHere(o) == 0) {
        return 0;
    }
    if (o->unkD68 < 300 / gFrameStep) {
        return 0;
    }
    band = Thanatos_GetRoomFloorBand(o->room, o->pos);
    switch (o->room) {
    case 4:
    case 0x50:
        floor = band;
        if (floor == -1) {
            o->unkD68 -= (s16)(60 / gFrameStep);
            return 0;
        }
        node = flGetHierarchySI(o->pos, floor + 3);
        if (node == -1) {
            o->unkD68 -= (s16)(60 / gFrameStep);
            return 0;
        }
        if ((s8)(floor + 3) == 3 && (s8)Thanatos_GetRoomFloorBand(D_0023BFF4->room, D_0023BFF4->pos) == 1) {
            node = 0x16;
        }
        o->unkCB7 = node;
        o->unkD88 = node;
        Nav_GetNodePos((f32 *)&o->unkD2C, o->unkCB7);
        o->unkD64 = D_0074C9BC[o->unkCB7];
        return 1;
    case 0x56:
        if (band == -1) {
            o->unkD68 -= (s16)(60 / gFrameStep);
            return 0;
        }
        node = flGetHierarchySI(o->pos, band);
        if (node == -1) {
            o->unkD68 -= (s16)(60 / gFrameStep);
            return 0;
        }
        o->unkCB7 = node;
        o->unkD88 = node;
        Nav_GetNodePos((f32 *)&o->unkD2C, o->unkCB7);
        o->unkD64 = D_24A310[o->unkCB7];
        return 1;
    default:
        return 0;
    }
}
