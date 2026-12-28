/* US FILE 1 ONLY | online > room_requests_us_f1.c */
/* NETAQ.BIN: functions the Japanese disc does not have. While this console is the host and its room is empty in the
   room table, it asks for the room again every 60 calls. */
#include "common.h"

extern u8 D_00825410[][4];
extern u16 gOptionsRoom[];
extern s8 D_00825CF5[];
extern s8 gGameState[];
extern s8 gGameHeld[];
extern u8 gGamePlayerNo[];
extern s32 gRoomRequestTimer;
extern u8 D_008B4C40[];
extern s32 D_0024B544;

void *memset(void *, int, int);
void func_00821130(int a, int row, int on);

/* The first player listed for this console's room, 0 when there is none.
   US File 1 only. */
s32 get_first_player_of_own_room(void) {
    u16 row = gOptionsRoom[0];
    u8 first;

    if (row >= 128) {
        return 0;
    }
    first = D_00825410[row][0];
    if (first == 0xFF) {
        return 0;
    }
    return first;
}

/* US File 1 only. */
void step_room_request(void) {
    if (D_00825CF5[0] != 0 && gGameHeld[0] == 0) {
        if (gGameState[0] != 2) {
            return;
        }
        if (get_first_player_of_own_room() == 0) {
            if (gRoomRequestTimer == 0) {
                func_00821130(gGamePlayerNo[0], gOptionsRoom[0], 0);
                gRoomRequestTimer = 60;
            } else {
                gRoomRequestTimer--;
            }
            return;
        }
    }
    if (gRoomRequestTimer != 0) {
        gRoomRequestTimer = 0;
    }
}

/* Starts the timer when it is not running.
   US File 1 only. */
void start_room_request_timer(void) {
    if (gRoomRequestTimer == 0) {
        gRoomRequestTimer = 30;
    }
}

/* Clears the 0x800 bytes at D_008B4C40 and the number beside them (File 2 clears both in MatchPlayer_ClearAll).
   US File 1 only. */
void clear_stored_session_data(void) {
    memset(D_008B4C40, 0, 0x800);
    D_0024B544 = 0;
}
