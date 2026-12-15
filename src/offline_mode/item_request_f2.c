/* FILE 2 ONLY | offline mode > item_request_f2.c */
/* File 2's single player: the request handler that netaq also has (dispatch_authority_checked_peer_action,
   src/online/game_session/aq_msg.c), with single's callees. */
#include "common.h"

#define AQPLAYER_SIZE 0x1100    /* File 2's player record */

extern u8 D_47BF12[][AQPLAYER_SIZE];    /* each player's room byte */
extern u8 D_0048BF7D[];                 /* this console's player */

s32 func_00821C30(s32 player);          /* whether this console may grant its own request */
s32 func_585C40(u8 item, u8 who);       /* ItemSlot_IsReservedByOther */
void func_585B80(u8 item, u8 who);      /* ItemSlot_Reserve */
void ItemSlot_Release(u8 item, u8 who);
void enqueue_single_peer_action_result();   /* no prototype: its values pass unmasked */
s32 func_68B700(u8 item, u16 n, u8 who);    /* claims a room object's second direction */
void func_68B880(u8 item, u8 who);          /* clears it */
s32 func_68AAE0(u8 item, u8 who);           /* whether the object's counter has room */
void func_68AA40(u8 item, u8 who);          /* counts it up */
void func_68AA90(u8 item, u8 who);          /* counts it down */

/* A received item or event record for player idx: byte 8 says which kind, bytes 0xC and 0xE what; with x nonzero
   only the player in this console's room (byte 0xD) may take it. Answers the sender with message 0 (1 taken,
   2 not). */
void func_00821D60(u8 *d, s32 idx, s32 x) {
    s32 kind = d[8];
    s32 host;
    s32 item = d[0xC];
    s32 state = d[0xD];
    s32 arg = d[0xE];

    if (x != 0) {
        if ((u8)state == D_47BF12[D_0048BF7D[0]][0]) {
            host = func_00821C30(D_0048BF7D[0]);
        } else {
            host = 0;
        }
    } else {
        host = 1;
    }
    switch (kind) {
    case 0:
        break;
    case 1:
        kind = 2;
        if (func_585C40(item, idx) == 0) {
            if (host) {
                func_585B80(item, idx);
                kind = 1;
            }
        }
        enqueue_single_peer_action_result(idx, kind, arg);
        break;
    case 2:
        ItemSlot_Release(item, idx);
        break;
    case 3: {
        u16 n = d[0xF] << 8;
        s32 res = 2;

        if (host && func_68B700(item, n, idx) != 0) {
            res = 1;
        }
        enqueue_single_peer_action_result(idx, res, arg);
        break;
    }
    case 4:
        func_68B880(item, idx);
        enqueue_single_peer_action_result(idx, 1, arg);
        break;
    case 5:
        kind = 2;
        if (func_68AAE0(item, idx) != 0) {
            if (host) {
                func_68AA40(item, idx);
                kind = 1;
            }
        }
        enqueue_single_peer_action_result(idx, kind, arg);
        break;
    case 6:
        func_68AA90(item, idx);
        break;
    }
}
