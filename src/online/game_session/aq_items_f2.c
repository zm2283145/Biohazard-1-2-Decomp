/* FILE 2 ONLY | online > game session > aq_items_f2.c */
/* NETAQ.BIN (File 2 only): File 2's own copies and extras for the AQ session's room player table (up to four players
   for each of 128 rooms) and for its shop slots (aq_shop.h). A shop slot is found by an item code: the code's low
   12 bits name a coded slot, and when they are zero the slot is found by the player in the code's top 4 bits. */
#include "common.h"
#include "aq_shop.h"

void *memcpy(void *, const void *, int);


extern AQSHOPSLOT lbShop[];
extern s8 D_00825CF5[];
extern u8 D_00825410[][4];
extern u8 D_00825810[][4];
extern u16 gOptionsRoom[];
extern u8 gGamePlayerNo[];
extern s8 gGame[];
extern u8 D_00476FB2[][0x1100];
extern s32 D_0024B528;

void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq);

/* Moves player a into room `row` (File 1's copy in aq_msg.c does the same). With `on` clear it tells the other
   consoles: when a is this console's player and its room value is under 0x80, it sends message 4 (8 bytes) with
   that value. With `on` set, on the host only, it puts a in the room's first free place of the room table D_00825410
   and takes a out of every other room, closing the gap.
   File 2 only. */
void func_007D3170(int a, int row, int on) {
    u8 m[16];
    s32 i;
    s32 k;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 id;

    if (a < 4) {
        if (on == 0) {
            u16 v = *(u16 *)D_00476FB2[a];

            if (v < 0x80 && a == gGamePlayerNo[0]) {
                m[0] = 4;
                m[1] = 8;
                m[2] = gGamePlayerNo[0];
                m[3] = 4;
                m[4] = 0;
                m[5] = gGamePlayerNo[0];
                m[6] = v;
                m[7] = 0;
                enqueue_outgoing_net_message(7, m, 0, 4);
            }
        } else if (D_00825CF5[0] != 0) {
            /* match: i is cleared before id and p are set; any other order moves registers */
            for (i = 0, id = a, p = D_00825410[row], q = p; i < 4; i++, q++) {
                if (*q == id) {
                    return;
                }
            }
            for (i = 0; i < 4; i++, p++) {
                if (*p == 0xFF) {
                    *p = a;
                    break;
                }
            }
            for (q = D_00825410[0], i = 0; i < 512; i++, q++) {
                if (i / 4 != row && *q == id) {
                    s = D_00825410[i / 4];
                    for (k = 0; k < 4; k++, s++) {
                        if (*s == id) {
                            break;
                        }
                    }
                    for (; k < 3; k++, s++) {
                        s[0] = s[1];
                    }
                    *s = 0xFF;
                }
            }
        }
    }
}

/* The first player listed for the current room (gOptionsRoom) in the room table D_00825810. 0 when there is none,
   which is also what player 0 gives.
   File 2 only. */
s32 get_room_first_player(void) {
    u16 id = gOptionsRoom[0];
    u8 r;

    if (id >= 0x80) {
        return 0;
    }
    r = D_00825810[id][0];
    if (r == 0xFF) {
        return 0;
    }
    return r;
}

/* While gGame is 2, gGame+0x28 is clear and the current room has no player listed, announces this console's room
   (the call to func_007D3170 with `on` clear) once every 0x3C calls.
   File 2 only. */
void repeat_room_announcement(void) {
    if (D_00825CF5[0] != 0 && gGame[0x28] == 0) {
        if (gGame[0] != 2) {
            return;
        }
        if (get_room_first_player() == 0) {
            if (D_0024B528 == 0) {
                func_007D3170(gGamePlayerNo[0], gOptionsRoom[0], 0);
                D_0024B528 = 0x3C;
            } else {
                D_0024B528--;
            }
            return;
        }
    }
    if (D_0024B528 != 0) {
        D_0024B528 = 0;
    }
}

/* 1 when the code's low 12 bits are not zero and a used coded shop slot holds the code's low byte; the result text
   then reads the slot's values. 0 otherwise. For a code whose low bits are zero it searches the used uncoded slots
   for the player in the top 4 bits but gives 0 whether it finds one or not: the loop changes nothing, and the code
   matches only this way. Its sibling MatchPlayer_GetNamesByCode returns 1 for the same test, so the original may have
   meant 1 here; that is not proven, so it is not marked as a bug.
   File 2 only. */
s32 MatchPlayer_HasCode(u16 code) {
    s8 player = (code & 0xF000) >> 12;
    u16 item = code & 0xFFF;
    s32 i;

    if (item == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && player == lbShop[i].id && lbShop[i].used != 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)item == lbShop[i].code && lbShop[i].used != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Copies the name and the 0x10 bytes after it from the used shop slot found by code (by player id when code is 0);
   1 when found.
   File 2 only. */
s32 MatchPlayer_GetNamesByCode(s32 id, s32 code, void *name, void *second) {
    s32 i;

    if ((u16)code == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && (s8)id == lbShop[i].id && lbShop[i].used != 0) {
                memcpy(name, lbShop[i].name, MATCH_NAME_LEN);
                memcpy(second, lbShop[i].second, 0x10);
                return 1;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)code == lbShop[i].code && lbShop[i].used != 0) {
                memcpy(name, lbShop[i].name, MATCH_NAME_LEN);
                memcpy(second, lbShop[i].second, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

/* Writes the state of every used shop slot found by code (by player id when code is 0).
   File 2 only. */
void MatchPlayer_SetStateByCode(s32 state, s32 code, s32 id) {
    s32 i;

    if ((u16)code == 0) {
        s32 want = (s8)id;
        s32 k = (s8)state;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && want == lbShop[i].id && lbShop[i].used != 0) {
                lbShop[i].state = k;
            }
        }
    } else {
        s32 want = (s8)code;
        s32 k = (s8)state;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && want == lbShop[i].code && lbShop[i].used != 0) {
                lbShop[i].state = k;
            }
        }
    }
}

/* The state of the used shop slot found by code (by player id when code is 0), or 0.
   File 2 only. */
s32 MatchPlayer_GetStateByCode(s32 id, s32 code) {
    s32 i;

    if ((u16)code == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && (s8)id == lbShop[i].id && lbShop[i].used != 0) {
                return lbShop[i].state;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)code == lbShop[i].code && lbShop[i].used != 0) {
                return lbShop[i].state;
            }
        }
    }
    return 0;
}
