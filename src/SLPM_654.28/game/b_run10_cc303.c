// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* GAME.BIN (File 1 only): functions whose switch jump tables use `addi`, so this unit builds with the older compiler. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* A2 requires state 0x16 and AD requires state 0x3B. Return 3 if the state is wrong
   or the actor is already doing the requested action, 1 if allowed and 0 otherwise. */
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
        default:
            return 0;
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA1:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
            break;
        }
    }
    return 0;
}
