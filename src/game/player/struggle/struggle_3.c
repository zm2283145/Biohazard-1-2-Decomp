// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > struggle > struggle_3.c */
/* The room's items: placements (item%03d%02d.tbl, by difficulty and a random pick), the item
   types and spots (item%03d.dat) and what the NPCs carry. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
s32 actor_action_three_substate_two_flag(DrawObjFull *o);

/* (Does nothing.) */
s32 actor_action_three_default_zero_stub(void) {
    return 0;
}

/* For a character in sub-step 2 whose unkCE2 has 0x80 and 0x40: sets 0x20, a count of 60 (120
   at 60 fps) in unk31[1], and starts action 1; returns whether it did. */
s32 actor_action_three_substate_two_flag(DrawObjFull *o) {
    /* match: a switch, as its branches to the shared return show. */
    switch (o->act[2]) {
    case 2:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = D_00306590.unkC != 0 ? 0x3CU : 0x78U;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
