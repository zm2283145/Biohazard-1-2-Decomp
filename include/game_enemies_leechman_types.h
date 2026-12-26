/* BOTH GAMES | include > game_enemies_leechman_types.h */
#ifndef GAME_ENEMIES_LEECHMAN_TYPES_H
#define GAME_ENEMIES_LEECHMAN_TYPES_H

#include "common.h"
#include "enemy_knock.h"

/* The Leech Man (enemy type 27, File 1 only) as its own code sees it: the members its steps read by name. Every enemy
   has the same first 0xCD8 bytes (include/enemy.h); from there on each kind of enemy keeps its own facts. The two
   offsets on each line are the Japanese and the PAL release's. */
typedef struct Leechman {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[0xB36];
#else
    u8 pad0[0xB1E];
#endif
    u8 grabAnswer;      /* 0xB1E / 0xB36: the two actors pass the grab state here (6: let go) */
    u8 hitWhere;        /* 0xB1F / 0xB37: which side the hit came from (half or quarter turn) */
    u8 padB20[0xCD8 - 0xB20];
    Knock hitSlots[2];  /* 0xCD8 / 0xCF0: its two knock-back pushes */
    Vec3 itemPos;       /* 0xD00 / 0xD18: where the floor item it goes for lies */
    Vec3 pointPos;      /* 0xD0C / 0xD24: the room point it walks to */
    Vec3 delta;         /* 0xD18 / 0xD30: how far it moves each frame to reach a place */
    f32 phaseA;         /* 0xD24 / 0xD3C: the first pulse countdown (Leechman_UpdatePulses) */
    f32 phaseB;         /* 0xD28 / 0xD40: the second pulse countdown */
    s16 wait;           /* 0xD2C / 0xD44: frames before it may leave its room */
    s16 chaseTime;      /* 0xD2E / 0xD46: frames spent waiting or chasing in this room */
    u8 timedItem;       /* 0xD30 / 0xD48: the floor item whose minute timer is running */
    u8 status2Mask;     /* 0xD31 / 0xD49: one bit for each player in the game who is bleeding (status 2) */
    s8 rememberedSlot;  /* 0xD32 / 0xD4A: the last player to start bleeding (-1: none) */
    u8 unkD33;          /* 0xD33 / 0xD4B: counts up when its trail of leech effects starts */
} Leechman;

typedef struct {
    s16 v[8];
} Delays8;

#endif
