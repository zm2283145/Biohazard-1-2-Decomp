// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_door_floor_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Where File 2's Thanatos finds his next door. */

#include "common.h"
#include "thanatos_door_floor_f2.h"

/* Whether his next door is on another floor of the room: 0 there is no way, 1 the same floor, 2 above, 3 below.
   File 2 only. */
s32 Thanatos_CompareDoorFloor(ActorF2 *o) {
    s16 i;
    s8 mine;
    s8 there;

    if ((u8)Enemy_IsRunHere() == 0) {
        return 0;
    }
    if (o->room == 0x56 || o->room == 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (o->unkC00[i] > 250) {
            return 0;
        }
    }
    if ((s8)Enemy_FindNextRouteDoorPose(o, &o->doorId, &o->standHeading, o->standPos) == 0) {
        return 0;
    }
    switch (o->room) {
    case 0x50:
    case 0x56:
        mine = Thanatos_GetRoomFloorBand(o->room, o->pos);
        there = Thanatos_GetRoomFloorBand(o->room, o->standPos);
        if (mine == -1 || there == -1) {
            return 0;
        }
        if (mine == there) {
            return 1;
        }
        if (mine < there) {
            return 2;
        }
        return mine > there ? 3 : 0;
    }
    return 1;
}
