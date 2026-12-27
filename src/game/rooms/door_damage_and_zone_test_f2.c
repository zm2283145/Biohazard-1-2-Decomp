// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > door_damage_and_zone_test_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's doors: the damage one takes, and whether a character stands in a zone. */

#include "common.h"
#include "door_damage_and_zone_test_f2.h"

/* Whether a bit of a word is set.
   File 2 only. */
static inline s32 Flags_HasBit(u32 word, s32 bit) {
    return word & bit;
}

/* Takes damage off a door, or off one of the other things that can break: a door that is through opens, with its
   effect, when it is in the room that is shown.
   Runs when Door_DamageAndTellOthers, Net_RecvRoomMessage and apply_pending_route_edge_values call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Door_TakeDamage(u8 room, u8 slot, s32 amount) {
    DoorZoneModels *z;

    if (slot < 16) {
        s32 bit = 1 << slot;

        if (Flags_HasBit(D_0048AFB4[room].done, bit)) {
            return;
        }
        if (room == gOptionsRoom[0]) {
            z = Zone_FindDoor(slot);
            if (z != NULL) {
                switch (z->kind) {
                case 0:
                    Effect_StartNearMatrixTowardCamera(&D_00470090.at[z->panel]);
                    break;
                case 2:
                    Effect_StartNearMatrixTowardCamera(&D_00470090.at[z->model]);
                    break;
                }
            }
            D_47972B[slot].v = 1;
        }
        if (Flags_HasBit(D_0048AFB4[room].broken, bit)) {
            D_004776E0[room][slot] = 0;
            D_47972B[slot].v = 0;
            D_00479736[slot].v = 0;
            return;
        }
        D_004776E0[room][slot] = D_004776E0[room][slot] - amount;
        if (D_004776E0[room][slot] <= 0) {
            D_004776E0[room][slot] = 500;
            if (room == gOptionsRoom[0]) {
                D_47972B[slot].v = 0;
                D_00479736[slot].v = 0;
                start_switch_anim_1d(slot);
            }
            FlagWord_Clear(room, slot, 0);
            FlagWord_Clear(room, slot, 3);
        }
    } else {
        D_004776E0[room][slot] = D_004776E0[room][slot] - amount;
        if (D_004776E0[room][slot] < 0) {
            D_004776E0[room][slot] = 0;
        }
    }
}

/* Whether a zone has a point in it for this character: each kind of zone has a test of its own, such as whom it is for,
   whether its door is closed, or what is held.
   Runs when Zone_Trigger calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Zone_ContainsCharacter(ActorF2 *o, DoorZoneModels *z, Vec3 *at, f32 height) {
    s32 p[2];
    s32 q[2];

    p[0] = at->x;
    p[1] = at->z;
    switch (z->kind) {
    case 1:
        if (func_00598D10(z, o) == 0) {
            return 0;
        }
        if (Polygon_ContainsPointInt(z, p, 4) == 0) {
            return 0;
        }
        break;
    case 2:
        if (z->how != 2) {
            if (D_004747C1[z->door].v != 0) {
                return 0;
            }
        }
        if (Polygon_ContainsPointInt(z, p, 4) == 0) {
            return 0;
        }
        break;
    case 0x80:
        if (Polygon_IsPointInsideOrNear(z, p, 4, height) == 0) {
            return 0;
        }
        break;
    case 0x81:
        if (Zone_ItemAllows(z, o) == 0) {
            return 0;
        }
        if (Polygon_IsPointInsideOrNear(z, p, 4, height) == 0) {
            return 0;
        }
        break;
    case 0x85:
        q[0] = o->pos[0];
        q[1] = o->pos[2];
        if (Polygon_ContainsPointInt(z, q, 4) == 0) {
            return 0;
        }
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x86:
    default:
        if (Polygon_ContainsPointInt(z, p, 4) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

/* Where the lines between the opposite corners of a zone cross, at the zone's height.
   Runs when func_00598990 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Zone_GetCentre(s32 (*in)[2], f32 *out) {
    f32 cross[4];
    f32 p[4][3];
    f32 d[2][3];
    s32 i;

    for (i = 0; i < 4; i++) {
        p[i][0] = in[i][0];
        p[i][1] = in[i][1];
        p[i][2] = 0.0f;
    }
    PointToPoint(d[0], p[2], p[0]);
    PointToPoint(d[1], p[3], p[1]);
    Ground_IntersectLines(cross, p[2], d[0], p[3], (f32 *)d[1]);
    out[0] = cross[0];
    out[1] = in[4][0];
    out[2] = cross[1];
}
