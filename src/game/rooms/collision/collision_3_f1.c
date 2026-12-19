/* FILE 1 ONLY | game > rooms > collision > collision_3_f1.c */
/* GAME.BIN: small action transitions of the characters and enemies, the sliding model, room and talk tests and table
   lookups. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
extern s16 D_00472FB0[][24];
extern u16 D_00470928[];

/* The 2-bit state (D_00470928) of the lock a collision header names (flag 0x4000, its number in bits 24 to 27) while
   the room's counter for it is above 0; else 0.
   File 1 only. */
s32 get_collision_header_dynamic_two_bit_state_candidate(u32 header) {
    if (header & 0x4000) {
        header = ((header >> 16) & 0xF00) >> 8;
        if (D_00472FB0[gOptions.room][header] > 0) {
            return (D_00470928[0] >> (header * 2)) & 3;
        }
    }
    return 0;
}
