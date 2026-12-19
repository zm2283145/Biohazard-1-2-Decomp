/* BOTH GAMES | online > lobby > rooms and floors > search_cursor.c */
/* NETWK.BIN: the room search screen's cursor. */
#include "netwk_arealist.h"

extern u8 D_005FFF41[];

/* Settles the search screen's cursor after it moved from prev to at (0 the name field, 1 the password field, 2 to 7
   the areas), stepping on past the places that cannot be chosen: going back it may end on prev, going on it gives 8
   when no area is left.
   Both games. */
s32 RoomSearch_SettleCursor(u8 at, u8 prev) {
    s32 i;

    if (at < prev) {
        if (at >= 2) {
            if (at < 8) {
                if (D_005FFF94[0] < at - 1) {
                    at = D_005FFF94[0] + 1;
                }
                if (at >= 2) {
                    do {
                        if (gNetAreaList[at - 2].enabled == 1) {
                            return at;
                        }
                        at--;
                    } while (at >= 2);
                }
            }
        }
        if (at == 1) {
            if (D_005FFF41[0] == 1) {
                return at;
            }
            at = 0;
        }
        if (at == 0) {
            if (gNetAreaList[0].unk0[0] == 1) {
                return 0;
            }
            return prev;
        }
    } else if (prev < at) {
        if (at == 1) {
            if (D_005FFF41[0] == 1) {
                return at;
            }
            at = 2;
        }
        if (at >= 2 && at < 8) {
            for (i = at - 2; i < D_005FFF94[0]; i++, at++) {
                if (gNetAreaList[i].enabled == 1) {
                    return at;
                }
            }
            return 8;
        }
    }
    return at;
}
