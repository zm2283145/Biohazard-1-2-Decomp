/* BOTH GAMES | include > online > net_room_make.h */
#ifndef ONLINE_NET_ROOM_MAKE_H
#define ONLINE_NET_ROOM_MAKE_H
#include "common.h"

/* The settings of a room to make (0x6A bytes): what the room screens fill in, create_slot_sm_arm copies into
   CnetSys_w.rule, and __cnet_bgProg_RoomSetRule sends to the lobby server. MH1's CNET_RULE in the same place has an
   explanation as well. */
typedef struct NetRoomMake {
    char name[0x41];            /* 0x00 */
    char pass[9];               /* 0x41: the password; empty for none */
    u8 pick[0x20];              /* 0x4A: the value chosen for each rule (gNetAreaList[i].cur) */
} NetRoomMake;

#endif
