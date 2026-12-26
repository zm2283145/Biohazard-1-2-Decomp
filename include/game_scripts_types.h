/* BOTH GAMES | include > game_scripts_types.h */
#ifndef GAME_SCRIPTS_TYPES_H
#define GAME_SCRIPTS_TYPES_H

#include "common.h"

typedef struct {
    s16 player; /* 0x00: the player's slot */
    u8 pad2[2];
    s16 item;   /* 0x04 */
    u8 pad6[2];
    s16 param;  /* 0x08: handed to the item slot as it is made */
    u8 padA[2];
    s16 count;  /* 0x0C */
} GiveItemArgs;

typedef struct {
    f32 rot[3];
    f32 off[3];
} MatrixAdjust;

typedef struct ResNode {
    u8 pad0[0x28];
    struct ResNode *next;
    u8 pad2C[4];
    u8 kind;
    u8 pad31[0xF];
    s32 recIdx;
    s16 mode;
    u16 a;
    u16 b;
    u16 c;
} ResNode;


#endif
