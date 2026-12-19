// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement_script_flags.c */
/* The script flags that the room's messages switch on and off. */
/* The script flags that the room's messages switch on and off. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"

void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);
void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);

/* Goes through row n of the table the room's messages start with: eight script flags, each switched on (bit 15
   set), off, or left (0xFFFF). Mode 2 does nothing.
   Both games. */
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n) {
    u16 *p;
    s32 i;
    s32 v;
    s32 id;

    /* match: the three cases, in this order, give the original's compare chain. */
    switch (mode) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        return;
    }
    p = (u16 *)((u8 *)gOptions.message + *(u16 *)gOptions.message);
    p += n * 8;
    for (i = 0; i < 8; i++, p++) {
        v = *p;
        if (v != 0xFFFF) {
            id = v & 0x7FFF;
            if (v & 0x8000) {
                set_or_clear_auxiliary_spk_bit(id, 1);
            } else {
                set_or_clear_auxiliary_spk_bit(id, 0);
            }
        }
    }
}

/* Switches script flag n on or off.
   Both games. */
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on) {
    if (on) {
        set_scene_auxiliary_work_bit_by_signed_index_candidate(n);
    } else {
        clear_scene_auxiliary_work_bit_by_signed_index_candidate(n);
    }
}
