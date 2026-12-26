#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > control_message.h */
#ifndef CONTROL_MESSAGE_H
#define CONTROL_MESSAGE_H

#include "common.h"

/* The control messages other players' consoles send in a session (SINGLE.BIN and NETAQ.BIN), and the record that
   hands one to the host sync. src/offline_mode/ and src/online/game_session/ use these two types. */

/* A control message as it arrives. */
typedef struct {
    s32 first;              /* 0x00: the sender's frame (single.c copies the queued record's time here) */
    u16 player;             /* 0x04: the sender's player number, counted from 1 */
    u8 type;                /* 0x06: the queued record's type byte (single.c copies it here) */
    u8 flags;               /* 0x07: the queued record's flags byte */
    u8 payload[0xF4];       /* 0x08: the data; its byte 1 is how many bytes are passed on */
} ControlMsg;

/* The record the host sync takes for one player. */
typedef struct {
    s32 kind;               /* 0x00: 1 for another player's data */
    s32 first;              /* 0x04: the message's first word: the sender's frame */
    u8 data[40];            /* 0x08: the data passed on */
} ForwardMsg;

void sync_host_sub(ForwardMsg *f, s32 to);

#endif

#else
#ifndef CONTROL_MESSAGE_H
#define CONTROL_MESSAGE_H

#include "common.h"

/* The control messages other players' consoles send in a session (SINGLE.BIN and NETAQ.BIN), and the record that
   hands one to the host sync. src/offline_mode/ and src/online/game_session/ use these two types. */

/* A control message as it arrives. */
typedef struct {
    s32 first;              /* 0x00: the sender's frame (single.c copies the queued record's time here) */
    u16 player;             /* 0x04: the sender's player number, counted from 1 */
    u8 type;                /* 0x06: the queued record's type byte (single.c copies it here) */
    u8 flags;               /* 0x07: the queued record's flags byte */
    u8 payload[0xF4];       /* 0x08: the data; its byte 1 is how many bytes are passed on */
} ControlMsg;

/* The record the host sync takes for one player. */
typedef struct {
    s32 kind;               /* 0x00: 1 for another player's data */
    s32 first;              /* 0x04: the message's first word: the sender's frame */
    u8 data[40];            /* 0x08: the data passed on */
} ForwardMsg;

void sync_host_sub(ForwardMsg *f, s32 to);

#endif

#endif
