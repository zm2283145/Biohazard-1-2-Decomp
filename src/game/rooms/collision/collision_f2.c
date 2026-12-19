/* FILE 2 ONLY | game > rooms > collision > collision_f2.c */
/* GAME.BIN, File 2: small actor and script-condition functions between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"
extern s16 D_477700[][32];
extern u16 D_00475078[];

/* The lock state (2 bits) of the door a contact's flags name in bits 24 to 27, when flag 0x4000 marks it as a door and
   the current room has one with that number; 0 otherwise.
   File 2 only. */
s32 func_005F3370(u32 flags) {
    if (flags & 0x4000) {
        u32 n = ((flags >> 16) & 0xF00) >> 8;

        if (D_477700[gOptions.room][n] > 0) {
            return (D_00475078[0] >> (n * 2)) & 3;
        }
    }
    return 0;
}
