/* FILE 2 ONLY | include > receive_room_message_f2.h */
#ifndef RECEIVE_ROOM_MESSAGE_F2_H
#define RECEIVE_ROOM_MESSAGE_F2_H

/* A message from another player about the room's flags, claims and doors. */

#include "common.h"
#include "row_views_f2.h"

/* Someone takes a claim, or gives it back. */
typedef struct {
    u8 claim;
    u8 take;
    s16 value;
} ClaimTake;

/* What the server says to that. */
typedef struct {
    u8 claim;
    u8 holder;
    u8 granted;
    u8 unk3;
    s16 value;
} ClaimAnswer;

/* The damage a door took. */
typedef struct {
    u8 room;
    u8 slot;
    s16 amount;
} DoorHit;

typedef struct {
    u8 kind;                /* 0x00: which of these it is, 0 to 9 */
    u8 unk1;
    u8 from;                /* 0x02: who sent it */
    u8 unk3;
    union {
        struct {
            u16 flag;
            u8 on;
        } event;            /* 0: an event flag */
        struct {
            u8 row;
            u8 bit;
            u8 on;
            u8 col;
        } word;             /* 1: a flag of the room */
        ClaimTake take;     /* 2 */
        ClaimAnswer answer; /* 3 */
        struct {
            u8 count;
            u8 unk1[3];
            DoorHit hits[1];
        } doors;            /* 4 */
        struct {
            u8 set;
            u8 value;
        } released;         /* 6: an enemy set let out */
        struct {
            u8 room;
            u8 bit;
            u8 on;
        } lock;             /* 7: a door locked */
        struct {
            u16 slot;
            u8 who;
            u8 op;
            f32 pos[3];
        } item;             /* 9: an item picked up, put down or used */
    } u;
} RoomNetMsg;

extern EnemyRowByte gEnemySetsReleased[];

void Door_TakeDamage(u8 room, u8 slot, s32 amount);
void Door_SetLockedAndBindPose();

#endif
