// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > commands > commands_6_f1.c */
/* GAME.BIN (File 1 only): functions whose switch jump tables use `addi` (the trapping add), so this unit builds with
   mwcps2-3.0.3-020716 like the other addi units. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
u16 Char_GetNetId(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* Handles the request of a related (linked) actor: enters action 0xAD when there is no linked actor, when that
   actor's action is not 1, or when it is in action 0xA2, 0xB5 or 0xDD; in actions 0xA3 to 0xAB, when one of the
   buttons 0xE3F is pressed, it either announces the state (online) or sets the linked actor back to action 0xA2.
   Returns 1 when it acted.
   File 1 only. */
/* match: the link's action is tested with a one-case switch (the other arm sits after the rest), and `return 1` is
   shared after the if/else. */
s32 route_related_actor_release(DrawObjFull *o) {
    DrawObjFull *link = Char_GetLinked(o);

    if (link == NULL) {
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->act[1] == 0xAD) {
        return 0;
    }
    switch (link->act[0]) {
    case 1:
        switch (link->act[1]) {
        case 0xA2:
        case 0xB5:
        case 0xDD:
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    switch (o->act[1]) {
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
        if (o->ctrl.pressed & 0xE3F) {
            if (is_session_submode_1_or_2() == 1) {
                o->unkC64 = 2;
                o->unkC65 = 4;
                o->unkC66 = Char_GetNetId(link);
                serialize_actor_state_message_candidate(o, 8);
                o->unkC64 = 0;
                o->act[0] = 1;
                o->act[1] = 0xAD;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                link->act[0] = 1;
                link->act[1] = 0xA2;
                link->act[3] = 0;
                link->act[2] = 0;
            }
            return 1;
        }
    }
    return 0;
}
