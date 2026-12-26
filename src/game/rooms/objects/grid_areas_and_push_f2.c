// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_areas_and_push_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's areas of a room's placed things: made again where one stands, and who may push it. */

#include "common.h"
#include "grid_areas_and_push_f2.h"

/* Makes the areas of a placed thing again where it stands now: its own, its two sides' and the one on top.
   Runs when func_00688950 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Grid_RefreshAreas(PlacedAreas *s) {
    s32 c[4][2];
    s32 b[4][2];
    s32 y;
    s32 top;

    if (s == NULL || s->obj == NULL) {
        return;
    }
    y = s->obj->y;
    top = y + s->floor * 50 - 1;
    if (s->hasOwn > 0 && (s->sides & 0xF)) {
        RoomObj_GetAreaCorners(s, c);
        if (s->z0 != NULL) {
            Zone_Free(s->z0);
        }
        s->z0 = create_active_type81_proxy(s->obj, c, y, top);
    }
    if (s->hasSide > 0) {
        build_room_grid_object_pair_of_offset_quads_candidate(s, c, b);
        if (s->z1 != NULL) {
            Zone_Free(s->z1);
        }
        if (s->z2 != NULL) {
            Zone_Free(s->z2);
        }
        s->z1 = create_active_type82_proxy(s->obj, c, y, top, 0);
        s->z2 = create_active_type82_proxy(s->obj, b, y, top, 1);
        build_grid_object_quad(s, c);
        if (s->z3 != NULL) {
            Zone_Free(s->z3);
        }
        s->z3 = create_active_type83_proxy(s->obj, c, top, top + 50);
    }
}

/* Online: whether a player may push a placed thing from the side he faces, once enough players are at the same side,
   and notes him there.
   No caller found yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Grid_MayPushFromSide(u8 n, u16 yaw, u8 who) {
    PushedPiece *o;
    s8 ok = 0;
    u8 side;
    s32 i;
    s32 count;
    s32 all;
    if (is_session_submode_1_or_2() == 0) {
        return 0;
    }
    o = &gRoomObjects[n & 0x1F];
    if (o->used == 0) {
        return 0;
    }
    if (o->flags & 0x30) {
        return 0;
    }
    if (o->busy != 0) {
        return 0;
    }
    side = (1 << (((yaw + 0x2000) / 0x4000) & 3)) & o->sides;
    if (side != 0) {
        if ((o->side == 0) || (o->side == side)) {
            all = o->who | (1 << who);
            for (count = 0, i = 0; i < ((u32)D_0023BE14); i++) {
                if (all & (1 << i)) {
                    count++;
                }
            }

            if (count <= o->need) {
                ok = 1;
            }
        }
        if (ok == 1) {
            o->side = side;
            o->who |= (u8)(1 << who);
        }
    }
    return ok;
}
