// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > commands > commands_4.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
extern u8 D_0048AEA8[];

/* Drops what the player was doing for a reaction: 0x200000 and the motion's hold cleared, and
   (when 0xBD0 held the controls) the buttons let go. */

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* likely: Player_CancelForReaction (medium; clears 0x200000 and lets the buttons go before a reaction)
   File 1 only. */
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o) {
    D_0048AEA8[0] = 0;
    o->status &= ~0x200000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}
