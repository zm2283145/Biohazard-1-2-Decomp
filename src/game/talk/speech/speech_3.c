// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > talk > speech > speech_3.c */
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"

extern u8 D_0048AEA5[];

/* Script flag n on.
   Both games. */
void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n) {
    D_00719628[n / 32] |= 1 << (n % 32);
}

/* Script flag n off.
   Both games. */
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n) {
    D_00719628[n / 32] &= ~(1 << (n % 32));
}

/* The scene variant: byte (current room) of entry D_0048AEA5 of the script's table 0x18 (offsets
   ending with -1); -1 when there's none. */

/* likely: Script_GetSceneVariant (high; the scene variant from script table 0x18; not applied: the main executable
   calls it)
   File 1 only. */
s32 lookup_scene_auxiliary_resource_index(void) {
    u8 i;
    u8 *script = gOptions.script;
    s32 n;
    s32 *table = ((s32 **)script)[0x18];

    if (table == NULL) {
        return -1;
    }
    for (n = 0; table[n] != -1; n++) {
    }
    i = D_0048AEA5[0];
    if (n < i) {
        return -1;
    }
    return (script + table[i])[gOptions.room];
}
