// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_get_pos_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* File 2's place of a thing on the room's grid (File 1's is in objects_f1.c). */

#include "common.h"
#include "grid_get_pos_f2.h"

/* Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on what it takes up.
   File 2 only. */
/* match: static, so that Grid_SetClimbStart knows which registers it uses. */
static void Grid_GetPos(f32 *out, RoomExtraSlot *s) {
    if (s == NULL || s->used == 0) {
        return;
    }
    if (out == NULL) {
        return;
    }
    *(Vec3 *)out = gRoomGrid;
    out[0] += 50.0f * s->x;
    out[2] += 50.0f * s->y;
    out[0] += 0.5f * (50.0f * s->w);
    out[2] += 0.5f * (50.0f * s->h);
}

/* Sets where a character has to stand to climb onto an object: before its side, not too near a corner.
   File 2 only. */
void Grid_SetClimbStart(ActorF2 *o, u8 slot) {
    Vec3 at;
    f32 w;
    f32 h;
    f32 low;
    f32 high;
    RoomExtraSlot *r = &gRoomObjects[slot & 0x1F];

    if (r == NULL || r->used == 0) {
        return;
    }
    Grid_GetPos(&at.x, r);
    w = 0.5f * (50.0f * r->w);
    h = 0.5f * (50.0f * r->h);
    switch ((u8)(1 << ((((u16)o->rot[1] + 0x2000) / 0x4000) & 3))) {
    case 2:
        o->standPos[0] = at.x - (50.0f + w);
        low = 20.0f + (at.z - h);
        high = (at.z + h) - 20.0f;
        if (o->pos[2] < low) {
            o->standPos[2] = low;
        }
        if (o->pos[2] > high) {
            o->standPos[2] = high;
        }
        o->standHeading = 0x4000;
        break;
    case 8:
        o->standPos[0] = at.x + (50.0f + w);
        low = 20.0f + (at.z - h);
        high = (at.z + h) - 20.0f;
        if (o->pos[2] < low) {
            o->standPos[2] = low;
        }
        if (o->pos[2] > high) {
            o->standPos[2] = high;
        }
        o->standHeading = 0xC000;
        break;
    case 1:
        o->standPos[2] = at.z - (50.0f + h);
        low = 20.0f + (at.x - w);
        high = (at.x + w) - 20.0f;
        if (o->pos[0] < low) {
            o->standPos[0] = low;
        }
        if (o->pos[0] > high) {
            o->standPos[0] = high;
        }
        o->standHeading = 0;
        break;
    case 4:
        o->standPos[2] = at.z + (50.0f + h);
        low = 20.0f + (at.x - w);
        high = (at.x + w) - 20.0f;
        if (o->pos[0] < low) {
            o->standPos[0] = low;
        }
        if (o->pos[0] > high) {
            o->standPos[0] = high;
        }
        o->standHeading = 0x8000;
        break;
    }
}
