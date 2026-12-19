/* FILE 1 ONLY | game > game flow > flags and messages > room_counters_f1.c */
/* The per-room countdowns (gRoomCounters, frames left, 24 for each of 128 rooms). Counters 0 to 15 are tied to the
   room's switches and doors: when one runs out it restarts at 500 frames, plays the switch's animation 0x1D in the
   current room and clears the switch's bit in columns 0 and 3 of the room's flag words (door_flags.c). Counters
   16 and up just count down to 0. Only RoomCounter_Decrease is here. player_4.c calls it each frame for the
   switches that are held down and for the doors they open; player_5.c calls it when another player sends counter
   amounts online. Why a counter restarts at 500 is not known. */

#include "common.h"
#include "savedtarget.h"
#include "object.h"
#include "gamedecl.h"
extern u16 gOptionsScenario[];

extern u8 D_004747CB[];         /* per switch (0x60 apart): set while its counter runs in the current room */
extern s16 gRoomCounters[0x80][0x18];  /* per room and counter: frames left */
extern u16 D_0048AFBA[][6];     /* per room: gRoomState column 5 (a set bit stops the counter) */
extern u16 D_0048AFB4[][6];     /* per room: gRoomState column 2, the lock bits (a set bit resets the counter to 0) */
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void start_switch_anim_1d(u8 counter);

/* match: a helper, not a plain "&": it gives the original's operand order
   File 1 only. */
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}

/* Counts counter `slot` of room `room` down by `amount` frames. For slots 0 to 15: nothing happens while the room's
   column 5 bit is set; while the column 2 bit is set the counter is reset to 0; otherwise at 0 it restarts at 500, the
   current room plays switch animation 0x1D, and the switch's bit is cleared in
   columns 0 and 3. Slots 16 and up count down to 0 and stop.
   File 1 only. */
void RoomCounter_Decrease(u8 room, u8 slot, s32 amount) {
    s16 *counter;
    s32 bit = slot; /* match: the range test and the mask use a copy, the table indexes the parameter */
    s32 mask;

    if (bit < 0x10) {
        if (room == gOptionsScenario[1]) {
            D_004747CB[slot * 0x60] = 1;
        }
        mask = 1 << bit;
        if (IsFlagged(D_0048AFBA[room][0], mask)) {
            return;
        }
        if (IsFlagged(D_0048AFB4[room][0], mask)) {
            gRoomCounters[room][slot & 0xFF] = 0; /* match: the mask written out is how the original recomputes it */
            D_004747CB[slot * 0x60] = 0;
            return;
        }
        counter = &gRoomCounters[room][slot & 0xFF];
        *counter = *counter - amount;
        if (*counter > 0) {
            return;
        }
        *counter = 500;
        if (room == gOptionsScenario[1]) {
            D_004747CB[slot * 0x60] = 0;
            start_switch_anim_1d(slot);
        }
        FlagWord_Clear(room, slot, 0);
        FlagWord_Clear(room, slot, 3);
    } else {
        counter = &gRoomCounters[room][slot];
        *counter = *counter - amount;
        if (*counter < 0) {
            *counter = 0;
        }
    }
}
