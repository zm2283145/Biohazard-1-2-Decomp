#ifndef AQ_SHOP_H
#define AQ_SHOP_H

#include "common.h"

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
    u8 name[8];         /* 0x08 */
    u8 second[0x14];    /* 0x10 */
} AQSHOPSLOT;           /* 0x24 */

#endif
