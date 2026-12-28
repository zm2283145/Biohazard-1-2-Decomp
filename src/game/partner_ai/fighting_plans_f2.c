/* FILE 2 ONLY | game > partner ai > fighting_plans_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: whether it changed enemy, and places to fight from. */
#include "partner_ai_file2.h"

typedef struct {
    f32 x, y, z;
} Point3;

extern u8 gEnemyPool[][0xDB0];
extern Zone *gZoneList;        /* the room's zones */

/* Flags the partner (unk1048 & 2) when its watched character isn't the enemy unk106E names.
   File 2 only. */
void mark_partner_watching_other(DrawObjFull *o) {
    if ((u8)o->dangerEnemy == 0xFF) {
        o->aiFlags |= 2;
    } else if (gEnemyPool[(u8)o->dangerEnemy] != (u8 *)o->watched) {
        o->aiFlags |= 2;
    }
}

/* Without a target (0x106E) and with find_nearest_kind7_zone at its place: half the time.
   File 2 only. */
s32 func_007E3A20(DrawObjFull *o) {
    f32 p[4];

    *(Point3 *)p = *(Point3 *)o->pos;
    if (FIELD(o, u16, 0x106E) != 0) {    /* (File 2; object.h has no field there) */
        return 0;
    }
    if (find_nearest_kind7_zone(p) == NULL) {
        return 0;
    }
    return random_number(1) % 100 < 50;
}

/* Whether height y is within zone z (200 under it at most).
   File 2 only. */
static inline s32 ZoneAtHeight(Zone *z, f32 y) {
    s32 r = 0;

    if (z->top > y) {
        if (z->top <= 200.0f + y) {
            r = 1;
        }
    } else if (z->top < y) {
        if (!(z->bottom < y)) {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* The nearest on kind 7 zone of id 4 at pos's height (within 10000); pos moves to its centre.
   File 2 only. */
Zone *find_nearest_kind7_zone(f32 *pos) {
    Zone *z;
    Zone *found = NULL;
    f32 min = 10000;
    Vec3 at;
    Vec3 best;
    f32 d;
#ifndef VERSION_F2_PAL
    f32 *py;
    f32 *pz;
#endif

    best = *(Vec3 *)pos;
    z = gZoneList;
#ifdef VERSION_F2_PAL
#define py (&at.y)
#define pz (&at.z)
#else
    py = &at.y;     /* match: the original writes the centre's y and z through two pointers it sets up here */
    pz = &at.z;
#endif
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (z->unk3D != 0) {
            z = z->next;
            continue;
        }
        if (z->kind != 7) {
            z = z->next;
            continue;
        }
        if (z->unk4C != 4) {
            z = z->next;
            continue;
        }
        if (ZoneAtHeight(z, pos[1])) {
            at.x = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) / 4;
            *py = z->top;
            *pz = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) / 4;
            d = flvecCalcDistance(pos, &at.x);
            if (d <= min) {
                min = d;
                found = z;
                best = at;
            }
        }
        z = z->next;
    }
    *(Vec3 *)pos = best;
    return found;
}
#undef py
#undef pz
