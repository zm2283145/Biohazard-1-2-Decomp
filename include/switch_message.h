/* BOTH GAMES | include > switch_message.h */
#ifndef SWITCH_MESSAGE_H
#define SWITCH_MESSAGE_H

/* The message that tells the others which switches and doors of a room changed. */

#include "common.h"

/* How far one switch or door of a room has moved. */
typedef struct {
    u8 room;
    u8 bit;
    s16 value;
} SwitchMove;

/* The message: up to ten of them. */
typedef struct {
    u8 type;            /* 0x0 */
    u8 len;             /* 0x1 */
    u8 unk2[2];
    u8 n;               /* 0x4 */
    u8 unk5[3];
    SwitchMove e[10];   /* 0x8 */
} SwitchMsg;

#endif
