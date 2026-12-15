/* FILE 1 ONLY | game > enemies > leechman > leechman_7_f1.c */
/* Leechman (type 27). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "vu0.h"

extern DrawObjFull D_00476DD0[]; /* the players */
u16 random_number(s32 n);
extern s8 D_006FC010[]; /* per room: how many points it has for a leechman to come out at */
extern f32 *D_006FC040[]; /* and the points (3 floats each) */
extern ItemSlot D_003967D0[];
extern s8 D_0023BE14; /* how many players are in the game */

/* match: a macro, not a function: the original writes the search out in each case */
#define KEEP_NEAREST_POINT(from)                                                                                       \
    for (k = 0; k < D_006FC010[at]; k++) {                                                                           \
        f32 dist = flvecCalcDistance(from, points + k * 3);                                                            \
                                                                                                                       \
        if (dist < bestDist) {                                                                                         \
            bestDist = dist;                                                                                           \
            best = (u8)k;                                                                                              \
        }                                                                                                              \
    }

/* Picks the point of a room where a leechman comes out: the nearest to an item of kind 0x3200 (modes 0 and 1), to a
   player in danger (2) or to any player (3), or a random one for any other mode. Returns its number, or 0xFF when the
   room has none. */
u8 choose_room_position_candidate_nearest_resource_actor_or_random_candidate(s32 room, s8 mode) {
    u8 best = 0xFF;
    f32 bestDist = 10000;
    f32 *points;
    s32 at = (u8)room;
    s8 k;
    s32 i;
    ItemSlot *it;
    DrawObjFull *p;

    points = D_006FC040[at];
    if (points == NULL) {
        return 0xFF;
    }
    switch (mode) {
    case 0:
    case 1:
        for (it = D_003967D0, i = 0; i < 256; i++, it++) {
            if (it->active != 0 && it->owner == 0 && (it->flags & 1) && (u8)it->unk1 == (u8)room &&
                it->unk6 == 0x3200) {
                KEEP_NEAREST_POINT(it->pos);
            }
        }
        break;
    case 2:
        for (p = D_00476DD0, i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && p->unk1E2 == at && (p->unkBA0 & 2)) {
                KEEP_NEAREST_POINT(p->unk38);
            }
        }
        break;
    case 3:
        for (p = D_00476DD0, i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && p->unk1E2 == at) {
                KEEP_NEAREST_POINT(p->unk38);
            }
        }
        break;
    default:
        best = (random_number(1) % D_006FC010[at]) & 0xFF;
        break;
    }
    return best;
}
