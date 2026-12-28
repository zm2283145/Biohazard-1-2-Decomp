/* FILE 1 ONLY | game > rooms > rooms_6_f1.c */
/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
void EvFlag_PutAsOurs(s32 id, s32 on);

u8 D_006D7190[32] = {
    0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Counts a record's timer up and, once it passes its limit in seconds, sets the class's event flag and deactivates
   the record.
   File 1 only. */
s32 Record_AdvanceWorkTimer(u8 *owner, u8 *work) {
    (*(s16 *)(work + 0x14))++;
    if (*(s16 *)(work + 0x14) > work[8] * 30) {
        EvFlag_PutAsOurs((s8)D_006D7190[owner[1]] + 0x32, 1);
        work[6] = 0;
    }
    return 0;
}

#include "talkcond.h"
