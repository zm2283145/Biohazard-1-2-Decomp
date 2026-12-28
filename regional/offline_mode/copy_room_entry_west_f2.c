/* US AND PAL FILE 2 ONLY | offline_mode > copy_room_entry_west_f2.c */
/* SINGLE.BIN: a function the Japanese disc does not have. NETAQ.BIN has the same one (copy_room_players). */
#include "common.h"

extern u8 gOfflineRoomEntries[][4];

/* Copies the four numbers listed for room `row` (0 to 127) in the room table to out. */
void copy_room_entry(s32 row, u8 *out) {
    s32 i;
    u8 *p;

    if (row < 128) {
        p = gOfflineRoomEntries[row];
        for (i = 0; i < 4; i++) {
            *out++ = *p++;
        }
    }
}
