/* BOTH GAMES | include > lobby_talking_to_the_server_types.h */
#ifndef LOBBY_TALKING_TO_THE_SERVER_TYPES_H
#define LOBBY_TALKING_TO_THE_SERVER_TYPES_H

#include "common.h"

typedef struct {
    u32 size;
    u32 got;                        /* bytes received so far */
    u32 base;                       /* where it goes */
} NetPiece;

typedef struct { s8 val; u8 pad[6]; } R7;

#endif
