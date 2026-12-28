/* US AND PAL FILE 2 ONLY | online > match_players_west_f2.c */
/* NETAQ.BIN: two functions the Japanese disc does not have, beside those of src/online/game_session/aq_items_f2.c. */
#include "common.h"
#include "aq_shop.h"

extern AQSHOPSLOT lbShop[];
extern u8 D_00825410[][4];

/* Copies the four players listed for room `row` (0 to 127) in the room table to out.
   US and PAL File 2 only. */
void copy_room_players(s32 row, u8 *out) {
    s32 i;
    u8 *p;

    if (row < 128) {
        p = D_00825410[row];
        for (i = 0; i < 4; i++) {
            *out++ = *p++;
        }
    }
}

/* Sets the flag of the shop slots found by code, or by player id when code is 0.
   US and PAL File 2 only. */
void MatchPlayer_SetFlagByCode(s32 id, s32 code) {
    s32 i;

    if ((u16)code == 0) {
        s32 want = (s8)id;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && want == lbShop[i].id) {
                lbShop[i].flag = 1;
            }
        }
    } else {
        s32 want = (s8)code;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && want == lbShop[i].code) {
                lbShop[i].flag = 1;
            }
        }
    }
}
