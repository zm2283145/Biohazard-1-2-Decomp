// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > commands > pair_steering.c */
/* What a character with a partner on its shoulder does by the controls. */

#include "grabbed.h"
#include "shoulder_partner.h"
#include "player_movement.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/character.h"
#include "enums/condition.h"

/* Goes to another step of action 1, from its first part.
   Both games. */
#define GO_TO(o, step)                                                         \
    start_step(o, 1, step);                                                    \
    return 1

/* The same, from its third part: the pair is walking already.
   Both games. */
#define GO_ON_TO(o, step)                                                      \
    (o)->act[0] = 1;                                                           \
    (o)->act[1] = step;                                                        \
    (o)->act[2] = 2;                                                           \
    (o)->act[3] = 0;                                                           \
    Char_SaveStart(o);                                                         \
    return 1

/* Lets go of the partner at once.
   Both games. */
#define LET_GO(o)                                                              \
    (o)->act[0] = 1;                                                           \
    (o)->act[1] = 0xA2;                                                        \
    (o)->act[2] = 0xFF;                                                        \
    (o)->act[3] = 0;                                                           \
    Char_SaveStart(o);                                                         \
    return 1

/* Cindy can start her own action (2, step 0x25) with the aim button without letting go.
   File 2 only. */
#ifdef VERSION_F2
#define START_CINDYS_OWN(o)                                                    \
    if ((o)->character == CHARACTER_CINDY && ((o)->ctrl.pressed & CTRL_AIM)) { \
        start_step(o, 2, 0x25);                                                \
        return 1;                                                              \
    }
#else
#define START_CINDYS_OWN(o)
#endif

/* Steers a character that walks with a partner on its shoulder (action 1, steps 0x98 to 0xA1): forward (0x9B, and 0x9C
   and 0x9D while turning), back (0x9E to 0xA0), turning on the spot (0x99, 0x9A). It lets go of the partner (0xA2) with
   the run button, in danger, or when the partner is gone or does something else; the action button leads to step 0xB5,
   where it can be used on what is near. Returns 1 when it changed the step.
   @bug: without a partner in the steps that go on, the partner's action is read all the same, from address 8.
   Both games. */
/* match: the one-case switches stand for ifs; the first of them also keeps the delay slots empty from here on. */
s32 Char_SteerPair(DrawObjFull *o) {
    DrawObjFull *link = Char_GetLinked(o);

#ifdef VERSION_F2
    if (link == NULL) {
        switch (o->act[0]) {
        case 1:
            switch (o->act[1]) {
            case 0xB5:
            case 0xDD:
                break;
            default:
                LET_GO(o);
            }
            break;
        default:
            LET_GO(o);
        }
    }
    switch (link->act[0]) {
    case 1:
        if (link->act[1] != 0xAD) {
            break;
        }
    default:
        if (o->act[1] != 0xDD && o->act[1] != 0xB5) {
            LET_GO(o);
        }
        break;
    }
    if (Char_GetLinked(link) != o) {
        LET_GO(o);
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
#else
    if (link == NULL) {
        switch (o->act[1]) {
        case 0xA2:
        case 0xB5:
        case 0xDD:
            break;
        default:
            LET_GO(o);
        }
    }
    if (link->act[0] != 1 || (link->act[0] == 1 && link->act[1] == 0xAD)) {
        if (o->act[1] != 0xDD && o->act[1] != 0xB5 && o->act[1] != 0xA2) {
            LET_GO(o);
        }
    }
    if (Char_GetLinked(link) != o && o->act[1] != 0xA2) {
        LET_GO(o);
    }
#endif
    if (o->act[1] != 0xDD && o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[1]) {
    case 0xA1:
        if (o->act[2] >= 2) {
            if (link->act[0] != 1) {
                o->status &= ~STATUS_PAIRED;
                LET_GO(o);
            }
            switch (link->act[1]) {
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
            case 0xAD:
                break;
            default:
                o->status &= ~STATUS_PAIRED;
                LET_GO(o);
            }
        }
        break;
    case 0x98:
        if (o->condition == CONDITION_DANGER) {
            GO_TO(o, 0xA2);
        }
#ifdef VERSION_F2
        if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc && o->f2_unk10D6 == 0) {
            GO_TO(o, 0xA2);
        }
#else
        if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc) {
            GO_TO(o, 0xA2);
        }
#endif
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            GO_TO(o, 0xB5);
        }
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, 0x9B);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, 0x9E);
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            GO_TO(o, 0x99);
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            GO_TO(o, 0x9A);
        }
        break;
    case 0x99:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, 0x9B);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, 0x9E);
        }
        if (!(o->ctrl.cur & CTRL_LEFT)) {
            GO_TO(o, 0x98);
        }
        break;
    case 0x9A:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, 0x9B);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, 0x9E);
        }
        if (!(o->ctrl.cur & CTRL_RIGHT)) {
            GO_TO(o, 0x98);
        }
        break;
    case 0x9B:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (!(o->ctrl.cur & CTRL_FORWARD)) {
            GO_TO(o, 0x98);
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            GO_ON_TO(o, 0x9C);
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            GO_ON_TO(o, 0x9D);
        }
        break;
    case 0x9C:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (!(o->ctrl.cur & CTRL_FORWARD)) {
            GO_TO(o, 0x98);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, 0x9E);
        }
        if (!(o->ctrl.cur & CTRL_LEFT)) {
            GO_ON_TO(o, 0x9B);
        }
        break;
    case 0x9D:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (!(o->ctrl.cur & CTRL_FORWARD)) {
            GO_TO(o, 0x98);
        }
        if (o->ctrl.cur & CTRL_BACK) {
            GO_TO(o, 0x9E);
        }
        if (!(o->ctrl.cur & CTRL_RIGHT)) {
            GO_ON_TO(o, 0x9B);
        }
        break;
    case 0x9E:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (!(o->ctrl.cur & CTRL_BACK)) {
            GO_TO(o, 0x98);
        }
        if (o->ctrl.cur & CTRL_LEFT) {
            GO_ON_TO(o, 0x9F);
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            GO_ON_TO(o, 0xA0);
        }
        break;
    case 0x9F:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (!(o->ctrl.cur & CTRL_BACK)) {
            GO_TO(o, 0x98);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, 0x9B);
        }
        if (!(o->ctrl.cur & CTRL_LEFT)) {
            GO_ON_TO(o, 0x9E);
        }
        break;
    case 0xA0:
        START_CINDYS_OWN(o);
        if (o->ctrl.pressed & CTRL_RUN) {
            GO_TO(o, 0xA2);
        }
        if (!(o->ctrl.cur & CTRL_BACK)) {
            GO_TO(o, 0x98);
        }
        if (o->ctrl.cur & CTRL_FORWARD) {
            GO_TO(o, 0x9B);
        }
        if (!(o->ctrl.cur & CTRL_RIGHT)) {
            GO_ON_TO(o, 0x9E);
        }
        break;
    case 0xB5:
        switch (o->act[2]) {
        case 3:
            if (Char_CheckActionButton(o)) {
                return 1;
            }
            break;
        }
        break;
    case 0xDD:
        switch (o->act[2]) {
        case 3:
            o->doorPending = 1;
            if (Char_DoZoneAction(o, 0)) {
                serialize_actor_state_message_candidate(o, 3);
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}
