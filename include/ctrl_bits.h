/* BOTH GAMES | include > ctrl_bits.h */
#ifndef CTRL_BITS_H
#define CTRL_BITS_H

/* The control bits the checks test (ctrl.cur: held, ctrl.pressed: newly pressed). They are the game's own bits; which
   controller button each is depends on the button map. Left and right follow walk_step_sets.h (entry 1 turns left
   and starts with bit 8, entry 2 turns right and starts with bit 4); the on-screen keyboard's SK_PAD_LEFT and
   SK_PAD_RIGHT have them the other way round, so the direction of these two is a weak guess. */
#define CTRL_FORWARD 0x1
#define CTRL_BACK 0x2
#define CTRL_RIGHT 0x4
#define CTRL_LEFT 0x8
#define CTRL_TURN (CTRL_LEFT | CTRL_RIGHT)
#define CTRL_RUN 0x10
#define CTRL_CONFIRM 0x20           /* the action button: confirm at a door, zone or item */
#define CTRL_AIM_FREE 0x40          /* aim at nothing in particular */
#define CTRL_AIM 0x400              /* aim at the nearest target */
#define CTRL_AIM_ANY (CTRL_AIM | CTRL_AIM_FREE)
#define CTRL_USE_ITEM 0x800         /* use the item in hand (a reload, as a good guess) */

#endif
