/* BOTH GAMES | include > enemy_set_route_work.h */
#ifndef ENEMY_SET_ROUTE_WORK_H
#define ENEMY_SET_ROUTE_WORK_H

#include "common.h"

/* The work record of an enemy set that walks from room to room (its route): the route points it was given, how long
   it waits at the next door, and the step it is on. It is the second argument of the route functions. */
typedef struct {
    u8 pad0[0x10];
    s16 nearestPoint;   /* 0x10: the room's route point nearest to where it starts */
    s16 wait;           /* 0x12: frames to wait before it may go on */
    u8 pad14[2];
    s16 endPoint;       /* 0x16: the route point it walks to (-1: none) */
    u8 step;            /* 0x18: the step of its route work (8 not let out yet, 0x14 to 0x16 dead, 0xA free) */
} EnemySetRouteWork;

#endif
