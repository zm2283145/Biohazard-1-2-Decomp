#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > offline_item_request.h */
/* The item and room-object requests that File 2's single player answers (src/offline_mode/item_request_f2.c). */
#ifndef OFFLINE_ITEM_REQUEST_H
#define OFFLINE_ITEM_REQUEST_H

#include "common.h"

/* What a request record asks for. */
typedef enum {
    ITEM_REQUEST_NONE = 0,
    ITEM_REQUEST_RESERVE = 1,           /* reserve the item for the player (answered: 1 taken, 2 not) */
    ITEM_REQUEST_RELEASE = 2,           /* give the reservation back */
    ITEM_REQUEST_CLAIM_DIRECTION = 3,   /* claim a room object's second direction (answered: 1 got it, 2 not) */
    ITEM_REQUEST_CLEAR_DIRECTION = 4,   /* clear that claim (answered: 1) */
    ITEM_REQUEST_COUNT_UP = 5,          /* count the room object up when its counter has room (answered: 1, 2) */
    ITEM_REQUEST_COUNT_DOWN = 6         /* count the room object down */
} ItemRequestKind;

/* The answers a request gets. */
#define ITEM_REQUEST_TAKEN 1
#define ITEM_REQUEST_REFUSED 2

/* A received request record for one player (see func_00821D60). */
typedef struct {
    u8 unk0[8];
    u8 kind;                /* 0x08: an ItemRequestKind */
    u8 unk9[3];
    u8 item;                /* 0x0C: the item, or the room object */
    u8 room;                /* 0x0D: the room the sender is in */
    u8 arg;                 /* 0x0E: handed back with the answer */
    u8 countHigh;           /* 0x0F: the high byte of the count for the direction claim */
} ItemRequestMsg;

#endif

#else
/* The item and room-object requests that File 2's single player answers (src/offline_mode/item_request_f2.c). */
#ifndef OFFLINE_ITEM_REQUEST_H
#define OFFLINE_ITEM_REQUEST_H

#include "common.h"

/* What a request record asks for. */
typedef enum {
    ITEM_REQUEST_NONE = 0,
    ITEM_REQUEST_RESERVE = 1,           /* reserve the item for the player (answered: 1 taken, 2 not) */
    ITEM_REQUEST_RELEASE = 2,           /* give the reservation back */
    ITEM_REQUEST_CLAIM_DIRECTION = 3,   /* claim a room object's second direction (answered: 1 got it, 2 not) */
    ITEM_REQUEST_CLEAR_DIRECTION = 4,   /* clear that claim (answered: 1) */
    ITEM_REQUEST_COUNT_UP = 5,          /* count the room object up when its counter has room (answered: 1, 2) */
    ITEM_REQUEST_COUNT_DOWN = 6         /* count the room object down */
} ItemRequestKind;

/* The answers a request gets. */
#define ITEM_REQUEST_TAKEN 1
#define ITEM_REQUEST_REFUSED 2

/* A received request record for one player (see func_00821D60). */
typedef struct {
    u8 unk0[8];
    u8 kind;                /* 0x08: an ItemRequestKind */
    u8 unk9[3];
    u8 item;                /* 0x0C: the item, or the room object */
    u8 room;                /* 0x0D: the room the sender is in */
    u8 arg;                 /* 0x0E: handed back with the answer */
    u8 countHigh;           /* 0x0F: the high byte of the count for the direction claim */
} ItemRequestMsg;

#endif

#endif
