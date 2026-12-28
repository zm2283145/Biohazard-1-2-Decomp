#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > aq_shop.h */
#ifndef AQ_SHOP_H
#define AQ_SHOP_H

#include "common.h"

/* A user id's bytes: 16 on the US and PAL network. */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
#define MATCH_NAME_LEN 16
#else
#define MATCH_NAME_LEN 8
#endif

/* One of the four players of the match, kept in lbShop (Monster Hunter's name for the space, where it held the shop;
   Outbreak keeps the match's players there). MatchPlayer_Set fills a slot; record_battle_result and
   FriendList_ScanPlayers read each player's user id (`name`) and handle (`handle`) back with MatchPlayer_Get.
   A slot is found by its id byte, or, when `coded` is set, by its `code`. The slot's `state` is set to 1 when it is
   filled; record_battle_result sorts the players by it. What `state` and `flag` mean beyond that is unproven. */
typedef struct {
    s8 used;            /* 0x00 in use */
    s8 id;              /* 0x01 */
    s8 state;           /* 0x02 */
    s8 flag;            /* 0x03 */
    s8 coded;           /* 0x04 the slot is found by code */
    s8 code;            /* 0x05 the item code's low byte */
    u8 pad6[2];         /* 0x06 */
    u8 name[MATCH_NAME_LEN];   /* 0x08 the player's user id */
    u8 handle[0x14];    /* 0x10 the player's handle name */
} AQSHOPSLOT;           /* 0x24 */

#endif

#else
#ifndef AQ_SHOP_H
#define AQ_SHOP_H

#include "common.h"

/* A user id's bytes: 16 on the US and PAL network. */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
#define MATCH_NAME_LEN 16
#else
#define MATCH_NAME_LEN 8
#endif

/* One of the four slots of lbShop in the AQ session layer (the name comes from Monster Hunter 1; what the game
   uses the slots for is unproven). A slot is found by its id byte (a player's number), or, when `coded` is set, by
   its `code`: the item code's low byte. The slot's `state` is set to 1 when it is filled; what `state` and `flag`
   mean is unproven. */
typedef struct {
    s8 used;            /* 0x00 in use */
    s8 id;              /* 0x01 */
    s8 state;           /* 0x02 */
    s8 flag;            /* 0x03 */
    s8 coded;           /* 0x04 the slot is found by code */
    s8 code;            /* 0x05 the item code's low byte */
    u8 pad6[2];         /* 0x06 */
    u8 name[MATCH_NAME_LEN];   /* 0x08 */
    u8 second[0x14];    /* 0x10 */
} AQSHOPSLOT;           /* 0x24 */

#endif

#endif
