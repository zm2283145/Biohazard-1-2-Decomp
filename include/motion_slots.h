/* BOTH GAMES | include > motion_slots.h */
#ifndef MOTION_SLOTS_H
#define MOTION_SLOTS_H

#include "common.h"

/* An actor's set of motions, and the parts of its model a motion moves. */

/* A set of motions: how many tracks each has, and their ids by hundreds. */
typedef struct {
    u8 base;            /* 0x0: the first of its tracks */
    u8 stride;          /* 0x1: how many tracks a motion has */
    u16 pad2;
    u16 slot[1];        /* 0x4 */
} MotionSlots;

/* A motion as it lies in memory, as far as how many parts it moves. */
typedef struct {
    u8 unk0[2];
    s16 count;          /* 0x2 */
} MotionHead;

/* A part of a model, as far as the track that moves it. */
typedef struct {
    u8 unk0[0xC6];
    s16 track;          /* 0xC6: 0 = none */
} TrackedPart;

/* A model, as far as its parts. */
typedef struct {
    u8 unk0[0x820];
    TrackedPart *parts[1];    /* 0x820 */
} ModelParts;

#endif
