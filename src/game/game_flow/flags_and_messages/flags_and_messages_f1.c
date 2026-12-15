/* FILE 1 ONLY | game > game flow > flags and messages > flags_and_messages_f1.c */
/* GAME.BIN (File 1): guarded drafts, fifth set: jobs that find a model in the room's list and request its sounds. Each
   sits under NON_MATCHING with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "savedtarget.h"
#include "object.h"
#include "gamedecl.h"
extern u16 D_003065AA[];

extern u8 D_004747CB[];         /* per counter (0x60 apart): the counter is running in the current room */
extern s16 D_00472F90[0x80][0x18];  /* per room and counter: frames left */
extern u16 D_0048AFBA[][6];     /* per room: the counters that are finished */
extern u16 D_0048AFB4[][6];     /* per room: the counters that are paused */
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void start_switch_anim_1d(u8 counter);

/* match: a helper, not a plain "&": it gives the original's operand order */
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}

/* Counts down one of a room's counters by `amount` frames (slots 0 to 15 are the ones that end an event): at zero it
   restarts the counter, reloads the scene program when it is the current room's and clears the counter's two flags. */
void decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry(u8 room, u8 slot, s32 amount) {
    s16 *counter;
    s32 bit = slot; /* match: the range test and the mask use a copy, the table indexes the parameter */
    s32 mask;

    if (bit < 0x10) {
        if (room == D_003065AA[1]) {
            D_004747CB[slot * 0x60] = 1;
        }
        mask = 1 << bit;
        if (IsFlagged(D_0048AFBA[room][0], mask)) {
            return;
        }
        if (IsFlagged(D_0048AFB4[room][0], mask)) {
            D_00472F90[room][slot & 0xFF] = 0; /* match: the mask written out is how the original recomputes it */
            D_004747CB[slot * 0x60] = 0;
            return;
        }
        counter = &D_00472F90[room][slot & 0xFF];
        *counter = *counter - amount;
        if (*counter > 0) {
            return;
        }
        *counter = 500;
        if (room == D_003065AA[1]) {
            D_004747CB[slot * 0x60] = 0;
            start_switch_anim_1d(slot);
        }
        FlagWord_Clear(room, slot, 0);
        FlagWord_Clear(room, slot, 3);
    } else {
        counter = &D_00472F90[room][slot];
        *counter = *counter - amount;
        if (*counter < 0) {
            *counter = 0;
        }
    }
}
