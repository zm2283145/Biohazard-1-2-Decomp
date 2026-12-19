/* FILE 2 ONLY | offline mode > item_request_f2.c */
/* File 2's single player answering a request about an item or a room object (src/offline_mode/README.md has the other
   half). Another console, or this one through the host sync (sync_host_sub in single.c, with x 0), sends a record: a
   kind (include/offline_item_request.h), the item, the room the sender is in. The handler below does what the kind
   asks (reserve or release the item, claim or clear a room object's secondary direction, count it up or down) and,
   for a request that can be refused, sends the sender the answer: ITEM_REQUEST_TAKEN or ITEM_REQUEST_REFUSED. File 1
   does the same in single.c, and the online code has its own twin in src/online/game_session/aq_msg.c. */
#include "common.h"
#include "offline_item_request.h"

#define AQPLAYER_SIZE 4352      /* File 2's player record */

extern u8 D_47BF12[][AQPLAYER_SIZE];    /* each player's room byte */
extern u8 gGamePlayerNo[];                 /* this console's player */

s32 func_00821C30(s32 player);          /* whether the player is the room's first owner */
s32 ItemSlot_IsReservedByOther(u8 item, u8 who);
void ItemSlot_Reserve(u8 item, u8 who);
void ItemSlot_Release(u8 item, u8 who);
/* declared without arguments on purpose: its arguments (to, answer, request) then pass as they are, not narrowed */
void send_item_request_reply();
s32 func_68B700(u8 item, u16 n, u8 who);    /* claims a room object's secondary direction */
void func_68B880(u8 item, u8 who);          /* clears that claim */
s32 func_68AAE0(u8 item, u8 who);           /* whether the object's counter is below its capacity */
void func_68AA40(u8 item, u8 who);          /* counts it up */
void func_68AA90(u8 item, u8 who);          /* counts it down */

/* Answers the request record d that player idx sent. With x nonzero a request is granted only if its room is the room
   of this console's player and that player is the room's first owner; with x 0 every request is granted. Kinds 1, 3, 4
   and 5 send the answer (ITEM_REQUEST_TAKEN or ITEM_REQUEST_REFUSED); release (2) and count-down (6) send none.
   File 2 only. */
/* match: the record is read through the cast at each use; a typed local pointer changes the register allocation. */
void func_00821D60(u8 *d, s32 idx, s32 x) {
    s32 kind = ((ItemRequestMsg *)d)->kind;
    s32 mayGrant;
    s32 item = ((ItemRequestMsg *)d)->item;
    s32 room = ((ItemRequestMsg *)d)->room;
    s32 arg = ((ItemRequestMsg *)d)->arg;
    s32 answer;

    if (x != 0) {
        if ((u8)room == D_47BF12[gGamePlayerNo[0]][0]) {
            mayGrant = func_00821C30(gGamePlayerNo[0]);
        } else {
            mayGrant = 0;
        }
    } else {
        mayGrant = 1;
    }
    switch (kind) {
    case ITEM_REQUEST_NONE:
        break;
    case ITEM_REQUEST_RESERVE:
        answer = ITEM_REQUEST_REFUSED;
        if (ItemSlot_IsReservedByOther(item, idx) == 0) {
            if (mayGrant) {
                ItemSlot_Reserve(item, idx);
                answer = ITEM_REQUEST_TAKEN;
            }
        }
        send_item_request_reply(idx, answer, arg);
        break;
    case ITEM_REQUEST_RELEASE:
        ItemSlot_Release(item, idx);
        break;
    case ITEM_REQUEST_CLAIM_DIRECTION: {
        u16 n = ((ItemRequestMsg *)d)->countHigh << 8;
        s32 res = ITEM_REQUEST_REFUSED;

        if (mayGrant && func_68B700(item, n, idx) != 0) {
            res = ITEM_REQUEST_TAKEN;
        }
        send_item_request_reply(idx, res, arg);
        break;
    }
    case ITEM_REQUEST_CLEAR_DIRECTION:
        func_68B880(item, idx);
        send_item_request_reply(idx, ITEM_REQUEST_TAKEN, arg);
        break;
    case ITEM_REQUEST_COUNT_UP:
        answer = ITEM_REQUEST_REFUSED;
        if (func_68AAE0(item, idx) != 0) {
            if (mayGrant) {
                func_68AA40(item, idx);
                answer = ITEM_REQUEST_TAKEN;
            }
        }
        send_item_request_reply(idx, answer, arg);
        break;
    case ITEM_REQUEST_COUNT_DOWN:
        func_68AA90(item, idx);
        break;
    }
}
