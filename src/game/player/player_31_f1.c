// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > player_31_f1.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"

s32 is_locally_controlled_actor(DrawObjFull *o);
s16 Char_GetHeldWeaponKind(void *o);
extern u8 D_006E5948[];

/* Selector 5 takes the vibration pattern from the held weapon's category. */
u8 D_006DEC68[] = { 6, 6, 6, 7, 6, 7, 8, 6, 8 };

/* Authority actor's controller vibration: selector 3 by a value of the actor's (0xC8 and 0x2BC thresholds), 4 and 6
   to 8 fixed patterns, 5 from the held weapon's table.
   File 1 only. */
/* match: the three-way pattern is one ternary chain feeding a single call, as the original does. */
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a) {
    s32 v;
    s32 p;
    u16 k;
    u8 t;

    if (is_locally_controlled_actor(o)) {
        switch ((u8)a) {
        case 3:
            v = o->damage;
            p = v < 0xC9 ? 1 : v < 0x2BC ? 2 : 3;
            start_pad0_vibration(p);
            break;
        case 4:
            start_pad0_vibration(4);
            break;
        case 5:
            k = Char_GetHeldWeaponKind(o);
            t = D_006E5948[k * 0x44];
            if (t != 0) {
                start_pad0_vibration(D_006DEC68[t]);
            }
            break;
        case 6:
            start_pad0_vibration(1);
            break;
        case 7:
            start_pad0_vibration(2);
            break;
        case 8:
            start_pad0_vibration(3);
            break;
        }
    }
}

/* An action request (kind 1) for action 0xA2 or 0xAD: 3 when the actor's byte 0x54F is not 0x16 (0x3B) or it already
   runs that action, else 1; 0 for every other request.
   File 1 only. */
s32 classify_actor_action_A2(Thing *t, u8 *req) {
    s32 r = 1;

    switch (req[0]) {
    case 1:
        switch (req[1]) {
        case 0xA2:
            if (FIELD(t, u8, 0x54F) != 0x16 || t->act[1] == 0xA2) {
                return 3;
            }
            return r;
        case 0xAD:
            if (FIELD(t, u8, 0x54F) != 0x3B || t->act[1] == 0xAD) {
                return 3;
            }
            return r;
        /* match: the unused table values are listed so the compiler emits the jump table */
        case 0x98: case 0x99: case 0x9A: case 0x9B: case 0x9C: case 0x9D: case 0x9E: case 0x9F:
        case 0xA0: case 0xA1: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7: case 0xA8:
        case 0xA9: case 0xAA: case 0xAB: case 0xAC:
            break;
        default:
            return 0;
        }
    }
    return 0;
}
